"""Сборка, тестирование и повторение исходной серии. Запускать можно из любой папки."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

root=Path(__file__).resolve().parents[2]
def run(*args):
    print('+',*args,flush=True)
    subprocess.run(args,cwd=root,check=True)
def prepend(name,items):
    os.environ[name]=os.pathsep.join([str(i) for i in items]+[os.environ.get(name,'')])

def find_cmake():
    if os.name != 'nt' or shutil.which('cmake'):
        return
    # Visual Studio может установить CMake и Ninja без добавления их каталогов в PATH.
    vswhere = Path(os.environ['ProgramFiles(x86)']) / 'Microsoft Visual Studio/Installer/vswhere.exe'
    if not vswhere.is_file():
        return
    install = subprocess.check_output([
        str(vswhere), '-latest', '-products', '*', '-prerelease', '-utf8',
        '-requires', 'Microsoft.VisualStudio.Component.VC.CMake.Project',
        '-property', 'installationPath'
    ], encoding='utf-8-sig').strip()
    if install:
        tools = Path(install) / 'Common7/IDE/CommonExtensions/Microsoft/CMake'
        prepend('PATH', [tools/'CMake/bin', tools/'Ninja'])

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--build',default='build-repro',type=Path)
    parser.add_argument('--zig',action='store_true',help='Use a preinstalled Zig compiler and Ninja')
    parser.add_argument('--report-only',action='store_true')
    parser.add_argument('--skip-report',action='store_true')
    args=parser.parse_args()
    deps=root/'.typeset'
    if deps.is_dir():
        prepend('PYTHONPATH',[deps])
        sys.path.insert(0,str(deps))
    build=root/args.build
    if not args.report_only:
        find_cmake()
        if not shutil.which('cmake'):
            parser.error('CMake 3.20 or newer is required')
        zig_dir=root/'.toolchain/ziglang'
        options=['-DCMAKE_BUILD_TYPE=Release',f'-DPython3_EXECUTABLE={sys.executable}']
        if args.zig or (zig_dir/'zig.exe').exists():
            if zig_dir.exists(): prepend('PATH',[zig_dir])
            if not shutil.which('zig'): parser.error('Zig compiler not found')
            os.environ.setdefault('ZIG_GLOBAL_CACHE_DIR',str(root/'.toolchain/zig-cache'))
            os.environ.setdefault('ZIG_LOCAL_CACHE_DIR',str(root/'.toolchain/local'))
            options+=['-G','Ninja','-DCMAKE_CXX_COMPILER=zig;c++']
        run('cmake','-S','.', '-B',build,*options)
        run('cmake','--build',build,'--config','Release','--parallel','4')
        run('ctest','--test-dir',build,'-C','Release','--output-on-failure')
        exe='study.exe' if os.name=='nt' else 'study'
        study=build/exe
        if not study.exists():study=build/'Release'/exe
        run(study,'--out','results')
        run(sys.executable,'framework/scripts/audit.py')
        run(sys.executable,'framework/scripts/analyse.py')
    if not args.skip_report:
        import typst
        pdf=root/'output/pdf/minimization.pdf'
        pdf.parent.mkdir(exist_ok=True,parents=True)
        data,warnings=typst.compile_with_warnings(str(root/'report/src/main.typ'),root=str(root))
        for w in warnings:print(w,file=sys.stderr)
        pdf.write_bytes(data)
        print(pdf)
if __name__=='__main__':main()
