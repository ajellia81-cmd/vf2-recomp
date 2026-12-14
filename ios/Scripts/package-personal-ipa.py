#!/usr/bin/env python3
"""Package an unsigned device build for personal re-signing. Never accepts ROMs."""
import hashlib
import json
import plistlib
import shutil
import subprocess
import zipfile
from pathlib import Path

root = Path(__file__).resolve().parents[2]
build = root / 'ios/build'
app = build / 'device/Build/Products/Release-iphoneos/Virtua Fighter 2 Recomp.app'
with (app / 'Info.plist').open('rb') as f:
    info = plistlib.load(f)
assert info['CFBundleVersion'] == '16'
assert info['CFBundleIdentifier'] == 'com.ajellia81.vf2recomp'
assert info['CFBundleSupportedPlatforms'] == ['iPhoneOS']
assert info.get('CADisableMinimumFrameDurationOnPhone') is True
assert info['CFBundleDisplayName'] == 'Virtua Fighter 2'
assert info['CFBundleIcons']['CFBundlePrimaryIcon']['CFBundleIconName'] == 'AppIcon'
assert (app / 'Assets.car').is_file()
for name in ('NotoSansKR-Medium.ttf', 'NotoSansKR-Bold.ttf', 'NotoSansKR-IOSFallback.otf'):
    packaged = app / 'assets' / 'fonts' / name
    assert packaged.is_file(), f'Missing bundled Korean font: {name}'
    assert packaged.read_bytes() == (root / 'assets' / 'fonts' / name).read_bytes()

exe = app / info['CFBundleExecutable']
assert subprocess.check_output(['xcrun', 'lipo', '-archs', str(exe)], text=True).strip() == 'arm64'
build_info = subprocess.check_output(['xcrun', 'vtool', '-show-build', str(exe)], text=True)
platforms = [line.strip().split()[1] for line in build_info.splitlines() if line.strip().startswith('platform ')]
assert platforms == ['IOS'], f'Expected iPhoneOS device binary, got {platforms}'
symbols = subprocess.check_output(['xcrun', 'nm', str(exe)], text=True)
assert 'sljit_' not in symbols, 'JIT symbols must never enter the iOS package'

# Ensure the shipped executable has no diagnostic UI, CSV export or recorders.
binary = exe.read_bytes()
for marker in (b'Save hit diagnostics', b'Record sound diagnostics', b'Test vibration',
               b'haptics-hit-diagnostics.csv', b'haptics-sound-diagnostics.csv'):
    assert marker not in binary, f'Diagnostic feature remains: {marker!r}'
assert 'combat_probe' not in symbols and 'combat_sound_probe' not in symbols

for file in app.rglob('*'):
    assert file.suffix.lower() not in {'.zip', '.bin', '.rom', '.ipa'}, f'Unexpected game/archive data: {file}'
    assert file.name != 'embedded.mobileprovision', 'Personal signing happens after download'

out = build / 'personal'
# Only replace this script's generated staging directory.
if out.exists():
    shutil.rmtree(out)
staged = out / 'Payload' / app.name
shutil.copytree(app, staged, symlinks=True)
for signature in staged.rglob('_CodeSignature'):
    shutil.rmtree(signature)
notices = []
def include(title, text):
    notices.append('\n\n' + '=' * 72 + '\n' + title + '\n' + '=' * 72 + '\n' + text)
include('Virtua Fighter 2 Recomp (MIT)', (root / 'LICENSE').read_text())
# Reuse the maintained MAME notice without executing the desktop dependency downloader.
release_licenses = (root / 'tools/release/licenses.sh').read_text()
include('MAME (BSD-3-Clause)', release_licenses.split("cat <<'BSD'\n", 1)[1].split('\nBSD\n', 1)[0])
for title, name in [('RmlUi (MIT)', 'third_party/rmlui/LICENSE.txt'),
                    ('robin_hood and itlib (MIT)', 'third_party/rmlui/Include/RmlUi/Core/Containers/LICENSE.txt'),
                    ('Barlow Condensed (SIL OFL 1.1)', 'assets/fonts/OFL.txt'),
                    ('Noto Sans (SIL OFL 1.1)', 'assets/fonts/OFL-NotoSans.txt'),
                    ('Noto Sans CJK and Korean supplement (SIL OFL 1.1)', 'assets/fonts/OFL-NotoSansCJK.txt')]:
    include(title, (root / name).read_text())
stb = (root / 'third_party/stb/stb_image.h').read_text()
include('stb_image (MIT option)', stb.split('ALTERNATIVE A - MIT License', 1)[1].split('ALTERNATIVE B', 1)[0])
for name in ('SDL.txt', 'FreeType.txt', 'FTL.TXT'):
    include(name, (build / 'licenses' / name).read_text())
include('FreeType attribution', 'Portions of this software are copyright (c) The FreeType Project (www.freetype.org). All rights reserved.')
sdk = Path(subprocess.check_output(['xcrun', '--sdk', 'iphoneos', '--show-sdk-path'], text=True).strip())
zlib_header = (sdk / 'usr/include/zlib.h').read_text()
include('System zlib', zlib_header.split('/*', 1)[1].split('*/', 1)[0])
(staged / 'LICENSES.txt').write_text('Third-party notices for the personal iOS build.\n' + ''.join(notices))
sha = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=root, text=True).strip()
(staged / 'BUILD-INFO.json').write_text(json.dumps({
    'source_commit': sha, 'execution': 'interpreter-only', 'battle_render_size': [2868, 1320], 'selectable_integer_scales': [1, 2, 3, 4, 5, 6], 'brightness_range_percent': [50, 200],
    'signed': False, 'roms_included': False, 'purpose': 'personal use; re-sign before installation',
    'gameplay_device_tested': False, 'diagnostic_features': False,
    'post_ko_sound_strength_mapping': False,
    'post_ko_intensity': 'maximum ordinary impact; respects configured gain',
    'lethal_hit_sound_strength_mapping': True,
    'impact_sound_window_us': 8000,
    'unknown_or_ambiguous_sound_fallback': True,
}, indent=2) + '\n')
ipa = out / 'VirtuaFighter2-build16-clean-unsigned.ipa'
subprocess.run(['ditto', '-c', '-k', '--sequesterRsrc', '--keepParent', 'Payload', ipa.name], cwd=out, check=True)
with zipfile.ZipFile(ipa) as z:
    assert z.testzip() is None
    assert f'Payload/{app.name}/Info.plist' in z.namelist()
    assert f'Payload/{app.name}/{exe.name}' in z.namelist()
print(f'Personal unsigned IPA: {ipa.name}; source: {sha}')
print(f'SHA-256: {hashlib.sha256(ipa.read_bytes()).hexdigest()}')
