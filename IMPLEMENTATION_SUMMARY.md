# cub3D: implementation summary, tests and pending items

State checked: commit `4baaac5` ("Raycasting engine"), clean working tree.
Everything below was checked against the code on disk, not from memory.

## 1. What is implemented

Pipeline, once per frame (`render_frame`, called by `mlx_loop_hook`):

```
for x in 0..WIN_W-1
    init_ray        -> ray direction for this column (dir + plane * camera_x)
    run_dda         -> first wall cell, which side (0 = vertical, 1 = horizontal)
    dist            -> perpendicular distance (no fisheye)
    set_draw_range  -> line_height, draw_start, draw_end (clamped to the screen)
    draw_column     -> ceiling / wall / floor pixels into the image
mlx_put_image_to_window   (only after all columns are drawn)
```

| Feature | File | What it does |
|---|---|---|
| Player state | `src/game/player.c`, `t_player` in `types.h` | N/S/E/W letter sets `dir`; `plane = (-dir_y, dir_x) * FOV_PLANE` (0.66); position is the cell centre (`+ 0.5`) |
| Ray setup | `src/render/ray_init.c` | `camera_x`, ray direction, `delta_x/y` (`1e30` when a component is 0), first `side_x/y`, step signs |
| DDA | `src/render/raycast.c` | Steps one grid line at a time; `is_wall` checks `y` against `height`, then `x` against `row_len[y]` (rows are ragged), and treats `'1'`, `' '` and out of range as wall; `dist = side - delta` of the axis last crossed |
| Wall height | `src/render/raycast.c` (`set_draw_range`) | `line_height = WIN_H / max(dist, MIN_DIST)`, centred on `WIN_H / 2`, `draw_start >= 0`, `draw_end <= WIN_H - 1` (inclusive) |
| Floor / ceiling colours | `src/render/draw.c` | `pack_color` = `(r << 16) \| (g << 8) \| b`; `F` below the wall, `C` above it; placeholder wall colours by side |
| Frame | `src/render/render.c` | `draw_scene` (all columns), then `mlx_put_image_to_window` |
| Hook | `src/game/hooks.c` | `mlx_loop_hook(..., render_frame, game)` |

Conventions that everything relies on: `y` grows downward, so north is `(0, -1)`;
`|dir| = 1` and `plane` is perpendicular to `dir`, which is what makes `t` equal the
perpendicular distance.

## 2. Tests to run

All commands run from the project root.

### 2.1 Build with the project flags

```bash
make re
```

Expected: no warnings (`-Wall -Wextra -Werror`). At the last check all 27 `.c` files
compiled cleanly one by one.

### 2.2 Norminette

```bash
norminette src includes
```

Expected today: only the findings listed in section 4 (the 42 header, hex constants,
comments in `main`, a missing final newline). Anything else is new.

### 2.3 Headless raycast and draw test (no window)

Save as `tests/ray_check.c`. It loads a map, casts all 1024 columns, draws them into a
fake in-memory image filled with a sentinel (`0xFFFFFFFF`), and checks:

- `0 <= draw_start <= draw_end <= WIN_H-1` and `dist > 0` for every column
- the top pixel is the ceiling colour and the bottom pixel the floor colour (when visible)
- the middle row was written
- no pixel of the whole image is left unwritten

