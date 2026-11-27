import types

from go2_bringup import mid360_session as m


def make_proc(tmp_path, procs):
    """A fake /proc: procs = {pid: [argv...]}."""
    root = tmp_path / 'proc'
    root.mkdir()
    for pid, argv in procs.items():
        d = root / str(pid)
        d.mkdir()
        (d / 'cmdline').write_bytes(b'\0'.join(a.encode() for a in argv) + b'\0')
    (root / 'self').mkdir()
    return root


def project(tmp_path):
    binary = tmp_path / 'livox_ros_driver2_node'
    binary.write_text('')
    params = tmp_path / 'driver.params.yaml'
    params.write_text('')
    return str(binary), str(params)


class Child:
    def __init__(self, on_poll=None):
        self.returncode, self.on_poll = None, on_poll

    def poll(self):
        if self.on_poll:
            self.on_poll()
        return self.returncode


def test_one_project_driver_is_left_alone(tmp_path):
    b, p = project(tmp_path)
    proc = make_proc(tmp_path, {11: [b, '--ros-args', '--params-file', p]})
    spawned = []
    out = m.ensure(b, p, str(tmp_path), str(proc), lambda *a, **k: spawned.append(a), lambda s: None, state_dir=tmp_path / 's')
    assert out == 'already running (left alone)' and spawned == []


def test_a_foreign_driver_is_a_conflict_and_nothing_is_started(tmp_path):
    b, p = project(tmp_path)
    proc = make_proc(tmp_path, {11: ['/opt/other/livox_ros_driver2_node', '--params-file', p]})
    spawned = []
    out = m.ensure(b, p, str(tmp_path), str(proc), lambda *a, **k: spawned.append(a), lambda s: None, state_dir=tmp_path / 's')
    assert out.startswith('conflict') and spawned == []


def test_two_drivers_are_a_conflict_even_if_both_are_ours(tmp_path):
    b, p = project(tmp_path)
    argv = [b, '--ros-args', '--params-file', p]
    proc = make_proc(tmp_path, {11: argv, 12: argv})
    assert m.ensure(b, p, str(tmp_path), str(proc), lambda *a, **k: 1 / 0, lambda s: None, state_dir=tmp_path / 's').startswith('conflict')


def test_no_driver_starts_one_and_verifies(tmp_path):
    b, p = project(tmp_path)
    proc = make_proc(tmp_path, {})
    calls = []

    def spawn(cmd, **kw):
        calls.append(cmd)
        return Child(on_poll=lambda: make_proc_add(proc, 99, [b, '--ros-args', '--params-file', p]))
    out = m.ensure(b, p, str(tmp_path), str(proc), spawn, lambda s: None, state_dir=tmp_path / 's')
    assert out == 'started'
    assert calls and calls[0][0] == 'bash' and b in calls[0][2] and p in calls[0][2] and 'setup.bash' in calls[0][2]


def make_proc_add(root, pid, argv):
    d = root / str(pid)
    if not d.exists():
        d.mkdir()
        (d / 'cmdline').write_bytes(b'\0'.join(a.encode() for a in argv) + b'\0')


def test_a_start_that_never_appears_is_reported_not_raised(tmp_path):
    b, p = project(tmp_path)
    proc = make_proc(tmp_path, {})
    out = m.ensure(b, p, str(tmp_path), str(proc), lambda *a, **k: Child(), lambda s: None, state_dir=tmp_path / 's', wait_s=3)
    assert out.startswith('start did not bring it up')


def test_a_driver_that_exits_at_once_is_reported(tmp_path):
    b, p = project(tmp_path)
    proc = make_proc(tmp_path, {})
    dead = Child()
    dead.returncode = 3
    out = m.ensure(b, p, str(tmp_path), str(proc), lambda *a, **k: dead, lambda s: None, state_dir=tmp_path / 's')
    assert out.startswith('start failed (exit 3)')


def test_no_binary_on_the_desk_does_nothing(tmp_path):
    assert m.ensure(str(tmp_path / 'nope'), 'x', str(tmp_path), str(tmp_path), lambda *a, **k: 1 / 0).startswith('skipped')


def test_an_exception_is_reported_not_raised(tmp_path):
    b, p = project(tmp_path)

    def boom(*a, **k):
        raise PermissionError('no')
    out = m.ensure(b, p, str(tmp_path), str(tmp_path / 'missing_proc'), boom, lambda s: None, state_dir=tmp_path / 's')
    assert out.startswith('failed:')


def test_driver_on_another_params_file_is_not_the_project_driver(tmp_path):
    b, p = project(tmp_path)
    item = {'executable': str(tmp_path / 'livox_ros_driver2_node'), 'args': [b, '--params-file', str(tmp_path / 'other.yaml')]}
    assert not m.is_project_driver(item, b, p)
    item['args'] = [b]
    assert not m.is_project_driver(item, b, p)
