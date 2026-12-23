"""Check the downloadable SDK archive, including its install boundary."""
import hashlib
import json
from pathlib import Path
import sys
import xml.etree.ElementTree as ET
import zipfile

vendor = 'sd88me'
name = 'Osirus 1024 P4'
folder = f'{vendor} - VST - {name}'
module = 'VST/osirus-arm64.so'
uid = '4f735034'
with zipfile.ZipFile(sys.argv[1]) as z:
    paths = z.namelist()
    assert z.testzip() is None and len(paths) == len(set(paths))
    assert {p.split('/')[0] for p in paths} == {folder, 'INSTALL.txt'}, f'MPC skin lookup requires {folder}'
    assert f'VST2 Plugins/{folder}/plugin.json' in z.read('INSTALL.txt').decode()
    def read(path):
        return z.read(folder + '/' + path)
    manifest = json.loads(read('plugin.json'))
    assert manifest['manufacturer'] == vendor and manifest['name'] == name
    assert manifest['file64'] == module and manifest['uid'] == '0x' + uid
    assert [p for p in paths if p.endswith('.so')] == [folder + '/' + module]
    assert all(not p.startswith('/') and '..' not in p.split('/') for p in paths)
    binary = read(module)
    assert binary == Path('build/osirus.so').read_bytes()
    if '--release' in sys.argv:
        assert hashlib.sha256(binary).hexdigest() == '1bdb2a789c9dbc54975b52ba3a2c11e03bfc907affbefbf52d258488070e7022'
    assert binary[:6] == b'\x7fELF\x02\x01' and binary[18:20] == b'\xb7\x00'
    assert all(value.encode()+b'\0' in binary for value in (name, vendor))
    for directory in ('roms', 'banks'):
        assert read('VST/osirus/' + directory + '/') == b''
    assert not any(p.lower().endswith(('.mid','.bin','.syx','.rom','.dat')) for p in paths)
    assert read('version.xml') and read('LICENSE')
    for skin in ('TUI.json', 'Q-Links.json'):
        assert json.loads(read('Plugin Skins/' + skin))
    presets = [p for p in paths if p.endswith('.xpl')]
    assert len(presets) == 2
    for p in presets:
        plugin = ET.fromstring(z.read(p)).find('PLUGIN')
        assert plugin.get('uid') == uid and plugin.get('manufacturer') == vendor
        assert plugin.get('name') == name and plugin.get('file') == 'VST:' + name
print('SDK package OK')
