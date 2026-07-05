// game.h
#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdlib>
#include "constants.h"

using namespace sf;
using namespace std;

// Forward declaration needed
void initializeMaze(int maze[GRID_HEIGHT][GRID_WIDTH]);

// Initialize Pac-Man at a known safe corridor position
void initPacman(float& x, float& y, float& dirX, float& dirY, float& nextDirX, float& nextDirY) {
    // Start at row 1, column 1 (top-left corridor - definitely safe) - centered on tile
    //45th pixel
    x = 1.0f * TILE_SIZE + TILE_SIZE / 2.0f;
    y = 1.0f * TILE_SIZE + TILE_SIZE / 2.0f;
    dirX = 0;
    dirY = 0;
    nextDirX = 0;
    nextDirY = 0;
}

// Initialize Ghosts
void initGhosts(float x[MAX_GHOSTS], float y[MAX_GHOSTS],
    float dirX[MAX_GHOSTS], float dirY[MAX_GHOSTS],
    bool active[MAX_GHOSTS], float releaseTimers[MAX_GHOSTS]) 
{
    // All ghosts start in the ghost house - centered on tiles
    // for position we want, we need to give exact x,y coordinate i.e exact pixelno
    //row 13 has ghost centre
    //means tile 13 starts at 390th pixel(topleft) and ends at 420th pixel, so ghost x cordinate shud be at 405th pixel
    x[0] = 13 * TILE_SIZE + TILE_SIZE / 2.0f;
    y[0] = 13 * TILE_SIZE + TILE_SIZE / 2.0f;

    x[1] = 14 * TILE_SIZE + TILE_SIZE / 2.0f;
    y[1] = 13 * TILE_SIZE + TILE_SIZE / 2.0f;

    x[2] = 13 * TILE_SIZE + TILE_SIZE / 2.0f;
    y[2] = 14 * TILE_SIZE + TILE_SIZE / 2.0f;

    x[3] = 14 * TILE_SIZE + TILE_SIZE / 2.0f;
    y[3] = 14 * TILE_SIZE + TILE_SIZE / 2.0f;

    // Initial directions - all start moving up to exit the house
    for (int i = 0; i < MAX_GHOSTS; i++)
     {  
        // we can only move one tile at a time, so thats why we can only have 0,1,-1 as options
        // here initially we just want the ghost to move up
        dirX[i] = 0;
        dirY[i] = -1; // Moving up
        active[i] = false; // Setting alls ghosts start as inactive coz we dont want them to move immediately
        releaseTimers[i] = i * GHOST_RELEASE_DELAY; // Staggered release
    }
    //after releasetimer calculated , we change the active status acordingly
    
    // First ghost is active immediately
    active[0] = true;

   
}

// Check if a grid position is valid (not a wall)

bool isValidGridPosition(int gridX, int gridY, int maze[GRID_HEIGHT][GRID_WIDTH]) {
    if (gridX < 0 || gridX >= GRID_WIDTH || gridY < 0 || gridY >= GRID_HEIGHT) {
        return false;
        // wall if out of grid
    }
    //means not wall
    return maze[gridY][gridX] != 0;
}
// Check if a circular entity can be at position (x, y) with given radius
// Check if a position is valid using a bounding box (simpler and more effective)
// Check if a position is valid using a bounding box (simpler and more effective)
// Check if Pac-Man can move to a position by checking distance from wall centers
// Simplest collision - just check if the tile Pac-Man is on is valid
// Grid-locked movement - Pac-Man moves along pellet centerlines
// Simple grid-locked movement - Pac-Man always stays centered on grid lines
// Simple grid-locked movement - Pac-Man always stays centered on grid lines

