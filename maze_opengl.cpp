#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <queue>

#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>

using namespace std;

// Maze configuration
const int MAZE_WIDTH = 20;
const int MAZE_HEIGHT = 20;
const int CELL_SIZE = 20;

// Window size
const int WINDOW_WIDTH = MAZE_WIDTH * CELL_SIZE;
const int WINDOW_HEIGHT = MAZE_HEIGHT * CELL_SIZE;

// Wall directions: 0=Top, 1=Right, 2=Bottom, 3=Left
enum Direction { TOP = 0, RIGHT = 1, BOTTOM = 2, LEFT = 3 };

struct Cell {
    bool walls[4] = {true, true, true, true}; // All walls start closed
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
        
        // Generate maze using recursive backtracking
        recursiveBacktracker(0, 0);
    }
    
    bool canMove(int x, int y, Direction dir) const {
        if (x < 0 || x >= width || y < 0 || y >= height) return false;
        return !grid[y][x].walls[dir];
    }
    
private:
    void recursiveBacktracker(int x, int y) {
        grid[y][x].visited = true;
        
        // Create array of directions and shuffle them
        vector<Direction> directions = {TOP, RIGHT, BOTTOM, LEFT};
        random_device rd;
        mt19937 g(rd());
        shuffle(directions.begin(), directions.end(), g);
        
        // Try each direction
        for (Direction dir : directions) {
            int nx = x, ny = y;
            
            // Calculate neighbor coordinates
            switch (dir) {
                case TOP:    ny = y - 1; break;
                case RIGHT:  nx = x + 1; break;
                case BOTTOM: ny = y + 1; break;
                case LEFT:   nx = x - 1; break;
            }
            
            // Check if neighbor is valid and unvisited
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && !grid[ny][nx].visited) {
                // Remove wall between current cell and neighbor
                grid[y][x].walls[dir] = false;
                
                // Remove opposite wall in neighbor
                Direction oppositeDir = static_cast<Direction>((dir + 2) % 4);
                grid[ny][nx].walls[oppositeDir] = false;
                
                // Recursively visit neighbor
                recursiveBacktracker(nx, ny);
            }
        }
    }
};

// Global variables
Maze* maze = nullptr;
int playerX = 0;
int playerY = 0;
bool showSolution = false;
vector<pair<int, int>> solutionPath;

// Function to solve maze using BFS
void solveMaze() {
    solutionPath.clear();
    
    vector<vector<bool>> visited(MAZE_HEIGHT, vector<bool>(MAZE_WIDTH, false));
    vector<vector<pair<int, int>>> parent(MAZE_HEIGHT, vector<pair<int, int>>(MAZE_WIDTH, {-1, -1}));
    
    queue<pair<int, int>> q;
    q.push({0, 0});
    visited[0][0] = true;
    
    int goalX = MAZE_WIDTH - 1;
    int goalY = MAZE_HEIGHT - 1;
    
    bool found = false;
    while (!q.empty() && !found) {
        pair<int, int> current = q.front();
        q.pop();
        
        int x = current.first;
        int y = current.second;
        
        if (x == goalX && y == goalY) {
            found = true;
            break;
        }
        
        // Check all four directions
        vector<pair<Direction, pair<int, int>>> moves = {
            {TOP,    {x, y - 1}},
            {RIGHT,  {x + 1, y}},
            {BOTTOM, {x, y + 1}},
            {LEFT,   {x - 1, y}}
        };
        
        for (auto& move : moves) {
            Direction dir = move.first;
            int nx = move.second.first;
            int ny = move.second.second;
            
            // Check if we can move in this direction and haven't visited the neighbor
            if (maze->canMove(x, y, dir) && 
                nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT && 
                !visited[ny][nx]) {
                
                visited[ny][nx] = true;
                parent[ny][nx] = {x, y};
                q.push({nx, ny});
            }
        }
    }
    
    // Reconstruct path if found
    if (found) {
        int curX = goalX, curY = goalY;
        while (curX != -1 && curY != -1) {
            solutionPath.push_back({curX, curY});
            pair<int, int> p = parent[curY][curX];
            curX = p.first;
            curY = p.second;
        }
        reverse(solutionPath.begin(), solutionPath.end());
    }
}

