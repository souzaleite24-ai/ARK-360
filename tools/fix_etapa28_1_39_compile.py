#!/usr/bin/env python3
"""Apply narrowly scoped GCC 15/XSDK compile fixes to the etapa 28.1.39 source."""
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

source = source.replace(
    "__atomic_load_n(&audio_volume, __ATOMIC_RELAXED)",
    "audio_volume_load()"
)
source = source.replace(
    "__atomic_store_n(&audio_volume, stored_volume, __ATOMIC_RELAXED)",
    "audio_volume_store(stored_volume)"
)
source = source.replace(
    "__atomic_store_n(&audio_volume, v, __ATOMIC_RELAXED)",
    "audio_volume_store(v)"
)
source = source.replace(
    "(unsigned)(audio_volume * 100.0f + 0.5f)",
    "(unsigned)(audio_volume_load() * 100.0f + 0.5f)"
)

notice_pattern = r"if \\(main_menu_notice\\[0\\] != '\\\\0'\\)\\s*xsdk_text_draw\\(bx, by \\+ row_step \\* 9, 1, 0xFF80FF80, main_menu_notice\\);"
source, notice_changed = re.subn(
    notice_pattern,
    "if (birth_notice && birth_notice[0] != '\\\\0')\\n\\t\\t\\t\\txsdk_text_draw(bx, by + row_step * 9, 1, 0xFF80FF80, birth_notice);",
    source,
)
if notice_changed != 1:
    raise SystemExit(f"expected one out-of-scope menu notice, fixed {notice_changed}")
\nif "main_menu_notice[0]" in source[source.index("static void draw_hud"):source.index("static float sens_step")]:\n    raise SystemExit("draw_hud still references the out-of-scope main_menu_notice")

# These identifiers are signed int32_t cave indices. Keep the unsigned
# uint32_t loop variable in cave_derived_at unchanged.
source, changed = re.subn(
    r"(?<![A-Za-z0-9_])(?:cave_index|cave|b->cave|p->cave) >= CAVE_COUNT",
    lambda m: m.group(0).replace(">= CAVE_COUNT", ">= (int32_t)CAVE_COUNT"),
    source
)
if changed != 16:
    raise SystemExit(f"expected 16 signed cave-index comparisons, changed {changed}")

replace_once(
    "chunk_index_for(-(float)MAP_HALF) == -(MAP_HALF / CHUNK_SIZE)",
    "chunk_index_for(-(float)MAP_HALF) == -(int32_t)(MAP_HALF / CHUNK_SIZE)"
)

if "__atomic_load_n(&audio_volume" in source or "__atomic_store_n(&audio_volume" in source:
    raise SystemExit("unconverted float atomic operation remains")
path.write_text(source, encoding="utf-8")
print(f"Applied compile fixes to {path}; signed cave checks changed: {changed}")
