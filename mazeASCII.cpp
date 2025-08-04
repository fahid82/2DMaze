#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

// Define a structure for each cell in the maze.
struct Cell {
    bool visited = false;
    // Walls: Order: 0 = Top, 1 = Right, 2 = Bottom, 3 = Left
    bool walls[4] = {true, true, true, true};
};

// Maze class encapsulating the grid and generator logic.
class Maze {
public:
    int width, height;
    vector<vector<Cell>> grid;

    Maze(int w, int h) : width(w), height(h) {
        // Initialize the grid with unvisited cells.
        grid.resize(height, vector<Cell>(width));
    }

    // Public function to initiate maze generation.
    void generateMaze(int startX = 0, int startY = 0) {
        recursiveBacktracker(startX, startY);
    }

private:
    // Recursive function to generate the maze using backtracking.
    void recursiveBacktracker(int x, int y) {
        grid[y][x].visited = true;

        // Create a list of directions (0: Top, 1: Right, 2: Bottom, 3: Left).
        vector<int> directions = {0, 1, 2, 3};

        // Randomize the order of directions.
        random_device rd;
        mt19937 g(rd());
        shuffle(directions.begin(), directions.end(), g);

        // Explore each direction in randomized order.
        for (int dir : directions) {
            int nx = x, ny = y;
            switch (dir) {
                case 0: ny = y - 1; break; // Move up (Top)
                case 1: nx = x + 1; break; // Move right
                case 2: ny = y + 1; break; // Move down (Bottom)
                case 3: nx = x - 1; break; // Move left
            }

            // Check if the neighboring cell is valid and unvisited.
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && !grid[ny][nx].visited) {
                // Remove the wall between current cell and neighbor.
                grid[y][x].walls[dir] = false;
                // Remove the opposite wall in the neighboring cell.
                int oppositeDir = (dir + 2) % 4;
                grid[ny][nx].walls[oppositeDir] = false;
                // Recursively generate the maze from the neighbor.
                recursiveBacktracker(nx, ny);
            }
        }
    }
};

// A simple function to print the maze as text.
void printMaze(const Maze& maze) {
    int width = maze.width, height = maze.height;

    // Print top border.
    for (int i = 0; i < width; i++) {
        cout << " _";
    }
    cout << endl;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Print the left wall.
            cout << (maze.grid[y][x].walls[3] ? "|" : " ");

            // Print the bottom wall; if the cell has a bottom wall use '_' otherwise a space.
            cout << (maze.grid[y][x].walls[2] ? "_" : " ");
        }
        cout << "|" << endl;  // Right border at the end of each row.
    }
}

int main() {
    int width = 10;   // Customize maze width
    int height = 10;  // Customize maze height
    Maze maze(width, height);
    
    // Generate the maze starting from the top-left corner (0,0).
    maze.generateMaze();

    // Display the generated maze in the console.
    printMaze(maze);

    return 0;
}
