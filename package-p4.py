"""Build the portable P4 archive from explicit public inputs only."""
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
folder = json.loads(Path('package/mpc-plugin.json').read_text())['skin']
archive = build / 'Osirus-1024-P4-MPC-arm64.zip'
assets = {'osirus.so': module}
for name in ['mpc-plugin.json','plugin.json','plugin-meta.xml','version.xml',
             'Presets/0000-Default.xpl','Presets/0001-INIT.xpl','Plugin Skins/browser_images/soundsmode.png']:
    assets[name] = Path('package') / name
for p in sorted(skin.iterdir()):
    if p.suffix in ('.png','.json'):
        assets['Plugin Skins/' + p.name] = p
for name in ['README.md','CREDITS.md','LICENSE','RELEASE.md']:
    assets['osirus/' + name] = Path(name)
for name in ['third_party/sdk/LICENSE','third_party/wrapper/LICENSE',
             'src/gearmulator/LICENSE.md','src/gearmulator/dsp56300/LICENSE.md',
             'src/gearmulator/dsp56300/asmjit/LICENSE.md',
             'src/gearmulator/dsp56300/vtuneSdk/src/ittnotify/LICENSE.BSD',
             'src/gearmulator/libresample/LICENSE-BSD.txt','vst/fonts/OFL.txt','tools/fonts/OFL.txt']:
    assets['osirus/licenses/' + name.replace('/', '-')] = Path(name)
with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
    for directory in ['roms','banks']:
        z.writestr(f'{folder}/osirus/{directory}/', b'')
    for name,p in assets.items():
        z.write(p, f'{folder}/{name}')
with zipfile.ZipFile(archive) as z:
    assert z.testzip() is None
    assert z.read(folder+'/osirus.so') == module.read_bytes()
digest = hashlib.sha256(archive.read_bytes()).hexdigest()
(build/'SHA256SUMS.txt').write_text(f'{digest}  {archive.name}\n')
print(digest, archive)
