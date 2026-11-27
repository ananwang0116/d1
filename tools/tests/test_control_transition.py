import sys
from pathlib import Path
import pytest
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from control_transition import prepare,TakeoverError

class Fake:
    def __init__(self):
        self.calls=[];self.fail=None
        self.state={'mapping_active':False,'mapping_process':False,'mapping_pgo_process':False,'vendor_teleop_enabled':False,
          'sdk_connections':1,'sdk_connection_pids':[99],'motion_main_pid':99,'motion_service':'active','orchestrator_running':True,'tracker_running':True,'bridge_pids':[321]}
    def snapshot(self):self.calls.append('snapshot');return self.state
    def run(self,x):
        self.calls.append(x)
        if self.fail==x:raise RuntimeError('injected failure')
    def stop_managed(self,x):self.run(x)
    def stop_verified_bridge(self,p):self.run('bridge:'+str(p))
    def stop_motion_service(self):self.run('motion')
    def verify_quiet(self):self.run('verify')

def test_mapping_or_unknown_connection_never_stops_services():
    for k,v in [('mapping_active',True),('sdk_connections',2)]:
        f=Fake();f.state[k]=v
        with pytest.raises(TakeoverError):prepare(f)
        assert f.calls==['snapshot']

def test_order_and_fail_closed():
    f=Fake();f.fail='bridge:321'
    with pytest.raises(TakeoverError,match='orchestrator, tracker'):prepare(f)
    assert f.calls==['snapshot','orchestrator','tracker','bridge:321']

def test_success_requires_final_exclusivity_check():
    f=Fake();assert prepare(f)==['orchestrator','tracker','bridge:321','motion_service']
    assert f.calls[-1]=='verify'

def test_cancellation_stops_further_transitions():
    f=Fake()
    with pytest.raises(TakeoverError,match='orchestrator'):
        prepare(f,cancelled=lambda: 'orchestrator' in f.calls)
    assert f.calls==['snapshot','orchestrator']

def test_single_unknown_sdk_connection_is_not_assumed_to_be_vendor_service():
    f=Fake();f.state['sdk_connection_pids']=[123]
    with pytest.raises(TakeoverError,match='无法归属'):
        prepare(f)
    assert f.calls==['snapshot']