```c
#include "cub3d.h"

static void	load_scene(t_game *game, char *path)
{
	char	*raw;
	char	**lines;
	int		map_start;
	int		i;

	raw = load_and_read(path);
	lines = split_lines(raw);
	free(raw);
	game->scene.map_start = -1;
	game->scene.raw_lines = lines;
	map_start = parse_headers(lines, &game->scene);
	build_map(lines, map_start, &game->scene);
	validate_map(&game->scene);
	i = 0;
	while (i < map_start)
		free(lines[i++]);
	free(lines);
	game->scene.raw_lines = NULL;
}

static unsigned int	px(t_game *game, int x, int y)
{
	return (*(unsigned int *)(game->addr + y * game->line_len + x * 4));
}

static int	check_column(t_game *game, int x, t_ray *r)
{
	int	bad;

	bad = 0;
	if (!(r->draw_start >= 0 && r->draw_start <= r->draw_end
			&& r->draw_end <= WIN_H - 1) || r->dist <= 0)
		bad++;
	if (r->draw_start > 0
		&& px(game, x, 0) != (unsigned int)pack_color(game->scene.ceiling_color))
		bad++;
	if (r->draw_end < WIN_H - 1 && px(game, x, WIN_H - 1)
		!= (unsigned int)pack_color(game->scene.floor_color))
		bad++;
	if (px(game, x, WIN_H / 2) == 0xFFFFFFFF)
		bad++;
	return (bad);
}

static void	print_cols(t_game *game)
{
	int		cols[3];
	int		i;
	t_ray	r;

	cols[0] = 0;
	cols[1] = WIN_W / 2;
	cols[2] = WIN_W - 1;
	i = 0;
	while (i < 3)
	{
		cast_ray(game, cols[i], &r);
		printf("col %4d: cell=(%d,%d) side=%d dist=%.4f line_height=%d "
			"start=%d end=%d\n", cols[i], r.map_x, r.map_y, r.side, r.dist,
			r.line_height, r.draw_start, r.draw_end);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_game	game;
	t_ray	r;
	int		x;
	int		bad;
	int		unset;

	if (argc != 2)
		return (2);
	ft_bzero(&game, sizeof(t_game));
	load_scene(&game, argv[1]);
	init_player(&game);
	game.bpp = 32;
	game.line_len = WIN_W * 4;
	game.addr = malloc(WIN_H * game.line_len);
	ft_memset(game.addr, 0xFF, WIN_H * game.line_len);
	bad = 0;
	x = -1;
	while (++x < WIN_W)
	{
		cast_ray(&game, x, &r);
		draw_column(&game, x, &r);
		bad += check_column(&game, x, &r);
	}
	unset = 0;
	x = 0;
	while (x < WIN_H * WIN_W)
		unset += (((unsigned int *)game.addr)[x++] == 0xFFFFFFFF);
	print_cols(&game);
	printf("%s: %d bad columns, %d unwritten pixels\n", argv[1], bad, unset);
	free(game.addr);
	free_scene(&game.scene);
	return (bad != 0 || unset != 0);
}
```

It links everything except `render.c`, `init.c` and `hooks.c`, because those need MLX.
`pixel.c` is included for `put_pixel`. The `-fsanitize` flags make it also check for
out-of-bounds reads and writes and undefined behaviour (including the `int` cast in
`set_draw_range`).

```bash
cc -Wall -Wextra -fsanitize=address,undefined -g -I includes -I libft -I minilibx_opengl_20191021 -o ray_check tests/ray_check.c src/parsing/*.c src/validation/*.c src/error_exit/exit.c src/game/player.c src/game/pixel.c src/render/draw.c src/render/ray_init.c src/render/raycast.c libft/libft.a -lm
```

```bash
for m in maps/valid_*.cub maps_mlx_setup/valid_*.cub; do ./ray_check $m; done
```

Expected: every line ends with `0 bad columns, 0 unwritten pixels`, and no sanitizer
report. Last result: 25 maps pass; `maps/valid_corridor.cub` is rejected by the
validator (see section 4, item 7), so it prints only an error.

### 2.4 Numbers to compare by hand

At spawn, facing the wall in front:

| Map | `dist` | `line_height` | `draw_start` | `draw_end` |
|---|---|---|---|---|
| `maps_mlx_setup/valid_dir_{N,E,S,W}.cub` | 1.5 | 512 | 128 | 640 |
| `maps_mlx_setup/valid_corridor.cub` (wall 0.5 away) | 0.5 | 1536 | 0 | 767 |

General rule: `line_height = 768 / dist`, `draw_start = 384 - line_height / 2`.

No-fisheye check: in `valid_dir_*`, columns 0, 512 and 1023 must print the same `dist`
and `line_height`. They hit different cells but the same flat wall. A map where column
0 hits a side wall (`valid_small.cub`) legitimately differs.

### 2.5 Visual checks with the real window

```bash
./cub3d maps_mlx_setup/valid_dir_N.cub
```

Repeat for `E`, `S` and `W`. For each one:

- the wall in front is centred and square-ish, the end wall is the lighter grey, the side walls the darker grey, and the horizon is at mid-height
- the corridor edges are straight lines, with no bulging
- ESC and the window close button both exit without a crash

Colour check: copy a map and set `F 0,0,255` and `C 255,0,0`. The top must be red and
the bottom blue. Note that on macOS saturated colours look shifted in screenshots (the
display uses Display P3): `C 225,30,0` showed as `(246,0,1)`. Neutral greys are exact.
To compare numerically, print `pack_color` of `floor_color` and `ceiling_color`:
`F 220,100,0` gives `0xdc6400` and `C 225,30,0` gives `0xe11e00`.

### 2.6 Parser regression suite (already in the repo)

```bash
maps_mlx_setup/run_tests.sh
```

