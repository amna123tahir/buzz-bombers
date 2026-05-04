# Buzz Bombers 🐝

A 2D arcade-style game built in C++ using the SFML library. Inspired by the classic Buzz Bombers game — spray bees before they build honeycombs, dodge the hummingbird, and survive as long as you can!

## Gameplay

- Control a spray can that moves left and right
- Shoot bullets upward to eliminate bees
- Bees move across the screen and drop honeycombs when they reach the bottom
- A hummingbird appears as a bonus/threat enemy
- Survive waves of bees across multiple levels
- Track your score and lives on screen

## Requirements

- GNU G++ Compiler
- SFML (Simple and Fast Multimedia Library)

## Installation

**Install dependencies (Linux/Ubuntu):**

```bash
sudo apt-get install g++
sudo apt-get install libsfml-dev
```

## How to Compile & Run

Run these commands from the project directory:

```bash
# Step 1: Compile the source file
g++ -c buzz.cpp

# Step 2: Link with SFML libraries
g++ buzz.o -o sfml-app -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system

# Step 3: Run the game
./sfml-app
```

## Project Structure

```
BuzzBombers/
├── buzz.cpp                        # Main game source code
├── menu_background.jpg             # Menu background image
├── Textures/                       # Sprite images (bees, bullets, honeycomb, etc.)
├── Music/                          # Background music tracks (.ogg)
├── Sound Effects/                  # In-game sound effects (.wav, .mp3)
└── Font/                           # Custom fonts used in UI
```

## Notes

- Make sure all asset folders (Textures, Music, Sound Effects, Font) are in the **same directory** as the compiled binary when running
- Developed and tested on Linux

## Author

Amna Tahir — 24i-0770
