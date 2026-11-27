"""Short-lived export client for an external LIO-SAM (no TF, no motion). Run in a child with the owner's message library.
It only asks for a NEW destination inside OUR run. The owner's service prepends HOME and removes that destination.
Never pass an arbitrary folder or an existing map path to that service.
"""
import argparse
import json
import os
import re
import time
import uuid
from pathlib import Path

from go2_loc import lio_core
from go2_common import names


def export_destination(run, home=None):
    run, home = Path(run).resolve(), Path(home or Path.home()).resolve()
    run.relative_to(home)                     # rejects non-home paths (the service prepends HOME)
    if 'runs' not in run.parts or not (run/'lio/attachment.json').is_file():
        raise ValueError('export is restricted to an attachment run under our runs directory')
    dest = run/'lio'/('export_' + uuid.uuid4().hex)
    if not re.fullmatch(r'[A-Za-z0-9_./-]+', str(dest)) or dest.exists():
        raise ValueError('unsafe/existing external export destination')
    return dest, '/' + str(dest.relative_to(home))


def main():
    import rclpy
    from rclpy.node import Node
    from lio_sam.srv import SaveMap
    parser = argparse.ArgumentParser();parser.add_argument('--run', required=True);args = parser.parse_args()
    run = Path(args.run);marker = run/'lio/save_result.json'
    rclpy.init(args=[]);node = Node('go2_lio_export', start_parameter_services=False)
    try:
        a = json.loads((run/'lio/attachment.json').read_text())
        dest, request_path = export_destination(run, a['export_home'])
        client = node.create_client(SaveMap, names.LIO_SAVE_MAP)
        if not client.wait_for_service(timeout_sec=8.):
            raise RuntimeError('external LIO save_map service is unavailable; keep the owner running until export finishes')
        req = SaveMap.Request();req.destination = request_path;req.resolution = .05
        future = client.call_async(req);deadline = time.monotonic()+20.
        while not future.done() and time.monotonic()<deadline:
            rclpy.spin_once(node, timeout_sec=.1)
        if not future.done() or not future.result().success:
            raise RuntimeError('external LIO map export failed/timed out')
        origin = json.loads((run/'lio/global_origin.json').read_text())
        n = lio_core.convert_external_map(dest, run, origin, a['R_base_sensor'], a['t_base_sensor'])
        result = {'success': True, 'points': n, 'source': 'external loop-corrected map export', 'export': str(dest)}
        rc = 0
    except Exception as e:
        result = {'success': False, 'error': f'{type(e).__name__}: {e}'};rc = 1
    finally:
        node.destroy_node();rclpy.shutdown()
    tmp = marker.with_suffix('.tmp');tmp.write_text(json.dumps(result));tmp.replace(marker)
    print(json.dumps(result), flush=True)
    return rc


if __name__ == '__main__':
    raise SystemExit(main())
