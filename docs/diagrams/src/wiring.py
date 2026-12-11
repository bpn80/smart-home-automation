"""Generate a simple labelled schematic-style SVG wiring sketch.
Not a Fritzing render; uses generic symbols and labelled nets.
Run: python wiring.py (writes ../wiring.svg). Requires no external packages.
"""
from pathlib import Path
svg="""<svg xmlns="http://www.w3.org/2000/svg" width="900" height="420" viewBox="0 0 900 420">
<rect width="900" height="420" fill="white"/><style>text{font-family:Arial,sans-serif;fill:#17202a}.label{font-size:18px;font-weight:bold}.small{font-size:14px}</style>
<rect x="70" y="80" width="250" height="250" rx="18" fill="#e8eef5" stroke="#34495e" stroke-width="3"/><text x="195" y="115" text-anchor="middle" class="label">ESP32 DevKit</text>
<text x="95" y="185" class="small">GPIO26</text><text x="95" y="245" class="small">3V3 / module VCC*</text><text x="95" y="295" class="small">GND*</text>
<rect x="590" y="100" width="220" height="210" rx="15" fill="#fdf2e9" stroke="#935116" stroke-width="3"/><text x="700" y="135" text-anchor="middle" class="label">Relay module</text><text x="620" y="190" class="small">IN</text><text x="620" y="240" class="small">VCC</text><text x="620" y="285" class="small">GND</text>
<path d="M180 180 H700 V190" stroke="#2874a6" stroke-width="4" fill="none"/><path d="M220 240 H540 V240 H700" stroke="#c0392b" stroke-width="4" fill="none"/><path d="M190 290 H500 V285 H700" stroke="#111" stroke-width="4" fill="none"/>
<text x="430" y="165" class="small" fill="#2874a6">Signal</text><text x="430" y="225" class="small" fill="#c0392b">VCC (only if supported)</text><text x="430" y="315" class="small">GND (if required by module)</text>
<text x="450" y="380" text-anchor="middle" class="small">*Check module datasheet; low-voltage DC load only. Not a Fritzing diagram.</text></svg>"""
Path(__file__).resolve().parents[1].joinpath('wiring.svg').write_text(svg,encoding='utf-8')
