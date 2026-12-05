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
mk() { printf '%s\n%s\n' "$HDR" "$2" > "$1.cub"; }
rep() { printf "%${2}s" "" | tr ' ' "$1"; }

# ---------- VALID: free movement, turning, speed (checks 1-9) ----------
mk valid_open_arena "$(rep 1 21)
1$(rep 0 19)1
1$(rep 0 19)1
1$(rep 0 19)1
1$(rep 0 19)1
1$(rep 0 9)N$(rep 0 9)1
1$(rep 0 19)1
1$(rep 0 19)1
1$(rep 0 19)1
1$(rep 0 19)1
$(rep 1 21)"

# ---------- VALID: wall hit and slide (checks 10-11) ----------
mk valid_slide_wall_E '11111111111111
10000000000001
10000000000001
1E000000000001
10000000000001
10000000000001
11111111111111'
mk valid_slide_wall_W '11111111111111
10000000000001
10000000000001
100000000000W1
10000000000001
10000000000001
11111111111111'

# ---------- VALID: inside and outside corners (check 12) ----------
mk valid_corners_L '1111111111111
1000000000001
1011111111101
1010000000101
1010000000101
1010000000101
1011111110101
1000000000001
10000N0000001
1111111111111'
mk valid_pillars_grid '111111111111111
100000000000001
101010101010101
100000000000001
101010101010101
100000000000001
101010101N10101
100000000000001
111111111111111'

# ---------- VALID: border and outside-space refusal (check 13) ----------
mk valid_irregular_outside '        1111111
        1000001
   111111000001
   1000000N0001
   1111111111111'
mk valid_spaces_outside '  1111111  
  1000001  
  10N0001  
  1111111  '

# ---------- VALID: spawn next to a wall, each facing (check 14) ----------
mk valid_spawn_wall_N '11111
1N001
10001
10001
11111'
mk valid_spawn_wall_E '11111
10001
10001
100E1
11111'
mk valid_spawn_wall_S '11111
10001
10001
10S01
11111'
mk valid_spawn_wall_W '11111
1W001
10001
10001
11111'
mk valid_spawn_cell_1x1 '111
1N1
111'

# ---------- VALID: corridors and doorways (check 15) ----------
mk valid_corridor_h "$(rep 1 20)
1E$(rep 0 17)01
$(rep 1 20)"
mk valid_corridor_v '111
1N1
101
101
101
101
101
101
111'
mk valid_corridor_turns '1111111111
1N00000001
1111111101
1111111101
1000000001
1011111111
1000000001
1111111101
1111111101
1000000001
1111111111'
mk valid_doorway '1111111111111
1000001000001
1000001000001
10N0000000001
1000001000001
1000001000001
1111111111111'
# diagonal wall of corner-touching cells: player must not slip between them
mk valid_diagonal_gap '111111111
1N0000011
100000101
100001001
100010001
100100001
101000001
110000001
111111111'

# ---------- INVALID: regression, collision relies on closed maps ----------
mk invalid_open_right '11111
10001
1N000
10001
11111'
mk invalid_open_bottom '11111
1N001
10001
10001
11 11'
mk invalid_space_inside '11111
1N001
10 01
10001
11111'
mk invalid_player_on_edge '11111
10001
10001
N0001
11111'
mk invalid_two_players '11111
1N001
100S1
11111'
