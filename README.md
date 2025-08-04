# 2D Maze Generator and Solver

This project contains implementations of a 2D maze generator using the recursive backtracking algorithm and a breadth-first search (BFS) solver.

## Files

- `mazeASCII.cpp` - Simple ASCII maze generator that prints to console
- `maze_opengl.cpp` - Interactive OpenGL version with player movement and optional path display
- `maze_debug.cpp` - Debug version that shows both maze and solution path in ASCII

## Building and Running

### ASCII Version
```bash
g++ -o mazeASCII mazeASCII.cpp
./mazeASCII
```

### OpenGL Version
```bash
g++ -framework OpenGL -framework GLUT -std=c++17 -o maze_opengl maze_opengl.cpp
./maze_opengl
```

### Debug Version
```bash
g++ -std=c++17 -o maze_debug maze_debug.cpp
./maze_debug
```

## Controls (OpenGL Version)

- **Arrow Keys**: Move the red player square through the maze
- **P**: Toggle solution path display (green line) ON/OFF
- **R**: Reset player position to start (top-left corner)
- **N**: Generate a new random maze
- **ESC**: Exit the program

## Features

### Fixed Issues:
1. **Path Toggle**: The solution path is now hidden by default and can be toggled with the 'P' key
2. **Consistent Maze/Path**: Maze generation and pathfinding now use the same data structure ensuring consistency
3. **Proper Maze Regeneration**: When generating new mazes, all cell states are properly reset
4. **Solution Path Display**: Fixed alignment issue where solution path markers would hide wall information, now walls are always visible even when part of the solution path

### Maze Generation:
- Uses recursive backtracking algorithm
- Ensures every cell is reachable from every other cell
- Randomized generation creates unique mazes each time

### Pathfinding:
- Uses breadth-first search (BFS) to find optimal shortest path
- Path goes from top-left corner (0,0) to bottom-right corner
- Green line shows the solution when enabled

### Player Movement:
- Red square represents the player
- Can only move through open passages (no walls)
- Movement restricted to valid maze paths

## Algorithm Details

**Maze Generation**: Recursive backtracking creates a perfect maze (no loops, single path between any two points) by:
1. Starting from a cell and marking it as visited
2. Randomly choosing an unvisited neighbor
3. Removing the wall between current cell and neighbor
4. Recursively continuing from the neighbor

**Pathfinding**: BFS guarantees the shortest path by:
1. Starting from the beginning cell
2. Exploring all reachable neighbors level by level
3. Tracking parent relationships to reconstruct the path
4. Stopping when the goal is reached

## Customization

You can modify these constants in the source code:
- `mazeWidth` and `mazeHeight`: Size of the maze grid
- `cellSize`: Size of each cell in pixels (OpenGL version)
- Start and goal positions in the solver functions

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
