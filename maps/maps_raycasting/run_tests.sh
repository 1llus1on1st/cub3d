#!/bin/bash
# Usage (from anywhere):  ./maps_raycasting/run_tests.sh
#   LEAKS=1  also run macOS `leaks` on every invalid map
#   WAIT=5   seconds a valid map must stay alive (default 3)
# Needs a built ./cub3d. Results are written to maps_raycasting/results.txt

DIR="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(dirname "$DIR")"
BIN="$ROOT/cub3d"
OUT="$DIR/results.txt"
ERR="$DIR/.stderr"
WAIT=${WAIT:-3}
M="$(basename "$DIR")"
cd "$ROOT" || exit 1
"$DIR/gen_maps.sh"

[ -x "$BIN" ] || { echo "$BIN not built (run make)" | tee "$OUT"; exit 1; }

pass=0; fail=0; known=0
: > "$OUT"
log() { echo "$*" >> "$OUT"; }

# expect_error <label> <known:0|1> <args...>  -> exit 1, "Error" on stderr, no window
expect_error() {
	local label=$1 isknown=$2 rc se; shift 2
	"$BIN" "$@" >/dev/null 2>"$ERR" </dev/null & local pid=$!
	( sleep "$WAIT"; kill "$pid" 2>/dev/null ) & local killer=$!
	wait "$pid"; rc=$?
	kill "$killer" 2>/dev/null; wait "$killer" 2>/dev/null
	se=$(tr '\n' '|' < "$ERR")
	if [ "$rc" -eq 1 ] && [[ "$se" == *Error* ]]; then
		pass=$((pass+1)); log "PASS   $label"
	elif [ "$isknown" = 1 ]; then
		known=$((known+1)); log "KNOWN  $label  (exit $rc, stderr: $se)"
	else
		fail=$((fail+1)); log "FAIL   $label  (exit $rc, stderr: $se)"
	fi
}

# expect_window <label> <map> -> still alive after $WAIT s (renders frames without crashing), stderr empty
expect_window() {
	local label=$1 map=$2 rc
	"$BIN" "$map" >/dev/null 2>"$ERR" </dev/null & local pid=$!
	sleep "$WAIT"
	if kill -0 "$pid" 2>/dev/null; then
		kill "$pid" 2>/dev/null; wait "$pid" 2>/dev/null
		if [ -s "$ERR" ]; then
			fail=$((fail+1)); log "FAIL   $label  (running, but stderr: $(tr '\n' '|' < "$ERR"))"
		else
			pass=$((pass+1)); log "PASS   $label"
		fi
	else
		wait "$pid"; rc=$?
		local why="exited $rc early"
		[ "$rc" -gt 128 ] && why="CRASHED (signal $((rc-128)))"
		fail=$((fail+1)); log "FAIL   $label  ($why, stderr: $(tr '\n' '|' < "$ERR"))"
	fi
}

log "cub3d raycasting tests  $(date)"
log "================================================"
log "--- argument errors (exit 1, no window) ---"
expect_error "no argument"     0
expect_error "two arguments"   0 $M/valid_dir_N.cub $M/valid_dir_S.cub
expect_error "wrong extension" 0 $M/not_a_cub.txt
expect_error "missing file"    0 $M/does_not_exist.cub

log ""
log "--- invalid maps (exit 1, 'Error', no window) ---"
for f in "$DIR"/invalid_*.cub; do
	b=$(basename "$f")
	if [ "$b" = invalid_texture_missing_file.cub ]; then
		expect_error "$M/$b" 1 "$M/$b"   # known: textures not loaded yet
	else
		expect_error "$M/$b" 0 "$M/$b"
	fi
done

log ""
log "--- valid maps (window opens, renders ${WAIT}s without crash, stderr empty) ---"
for f in "$DIR"/valid_*.cub; do
	expect_window "$M/$(basename "$f")" "$M/$(basename "$f")"
done

if [ "${LEAKS:-0}" = "1" ] && command -v leaks >/dev/null; then
	log ""
	log "--- leaks on invalid maps (your code must show 0 leaks) ---"
	for f in "$DIR"/invalid_*.cub; do
		# known: this map still opens a window, and leaks would wait for it to close
		if [ "$(basename "$f")" = invalid_texture_missing_file.cub ]; then
			log "$(basename "$f"): skipped (known: opens a window)"; continue
		fi
		r=$(leaks --atExit -- "$BIN" "$f" 2>&1 </dev/null | grep -E "total leaked" | head -1)
		log "$(basename "$f"): $r"
	done
fi

rm -f "$ERR"
log ""
log "================================================"
log "passed: $pass   failed: $fail   known-failing: $known"
log ""
log "MANUAL CHECKS (need eyes and keyboard):"
log "  valid_dir_N/E/S/W        view faces N/E/S/W; walls get the right side shading"
log "  valid_start_facing_wall_* wall fills the screen, no division by zero / flicker"
log "  valid_corner_NW/SE       no out-of-bounds when rays leave the map near the corner"
log "  valid_corridor_h/v       fisheye-free, wall height shrinks smoothly with distance"
log "  valid_pillars_grid       pillars show different faces; no gaps between columns"
log "  valid_gaps_in_wall       no light leaking through wall seams"
log "  valid_large_open_60x40   frame rate stays smooth (rays are long)"
log "  valid_tall_3x60 / wide_120x3  no overflow on non-square maps"
log "  ESC and red close button exit with status 0 on every valid map"
cat "$OUT"
[ $fail -eq 0 ]
