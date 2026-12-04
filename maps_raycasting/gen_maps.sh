#!/bin/bash
# Generates every .cub test map in this folder (safe to re-run).
DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$DIR" || exit 1

HDR='NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm
F 220,100,0
C 225,30,0
'
# mk <name> <map-body>   (header + blank line + body)
mk() { printf '%s\n%s\n' "$HDR" "$2" > "$1.cub"; }
# repeat <char> <n>
rep() { printf "%${2}s" "" | tr ' ' "$1"; }

# ---------- VALID: start direction (facing each wall) ----------
room='11111
10001
10@01
10001
11111'
for d in N E S W; do mk "valid_dir_$d" "${room/@/$d}"; done

# ---------- VALID: start next to a wall (ray hits at distance < 1) ----------
mk valid_start_facing_wall_N '111
1N1
101
111'
mk valid_start_facing_wall_E '1111
1E01
1111'
mk valid_corner_NW '11111
1N001
10001
10001
11111'
mk valid_corner_SE '11111
10001
10001
100W1
11111'

# ---------- VALID: smallest map ----------
mk valid_tiny_3x3 '111
1N1
111'

# ---------- VALID: corridors (the .md valid_corridor had two players: fixed) ----------
mk valid_corridor_h "$(rep 1 16)
1E$(rep 0 13)1
$(rep 1 16)"
mk valid_corridor_v "111
1N1
101
101
101
101
101
101
101
101
111"
mk valid_corridor_turns '1111111
1N00001
1111101
1000001
1011111
1000001
1111111'

# ---------- VALID: obstacles / long rays ----------
mk valid_pillars_grid '1111111111111
1000000000001
1010101010101
1000000000001
1010101010101
1000N00000001
1010101010101
1000000000001
1111111111111'
mk valid_checker '111111111
1N0101011
101010101
110101011
101010101
110101011
111111111'
mk valid_spiral '111111111
1N0000001
111111101
100000101
101110101
101000101
101111101
100000001
111111111'
mk valid_gaps_in_wall '111111111
1N0000001
111101111
100000001
110111011
100000001
111111111'

# ---------- VALID: size extremes ----------
big="$(rep 1 60)"
mid="1$(rep 0 58)1"
body="$big"; for i in $(seq 1 38); do body+=$'\n'"$mid"; done; body+=$'\n'"$big"
body=$(printf '%s' "$body" | sed '2s/^10/1N/')
mk valid_large_open_60x40 "$body"

wide="$(rep 1 120)"
mk valid_wide_120x3 "$wide
1S$(rep 0 117)1
$wide"

tall="111"; for i in $(seq 1 58); do tall+=$'\n'"101"; done; tall+=$'\n111'
tall=$(printf '%s' "$tall" | sed '2s/^101/1N1/')
mk valid_tall_3x60 "$tall"

# ---------- VALID: shape / parser interaction with rendering ----------
mk valid_irregular_L '  11111
  10001
1111N1111
100000001
111111111'
mk valid_spaces_outside '        1111
        1001
   11111N01
   10000001
   11111111'
printf '%s\n\n%s' "$HDR" '11111
10N01
11111' > valid_no_trailing_newline.cub

# ---------- INVALID (must exit 1 with "Error", no window) ----------
mk invalid_open_top '10111
1N001
11111'
mk invalid_open_bottom '11111
1N001
11011'
mk invalid_open_left '11111
0N001
11111'
mk invalid_open_right '11111
1N000
11111'
mk invalid_no_player '111
101
111'
mk invalid_two_players_corridor "$(rep 1 16)
1N$(rep 0 12)E1
$(rep 1 16)"
mk invalid_bad_char '111
1N1
1X1
111'
mk invalid_player_on_edge '1N1
101
111'
mk invalid_space_inside '11111
1N 01
11111'
mk invalid_blank_line_in_map '111
1N1

111'
printf '%s\n%s\n' "$(printf '%s' "$HDR" | grep -v '^C ')" '111
1N1
111' > invalid_missing_ceiling.cub
printf '%s\n%s\n' "$(printf '%s' "$HDR" | sed 's/^F .*/F 256,100,0/')" '111
1N1
111' > invalid_color_over_255.cub
printf '%s\n%s\n' "$(printf '%s' "$HDR" | sed 's/^NO .*/NO .\/textures\/does_not_exist.xpm/')" '111
1N1
111' > invalid_texture_missing_file.cub
: > invalid_empty_file.cub
echo "not a cub file" > not_a_cub.txt
