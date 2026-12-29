"""构建时嵌入本地 Lua 源码，避免运行时依赖当前目录。"""
import pathlib
import sys

folder, bridge, out = map(pathlib.Path, sys.argv[1:])
names = (folder / 'allfiles.txt').read_text(encoding='utf-8-sig').lower().split()
if names != ['aimanager.lua', 'constant.lua', 'utility.lua', 'autokillmonster.lua']:
    raise SystemExit('unexpected autopolicy manifest')
paths = [folder / name for name in names] + [bridge]
with out.open('w', encoding='ascii') as f:
    for i, path in enumerate(paths):
        data = path.read_text(encoding='utf-8-sig').encode('utf-8')
        print(f'static const unsigned char code{i}[] = {{', file=f)
        for start in range(0, len(data), 32):
            print(','.join(map(str, data[start:start+32])) + ',', file=f)
        print('};', file=f)
    print('static const Script scripts[] = {', file=f)
    for i, path in enumerate(paths):
        print(f'    {{code{i}, sizeof(code{i}), "@{path.name}"}},', file=f)
    print('};', file=f)
