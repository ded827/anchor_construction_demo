import base64, pathlib, subprocess, os
P=pathlib.Path
subprocess.run([os.getenv('ZIG','zig'),'cc','-target','wasm32-freestanding','-std=c11','-Oz','-nostdlib','-Wl,--no-entry',*['-Wl,--export='+n for n in 'unitRate contract clearDraft resetLedger selectLine setValue selected value validate submit readAlert unread alertCount component metric'.split()],'ledger.c','-o','ledger.wasm'],check=True)
P('public/index.html').write_text(P('template.html').read_text().replace('WASM_DATA',base64.b64encode(P('ledger.wasm').read_bytes()).decode()))
