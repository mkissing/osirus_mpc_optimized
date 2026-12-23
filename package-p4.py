"""Build the SDK P4 archive from explicit public inputs only."""
from pathlib import Path
import hashlib, json, os, subprocess, sys, zipfile

root = Path(__file__).resolve().parent
os.chdir(root)
build = root / 'build'
skin = build / 'generated-skins'
module = build / 'osirus.so'
if not module.is_file():
    sys.exit('Build the ARM64 module first with ./build-p4.sh')
subprocess.run([sys.executable, 'tools/make_tui.py'], check=True,
               env=dict(os.environ, OSIRUS_SKIN_OUT=str(skin)))
subprocess.run([sys.executable, 'tests/check_skin.py', str(skin)], check=True)
manifest = json.loads(Path('package/plugin.json').read_text())
folder = f"{manifest['manufacturer']} - VST - {manifest['name']}"
if any(c in folder for c in '/\\'):
    sys.exit('Invalid plugin folder name')
archive = build / 'Osirus-1024-mpc-sdk.zip'
module_path = manifest['file64']
assets = {module_path: module}
for name in ['plugin.json','version.xml',
             'Presets/0000-Default.xpl','Presets/0001-INIT.xpl','Plugin Skins/browser_images/soundsmode.png']:
    assets[name] = Path('package') / name
for p in sorted(skin.iterdir()):
    if p.suffix in ('.png','.json'):
        assets['Plugin Skins/' + p.name] = p
for name in ['README.md','CREDITS.md','LICENSE','RELEASE.md']:
    assets[name] = Path(name)
for name in ['third_party/sdk/LICENSE','third_party/wrapper/LICENSE',
             'src/gearmulator/LICENSE.md','src/gearmulator/dsp56300/LICENSE.md',
             'src/gearmulator/dsp56300/asmjit/LICENSE.md',
             'src/gearmulator/dsp56300/vtuneSdk/src/ittnotify/LICENSE.BSD',
             'src/gearmulator/libresample/LICENSE-BSD.txt','vst/fonts/OFL.txt','tools/fonts/OFL.txt']:
    assets['licenses/' + name.replace('/', '-')] = Path(name)
with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
    z.write('package/INSTALL.txt', 'INSTALL.txt')
    for directory in ['roms','banks']:
        z.writestr(f'{folder}/VST/osirus/{directory}/', b'')
    for name,p in assets.items():
        z.write(p, f'{folder}/{name}')
subprocess.run([sys.executable, 'tests/check_package.py', str(archive)], check=True)
digest = hashlib.sha256(archive.read_bytes()).hexdigest()
(build/'SHA256SUMS.txt').write_text(f'{digest}  {archive.name}\n')
print(digest, archive)
