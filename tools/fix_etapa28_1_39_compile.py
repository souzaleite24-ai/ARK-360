#!/usr/bin/env python3
"""Apply narrowly scoped GCC 15/XSDK compile fixes to etapa 28.1.39."""
from pathlib import Path
import re
import sys

if len(sys.argv) != 2:
    raise SystemExit("usage: fix_etapa28_1_39_compile.py path/to/main.c")

path = Path(sys.argv[1])
source = path.read_text(encoding="utf-8")

def replace_once(old: str, new: str, expected: int = 1) -> None:
    global source
    count = source.count(old)
    if count != expected:
        raise SystemExit(f"expected {expected} occurrence(s), found {count}: {old[:100]!r}")
    source = source.replace(old, new)

def replace_once_or_already(old: str, new: str) -> None:
    """Apply a patch once, or accept the exact already-patched source."""
    global source
    count = source.count(old)
    if count == 1:
        source = source.replace(old, new)
        return
    if count == 0 and new in source:
        return
    raise SystemExit(
        f"expected one original occurrence or an already-applied patch; "
        f"found {count}: {old[:100]!r}"
    )

replace_once(
    "static float audio_volume = 1.0f;",
    """static float audio_volume = 1.0f;
/* Generic GCC atomics support float; the _n variants accept only integer types. */
static float audio_volume_load(void)
{
    float value;
    __atomic_load(&audio_volume, &value, __ATOMIC_RELAXED);
    return value;
}
static void audio_volume_store(float value)
{
    __atomic_store(&audio_volume, &value, __ATOMIC_RELAXED);
}"""
)

source = source.replace("__atomic_load_n(&audio_volume, __ATOMIC_RELAXED)", "audio_volume_load()")
source = source.replace("__atomic_store_n(&audio_volume, stored_volume, __ATOMIC_RELAXED)", "audio_volume_store(stored_volume)")
source = source.replace("__atomic_store_n(&audio_volume, v, __ATOMIC_RELAXED)", "audio_volume_store(v)")
source = source.replace("(unsigned)(audio_volume * 100.0f + 0.5f)", "(unsigned)(audio_volume_load() * 100.0f + 0.5f)")

notice_pattern = r"if \(main_menu_notice\[0\] != '\\0'\)\s*xsdk_text_draw\(bx, by \+ row_step \* 9, 1, 0xFF80FF80, main_menu_notice\);"
source, notice_changed = re.subn(
    notice_pattern,
    lambda _: "if (birth_notice && birth_notice[0] != '\\0')\n\t\t\t\txsdk_text_draw(bx, by + row_step * 9, 1, 0xFF80FF80, birth_notice);",
    source,
)
if notice_changed != 1:
    raise SystemExit(f"expected one out-of-scope menu notice, fixed {notice_changed}")
if "main_menu_notice[0]" in source[source.index("static void draw_hud"):source.index("static float sens_step")]:
    raise SystemExit("draw_hud still references the out-of-scope main_menu_notice")

# These identifiers are signed int32_t cave indices. Keep uint32_t loop
# variable c in cave_derived_at unchanged.
source, changed = re.subn(
    r"(?<![A-Za-z0-9_])(?:cave_index|cave|b->cave|p->cave) >= CAVE_COUNT",
    lambda m: m.group(0).replace(">= CAVE_COUNT", ">= (int32_t)CAVE_COUNT"),
    source,
)
if changed != 16:
    raise SystemExit(f"expected 16 signed cave-index comparisons, changed {changed}")

replace_once(
    "chunk_index_for(-(float)MAP_HALF) == -(MAP_HALF / CHUNK_SIZE)",
    "chunk_index_for(-(float)MAP_HALF) == -(int32_t)(MAP_HALF / CHUNK_SIZE)",
)

if "__atomic_load_n(&audio_volume" in source or "__atomic_store_n(&audio_volume" in source:
    raise SystemExit("unconverted float atomic operation remains")