//for any movement
void updatePacman(float& x, float& y, float& dirX, float& dirY, float nextDirX, float nextDirY,
    int maze[GRID_HEIGHT][GRID_WIDTH], float speed, float dt) 
{



    // Get current grid position (where Pac-Man currently is) from pixel position
    //dividing to convert from pixel cordinates to grid cordinates
    int gridX = static_cast<int>(x / TILE_SIZE);
    int gridY = static_cast<int>(y / TILE_SIZE);

    
    // Clamp to valid grid
    if (gridX < 0) gridX = 0;
    if (gridX >= GRID_WIDTH) gridX = GRID_WIDTH - 1;
    if (gridY < 0) gridY = 0;
    if (gridY >= GRID_HEIGHT) gridY = GRID_HEIGHT - 1;

    // Calculate tile center
    //becoz pacman always moves from centre of one tile to centre of other to prevent diagonal moving
    float tileCenterX = gridX * TILE_SIZE + TILE_SIZE / 2.0f;
    float tileCenterY = gridY * TILE_SIZE + TILE_SIZE / 2.0f;

    // Check if we're aligned with grid (at an intersection/tile center)
    float distX = fabs(x - tileCenterX);
    float distY = fabs(y - tileCenterY);
    // we doing check to see if pacman allowed to change direction
    //pacman cannot go up down right left change direction if it aint near tile centre

    //it is considered at centre if within 3 pixel distance range
    bool atCenter = (distX < 3.0f && distY < 3.0f);


    // Moving and Try to change direction when at center/intersection BY CHECKING THE RESULTING POSSIBLE CORDINATES
    // 
    //so this scenario A plays out: if pacman at/near centre AND atleast ONe nextdire x/y cordinate changing
    //and if nextdirection coordindates r actuaaly different from the cuurent ones

    if (atCenter && (nextDirX != 0 || nextDirY != 0) && (nextDirX != dirX || nextDirY != dirY)) 
    {
        //calculating new x,y coordinates for pacman new proposed position
        // 
        //nextdir has either 0,1,-1

        
        int testGridX = gridX + static_cast<int>(nextDirX);
        int testGridY = gridY + static_cast<int>(nextDirY);

        // Handle wraparound for direction testing

        // Wanna bring pacman from opposite side if it gets out of grid
        if (testGridX < 0) testGridX = GRID_WIDTH - 1;
        if (testGridX >= GRID_WIDTH) testGridX = 0;

        // Check bounds (only Y axis check no wrap around, X wraps around)
        if (testGridY >= 0 && testGridY < GRID_HEIGHT) 
        
        {
            // Check if requested direction is valid (not a wall)
            if (maze[testGridY][testGridX] != 0) 
            {
                // Accept new direction
                dirX = nextDirX;
                dirY = nextDirY;
                // MOves perfectly to centre pacman position for smooth
                x = tileCenterX;
                y = tileCenterY;
            }
        }
    }

    // ScenarioB: If not moving originally, try to start moving in requested direction
    // made this other secenario becozscenario A wouldnt have handled the case if both dirx and diry changing due to new nextdirx,nextdiry

    if (dirX == 0 && dirY == 0 && (nextDirX != 0 || nextDirY != 0))
    {
        int testGridX = gridX + static_cast<int>(nextDirX);
        int testGridY = gridY + static_cast<int>(nextDirY);

        // Handle wraparound for starting movement
        if (testGridX < 0) testGridX = GRID_WIDTH - 1;
        if (testGridX >= GRID_WIDTH) testGridX = 0;

        if (testGridY >= 0 && testGridY < GRID_HEIGHT) {
            if (maze[testGridY][testGridX] != 0) {
                dirX = nextDirX;
                dirY = nextDirY;
                x = tileCenterX;
                y = tileCenterY;
            }
        }
    }

    // This part responsible for actually moving in whatever direction selected in upper portion
    //WE FINDING PROJECTED MOVEMENT DIRECTION QUEUING?
    //means we checking if not stationery, only then will make it move
    if (dirX != 0 || dirY != 0) 
    {
        //moveamount will tell how many pixels to move 
        float moveAmount = speed * dt;

        // Calculate next position in pixels
       
        float nextX = x + dirX * moveAmount;
        float nextY = y + dirY * moveAmount;

        // Handle horizontal wraparound FIRST (before checking tiles)
        if (nextX < 0)
        {
            //we have to do this in pixels wrappig around coz otherwise frames wouldnot be exact not smooth 
            // Going off left edge so now wrap to right
            //if we move (-3) pixels accidently out of leftmost boundary, we will come back at (560-3)=557 i.e at 3 pixels from rightboundary
            
            x = (GRID_WIDTH * TILE_SIZE) + nextX;
            y = gridY * TILE_SIZE + TILE_SIZE / 2.0f;  // Lock Y position means height/lane remains same
            return;
        }
        if (nextX >= GRID_WIDTH * TILE_SIZE) {
            // Going off right edge - wrap to left
            x = nextX - (GRID_WIDTH * TILE_SIZE);
            y = gridY * TILE_SIZE + TILE_SIZE / 2.0f;  // Lock Y position
            return;
        }

        // Calculate which tile we'll be in after moving
        int nextGridX = static_cast<int>(nextX / TILE_SIZE);
        int nextGridY = static_cast<int>(nextY / TILE_SIZE);

        // Check vertical bounds (no wraparound for vertical)
        if (nextGridY < 0 || nextGridY >= GRID_HEIGHT)
        {
            // Out of bounds vertically - stop at current center
            x = tileCenterX;
            y = tileCenterY;
            dirX = 0;
            dirY = 0;
            return;
        }

        // Check if next tile is walkable (not a wall)
        if (maze[nextGridY][nextGridX] != 0) {
            // Move freely
            x = nextX;
            y = nextY;

            //at one time pacman can move either right/left OR north/south


            // Lock to perpendicular axis (stay on track)
            if (dirX != 0)
            {
                // Moving horizontally - lock Y to current row
                y = gridY * TILE_SIZE + TILE_SIZE / 2.0f;
            }
            if (dirY != 0) {
                // Moving vertically - lock X to current column
                x = gridX * TILE_SIZE + TILE_SIZE / 2.0f;
            }
        }
        else {
            // Hit a wall - snap to center and stop
            x = tileCenterX;
            y = tileCenterY;
            dirX = 0;
            dirY = 0;
        }
    }
}