Needs a built `./cub3d`. Invalid maps must exit with `Error`, valid ones must open a
window. Results are written to `maps_mlx_setup/results.txt`.

## 3. Pending suggestions, re-checked against the code

### Still pertinent now

| # | Item | Why |
|---|---|---|
| 1 | Replace the hex colour constants in `game.h` (`0xB0B0B0`, `0x808080`) with decimal (`11579568`, `8421504`) | This norminette rejects hex literals (`INVALID_SUFFIX`), lowercase or uppercase. The placeholders disappear once textures exist, so this only matters until then |
| 2 | Delete the commented-out `printf` in `main.c` (lines 49-50) | `WRONG_SCOPE_COMMENT`: comments are not allowed inside a function |
| 3 | Add the missing final newline in `src/render/render.c` | `BRACE_SHOULD_EOL` |
| 4 | Add the 42 header to every file before submitting | `INVALID_HEADER`, reported for every file in the project, including the old ones |
| 5 | Make the Makefile work on Linux | Evaluation runs on Linux. See below |
| 6 | Keep `tests/ray_check.c` in the repo (section 2.3) | It was only suggested in chat, so it does not exist on disk yet |
| 7 | Fix `maps/valid_corridor.cub` | See section 4 |

Linux changes for item 5:

- pick the MLX and flags by `uname -s`: the macOS `-framework OpenGL -framework AppKit` line becomes `-lmlx -lXext -lX11 -lm` with `minilibx-linux`
- `KEY_ESC` is `53` on macOS and `65307` on Linux
- add `-lm` (`fabs`) on Linux
- the key press hook usually wants the event mask on Linux (`mlx_hook(win, 2, 1L << 0, ...)`)
- check `game->endian` if colours look swapped (rare on x86 and ARM)

### Pertinent later (when the feature arrives)

| Item | When |
|---|---|
| Texture selection from `side` and the step sign: `side 0, step_x > 0` is the west face (WE); `side 0, step_x < 0` is EA; `side 1, step_y > 0` is NO; `side 1, step_y < 0` is SO. The texture is the face you see, opposite to the travel direction | Texturing |
| Texture start offset: `(draw_start - WIN_H / 2 + line_height / 2) * step`. It works because `line_height` is kept unclamped | Texturing |
| Wall hit coordinate: `pos_y + dist * dir_y` (side 0) or `pos_x + dist * dir_x` (side 1), keep the fractional part. That is why `t_ray` keeps `dir_x/dir_y` | Texturing |
| Delete `WALL_COLOR_X/Y` and `wall_color()` | After textures work |
| Redraw only when something changed (a "dirty" flag) instead of every idle tick | Movement |
| Collision margin so the player cannot get closer to a wall than `MIN_DIST` (0.001) | Movement |
| If `FOV_PLANE` or the window size changes a lot, use `WIN_W / (2 * FOV_PLANE * dist)` instead of `WIN_H / dist` | Only if FOV changes |

### No longer pertinent

| Item | Why |
|---|---|
| Overwrite the player's grid cell with `'0'` | `is_wall` only treats `'1'` and `' '` as walls, so the player letter is harmless. Revisit only if collision code tests `!= '0'` |
| Share one bounds-safe lookup between `validate_closed.c` (`cell_at`) and `raycast.c` (`is_wall`) | Optional cleanup, no behaviour change |
| Add `render/raycast.c`, `ray_init.c`, `draw.c`, `render.c` to the Makefile; include `math.h`; move `FOV_PLANE` into `game.h`; split `raycast.c` for the 5-function limit; call `init_player` | Done and verified |

## 4. Findings from this check

1. All sources compile with `-Wall -Wextra -Werror`.
2. Raycast, draw range and floor/ceiling pass on 25 valid maps with ASan + UBSan: 0 bad columns, 0 unwritten pixels.
3. The window was not opened in this check. The earlier screenshot (corridor, red ceiling, orange floor, square end wall) matched the expected geometry.
4. Norminette: INVALID_HEADER everywhere; INVALID_SUFFIX in `game.h` (hex constants); WRONG_SCOPE_COMMENT in `main.c`; BRACE_SHOULD_EOL in `render.c`.
5. Nothing was tested on Linux.
6. `draw_scene` is `static`, so the test calls `cast_ray` and `draw_column` directly, which is the same loop.
7. `maps/valid_corridor.cub` contains two player letters (`N` and `E` in the same row), so the validator correctly rejects it with "map must contain exactly one player start". Either change the `E` to `0` or rename the file. The copy in `maps_mlx_setup/` is fine.