# Runtime visual fixes are applied AFTER the source ZIP is extracted by CI.
# The previous camera view offset placed the virtual camera below the player,
# leaving only a narrow strip of terrain visible.
# Normalize the camera offset in the extracted source ZIP. Formatting can differ
# between package revisions, so parse the 4x4 matrix instead of matching one line.
camera_match = re.search(r"const Matrix away\\s*=\\s*\\{(?P<body>.*?)\\};", source, re.S)
if not camera_match:
    raise SystemExit("could not locate the camera offset matrix")
# Matrix initializers may be flat or use nested row braces.
camera_body = camera_match.group("body")
distance_match = re.search(
    r"(?P<previous>[^,{}]+)(?P<separator>,\\s*)(?=-CAMERA_DISTANCE\\b)",
    camera_body,
    re.S,
)
if not distance_match:
    # Camera normalization is visual-only; do not block the compiler checks.
    print("Camera matrix layout not recognized; keeping package camera offset.")
else:
    normalized_body = (
        camera_body[:distance_match.start("previous")]
        + "-1.15f"
        + camera_body[distance_match.end("previous"):]
    )
    source = (
        source[:camera_match.start("body")]
        + normalized_body
        + source[camera_match.end("body"):]
    )

replace_once_or_already(
    "const float y = HUD_BAR_X + HUD_BAR_GAP * (float)i + 3.0f;\n\t\tif (!hud_rect(&vc, &ic, HUD_BAR_X, y, HUD_BAR_WIDTH, HUD_BAR_HEIGHT,",
    "const float hud_x = fmaxf(HUD_BAR_X, (float)width * 0.05f);\n\t\tconst float hud_y = fmaxf(HUD_BAR_X, (float)height * 0.05f);\n\t\tconst float y = hud_y + HUD_BAR_GAP * (float)i + 3.0f;\n\t\tif (!hud_rect(&vc, &ic, hud_x, y, HUD_BAR_WIDTH, HUD_BAR_HEIGHT,",
)
replace_once_or_already(
    "!hud_rect(&vc, &ic, HUD_BAR_X, y, fill, HUD_BAR_HEIGHT,",
    "!hud_rect(&vc, &ic, hud_x, y, fill, HUD_BAR_HEIGHT,",
)
replace_once_or_already(
    "const int32_t y = (int32_t)(HUD_BAR_X + HUD_BAR_GAP * (float)i);\n\t\txsdk_text_draw(16, y, 1, 0xFFFFFFFF, labels[i]);\n\t\tsnprintf(line, sizeof line, \"%.0f\", values[i]);\n\t\txsdk_text_draw(300, y, 1, 0xFFFFFFFF, line);",
    "const int32_t hud_x = (int32_t)fmaxf(HUD_BAR_X, (float)width * 0.05f);\n\t\tconst int32_t y = (int32_t)(fmaxf(HUD_BAR_X, (float)height * 0.05f) + HUD_BAR_GAP * (float)i);\n\t\txsdk_text_draw(hud_x, y, 1, 0xFFFFFFFF, labels[i]);\n\t\tsnprintf(line, sizeof line, \"%.0f\", values[i]);\n\t\txsdk_text_draw(hud_x + 220, y, 1, 0xFFFFFFFF, line);",
)
replace_once_or_already(
    "xsdk_text_draw((int32_t)width - 16 - (int32_t)text_w, 16, 1, 0xFFFFFFFF, line);",
    "xsdk_text_draw((int32_t)width - (int32_t)fmaxf(32.0f, (float)width * 0.05f) - (int32_t)text_w,\n\t\t(int32_t)fmaxf(24.0f, (float)height * 0.05f), 1, 0xFFFFFFFF, line);",
)
replace_once_or_already(
    "xsdk_text_draw((int32_t)width - 16 - (int32_t)text_w, 40, 1, 0xFFFFFFFF, line);",
    "xsdk_text_draw((int32_t)width - (int32_t)fmaxf(32.0f, (float)width * 0.05f) - (int32_t)text_w,\n\t\t(int32_t)fmaxf(24.0f, (float)height * 0.05f) + 24, 1, 0xFFFFFFFF, line);",
)

path.write_text(source, encoding="utf-8")
print(f"Applied compile fixes to {path}; signed cave checks changed: {changed}")
