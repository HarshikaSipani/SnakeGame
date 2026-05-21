# 🐍 Snake Game in C (Raylib)

A classic Snake game built in **C using Raylib**, featuring dynamic gameplay elements, collectible items, sound effects, and a persistent leaderboard system.

The game is grid-based and includes a player-controlled snake, a dynamic AI snake acting as a moving obstacle, and multiple collectible types that affect scoring.

---

## 🎮 Features

- 🐍 Classic grid-based snake gameplay
- 🤖 Dynamic AI snake that adds movement and complexity to the board
- 🍎 Multiple collectible types (fruits and coins)
- 🏆 Persistent leaderboard stored in a local file
- 🔊 Sound effects for eating items and game over events
- 🎨 Colorful grid-based rendering using Raylib
- ⚡ Fixed-speed movement system

---

## 🧠 Game Overview

The game operates on a grid where the snake moves step-by-step at a fixed speed. The player must:

- Collect fruits and coins to increase score and length
- Avoid collisions with walls
- Avoid colliding with itself
- Avoid the dynamically moving AI snake

The AI snake is designed as an additional moving obstacle to increase difficulty and make the board more engaging.

---

## 🤖 AI Snake

The computer-controlled snake is a **dynamic moving entity** that increases gameplay complexity.

- Moves independently of the player
- Uses simple movement logic
- Acts as a moving obstacle on the grid
- Enhances challenge by limiting safe movement space

It is not designed as a strategic opponent, but rather as a gameplay pressure element.

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| ⬆️⬇️⬅️➡️ | Move snake |
| P | Pause / Resume |
| ENTER | Start / Restart |
| ESC | Exit game |

---

## 🍎 Collectibles

| Item | Effect |
|------|--------|
| 🍎 Fruits | Increase score and snake length |
| 🪙 Coins | Provide bonus points |

Each collectible spawns randomly on the grid and contributes differently to the score.

---

## 🛠️ Requirements

### Dependencies
- Raylib library
- GCC / Clang compiler

### Install Raylib (Linux)
```bash
sudo apt install libraylib-dev
