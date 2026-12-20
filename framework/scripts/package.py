"""Create and verify a portable archive from the repository and optional build."""
import hashlib
from pathlib import Path
import zipfile

root = Path(__file__).resolve().parents[2]
archive = root / 'output/minimization-project.zip'
archive.parent.mkdir(parents=True, exist_ok=True)

# Include the published series. Local runs and toolchains stay outside the archive.
patterns = (
    'README.md', 'CMakeLists.txt', '.gitignore', '.gitattributes',
    '*_search/README.md', '*_search/*.cpp', '*_search/*.typ', '*_search/*.pdf',
    'framework/README.md', 'framework/requirements.txt', 'framework/include/opt/*.hpp',
    'framework/src/*.cpp', 'framework/scripts/*.py', 'framework/tests/*.cpp',
    'framework/tests/*.py', 'framework/research/catalogue.json',
    'report/Отчёт.pdf', 'report/Отчёт.docx', 'report/SHA256SUMS.txt',
    'report/src/*.typ', 'report/results/README.md', 'report/results/traces.zip',
    'report/results/*.csv', 'report/results/*.json', 'report/results/*.svg',
)
files = {}
for pattern in patterns:
    for path in sorted(root.glob(pattern)):
        if path.name not in {'trace.csv', 'probes.csv', 'pilot_trace.csv'}:
            files[path.relative_to(root).as_posix()] = path

for name in ('study.exe', 'unit.exe'):
    for folder in ('build-repro', 'build-repro/Release'):
        exe = root / folder / name
        if exe.is_file():
            files['framework/bin/' + name] = exe
            break

with zipfile.ZipFile(archive, 'w', compression=zipfile.ZIP_DEFLATED, compresslevel=5) as z:
    hashes = []
    for name, path in files.items():
        z.write(path, name)
        hashes.append(hashlib.sha256(path.read_bytes()).hexdigest() + '  ' + name)
    z.writestr('SHA256SUMS.txt', '\n'.join(hashes) + '\n')

with zipfile.ZipFile(archive) as z:
    if z.testzip() is not None:
        raise ValueError('damaged ZIP')
    for line in z.read('SHA256SUMS.txt').decode().splitlines():
        digest, name = line.split('  ', 1)
        if hashlib.sha256(z.read(name)).hexdigest() != digest:
            raise ValueError(name)
    print(archive, len(z.namelist()), archive.stat().st_size)
