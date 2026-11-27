import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/home/an/go2_v3/runs/_analysis/realtime_port/install/go2_bringup'
