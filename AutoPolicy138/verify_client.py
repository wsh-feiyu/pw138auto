"""只读核对工作区 138 版本及反编译文件中固定长度的反馈消息。"""
import hashlib
from pathlib import Path
import re
import sys

import os
root = Path(os.environ.get('PW138_ROOT') or Path(__file__).resolve().parents[2])
client = root / '138客户端-版本号1274' / 'element' / 'elementclient.exe'
source = root / '138v29 linux 反编译' / 'elementclient.exe.c'
expected = 'ccddd0ccb6331eb3fa37a74d4f92bb5b4e6587dea46c6aa4cd79ae4cc25c595e'
if not client.exists() or not source.exists():
    print('SKIP reference_client: 未找到 138 参考客户端（设置 PW138_ROOT 指向工作区根目录即可运行）')
    sys.exit(0)
if hashlib.sha256(client.read_bytes()).hexdigest() != expected:
    sys.exit('Client build changed. Recheck the reference decompilation.')

# 只接受连续 case 后紧跟常数 return 的形式，不对动态长度分支作推测。
lengths = {}
cases = []
with source.open('r', encoding='utf-8', errors='replace') as stream:
    for line in stream:
        if line.startswith('//----- (00635C20)'):
            break
    for line in stream:
        if line.startswith('//-----'):
            break
        line = line.strip()
        case = re.fullmatch(r'case (0x[0-9A-F]+|[0-9]+)u?:', line)
        if case:
            cases.append(int(case[1], 0))
            continue
        ret = re.fullmatch(r'return (\d+);', line)
        if ret:
            lengths.update(dict.fromkeys(cases, int(ret[1])))
        cases.clear()

# 命令号和完整长度来自 x86 编译的 pww138 类型及适配层的额外 max_ap 字段。
import subprocess
rows = subprocess.check_output([sys.argv[1], '--layout'], text=True).splitlines()
if len(rows) != 11:
    sys.exit('Unexpected message coverage')
for row in rows:
    name, cmd, total = row.split()
    body = lengths.get(int(cmd))
    if body is None or body + 2 != int(total):
        sys.exit(f'{name} client payload={body} module total={total}')
    print(f'{name:<22} cmd={cmd:>3} payload={body:>2} total={total:>2}')
print('PASS 138 reference client: 11 fixed message sizes')
