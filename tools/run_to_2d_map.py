#!/usr/bin/python3
# Usage: source ~/go2_v3/go2_env.sh; /usr/bin/python3 tools/run_to_2d_map.py runs/<run> <map name>
# Offline, read-only on the run: Leg-KILO's submaps (runs/<run>/kilo/runtime/, copied there by the launch when
# legkilo_node exits) -> maps/<map name>/map.pgm + map.yaml + source.md (2D occupancy map for per_map; unknown = 205, read as unknown with free_thresh 0.196).
# Each submap's floor plane is fitted and the submap levelled to z=0 (Leg-KILO's z / roll / pitch drift stacks floors in
# the 3D map), then cut: LOW band any point = occupied, HIGH band only solid columns, floor band + walked path = free.
# Ported from ~/go2_kilo/tools/pcd_to_2d_map.py (algorithm unchanged; output layout, no PIL/matplotlib). Never overwrites.
# Frame: Leg-KILO world = odom of THAT run = where the dog stood at its start (map -> odom = identity there).
import csv
import re
import struct
import sys
from datetime import datetime
from pathlib import Path

import cv2
import numpy as np

RES = 0.05
LOW = (0.12, 0.55)       # [m above floor] what the dog (0.52 m high) can hit: any point counts
HIGH = (0.55, 1.60)      # higher up only a solid column counts (a wall, not a table top); ceilings (>2 m) are excluded
HIGH_MIN = 4
FLOOR_BAND = 0.06        # |z| < this = floor seen => free space evidence
MIN_PTS = 1              # points in a 5 cm column (in the band, all submaps) to call it occupied (the clouds are sparse)


def lzf_decompress(data, out_len):
    out = bytearray(); i = 0
    while i < len(data):
        c = data[i]; i += 1
        if c < 32:
            out += data[i:i + c + 1]; i += c + 1
        else:
            ln = c >> 5
            if ln == 7: ln += data[i]; i += 1
            ref = len(out) - ((c & 0x1f) << 8) - data[i] - 1; i += 1
            for _ in range(ln + 2):
                out.append(out[ref]); ref += 1
    assert len(out) == out_len
    return bytes(out)


def load_xyz(path):
    """x y z of a submap .pcd: Leg-KILO's binary_compressed (columns) or the LIO-SAM bridge's plain binary (rows, fields x y z)."""
    raw = open(path, 'rb').read()
    if b'DATA binary_compressed\n' not in raw[:600]:
        end = raw.index(b'DATA binary\n') + len(b'DATA binary\n')
        n = int(re.search(r'POINTS (\d+)', raw[:end].decode()).group(1))
        return np.frombuffer(raw[end:end + 12 * n], dtype=np.float32).reshape(n, 3).astype(np.float64)
    end = raw.index(b'DATA binary_compressed\n') + len(b'DATA binary_compressed\n')
    n = int(re.search(r'POINTS (\d+)', raw[:end].decode()).group(1))
    comp, uncomp = struct.unpack('<II', raw[end:end + 8])
    body = lzf_decompress(raw[end + 8:end + 8 + comp], uncomp)
    return np.frombuffer(body, dtype=np.float32, count=3 * n).reshape(3, n).T.astype(np.float64)


def quat_to_R(x, y, z, w):
    return np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
                     [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
                     [2 * (x * z - y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y)]])


def rot_between(a, b):
    """Smallest rotation taking unit a onto unit b."""
    v = np.cross(a, b); c = float(a @ b)
    if np.linalg.norm(v) < 1e-9: return np.eye(3)
    K = np.array([[0, -v[2], v[1]], [v[2], 0, -v[0]], [-v[1], v[0], 0]])
    return np.eye(3) + K + K @ K / (1 + c)