// Eat dots and pellets
void eatDots(float pacmanX, float pacmanY, int maze[GRID_HEIGHT][GRID_WIDTH], int& score) {
    int gridX = static_cast<int>(pacmanX / TILE_SIZE);
    int gridY = static_cast<int>(pacmanY / TILE_SIZE);

    if (gridX >= 0 && gridX < GRID_WIDTH && gridY >= 0 && gridY < GRID_HEIGHT) {
        if (maze[gridY][gridX] == 1) {
            maze[gridY][gridX] = 3;
            score += 10;
        }
        else if (maze[gridY][gridX] == 2) {
            maze[gridY][gridX] = 3;
            score += 50;
        }
    }
}

// Check collision between two ghosts
bool checkGhostCollision(float x1, float y1, float x2, float y2) {
    float dist = sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
    return dist < TILE_SIZE * 0.9f;
}

// Get possible directions for ghost (excluding backwards)
void getPossibleDirections(float x, float y, float currentDirX, float currentDirY,
    int maze[GRID_HEIGHT][GRID_WIDTH], float possibleDirs[][2], int& count) {
    count = 0;

    // Four possible directions
    float directions[4][2] = {
        {1, 0},   // Right
        {-1, 0},  // Left
        {0, -1},  // Up
        {0, 1}    // Down
    };

    for (int i = 0; i < 4; i++) {
        float testDirX = directions[i][0];
        float testDirY = directions[i][1];

        // Don't go backwards (opposite direction)
        if (testDirX == -currentDirX && testDirY == -currentDirY) {
            continue;
        }

        // Check if this direction is valid
        float testX = x + testDirX * TILE_SIZE;
        float testY = y + testDirY * TILE_SIZE;
        int gridX = static_cast<int>(testX / TILE_SIZE);
        int gridY = static_cast<int>(testY / TILE_SIZE);

        if (isValidGridPosition(gridX, gridY, maze)) {
            possibleDirs[count][0] = testDirX;
            possibleDirs[count][1] = testDirY;
            count++;
        }
    }
}

// Update ghost AI - always moving, ghosts can overlap each other
void updateGhost(float& x, float& y, float& dirX, float& dirY,
    int maze[GRID_HEIGHT][GRID_WIDTH], float speed, float dt,
    bool& active, float& releaseTimer, float gameTime,
    float allGhostX[MAX_GHOSTS], float allGhostY[MAX_GHOSTS], int ghostIndex) {

    // Handle ghost release
    if (!active) {
        if (gameTime >= releaseTimer) {
            active = true;
        }
        else {
            return; // Ghost hasn't been released yet
        }
    }

    // ALWAYS MOVE - calculate new position
    float moveAmount = speed * dt;
    float newX = x + dirX * moveAmount;
    float newY = y + dirY * moveAmount;
    int newGridX = static_cast<int>(newX / TILE_SIZE);
    int newGridY = static_cast<int>(newY / TILE_SIZE);

    // Check if we can move to new position (only check walls, NOT other ghosts)
    bool canMove = isValidGridPosition(newGridX, newGridY, maze);

    if (canMove) {
        // Move freely - ghosts can overlap each other!
        x = newX;
        y = newY;
    }
    else {
        // Hit wall - change direction
        // Snap to grid center
        int currentGridX = static_cast<int>(x / TILE_SIZE);
        int currentGridY = static_cast<int>(y / TILE_SIZE);
        x = currentGridX * TILE_SIZE + TILE_SIZE / 2.0f;
        y = currentGridY * TILE_SIZE + TILE_SIZE / 2.0f;

        // Get possible directions (excluding backwards)
        float possibleDirs[4][2];
        int possibleCount = 0;
        getPossibleDirections(x, y, dirX, dirY, maze, possibleDirs, possibleCount);

        if (possibleCount > 0) {
            // Choose random valid direction
            int choice = rand() % possibleCount;
            dirX = possibleDirs[choice][0];
            dirY = possibleDirs[choice][1];
        }
        else {
            // No choice - go backwards
            dirX = -dirX;
            dirY = -dirY;
        }

        // Move immediately in new direction
        newX = x + dirX * moveAmount;
        newY = y + dirY * moveAmount;
        newGridX = static_cast<int>(newX / TILE_SIZE);
        newGridY = static_cast<int>(newY / TILE_SIZE);

        if (isValidGridPosition(newGridX, newGridY, maze)) {
            x = newX;
            y = newY;
        }
    }
}

