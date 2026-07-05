// fileio.h
#ifndef FILEIO_H
#define FILEIO_H

#include <fstream>
#include <string>
#include "constants.h"

using namespace sf;
using namespace std;

// Save game state
void saveGame(int maze[GRID_HEIGHT][GRID_WIDTH], float pacmanX, float pacmanY,
    float pacmanDirX, float pacmanDirY, int score, int lives,
    float ghostX[MAX_GHOSTS], float ghostY[MAX_GHOSTS],
    float ghostDirX[MAX_GHOSTS], float ghostDirY[MAX_GHOSTS])
{
    ofstream file(SAVE_FILE);
    if (file.is_open()) 
    {
        // Save Pac-Man data
        file << pacmanX << " " << pacmanY << " " << pacmanDirX << " " << pacmanDirY << "\n";
        file << score << " " << lives << "\n";

        // Save ghost data
        for (int i = 0; i < MAX_GHOSTS; i++) {
            file << ghostX[i] << " " << ghostY[i] << " " << ghostDirX[i] << " " << ghostDirY[i] << "\n";
        }

        // Save maze state
        for (int y = 0; y < GRID_HEIGHT; y++) {
            for (int x = 0; x < GRID_WIDTH; x++) {
                file << maze[y][x] << " ";
            }
            file << "\n";
        }
        file.close();
    }
}

// Load game state
bool loadGame(int maze[GRID_HEIGHT][GRID_WIDTH], float& pacmanX, float& pacmanY,
    float& pacmanDirX, float& pacmanDirY, int& score, int& lives,
    float ghostX[MAX_GHOSTS], float ghostY[MAX_GHOSTS],
    float ghostDirX[MAX_GHOSTS], float ghostDirY[MAX_GHOSTS])
{
   ifstream file(SAVE_FILE);
    if (file.is_open()) 
    {
        // Load Pac-Man data
        file >> pacmanX >> pacmanY >> pacmanDirX >> pacmanDirY;
        file >> score >> lives;

        // Load ghost data
        for (int i = 0; i < MAX_GHOSTS; i++) {
            file >> ghostX[i] >> ghostY[i] >> ghostDirX[i] >> ghostDirY[i];
        }

        // Load maze state
        for (int y = 0; y < GRID_HEIGHT; y++) {
            for (int x = 0; x < GRID_WIDTH; x++) {
                file >> maze[y][x];
            }
        }
        file.close();
        return true;
    }
    return false;
}

// Save high scores
void saveHighScores(int scores[MAX_HIGH_SCORES], char names[MAX_HIGH_SCORES][MAX_NAME_LENGTH]) {
    ofstream file(HIGHSCORE_FILE);
    if (file.is_open()) {
        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
            file << scores[i] << " " << names[i] << "\n";
        }
        file.close();
    }
}
//load means file se utha kar vaiables mein
// Load high scores
void loadHighScores(int scores[MAX_HIGH_SCORES], char names[MAX_HIGH_SCORES][MAX_NAME_LENGTH]) {
    ifstream file(HIGHSCORE_FILE);
    if (file.is_open()) 
    {
        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
            file >> scores[i];
            file.ignore(); // Ignore space
            file.getline(names[i], MAX_NAME_LENGTH);
        }
        file.close();
    }
    else {
        // Initialize with defaults
        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
            scores[i] = 0;
            for (int j = 0; j < MAX_NAME_LENGTH; j++) {
                names[i][j] = '\0';
            }
            names[i][0] = 'N';
            names[i][1] = 'O';
            names[i][2] = 'N';
            names[i][3] = 'E';
            names[i][4] = '\0';
        }
    }
}

// Add new high score
bool addHighScore(int newScore, const char* playerName, int scores[MAX_HIGH_SCORES],
    char names[MAX_HIGH_SCORES][MAX_NAME_LENGTH]) {
    // Check if score qualifies
    if (newScore <= scores[MAX_HIGH_SCORES - 1]) {
        return false;
    }

    // Find insertion position nly right index find
    int position = MAX_HIGH_SCORES - 1;
    for (int i = 0; i < MAX_HIGH_SCORES; i++) {
        if (newScore > scores[i]) {
            position = i;
            break;
        }
    }

    // Shift scores down
    for (int i = MAX_HIGH_SCORES - 1; i > position; i--) {
        scores[i] = scores[i - 1];
        for (int j = 0; j < MAX_NAME_LENGTH; j++) {
            names[i][j] = names[i - 1][j];
        }
    }

    // Insert new score
    scores[position] = newScore;
    for (int i = 0; i < MAX_NAME_LENGTH; i++) {
        names[position][i] = playerName[i];
        if (playerName[i] == '\0') break;
    }

    return true;
}

// Save settings
void saveSettings(int volume, int difficulty) {
    ofstream file(SETTINGS_FILE);
    if (file.is_open()) {
        file << volume << " " << difficulty << "\n";
        file.close();
    }
}

// Load settings
void loadSettings(int& volume, int& difficulty) {
    ifstream file(SETTINGS_FILE);
    if (file.is_open()) {
        file >> volume >> difficulty;
        file.close();
    }
    else {
        volume = DEFAULT_VOLUME;
        difficulty = DEFAULT_DIFFICULTY;
    }
}

#endif