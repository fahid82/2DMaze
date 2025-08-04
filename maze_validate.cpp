#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <queue>
using namespace std;

// Each cell has a visited flag and four walls: 0 = Top, 1 = Right, 2 = Bottom, 3 = Left.
const int mazeWidth  = 5;   // Small maze for easy validation
const int mazeHeight = 5;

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

// Print detailed wall information for debugging
void printDetailedMaze(const Maze& maze) {
    cout << "Detailed Maze Structure:" << endl;
    for (int y = 0; y < maze.height; y++) {
        for (int x = 0; x < maze.width; x++) {
            cout << "Cell (" << x << "," << y << "): ";
            cout << "T:" << (maze.grid[y][x].walls[0] ? "1" : "0") << " ";
            cout << "R:" << (maze.grid[y][x].walls[1] ? "1" : "0") << " ";
            cout << "B:" << (maze.grid[y][x].walls[2] ? "1" : "0") << " ";
            cout << "L:" << (maze.grid[y][x].walls[3] ? "1" : "0") << endl;
        }
    }
}

// Print the maze as ASCII
void printMaze(const Maze& maze) {
    cout << "\nGenerated Maze:" << endl;
    // Print top border
    for (int i = 0; i < maze.width; i++) {
        cout << " _";
    }
    cout << endl;

    for (int y = 0; y < maze.height; y++) {
        for (int x = 0; x < maze.width; x++) {
            // Print the left wall
            cout << (maze.grid[y][x].walls[3] ? "|" : " ");
            // Print the bottom wall
            cout << (maze.grid[y][x].walls[2] ? "_" : " ");
        }
        cout << "|" << endl;  // Right border
    }
}

// Solve maze using BFS
vector<pair<int, int>> solveMaze(const Maze& maze) {
    int startX = 0, startY = 0;
    int goalX = maze.width - 1, goalY = maze.height - 1;
    
    vector<vector<bool>> visited(maze.height, vector<bool>(maze.width, false));
    vector<vector<pair<int, int>>> parent(maze.height, vector<pair<int, int>>(maze.width, {-1, -1}));
    
    queue<pair<int, int>> q;
    q.push({startX, startY});
    visited[startY][startX] = true;
    
    bool found = false;
    while (!q.empty() && !found) {
        auto [x, y] = q.front();
        q.pop();
        
        if (x == goalX && y == goalY) {
            found = true;
            break;
        }
        
        // Check accessible neighbors based on missing walls
        // Up:
        if (!maze.grid[y][x].walls[0] && y - 1 >= 0 && !visited[y - 1][x]) {
            visited[y - 1][x] = true;
            parent[y - 1][x] = {x, y};
            q.push({x, y - 1});
        }
        // Right:
        if (!maze.grid[y][x].walls[1] && x + 1 < maze.width && !visited[y][x + 1]) {
            visited[y][x + 1] = true;
            parent[y][x + 1] = {x, y};
            q.push({x + 1, y});
        }
        // Down:
        if (!maze.grid[y][x].walls[2] && y + 1 < maze.height && !visited[y + 1][x]) {
            visited[y + 1][x] = true;
            parent[y + 1][x] = {x, y};
            q.push({x, y + 1});
        }
        // Left:
        if (!maze.grid[y][x].walls[3] && x - 1 >= 0 && !visited[y][x - 1]) {
            visited[y][x - 1] = true;
            parent[y][x - 1] = {x, y};
            q.push({x - 1, y});
        }
    }
    
    vector<pair<int, int>> path;
    if (found) {
        int curX = goalX;
        int curY = goalY;
        path.push_back({curX, curY});
        while (!(curX == startX && curY == startY)) {
            auto par = parent[curY][curX];
            curX = par.first;
            curY = par.second;
            path.push_back({curX, curY});
        }
        reverse(path.begin(), path.end());
    }
    return path;
}

// Validate each step in the solution path
bool validatePath(const Maze& maze, const vector<pair<int, int>>& path) {
    cout << "\nValidating solution path:" << endl;
    for (size_t i = 0; i < path.size() - 1; i++) {
        int x1 = path[i].first, y1 = path[i].second;
        int x2 = path[i+1].first, y2 = path[i+1].second;
        
        cout << "Step " << i << ": (" << x1 << "," << y1 << ") -> (" << x2 << "," << y2 << ") ";
        
        // Check if the move is valid (adjacent cells)
        int dx = x2 - x1;
        int dy = y2 - y1;
        
        if (abs(dx) + abs(dy) != 1) {
            cout << "INVALID: Not adjacent cells!" << endl;
            return false;
        }
        
        // Check if the wall allows this movement
        bool canMove = false;
        if (dx == 1) { // Moving right
            canMove = !maze.grid[y1][x1].walls[1];
            cout << "(RIGHT) ";
        } else if (dx == -1) { // Moving left
            canMove = !maze.grid[y1][x1].walls[3];
            cout << "(LEFT) ";
        } else if (dy == 1) { // Moving down
            canMove = !maze.grid[y1][x1].walls[2];
            cout << "(DOWN) ";
        } else if (dy == -1) { // Moving up
            canMove = !maze.grid[y1][x1].walls[0];
            cout << "(UP) ";
        }
        
        if (canMove) {
            cout << "VALID" << endl;
        } else {
            cout << "INVALID: Wall blocks this move!" << endl;
            return false;
        }
    }
    return true;
}

// Print maze with solution path overlaid
void printMazeWithPath(const Maze& maze, const vector<pair<int, int>>& path) {
    cout << "\nMaze with Solution Path (marked with '*'):" << endl;
    
    // Create a grid to mark path cells
    vector<vector<bool>> pathCells(maze.height, vector<bool>(maze.width, false));
    for (const auto& p : path) {
        pathCells[p.second][p.first] = true;
    }
    
    // Print top border
    for (int i = 0; i < maze.width; i++) {
        cout << " _";
    }
    cout << endl;

    for (int y = 0; y < maze.height; y++) {
        for (int x = 0; x < maze.width; x++) {
            // Print the left wall
            cout << (maze.grid[y][x].walls[3] ? "|" : " ");
            // Print the bottom wall and path marker
            if (maze.grid[y][x].walls[2]) {
                // There's a bottom wall - show it regardless of path
                cout << "_";
            } else if (pathCells[y][x]) {
                // No bottom wall and cell is in path - show path marker
                cout << "*";
            } else {
                // No bottom wall and not in path - show space
                cout << " ";
            }
        }
        cout << "|" << endl;  // Right border
    }
}

int main() {
    Maze maze(mazeWidth, mazeHeight);
    maze.generateMaze();
    
    printDetailedMaze(maze);
    printMaze(maze);
    
    vector<pair<int, int>> path = solveMaze(maze);
    
    if (path.empty()) {
        cout << "\nNo path found!" << endl;
        return 1;
    } else {
        cout << "\nSolution path found with " << path.size() << " steps:" << endl;
        for (size_t i = 0; i < path.size(); i++) {
            cout << "(" << path[i].first << "," << path[i].second << ")";
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
        
        bool isValid = validatePath(maze, path);
        if (isValid) {
            cout << "\nPATH VALIDATION: SUCCESS - All moves are valid!" << endl;
        } else {
            cout << "\nPATH VALIDATION: FAILED - Invalid moves detected!" << endl;
        }
        
        printMazeWithPath(maze, path);
    }
    
    return 0;
}
