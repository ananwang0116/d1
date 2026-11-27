#!/usr/bin/python3
# Usage (started detached by web_server, or by hand): /usr/bin/python3 -I tools/finish_map.py <run dir> <map name> <maps dir>
# Waits (up to 120 s) until <run>/events.log has "[run] KILO_SAVED" (Leg-KILO writes its map when the launch is stopped),
# then runs tools/run_to_2d_map.py, copies the run's 3D global map to maps/<name>/cloud.pcd (the web page shows it) and, if
# <run>/route.yaml exists (the web console's "save the driven path"), puts it at maps/<name>/routes/<route>.yaml.
# Output goes to <run>/finish_map.log. Never overwrites a map. It outlives the launch on purpose (own session).
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path


def say(text):
    print(time.strftime('%H:%M:%S'), text, flush=True)


def main():
    if len(sys.argv) < 4:
        print(open(__file__).read().split('import shutil')[0])
        return 2
    run, name, maps_dir = Path(sys.argv[1]), sys.argv[2], Path(sys.argv[3])
    ws = Path(__file__).resolve().parents[1]
    say(f'waiting for KILO_SAVED in {run}/events.log')
    deadline = time.time() + 120
    while time.time() < deadline:
        log = run / 'events.log'
        if log.is_file() and '[run] KILO_SAVE_FAILED' in log.read_text(errors='replace'):
            say('FAIL SLAM did not finish saving its map; see launch.log and lio/save_result.json')
            return 1
        if log.is_file() and '[run] KILO_SAVED' in log.read_text(errors='replace'):
            break
        time.sleep(1)
    else:
        say('FAIL no KILO_SAVED within 120 s: Leg-KILO did not write its map (check launch.log); nothing made')
        return 1
    log_text = (run / 'events.log').read_text(errors='replace')
    say('KILO_SAVED seen, making the 2D map')
    r = subprocess.run([sys.executable, str(ws / 'tools' / 'run_to_2d_map.py'), str(run), name], capture_output=True, text=True)
    say(r.stdout.strip())
    if r.returncode != 0:
        why = r.stderr.strip().splitlines()[-1][:300] if r.stderr.strip() else 'see the lines above'
        kilo = re.search(r'\[run\] KILO_SAVED returncode=(-?\d+)', log_text)
        jumps = re.findall(r'^(\S+ \S+) .*\[loc\] JUMP', log_text, re.M)
        gaps = re.findall(r'^(\S+ \S+) .*\[dev\] IMU_GAP count=\d+ longest_ms=(\d+)', log_text, re.M)
        hints = []
        if kilo and kilo.group(1) != '0':
            hints.append(f'Leg-KILO exited abnormally (returncode {kilo.group(1)}; -6 = aborted)')
        if jumps:
            hints.append(f'its pose jumped {len(jumps)} time(s), first at {jumps[0][-12:]}')
        if gaps:
            hints.append(f'IMU gaps: first at {gaps[0][0][-12:]} ({gaps[0][1]} ms)')
        say('FAIL no map made: ' + (why if not hints else '; '.join(hints) + ' - the map of this run is not usable, make a new one'))
        return 1
    clouds = sorted((run / 'kilo').glob('kilo_*/global_map/global_map.pcd'))
    if clouds:
        shutil.copy2(clouds[-1], maps_dir / name / 'cloud.pcd')
        say(f'copied {clouds[-1].name} -> {maps_dir / name}/cloud.pcd')
    else:
        say('no global_map.pcd in the run: the map has no 3D cloud')
    route = run / 'route.yaml'
    if route.is_file():                                  # written by the web console when the user asked to keep the driven path
        import yaml
        r = yaml.safe_load(route.read_text())
        dest = maps_dir / name / 'routes'
        dest.mkdir(exist_ok=True)
        (dest / f"{r['name']}.yaml").write_text(yaml.safe_dump(r, allow_unicode=True))
        say(f"teach route {r['name']} saved ({r['length_m']} m, {len(r['marks'])} marks)")
    say(f'DONE map {name}: start the stack with mode:=nav map:={name}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
