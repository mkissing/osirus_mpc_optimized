"""Check the packaged TUI against the native frontend, including the first touch."""
import json
import re
import sys
from pathlib import Path

skin = Path(sys.argv[1])
root = Path(__file__).resolve().parents[1]
lock = (root / "params.lock").read_text().splitlines()
menus = [k[:-6] for k in lock if k.endswith("__open")]
ui = lock.index(menus[0] + "__open")
assert len(menus) == 43
items = []
def collect(obj):
    if "componentData" in obj and "handle remapping" in obj:
        items.append(obj)
    return obj

text = (skin / "TUI.json").read_text()
json.loads(text, object_hook=collect)
for asset in set(re.findall(r'"([^"]+\.png)"', text)):
    if asset.startswith("art images/"): continue
    assert (skin / asset).exists(), asset

def target(item):
    return dict((p["key"], p["value"]) for p in item["handle remapping"]["map"]).get("Data")

fields = {i["componentData"]["name"]: i for i in items}
legacy = [target(i) for i in items if i["componentData"]["type"].startswith("shPopField")]
assert not legacy, f"{len(legacy)} legacy fields, last three targets {legacy[-3:]}"
for value, key in enumerate(menus, 1):
    field = fields[key+" field"]
    data = field["componentData"]["data"]
    assert target(field) == f"Parameter {ui}" and data["buttonId"] == value, key
    assert data["numButtonsInGroup"] == len(menus)+1
    panel = fields["list "+key]
    assert target(panel) == f"Parameter {lock.index(key)}", key
    assert f"IndexedEnabling/{value}/{len(menus)+1}/Parameter {ui}" in panel["bounds"]["additionalInvalidatingHandles"], key
print("OK: 43 open buttons, panels, selection targets and PNG assets")
