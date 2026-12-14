# Chess Game in C++

A simple graphical chess game developed using C++ and Raylib.

## About the Project

This project is an implementation of the classic chess game using C++ and Raylib. It focuses on applying Object-Oriented Programming concepts to develop chess pieces, manage the chessboard, validate moves and handle game rules.

## Technologies Used

- C++
- Raylib
- GNU++14
- Object-Oriented Programming
- Visual Studio Code

## Implementation and Design

The project follows an object-oriented approach, with different classes responsible for representing chess pieces, managing the chessboard and rendering the graphical interface.

### 1. Chess Piece Classes

Each chess piece is represented by its own class:

- `Pawn`
- `Rook`
- `Knight`
- `Bishop`
- `Queen`
- `King`

These classes build upon the common `Piece` class. Each piece has its own movement rules and validation logic.

### 2. Chessboard Management

The `Chessboard` class manages the chessboard and coordinates the game logic.

Its responsibilities include:
- Maintaining the positions of chess pieces.
- Handling piece selection and movement.
- Validating moves according to chess rules.
- Managing captures and board updates.
- Checking game conditions such as check and checkmate.

### 3. Move Validation and Game Logic

Movement validation is implemented according to the rules of each chess piece.

The game also handles important chess conditions, including:
- Valid and invalid moves.
- Capturing opponent pieces.
- Check detection.
- Checkmate detection.

### 4. Graphical Interface

The `ChessRenderer` class handles the graphical representation of the game using Raylib.

It is responsible for:
- Drawing the chessboard.
- Rendering chess pieces using image assets.
- Handling graphical interactions.
- Displaying the game visually.

## Project Structure

- `engine/` – Chess piece classes and game logic.
- `gui/` – Graphical interface and rendering.
- `assets/` – Chess piece images.
- `.vscode/` – VS Code compiler and build configuration.
- `main.cpp` – Main program.

## How to Run

### Prerequisites

- Windows
- Visual Studio Code
- Raylib installed at `C:\raylib`
- Raylib's w64devkit compiler

### Running the Game

1. Clone or download this repository.
2. Open the project folder in Visual Studio Code.
3. Ensure Raylib and w64devkit are installed and configured at the paths specified in `.vscode/tasks.json`.
4. Run the configured VS Code task: `Build and Run Chess Game`.

You may need to modify the compiler and Raylib paths in the configuration to match your installation.

## Author

Dabbiru Rakshith Sai

---

## Copyright

Copyright © 2026 Dabbiru Rakshith Sai. All rights reserved.

This project is publicly available for viewing. Reproduction, redistribution or modification requires permission from the author.