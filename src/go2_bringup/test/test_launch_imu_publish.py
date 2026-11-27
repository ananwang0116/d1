import ast
from pathlib import Path


def test_dev_bridge_launch_sets_imu_publication_from_slam_mode():
    launch_file = Path(__file__).parents[1] / 'launch' / 'go2.launch.py'
    tree = ast.parse(launch_file.read_text())
    dev_bridge = next(
        call for call in ast.walk(tree)
        if isinstance(call, ast.Call)
        and isinstance(call.func, ast.Name) and call.func.id == 'Node'
        and any(k.arg == 'name' and isinstance(k.value, ast.Constant) and k.value.value == 'dev_bridge'
                for k in call.keywords)
    )
    params = next(k.value for k in dev_bridge.keywords if k.arg == 'parameters')
    config = params.elts[0]
    enabled_expr = next(value for key, value in zip(config.keys, config.values)
                        if isinstance(key, ast.Constant) and key.value == 'publish_imu_enabled')
    assert ast.dump(enabled_expr) == ast.dump(ast.Name(id='publish_imu_enabled', ctx=ast.Load()))
    assignment = next(node for node in ast.walk(tree) if isinstance(node, ast.Assign)
                      and any(isinstance(target, ast.Name) and target.id == 'publish_imu_enabled'
                              for target in node.targets))
    assert ast.dump(assignment.value) == ast.dump(
        ast.parse("slam != 'liosam'", mode='eval').body)
    assert {slam: slam != 'liosam' for slam in ('kilo', 'liosam')} == {'kilo': True, 'liosam': False}

