# save as find_in_dump.py
import re
from pathlib import Path

dump = Path("C:/Users/vazha/AppData/Local/Temp/Asphalt9_gdk_x64_rtl.DMP").read_bytes()
keywords = [b"ferrari", b"lamborghini", b"koenigsegg", b"top_speed", b"acceleration", b"nitro", b"car", b"vehicle"]

for kw in keywords:
    for m in re.finditer(re.escape(kw), dump, flags=re.IGNORECASE):
        start = max(0, m.start()-200)
        end = min(len(dump), m.end()+200)
        snippet = dump[start:end]
        try:
            print("=== Found", kw.decode(), "at", m.start(), "===\n")
            print(snippet.decode('utf-8', errors='ignore'))
            print("\n\n")
        except Exception as e:
            print("(non-decodable snippet)", e)
