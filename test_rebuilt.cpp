#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;

// Same logic as the rebuilt OpenGL version
const int MAZE_WIDTH = 5;
const int MAZE_HEIGHT = 5;

enum Direction { TOP = 0, RIGHT = 1, BOTTOM = 2, LEFT = 3 };

struct Cell {
    bool walls[4] = {true, true, true, true};
    bool visited = false;
};

class Maze {
public:
    int width, height;
    vector<vector<Cell>> grid;
    
    Maze(int w, int h) : width(w), height(h) {
        grid.resize(height, vector<Cell>(width));
    }
    
    void generate() {
        // Reset all cells
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                grid[y][x].walls[TOP] = true;
                grid[y][x].walls[RIGHT] = true;
                grid[y][x].walls[BOTTOM] = true;
                grid[y][x].walls[LEFT] = true;
                grid[y][x].visited = false;
            }
        }
        
        recursiveBacktracker(0, 0);
    }
    
    bool canMove(int x, int y, Direction dir) const {
        if (x < 0 || x >= width || y < 0 || y >= height) return false;
        return !grid[y][x].walls[dir];
    }
    
private:
    void recursiveBacktracker(int x, int y) {
        grid[y][x].visited = true;
        
        vector<Direction> directions = {TOP, RIGHT, BOTTOM, LEFT};
        random_device rd;
        mt19937 g(rd());
        shuffle(directions.begin(), directions.end(), g);
        
        for (Direction dir : directions) {
            int nx = x, ny = y;
            
            switch (dir) {
                case TOP:    ny = y - 1; break;
                case RIGHT:  nx = x + 1; break;
                case BOTTOM: ny = y + 1; break;
                case LEFT:   nx = x - 1; break;
            }
            
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && !grid[ny][nx].visited) {
                grid[y][x].walls[dir] = false;
                Direction oppositeDir = static_cast<Direction>((dir + 2) % 4);
                grid[ny][nx].walls[oppositeDir] = false;
                recursiveBacktracker(nx, ny);
            }
        }
    }
};

void printMaze(const Maze& maze) {
    cout << "Generated Maze:" << endl;
    // Print top border
    for (int i = 0; i < maze.width; i++) {
        cout << " _";
    }
    cout << endl;

    for (int y = 0; y < maze.height; y++) {
        for (int x = 0; x < maze.width; x++) {
            cout << (maze.grid[y][x].walls[LEFT] ? "|" : " ");
            cout << (maze.grid[y][x].walls[BOTTOM] ? "_" : " ");
        }
        cout << "|" << endl;
    }
}

void testPlayerMovement(const Maze& maze) {
    cout << "\nTesting player movement from (0,0):" << endl;
    int playerX = 0, playerY = 0;
    
    cout << "Starting position: (" << playerX << "," << playerY << ")" << endl;
    cout << "Available moves:" << endl;
    
    if (maze.canMove(playerX, playerY, TOP)) {
        cout << "  ↑ UP: Can move to (" << playerX << "," << (playerY-1) << ")" << endl;
    } else {
        cout << "  ↑ UP: BLOCKED by wall" << endl;
    }
    
    if (maze.canMove(playerX, playerY, RIGHT)) {
        cout << "  → RIGHT: Can move to (" << (playerX+1) << "," << playerY << ")" << endl;
    } else {
        cout << "  → RIGHT: BLOCKED by wall" << endl;
    }
    
    if (maze.canMove(playerX, playerY, BOTTOM)) {
        cout << "  ↓ DOWN: Can move to (" << playerX << "," << (playerY+1) << ")" << endl;
    } else {
        cout << "  ↓ DOWN: BLOCKED by wall" << endl;
    }
    
    if (maze.canMove(playerX, playerY, LEFT)) {
        cout << "  ← LEFT: Can move to (" << (playerX-1) << "," << playerY << ")" << endl;
    } else {
        cout << "  ← LEFT: BLOCKED by wall" << endl;
    }
    
    // Count available moves
    int availableMoves = 0;
    if (maze.canMove(playerX, playerY, TOP)) availableMoves++;
    if (maze.canMove(playerX, playerY, RIGHT)) availableMoves++;
    if (maze.canMove(playerX, playerY, BOTTOM)) availableMoves++;
    if (maze.canMove(playerX, playerY, LEFT)) availableMoves++;
    
    cout << "Total available moves: " << availableMoves << endl;
    
    if (availableMoves == 0) {
        cout << "❌ ERROR: Player is trapped at starting position!" << endl;
    } else {
        cout << "✅ Player can move in " << availableMoves << " direction(s)" << endl;
    }
}

int main() {
    cout << "Testing rebuilt maze logic..." << endl;
    
    for (int test = 1; test <= 3; test++) {
        cout << "\n" << string(40, '=') << endl;
        cout << "TEST " << test << endl;
        cout << string(40, '=') << endl;
        
        Maze maze(MAZE_WIDTH, MAZE_HEIGHT);
        maze.generate();
        
        printMaze(maze);
        testPlayerMovement(maze);
    }
    
    return 0;
}
