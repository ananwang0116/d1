from pathlib import Path
import subprocess

ROOT=Path(__file__).resolve().parents[2]

def test_fresh_result_directory_never_clears_existing_data(tmp_path):
    code=tmp_path/'check.cpp'
    code.write_text('''#include <iostream>\n#include "common/file_io.hpp"\nint main(int n,char**v){try{legkilo::file_io::createNewDirectory(v[1]); return 0;}catch(const std::exception&){return 7;}}\n''')
    binary=tmp_path/'check'
    subprocess.run(['g++','-std=c++17','-I',str(ROOT/'src/legkilo/src'),str(code),'-lboost_filesystem','-lboost_system','-o',str(binary)],check=True,timeout=25)
    out=tmp_path/'newrun'
    assert subprocess.run([str(binary),str(out)],timeout=5).returncode==0
    sentinel=out/'keep-map.pcd';sentinel.write_text('do not delete')
    assert subprocess.run([str(binary),str(out)],timeout=5).returncode==7
    assert sentinel.read_text()=='do not delete'