// OpenGL display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Draw maze walls
    glColor3f(1.0f, 1.0f, 1.0f); // White walls
    glLineWidth(2.0f);
    
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            int screenX = x * CELL_SIZE;
            int screenY = (MAZE_HEIGHT - 1 - y) * CELL_SIZE; // Flip Y coordinate
            
            glBegin(GL_LINES);
            
            // Top wall
            if (maze->grid[y][x].walls[TOP]) {
                glVertex2i(screenX, screenY + CELL_SIZE);
                glVertex2i(screenX + CELL_SIZE, screenY + CELL_SIZE);
            }
            
            // Right wall
            if (maze->grid[y][x].walls[RIGHT]) {
                glVertex2i(screenX + CELL_SIZE, screenY + CELL_SIZE);
                glVertex2i(screenX + CELL_SIZE, screenY);
            }
            
            // Bottom wall
            if (maze->grid[y][x].walls[BOTTOM]) {
                glVertex2i(screenX + CELL_SIZE, screenY);
                glVertex2i(screenX, screenY);
            }
            
            // Left wall
            if (maze->grid[y][x].walls[LEFT]) {
                glVertex2i(screenX, screenY);
                glVertex2i(screenX, screenY + CELL_SIZE);
            }
            
            glEnd();
        }
    }
    
    // Draw solution path if enabled
    if (showSolution && !solutionPath.empty()) {
        glColor3f(0.0f, 1.0f, 0.0f); // Green solution path
        glLineWidth(3.0f);
        glBegin(GL_LINE_STRIP);
        
        for (const auto& point : solutionPath) {
            int screenX = point.first * CELL_SIZE + CELL_SIZE / 2;
            int screenY = (MAZE_HEIGHT - 1 - point.second) * CELL_SIZE + CELL_SIZE / 2;
            glVertex2i(screenX, screenY);
        }
        
        glEnd();
    }
    
    // Draw player
    glColor3f(1.0f, 0.0f, 0.0f); // Red player
    int playerScreenX = playerX * CELL_SIZE;
    int playerScreenY = (MAZE_HEIGHT - 1 - playerY) * CELL_SIZE;
    
    glBegin(GL_QUADS);
    glVertex2i(playerScreenX + 3, playerScreenY + 3);
    glVertex2i(playerScreenX + CELL_SIZE - 3, playerScreenY + 3);
    glVertex2i(playerScreenX + CELL_SIZE - 3, playerScreenY + CELL_SIZE - 3);
    glVertex2i(playerScreenX + 3, playerScreenY + CELL_SIZE - 3);
    glEnd();
    
    // Draw goal
    glColor3f(0.0f, 0.0f, 1.0f); // Blue goal
    int goalScreenX = (MAZE_WIDTH - 1) * CELL_SIZE;
    int goalScreenY = (MAZE_HEIGHT - 1 - (MAZE_HEIGHT - 1)) * CELL_SIZE; // Bottom-right in grid = top-right on screen
    
    glBegin(GL_QUADS);
    glVertex2i(goalScreenX + 5, goalScreenY + 5);
    glVertex2i(goalScreenX + CELL_SIZE - 5, goalScreenY + 5);
    glVertex2i(goalScreenX + CELL_SIZE - 5, goalScreenY + CELL_SIZE - 5);
    glVertex2i(goalScreenX + 5, goalScreenY + CELL_SIZE - 5);
    glEnd();
    
    glutSwapBuffers();
}

// Handle special keys (arrow keys)
void specialKeys(int key, int x, int y) {
    int newX = playerX;
    int newY = playerY;
    
    switch (key) {
        case GLUT_KEY_UP:
            if (maze->canMove(playerX, playerY, TOP)) {
                newY = playerY - 1;
            }
            break;
            
        case GLUT_KEY_DOWN:
            if (maze->canMove(playerX, playerY, BOTTOM)) {
                newY = playerY + 1;
            }
            break;
            
        case GLUT_KEY_LEFT:
            if (maze->canMove(playerX, playerY, LEFT)) {
                newX = playerX - 1;
            }
            break;
            
        case GLUT_KEY_RIGHT:
            if (maze->canMove(playerX, playerY, RIGHT)) {
                newX = playerX + 1;
            }
            break;
    }
    
    // Update player position if the move is valid
    if (newX >= 0 && newX < MAZE_WIDTH && newY >= 0 && newY < MAZE_HEIGHT) {
        playerX = newX;
        playerY = newY;
        
        // Check if player reached the goal
        if (playerX == MAZE_WIDTH - 1 && playerY == MAZE_HEIGHT - 1) {
            cout << "🎉 Congratulations! You reached the goal!" << endl;
        }
    }
    
    glutPostRedisplay();
}

// Handle regular keyboard input
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'p':
        case 'P':
            showSolution = !showSolution;
            cout << "Solution path: " << (showSolution ? "ON" : "OFF") << endl;
            break;
            
        case 'r':
        case 'R':
            playerX = 0;
            playerY = 0;
            cout << "Player reset to start position" << endl;
            break;
            
        case 'n':
        case 'N':
            cout << "Generating new maze..." << endl;
            maze->generate();
            solveMaze();
            playerX = 0;
            playerY = 0;
            cout << "New maze generated!" << endl;
            break;
            
        case 'd':
        case 'D':
            // Debug: Print current position and walls
            cout << "Player at (" << playerX << "," << playerY << ")" << endl;
            cout << "Walls: T:" << (maze->grid[playerY][playerX].walls[TOP] ? "1" : "0")
                 << " R:" << (maze->grid[playerY][playerX].walls[RIGHT] ? "1" : "0")
                 << " B:" << (maze->grid[playerY][playerX].walls[BOTTOM] ? "1" : "0")
                 << " L:" << (maze->grid[playerY][playerX].walls[LEFT] ? "1" : "0") << endl;
            break;
            
        case 27: // ESC key
            exit(0);
            break;
    }
    
    glutPostRedisplay();
}

// OpenGL initialization
void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Window reshape handler
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    cout << "🧩 2D Maze Game" << endl;
    cout << "=================" << endl;
    
    // Initialize maze
    maze = new Maze(MAZE_WIDTH, MAZE_HEIGHT);
    maze->generate();
    solveMaze();
    
    cout << "Controls:" << endl;
    cout << "  Arrow Keys - Move player (red square)" << endl;
    cout << "  P - Toggle solution path display" << endl;
    cout << "  R - Reset player to start" << endl;
    cout << "  N - Generate new maze" << endl;
    cout << "  D - Debug: Show current position info" << endl;
    cout << "  ESC - Exit" << endl;
    cout << "Goal: Reach the blue square at bottom-right!" << endl;
    cout << "=================" << endl;
    
    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("2D Maze Game - Navigate to the blue goal!");
    
    // Set up callbacks
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);
    
    // Start the main loop
    glutMainLoop();
    
    // Cleanup
    delete maze;
    return 0;
}
