
#include <iostream>
#include <vector>
#include <set>
#include <string>

using namespace std;

// Direction constants: 0=up, 1=right, 2=down, 3=left
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;

// Function to check if a position is valid and not a wall
bool isValid(int x, int y, const vector<vector<int>>& grid) {
    return x >= 0 && x < 10 && y >= 0 && y < 10 && grid[x][y] != 0;
}

// Function to get the next direction based on right-hand rule
int getNextDirection(int x, int y, int currentDir, const vector<vector<int>>& grid) {
    // Directions in order of priority for right-hand rule: right, straight, left, turn around
    int priorities[4];
    switch (currentDir) {
        case UP:
            priorities[0] = RIGHT;    // right
            priorities[1] = UP;       // straight
            priorities[2] = LEFT;     // left
            priorities[3] = DOWN;     // turn around
            break;
        case RIGHT:
            priorities[0] = DOWN;     // right
            priorities[1] = RIGHT;    // straight
            priorities[2] = UP;       // left
            priorities[3] = LEFT;     // turn around
            break;
        case DOWN:
            priorities[0] = LEFT;     // right
            priorities[1] = DOWN;     // straight
            priorities[2] = RIGHT;    // left
            priorities[3] = UP;       // turn around
            break;
        case LEFT:
            priorities[0] = UP;       // right
            priorities[1] = LEFT;     // straight
            priorities[2] = DOWN;     // left
            priorities[3] = RIGHT;    // turn around
            break;
    }
    
    // Check each direction in priority order
    for (int i = 0; i < 4; i++) {
        int dir = priorities[i];
        int nx = x, ny = y;
        switch (dir) {
            case UP:    nx--; break;
            case RIGHT: ny++; break;
            case DOWN:  nx++; break;
            case LEFT:  ny--; break;
        }
        if (isValid(nx, ny, grid)) {
            return dir;
        }
    }
    // Should not reach here if there's a valid move
    return currentDir;
}

// Function to get next position given current position and direction
pair<int, int> getNextPosition(int x, int y, int dir) {
    switch (dir) {
        case UP:    return {x-1, y};
        case RIGHT: return {x, y+1};
        case DOWN:  return {x+1, y};
        case LEFT:  return {x, y-1};
        default:    return {x, y};
    }
}

int main() {
    // Read the 10x10 grid
    vector<vector<int>> grid(10, vector<int>(10));
    int startX = -1, startY = -1;
    
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 4) {
                startX = i;
                startY = j;
            }
        }
    }
    
    // Start position and direction
    int x = startX, y = startY;
    int dir = UP; // Start moving upward
    
    // Score starts at 0
    int score = 0;
    
    // Set to detect cycles (position + direction)
    set<tuple<int, int, int>> visited;
    
    // Mark the starting position as having a dot if it had one
    if (grid[x][y] == 2) {
        score += 2;
        grid[x][y] = 1; // Dot is eaten
    }
    
    // Simulation loop
    while (true) {
        // Check if we've been in this state before (cycle detection)
        tuple<int, int, int> state = make_tuple(x, y, dir);
        if (visited.find(state) != visited.end()) {
            cout << "Silly Pacman" << endl;
            return 0;
        }
        visited.insert(state);
        
        // Get next direction based on right-hand rule
        dir = getNextDirection(x, y, dir, grid);
        
        // Get next position
        auto nextPos = getNextPosition(x, y, dir);
        int nx = nextPos.first;
        int ny = nextPos.second;
        
        // Check if next position is valid
        if (!isValid(nx, ny, grid)) {
            // Should not happen if getNextDirection is working correctly
            break;
        }
        
        // Move to next position
        x = nx;
        y = ny;
        
        // Check what's at the new position
        if (grid[x][y] == 3) {
            // Hit a ghost
            score -= 500;
            cout << score << endl;
            return 0;
        } else if (grid[x][y] == 2) {
            // Eat a dot
            score += 2;
            grid[x][y] = 1; // Dot is now empty
        }
        // If it's 1 (empty) or 4 (start, now empty), no change to score
    }
    
    // This should not be reached under normal circumstances
    cout << score << endl;
    return 0;
}