// Check collision between Pac-Man and ghosts
bool checkCollision(float pacmanX, float pacmanY, float ghostX, float ghostY) {
    float dist = sqrt(pow(pacmanX - ghostX, 2) + pow(pacmanY - ghostY, 2));
    return dist < TILE_SIZE * 0.8f;
}

// Handle collision with ghost
void handleGhostCollision(float& pacmanX, float& pacmanY, float& pacmanDirX, float& pacmanDirY,
    float& nextDirX, float& nextDirY, int& lives, bool& gameOver,
    float ghostX[MAX_GHOSTS], float ghostY[MAX_GHOSTS],
    bool ghostActive[MAX_GHOSTS], float ghostReleaseTimers[MAX_GHOSTS],
    float ghostDirX[MAX_GHOSTS], float ghostDirY[MAX_GHOSTS]) {
    lives--;
    if (lives <= 0) {
        gameOver = true;
    }
    else {
        // Reset Pac-Man position to safe starting position (top-left corridor) - centered
        pacmanX = 1.0f * TILE_SIZE + TILE_SIZE / 2.0f;
        pacmanY = 1.0f * TILE_SIZE + TILE_SIZE / 2.0f;
        pacmanDirX = 0;
        pacmanDirY = 0;
        nextDirX = 0;
        nextDirY = 0;

        // Reset ghost positions and states - centered on tiles
        ghostX[0] = 13 * TILE_SIZE + TILE_SIZE / 2.0f;
        ghostY[0] = 13 * TILE_SIZE + TILE_SIZE / 2.0f;
        ghostX[1] = 14 * TILE_SIZE + TILE_SIZE / 2.0f;
        ghostY[1] = 13 * TILE_SIZE + TILE_SIZE / 2.0f;
        ghostX[2] = 13 * TILE_SIZE + TILE_SIZE / 2.0f;
        ghostY[2] = 14 * TILE_SIZE + TILE_SIZE / 2.0f;
        ghostX[3] = 14 * TILE_SIZE + TILE_SIZE / 2.0f;
        ghostY[3] = 14 * TILE_SIZE + TILE_SIZE / 2.0f;

        // Reset ghost activity and timers
        for (int i = 0; i < MAX_GHOSTS; i++) {
            ghostActive[i] = (i == 0); // Only first ghost active
            ghostReleaseTimers[i] = i * GHOST_RELEASE_DELAY;
            ghostDirX[i] = 0;
            ghostDirY[i] = -1; // All start moving up
        }
    }
}

// Animate Pac-Man mouth
void animateMouth(float& angle, bool& opening, float dt) {
    if (opening) {
        angle += 200.f * dt;
        if (angle > 45.f) opening = false;
    }
    else {
        angle -= 200.f * dt;
        if (angle < 0.f) opening = true;
    }
}

// Get rotation angle based on direction
float getRotation(float dirX, float dirY) {
    if (dirX > 0) return 0;
    else if (dirX < 0) return 180;
    else if (dirY < 0) return 270;
    else if (dirY > 0) return 90;
    return 0;
}

// Reset game state
void resetGame(int maze[GRID_HEIGHT][GRID_WIDTH], float& pacmanX, float& pacmanY,
    float& pacmanDirX, float& pacmanDirY, float& nextDirX, float& nextDirY,
    int& score, int& lives, bool& gameOver,
    float ghostX[MAX_GHOSTS], float ghostY[MAX_GHOSTS],
    float ghostDirX[MAX_GHOSTS], float ghostDirY[MAX_GHOSTS],
     bool ghostActive[MAX_GHOSTS],
    float ghostReleaseTimers[MAX_GHOSTS], float& gameTime, int difficulty) {
    initPacman(pacmanX, pacmanY, pacmanDirX, pacmanDirY, nextDirX, nextDirY);
    initGhosts(ghostX, ghostY, ghostDirX, ghostDirY,  ghostActive, ghostReleaseTimers);
    score = 0;
    lives = DIFFICULTY_LIVES[difficulty];  // NEW LINE
    gameOver = false;
    gameTime = 0.0f;

    // Reset maze - reinitialize from scratch
    int tempMaze[GRID_HEIGHT][GRID_WIDTH];
    initializeMaze(tempMaze);
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            maze[y][x] = tempMaze[y][x];
        }
    }
}

#endif