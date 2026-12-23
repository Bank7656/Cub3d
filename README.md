*This project has been created as part of the 42 curriculum by thacharo, pukchayn.*

# cub3D

## Description

cub3D is a small 3D maze viewer written in C, inspired by Wolfenstein 3D (1992).
The map is only a 2D grid. The program uses **ray casting** to show it as a 3D view
from the eyes of the player.

The goal of the project is to learn how a simple 3D engine works: parsing a scene
file, using vectors and trigonometry, drawing textures pixel by pixel, and handling
the keyboard and the window.

Features:

- Four different wall textures, one for each side (north, south, east, west)
- Floor and ceiling colours read from the scene file
- Smooth movement and rotation, with wall collisions
- Strict checks on the scene file, with a clear error message
- Bonus: sprites placed on the map, hidden correctly behind walls

## Instructions

### Requirements

- `cc`, `make`, `git`
- `cmake` 3.16 or newer and a C++ compiler (needed to build MLX42)
- GLFW 3

for ubuntu: 

```sh
sudo apt install build-essential git cmake libglfw3-dev
```

### Compilation

The graphics library, [MLX42](https://github.com/codam-coding-college/MLX42), is not
stored in this repository. Download it once, at the root of the project:

```sh
git clone --depth 1 --branch v2.4.2 https://github.com/codam-coding-college/MLX42.git
```

Then build the program. The Makefile also builds MLX42 and libft.

```sh
make
```

| Rule | What it does |
|---|---|
| `make` | Builds `cub3D` |
| `make bonus` | Builds `cub3D_bonus` |
| `make clean` | Removes the object files |
| `make fclean` | Removes the object files, libft and both programs |
| `make fclean_all` | Same as `fclean`, and also removes the MLX42 build |
| `make re` | Runs `fclean`, then builds `cub3D` again |

### Execution

Run the programs from the root of the project, because the texture paths in our maps
are relative.

```sh
./cub3D map/test.cub
./cub3D_bonus map/test.cub
```

### Controls

| Key | Action |
|---|---|
| `W` / `S` | Move forward / backward |
| `A` / `D` | Move left / right |
| `←` / `→` | Look left / right |
| `ESC` or the window's close button | Quit |

## Scene file

A scene is a text file with the `.cub` extension. The six settings can be in any
order, and empty lines are allowed between them. The map must be last.

```
NO ./Texture/bluestone.png
SO ./Texture/wall_1.png
WE ./Texture/wall_2.png
EA ./Texture/wood.png

F 220,100,125
C 0,0,0

111111
100101
101001
1100N1
111111
```

| Setting | Meaning |
|---|---|
| `NO` `SO` `WE` `EA` | Path to the PNG texture of each side |
| `F` `C` | Floor and ceiling colour: `R,G,B`, each from 0 to 255 |

| Map character | Meaning |
|---|---|
| `0` | Floor |
| `1` | Wall |
| `N` `S` `E` `W` | Start position and direction of the player (exactly one) |
| space | Outside of the map |
| `M` | Sprite (only in `cub3D_bonus`) |

The map must be closed by walls. If something is wrong in the file, the program prints
`Error` with an explanation, frees its memory and exits with status 1.

## How it works

1. **Read the scene** (`open_file.c`, `parse.c`, `set_texture.c`, `colour.c`): load the
   file, then the textures and the colours.
2. **Check the map** (`parse_map.c`, `parse_map_utils.c`): allowed characters, one
   player, and no floor tile that touches the outside.
3. **Cast the rays** (`init.c`, `frame.c`): for each of the 1280 columns of the screen,
   one ray goes from the player into the map. The DDA algorithm moves it from grid line
   to grid line until it reaches a wall.
4. **Draw the walls** (`draw.c`, `get_texture.c`): the distance gives the height of the
   wall, and the hit point gives the column of the texture.
5. **Move the player** (`moves.c`): the speed depends on the time between two frames, so
   it is the same on a fast and on a slow computer.
6. **Draw the sprites** (bonus, `sprite_bonus.c`, `sprite_draw_bonus.c`,
   `merge_sort_bonus.c`): sort the sprites from far to near, then skip the columns where
   a wall is closer.

Technical choices:

- **DDA instead of small fixed steps**: it checks every tile on the way, so a ray cannot
  jump over a wall, and it needs few steps.
- **Distance to the camera plane instead of the length of the ray**: this avoids the
  fisheye effect, where flat walls look curved.
- **Camera plane of length 0.66**: this gives a field of view of about 67 degrees.
- **Merge sort for the sprites**: it stays fast with many sprites on the map.

## Resources

### References

- [Lode's Computer Graphics Tutorial: Raycasting](https://lodev.org/cgtutor/raycasting.html):
  camera plane, DDA and textured walls
- [Lode's Computer Graphics Tutorial: Sprites](https://lodev.org/cgtutor/raycasting3.html):
  drawing sprites with a depth buffer
- [Ray-Casting Tutorial by F. Permadi](https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/):
  another explanation of the same technique, with angles
- [Digital differential analyzer (Wikipedia)](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm))
- [MLX42](https://github.com/codam-coding-college/MLX42): source code and documentation
  of the graphics library

### Use of AI

- **debugging and memory management**:
  - map border check, player count and unknown lines in the scene file
    (`parse_map.c`, `init.c`, `parse.c`)
  - mirrored wall textures and colour packing (`get_texture.c`, `colour.c`)
  - memory leaks on exit (`main.c`, `clear_bonus.c`)
  - sprite sorting, drawing limits and missing error checks (`_bonus` files)
- **Testing**: invalid scene files, memory checks, and builds on macOS and Linux.

- **generalized approach:** AI was used to accelerate documentation reading (e.g., summarizing specific bash manual pages) and to help generate defensive testing scripts to ensure the pipeline orchestration handled file descriptor closures without hanging. All core logic and implementation were written and reviewed manually.

- **Documentation**: Create pictorial slides to improve more understanding about the ray casting calculations.