def fit_floor(pw, rng):
    """pw: Nx3 world points of one submap.  Floor = biggest near-horizontal plane among the lowest points."""
    low = pw[pw[:, 2] <= np.percentile(pw[:, 2], 40)]  # a perfectly planar exported floor must not produce an empty set
    best, best_n = None, 0
    for _ in range(300):
        s = low[rng.choice(len(low), 3, replace=False)]
        n = np.cross(s[1] - s[0], s[2] - s[0]); ln = np.linalg.norm(n)
        if ln < 1e-9: continue
        n /= ln
        if n[2] < 0: n = -n
        if n[2] < 0.97: continue
        d = -n @ s[0]
        cnt = int((np.abs(low @ n + d) < 0.05).sum())
        if cnt > best_n: best, best_n = (n, d), cnt
    n, d = best
    for _ in range(3):                                   # refine on the inliers (least squares)
        inl = low[np.abs(low @ n + d) < 0.05]
        c = inl.mean(0); u, s, vt = np.linalg.svd(inl - c, full_matrices=False)
        n = vt[2] if vt[2][2] > 0 else -vt[2]; d = -n @ c
    return n, d, int((np.abs(pw @ n + d) < 0.05).sum()) / len(pw)


def level_run(run, rng=None, verbose=True):
    """-> (levelled Nx3 world cloud, submap rows).  Each submap's floor is fitted and moved to z=0."""
    rng = rng or np.random.default_rng(0)
    rows = list(csv.DictReader(open(run + '/runtime/submaps.csv')))
    clouds = []
    for r in rows:
        i = int(r['submap_id'])
        p = load_xyz(f'{run}/runtime/submap_{i}.pcd')
        t = np.array([float(r['backend_t' + a]) for a in 'xyz'])
        R = quat_to_R(*[float(r['backend_q' + a]) for a in ('x', 'y', 'z', 'w')])
        pw = p @ R.T + t
        n, d, frac = fit_floor(pw, rng)
        tilt = np.degrees(np.arccos(n[2]))
        # rotate about the submap origin (xy of t) so the floor normal becomes +z, then drop the floor to z=0 at that xy
        Q = rot_between(n, np.array([0, 0, 1.0]))
        pivot = np.array([t[0], t[1], -(n[0] * t[0] + n[1] * t[1] + d) / n[2]])   # floor point under the submap origin
        pl = (pw - pivot) @ Q.T + np.array([pivot[0], pivot[1], 0.0])   # rotate about the floor point under the origin, keep xy there
        clouds.append(pl)
        if verbose: print(f'submap {i:2d}: {len(p):5d} pts  origin z {t[2]:+.2f}  floor tilt {tilt:4.1f} deg  floor under origin z {pivot[2]:+.2f}  floor inliers {frac:.0%}')
    return np.vstack(clouds), rows


def frames_xy(run):
    return np.array([[float(r['tx']), float(r['ty'])] for r in csv.DictReader(open(run + '/runtime/frontend_frames.csv'))])


