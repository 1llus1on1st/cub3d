#!/bin/bash
# Usage (from anywhere):  ./maps_movement/run_tests.sh
#   WAIT=3         seconds a valid map must stay alive (default 3)
#   LEAKS=1        also run macOS `leaks` on invalid maps
#   INTERACTIVE=1  after the automatic part, open each valid map and ask
#                  you pass/fail/skip for its movement checks (ESC to close)
# Needs a built ./cub3d. Results are written to maps_movement/results.txt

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

pass=0; fail=0
: > "$OUT"
log() { echo "$*" >> "$OUT"; }

expect_error() {
	local label=$1 rc se; shift
	"$BIN" "$@" >/dev/null 2>"$ERR" </dev/null & local pid=$!
	( sleep "$WAIT"; kill "$pid" 2>/dev/null ) & local killer=$!
	wait "$pid"; rc=$?
	kill "$killer" 2>/dev/null; wait "$killer" 2>/dev/null
	se=$(tr '\n' '|' < "$ERR")
	if [ "$rc" -eq 1 ] && [[ "$se" == *Error* ]]; then
		pass=$((pass+1)); log "PASS   $label"
	else
		fail=$((fail+1)); log "FAIL   $label  (exit $rc, stderr: $se)"
	fi
}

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

# what to check by hand on each valid map (MOVEMENT.md section 3.3 numbers)
declare -a ASK_MAP ASK_TXT
ask() { ASK_MAP+=("$1"); ASK_TXT+=("$2"); }
ask valid_open_arena       "#1-9: W/S, A/D strafe, W+D same speed, W+S cancel, arrows turn (no skew), both arrows = none, 360 turn returns, curved path while turning"
ask valid_slide_wall_E     "#10-11: face E; hold W into wall (stops, no clip), then W+A / W+D slides along it"
ask valid_slide_wall_W     "#10-11: same facing W"
ask valid_corners_L        "#12: walk the inner ring: no snag on inside/outside corners, no peeking through"
ask valid_pillars_grid     "#12: walk between pillars and around them: no snag, no peeking"
ask valid_irregular_outside "#13: cannot walk into the space area or off the border"
ask valid_spaces_outside   "#13: same, small room with spaces all round"
ask valid_spawn_wall_N     "#14: spawn at NW corner facing N: can turn and move away from walls"
ask valid_spawn_wall_E     "#14: spawn at SE corner facing E: can move away"
ask valid_spawn_wall_S     "#14: spawn at S wall facing S: can move away"
ask valid_spawn_wall_W     "#14: spawn at W wall facing W: can move away"
ask valid_spawn_cell_1x1   "#14: 1x1 cell: turn freely, walls never fill whole screen, no crash"
ask valid_corridor_h       "#15: 1-cell corridor end to end, no sticking"
ask valid_corridor_v       "#15: same, vertical"
ask valid_corridor_turns   "#15: corridor with 90-degree turns, no sticking at bends"
ask valid_doorway          "#15: pass the 1-wide door in both directions"
ask valid_diagonal_gap     "#12: the diagonal line of corner-touching walls: cannot slip through"

log "cub3d movement tests  $(date)"
log "================================================"
log "--- argument errors (exit 1, no window) ---"
expect_error "no argument"
expect_error "wrong extension" $M/valid_open_arena.cub.txt
expect_error "missing file"    $M/does_not_exist.cub

log ""
log "--- invalid maps (exit 1, 'Error', no window): collision relies on closed maps ---"
for f in "$DIR"/invalid_*.cub; do
	b=$(basename "$f")
	expect_error "$M/$b" "$M/$b"
done

log ""
log "--- valid maps (window opens, renders ${WAIT}s without crash, stderr empty) ---"
for f in "$DIR"/valid_*.cub; do
	expect_window "$M/$(basename "$f")" "$M/$(basename "$f")"
done

if [ "${LEAKS:-0}" = "1" ] && command -v leaks >/dev/null; then
	log ""
	log "--- leaks on invalid maps (must be 0) ---"
	for f in "$DIR"/invalid_*.cub; do
		r=$(leaks --atExit -- "$BIN" "$f" 2>&1 </dev/null | grep -E "total leaked" | head -1)
		log "$(basename "$f"): $r"
	done
fi

if [ "${INTERACTIVE:-0}" = "1" ]; then
	log ""
	log "--- interactive checks (y=pass n=fail s=skip) ---"
	for i in "${!ASK_MAP[@]}"; do
		map="$M/${ASK_MAP[$i]}.cub"
		clear
		cols=$(tput cols 2>/dev/null || echo 80)
		echo "[$((i+1))/${#ASK_MAP[@]}] ${ASK_MAP[$i]}"
		echo
		echo "${ASK_TXT[$i]}" | fold -s -w $((cols-2))
		echo
		echo "Test it, then close with ESC."
		"$BIN" "$map" >/dev/null 2>&1
		rc=$?
		read -r -p "Result? [y/n/s] " a </dev/tty
		case "$a" in
			y|Y) pass=$((pass+1)); log "PASS   (manual, exit $rc) $map";;
			n|N) fail=$((fail+1)); log "FAIL   (manual, exit $rc) $map: ${ASK_TXT[$i]}";;
			*)   log "SKIP   (manual) $map";;
		esac
	done
fi

rm -f "$ERR"
log ""
log "================================================"
log "passed: $pass   failed: $fail"
if [ "${INTERACTIVE:-0}" != "1" ]; then
	log ""
	log "MANUAL CHECKS still to do (or rerun with INTERACTIVE=1):"
	for i in "${!ASK_MAP[@]}"; do
		log "  ${ASK_MAP[$i]}: ${ASK_TXT[$i]}"
	done
	log "  also: hold a key and release it quickly many times (never stuck); ESC and the red close button both exit cleanly"
fi
# keep terminal output short: only failures and totals (full list is in the file)
echo
grep -E '^(FAIL|SKIP)' "$OUT"
echo "passed: $pass   failed: $fail"
echo "full report: $OUT"
[ $fail -eq 0 ]
