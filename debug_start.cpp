#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

// Same maze structure as the main programs
const int mazeWidth  = 20;
const int mazeHeight = 20;

struct Cell {
    bool visited = false;
    bool walls[4] = { true, true, true, true };
};

class Maze {
public:
    int width, height;
    vector<vector<Cell>> grid;
    
    Maze(int w, int h) : width(w), height(h) {
        grid.resize(height, vector<Cell>(width));
    }
    
    void generateMaze(int startX = 0, int startY = 0) {
        // Reset all cells to unvisited with all walls intact
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                grid[y][x].visited = false;
                grid[y][x].walls[0] = grid[y][x].walls[1] = grid[y][x].walls[2] = grid[y][x].walls[3] = true;
            }
        }
        recursiveBacktracker(startX, startY);
    }
    
private:
    void recursiveBacktracker(int x, int y) {
        grid[y][x].visited = true;
        vector<int> directions = {0, 1, 2, 3};
        random_device rd;
        mt19937 g(rd());
        shuffle(directions.begin(), directions.end(), g);
        
        for (int dir : directions) {
            int nx = x, ny = y;
            switch (dir) {
                case 0: ny = y - 1; break; // Top
                case 1: nx = x + 1; break; // Right
                case 2: ny = y + 1; break; // Bottom
                case 3: nx = x - 1; break; // Left
            }
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && !grid[ny][nx].visited) {
                grid[y][x].walls[dir] = false;
                int oppositeDir = (dir + 2) % 4;
                grid[ny][nx].walls[oppositeDir] = false;
                recursiveBacktracker(nx, ny);
            }
        }
    }
};

void debugStartingPosition(const Maze& maze) {
    cout << "=== DEBUGGING STARTING POSITION (0,0) ===" << endl;
    cout << "Starting cell (0,0) wall states:" << endl;
    cout << "  Top wall (0):    " << (maze.grid[0][0].walls[0] ? "CLOSED" : "OPEN") << endl;
    cout << "  Right wall (1):  " << (maze.grid[0][0].walls[1] ? "CLOSED" : "OPEN") << endl;
    cout << "  Bottom wall (2): " << (maze.grid[0][0].walls[2] ? "CLOSED" : "OPEN") << endl;
    cout << "  Left wall (3):   " << (maze.grid[0][0].walls[3] ? "CLOSED" : "OPEN") << endl;
    
    int openWalls = 0;
    if (!maze.grid[0][0].walls[0]) openWalls++;
    if (!maze.grid[0][0].walls[1]) openWalls++;
    if (!maze.grid[0][0].walls[2]) openWalls++;
    if (!maze.grid[0][0].walls[3]) openWalls++;
    
    cout << "  Total open walls: " << openWalls << endl;
    
    if (openWalls == 0) {
        cout << "  ❌ ERROR: Starting position is completely enclosed!" << endl;
        cout << "  This indicates a problem with maze generation." << endl;
    } else {
        cout << "  ✅ Starting position has " << openWalls << " open passage(s)." << endl;
    }
    
    cout << "\nNeighboring cells:" << endl;
    
    // Check adjacent cells
    if (maze.grid[0][0].walls[1] == false) { // Right wall is open
        cout << "  Right neighbor (1,0) - Left wall: " << (maze.grid[0][1].walls[3] ? "CLOSED" : "OPEN") << endl;
    }
    if (maze.grid[0][0].walls[2] == false) { // Bottom wall is open
        cout << "  Bottom neighbor (0,1) - Top wall: " << (maze.grid[1][0].walls[0] ? "CLOSED" : "OPEN") << endl;
    }
}

void printSmallMazeSection(const Maze& maze) {
    cout << "\n=== TOP-LEFT 5x5 SECTION ===" << endl;
    cout << "   0 1 2 3 4" << endl;
    
    // Print top border
    cout << "  ";
    for (int i = 0; i < 5; i++) {
        cout << " _";
    }
    cout << endl;
    
    for (int y = 0; y < 5; y++) {
        cout << y << " ";
        for (int x = 0; x < 5; x++) {
            // Print the left wall
            cout << (maze.grid[y][x].walls[3] ? "|" : " ");
            // Print the bottom wall
            cout << (maze.grid[y][x].walls[2] ? "_" : " ");
        }
        cout << "|" << endl;
    }
}

int main() {
    cout << "Generating maze and checking starting position..." << endl;
    
    for (int test = 0; test < 5; test++) {
        cout << "\n" << string(50, '=') << endl;
        cout << "TEST " << (test + 1) << endl;
        cout << string(50, '=') << endl;
        
        Maze maze(mazeWidth, mazeHeight);
        maze.generateMaze();
        
        debugStartingPosition(maze);
        printSmallMazeSection(maze);
    }
    
    return 0;
}
