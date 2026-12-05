#!/bin/bash
# Texture tests for cub3D. Run from anywhere: ./maps_textures/test_textures.sh
# Results: maps_textures/results.txt
# Env: OPEN_WAIT=2 (seconds a valid map must stay open), SKIP_BUILD=1, SKIP_LEAKS=1

cd "$(dirname "$0")/.." || exit 1
DIR=maps_textures
OUT=$DIR/results.txt
OPEN_WAIT=${OPEN_WAIT:-2}
PASS=0; FAIL=0

: > "$OUT"
log() { echo "$*" | tee -a "$OUT"; }
result() { # status name detail
	if [ "$1" = PASS ]; then PASS=$((PASS+1)); else FAIL=$((FAIL+1)); fi
	log "[$1] $2 - $3"
}

log "cub3D texture tests - $(date)"
log "commit: $(git rev-parse --short HEAD 2>/dev/null)"
log "======================================================"

# --- 1. build -------------------------------------------------------------
if [ -z "$SKIP_BUILD" ]; then
	log ""; log "## 1. Build (make re)"
	if make re >"$DIR/.build.log" 2>&1 && ! grep -Eq "^(src|includes)/.*(warning|error):" "$DIR/.build.log"; then
		result PASS build "make ok, no warnings in src/ (MLX own warnings ignored)"
	else
		result FAIL build "see $DIR/.build.log"
	fi
fi
[ -x ./cub3d ] || { log "no ./cub3d binary, abort"; exit 1; }

# --- 2. error maps: message + exit 1 + no window ------------------------------
# name|expected message
ERRORS="
invalid_orig_missing_file|texture file missing or unreadable
invalid_orig_duplicate|duplicate texture identifier
invalid_no_dir|texture file missing or unreadable
invalid_so_dir|texture file missing or unreadable
invalid_we_dir|texture file missing or unreadable
invalid_ea_dir|texture file missing or unreadable
invalid_no_empty_path|texture file missing or unreadable
invalid_so_empty_path|texture file missing or unreadable
invalid_we_empty_path|texture file missing or unreadable
invalid_ea_empty_path|texture file missing or unreadable
invalid_no_spaces_in_path|texture file missing or unreadable
invalid_no_missing|texture file missing or unreadable
invalid_so_missing|texture file missing or unreadable
invalid_we_missing|texture file missing or unreadable
invalid_ea_missing|texture file missing or unreadable
invalid_no_not_xpm|could not load texture
invalid_so_not_xpm|could not load texture
invalid_we_not_xpm|could not load texture
invalid_ea_not_xpm|could not load texture
invalid_not_xpm_jpg|could not load texture
"
log ""; log "## 2. Texture errors (expect 'Error', message, exit 1)"
while IFS='|' read -r name msg; do
	[ -z "$name" ] && continue
	out=$(perl -e 'alarm 5; exec @ARGV' ./cub3d "$DIR/$name.cub" 2>&1 </dev/null)
	rc=$?
	if echo "$out" | grep -q "^Error" && echo "$out" | grep -q "$msg" && [ "$rc" = 1 ]; then
		result PASS "$name" "exit=1, '$msg'"
	else
		result FAIL "$name" "rc=$rc output: $(echo "$out" | tr '\n' ' ')"
	fi
done <<< "$ERRORS"

# --- 3. leaks on error paths --------------------------------------------------
log ""; log "## 3. Leaks on error paths"
if [ -n "$SKIP_LEAKS" ] || ! command -v leaks >/dev/null; then
	log "(skipped: no 'leaks' tool or SKIP_LEAKS set)"
else
	for name in invalid_orig_missing_file invalid_orig_duplicate invalid_no_dir \
		invalid_no_empty_path invalid_no_not_xpm invalid_so_not_xpm \
		invalid_we_not_xpm invalid_ea_not_xpm invalid_ea_missing; do
		o=$(leaks --atExit -- ./cub3d "$DIR/$name.cub" 2>&1 </dev/null)
		if echo "$o" | grep -q " 0 leaks for 0 total leaked bytes"; then
			result PASS "leaks:$name" "0 leaks"
		else
			result FAIL "leaks:$name" "$(echo "$o" | grep 'leaks for' | head -1)"
		fi
	done
fi

# --- 4. valid maps: window must open and stay open ----------------------------
VALID="valid_trailing_spaces valid_trailing_tab valid_trailing_cr
valid_path_no_dot_slash valid_same_texture_all valid_swapped_textures
face_player_N face_player_S face_player_W face_player_E
face_close_wall face_large face_pillars"
log ""; log "## 4. Valid maps (window must stay open ${OPEN_WAIT}s; closed automatically)"
for name in $VALID; do
	./cub3d "$DIR/$name.cub" >"$DIR/.run.tmp" 2>&1 </dev/null &
	pid=$!
	sleep "$OPEN_WAIT"
	if kill -0 $pid 2>/dev/null; then
		kill $pid 2>/dev/null; wait $pid 2>/dev/null
		result PASS "$name" "window opened"
	else
		wait $pid; rc=$?
		result FAIL "$name" "exited early rc=$rc: $(tr '\n' ' ' < "$DIR/.run.tmp")"
	fi
done
rm -f "$DIR/.run.tmp"

# --- 5. headless texture test (sanitizers, no window) -------------------------
# map|expected centre face (0 NO, 1 SO, 2 WE, 3 EA); -1 = any
# (face_pillars is window-only: its pillar corners jump between faces, which the
# checker would count as u errors.)
HEAD="
face_player_N|1
face_player_S|0
face_player_W|3
face_player_E|2
face_close_wall|1
face_large|-1
"
log ""; log "## 5. Headless test (tex_check, ASan+UBSan)"
CHK=$DIR/tex_check
if cc -Wall -Wextra -fsanitize=address,undefined -g -I includes -I libft \
	-I minilibx_opengl_20191021 -o "$CHK" $DIR/tex_check.c src/parsing/*.c \
	src/validation/*.c src/error_exit/exit.c src/game/player.c src/game/pixel.c \
	src/render/draw.c src/render/ray_init.c src/render/raycast.c libft/libft.a \
	-lm >"$DIR/.cc.log" 2>&1; then
	while IFS='|' read -r name face; do
		[ -z "$name" ] && continue
		o=$("$CHK" "$DIR/$name.cub" 2>&1)
		got=$(echo "$o" | sed -n 's/.*tex=\([0-9-]*\),.*/\1/p')
		if echo "$o" | grep -q " 0 errors" && { [ "$face" = -1 ] || [ "$got" = "$face" ]; }; then
			result PASS "$name" "face=$got, 0 errors"
		else
			result FAIL "$name" "expected face=$face got: $(echo "$o" | head -3 | tr '\n' ' ')"
		fi
	done <<< "$HEAD"
	rm -f "$CHK"; rm -rf "$CHK.dSYM"
else
	result FAIL tex_check_build "see $DIR/.cc.log"
fi

# --- summary ------------------------------------------------------------------
log ""; log "======================================================"
log "TOTAL: $PASS passed, $FAIL failed"
log "Manual checks still needed: visual look (TEXTURES.md 2.5), ESC/red button exit, norminette."
[ "$FAIL" -eq 0 ]