def build_map(P, traj, prefix):
    """P: levelled Nx3 world cloud (floor = z 0); traj: Mx2 xy where the dog walked (free).  Writes prefix.pgm/.yaml/_debug.png."""
    print('levelled z range', P[:, 2].min(), P[:, 2].max())


    x0, y0 = P[:, 0].min() - 1, P[:, 1].min() - 1
    W = int((P[:, 0].max() + 1 - x0) / RES) + 1; H = int((P[:, 1].max() + 1 - y0) / RES) + 1
    ix = ((P[:, 0] - x0) / RES).astype(int); iy = ((P[:, 1] - y0) / RES).astype(int)
    z = P[:, 2]
    occ = np.zeros((H, W), int); flo = np.zeros((H, W), bool)
    hi = np.zeros((H, W), int)
    m = (z > LOW[0]) & (z < LOW[1]); np.add.at(occ, (iy[m], ix[m]), 1)
    m = (z > HIGH[0]) & (z < HIGH[1]); np.add.at(hi, (iy[m], ix[m]), 1)
    m = np.abs(z) < FLOOR_BAND; flo[iy[m], ix[m]] = True
    from scipy import ndimage as ndi
    occupied = ndi.binary_dilation((occ >= MIN_PTS) | (hi >= HIGH_MIN))      # 1 cell = ~10 cm thick walls
    # trajectory cells are free for sure (the dog stood there)
    tj = np.zeros((H, W), bool); tj[((traj[:, 1] - y0) / RES).astype(int), ((traj[:, 0] - x0) / RES).astype(int)] = True
    walked = ndi.binary_dilation(tj, iterations=int(0.35 / RES))      # the dog stood here: nothing can be occupied (noise / its own body)
    occupied &= ~walked
    grid = np.full((H, W), 205, np.uint8)                  # unknown
    free = (ndi.binary_closing(flo, iterations=3) | walked) & ~occupied
    grid[free] = 254
    # drop isolated speckle: occupied components smaller than 12 cells
    lab, nlab = ndi.label(occupied, structure=np.ones((3, 3)))
    size = ndi.sum(occupied, lab, range(1, nlab + 1))
    keep = np.isin(lab, 1 + np.flatnonzero(size >= 12))
    grid[keep] = 0
    img = np.flipud(grid)
    cv2.imwrite(prefix + '.pgm', img)
    open(prefix + '.yaml', 'w').write(f'image: {Path(prefix).name}.pgm\nmode: trinary\nresolution: {RES}\norigin: [{x0:.3f}, {y0:.3f}, 0]\nnegate: 0\noccupied_thresh: 0.65\nfree_thresh: 0.196\n')
    return dict(width=W, height=H, occupied=int(keep.sum()), free=int(free.sum()), origin=(round(x0, 3), round(y0, 3)))
    print('map', W, 'x', H, 'cells; occupied', int(keep.sum()), 'free', int(free.sum()), 'origin', x0, y0)




def main():
    if len(sys.argv) != 3:
        print(__doc__ or open(__file__).read().split('import csv')[0])
        return 2
    run, name = Path(sys.argv[1].rstrip('/')), sys.argv[2]
    runtime = run / 'kilo'
    if not (runtime / 'runtime' / 'submaps.csv').is_file():
        print(f'{runtime}/runtime/submaps.csv not found: was Leg-KILO running and stopped with Ctrl-C in that run?')
        return 2
    ws = Path(__file__).resolve().parents[1]
    out = ws / 'maps' / name
    if out.exists():
        print(f'{out} exists; choose another name (maps are never overwritten)')
        return 2
    n_rows = len(list(csv.DictReader(open(runtime / 'runtime' / 'submaps.csv'))))
    if n_rows == 0:
        n_pcd = len(list((runtime / 'runtime').glob('submap_*.pcd')))
        print('submaps.csv has no rows: Leg-KILO writes its pose tables only when it shuts down cleanly, and this run did not '
              f'(it aborted or was killed; {n_pcd} submap files exist but without poses they cannot be placed). Nothing to build from; '
              'see KILO_SAVED returncode and the [loc] JUMP events in the run\'s events.log. (This used to end in '
              '"ValueError: need at least one array to concatenate".)')
        return 3
    P, rows = level_run(str(runtime))
    out.mkdir(parents=True)
    info = build_map(P, frames_xy(str(runtime)), str(out / 'map'))
    (out / 'source.md').write_text(
        f"# {name}\n\n- made: {datetime.now().isoformat(timespec='seconds')} by tools/run_to_2d_map.py\n- run: {run}\n"
        f"- submaps: {len(rows)}\n- size: {info['width']} x {info['height']} cells at {RES} m, origin {info['origin']}\n"
        f"- occupied cells {info['occupied']}, free cells {info['free']}\n"
        f"- bands: LOW {LOW} m any point, HIGH {HIGH} m columns >= {HIGH_MIN} points, floor |z| < {FLOOR_BAND} m\n"
        f"- frame: odom of that run (start pose of the dog)\n")
    if (run/'lio/attachment.json').is_file():
        with (out/'source.md').open('a') as f:
            f.write('- backend: external LIO-SAM loop-corrected export; includes its full current mapping session.\n'
                    '- origin: dog body pose when our bridge joined; inputs/rotation provenance in lio/attachment.json.\n')
    print(f'wrote {out}/map.pgm, map.yaml, source.md; add a row to maps/README.md')
    return 0


if __name__ == '__main__':
    sys.exit(main())
