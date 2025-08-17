# 🐍 Snake Game in C


## Table of Contents

Overview

Features

Controls

Code Structure

Dependencies

Possible Enhancements

Contributing

License


**OVERVIEW**

This is a simple Snake Game implemented in C for the Windows console. The game demonstrates the use of arrays, structs, and console manipulation to create a classic Snake gameplay experience. Players control the snake to collect food while avoiding collisions with walls or itself.


⚡ Features

Classic Snake gameplay with growing snake.

Randomly spawning food.

Score tracking.

Flicker-free rendering using console cursor manipulation.

Splash screen with welcome message.

Configurable board size and speed.


⌨️ Controls

Key	Action:

W / ↑	Move Up
S / ↓	Move Down
A / ←	Move Left
D / →	Move Right
X	Quit Game

Note: Snake cannot reverse direction instantly to prevent self-collision.


🧩 Code Structure

a. Global Variables

snake[MAX_SNAKE] → Stores snake segments

snakeLength → Current length of the snake

dir, pendingDir → Current and pending movement directions

food → Position of the food

score → Player score

gameOver → Game state flag

b. Functions

hideCursor() → Hides blinking cursor

clear_screen() → Moves cursor to top-left for flicker-free redraw

place_food() → Generates random food inside boundaries

setup() → Initializes snake, score, direction, and food

draw() → Draws board, snake, food, and score

input() → Handles keypresses for movement and quitting

logic() → Updates snake movement, collisions, and growth

splashScreen() → Displays welcome screen and waits for Enter

main() → Runs the game loop until game over



🔧 Dependencies

Standard C libraries: stdio.h, stdlib.h, time.h

Windows-specific libraries: conio.h, windows.h



💡 Possible Enhancements

Add levels or speed increase as the snake grows

Implement high-score saving

Add colorful snake and food using console attributes

Make it cross-platform using ncurses for Linux/macOS



🤝 Contributing

Contributions are welcome! Suggestions:

Improve game mechanics or visuals (especially the flickering)

Add new features like speed-ups or obstacles

Optimize performance and input handling



📄 License

This project is MIT Licensed – see the LICENSE file for details.