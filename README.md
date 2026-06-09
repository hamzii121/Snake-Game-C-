# Snake Game in C++

## Introduction

This is a simple console-based Snake Game developed in C++. The player controls a snake that moves around a grid, eats fruits, grows longer, and avoids obstacles, walls, and its own body.

The game is designed for beginners who are learning C++ programming concepts such as:

* Structures (struct)
* Vectors
* Functions
* Loops
* Conditional Statements
* Random Number Generation
* Keyboard Input Handling
* Simple Game Development

---

## Features

### 1. Custom Grid Size

When the game starts, the player can enter:

* Grid Width
* Grid Height

This allows the game board size to be customized.

### 2. Snake Movement

The snake can move using:

| Key | Action     |
| --- | ---------- |
| W   | Move Up    |
| A   | Move Left  |
| S   | Move Down  |
| D   | Move Right |

### 3. Regular Fruit

* Represented by **F**
* Increases snake length by 1
* Increases score

### 4. Bonus Fruit

* Represented by **#**
* Gives extra growth to the snake
* Appears during gameplay

### 5. Obstacles

* Random obstacles are generated on the grid
* Hitting an obstacle ends the game

### 6. Score System

The score is calculated using:

Score = Snake Length - 1

### 7. Play Time Counter

The game displays how long the player has survived.

### 8. Restart Option

After the game ends:

* Press **R** to restart
* Press any other key to exit

---

## Game Symbols

| Symbol   | Meaning       |
| -------- | ------------- |
| O        | Snake Head    |
| @        | Snake Body    |
| F        | Fruit         |
| #        | Bonus Fruit   |
| *        | Obstacle      |
| # Border | Game Boundary |

---

## Rules

1. Eat fruits to increase your score.
2. Avoid hitting:

   * Walls
   * Obstacles
   * Your own body
3. Collect bonus fruits for extra growth.
4. Survive as long as possible and achieve the highest score.

---

## Requirements

### Software

* Windows Operating System
* C++ Compiler

### Recommended Compilers

* Code::Blocks
* Dev-C++
* Visual Studio
* MinGW (g++)

### Required Header Files

```cpp
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>
```

---

## How to Compile

Using g++:

```bash
g++ snake_game.cpp -o snake_game
```

Run:

```bash
snake_game.exe
```

---

## Project Structure

```text
Snake Game
│
├── welcome()
├── setup()
├── render()
├── command()
├── save()
├── display()
├── generateObstacles()
├── generateBonusFruit()
├── playAgainPrompt()
└── main()
```

---

## Learning Outcomes

After studying this project, beginners will understand:

* Basic game loops
* User input handling
* Collision detection
* Dynamic arrays using vectors
* Structs in C++
* Random object generation
* Console graphics
* Function-based program design

---

## Future Improvements

Possible enhancements include:

* Multiple Levels
* Difficulty Selection
* High Score Saving
* Colored Graphics
* Sound Effects
* Pause Functionality
* Better Obstacle Generation
* File Handling for Scores

---

## Author

Developed as a beginner-level C++ Snake Game project for learning game programming concepts.
