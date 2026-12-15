Tic-Tac-Toe !

A simple Tic-Tac-Toe game made with C++ using OOP concepts.

Features

- Player vs Player.
- Player vs Computer.
- Choose X or O.
- Choose who starts first.
- Three difficulty levels:
  - Easy: Random moves.
  - Medium: Tries to win or block.
  - Hard: Uses Minimax.
- Score tracking.
- Play multiple rounds.
- Option to reset the scores.

Main Classes

- Board
- Player
- HumanPlayer
- ComputerPlayer
- Strategy
- RandomStrategy
- MediumStrategy
- MinimaxStrategy
- Game

OOP Concepts

- Encapsulation: Class data is kept private and accessed through public methods.
- Abstraction: Abstract classes are used for Player and Strategy.
- Inheritance: HumanPlayer and ComputerPlayer inherit from Player. The different strategies inherit from Strategy.
- Polymorphism: Virtual functions allow different player and strategy implementations.
- Strategy Pattern: Different computer difficulty levels use different strategies.

How to Run

1. Open "Tic-Tac-Toe.cpp" in a C++ compiler.
2. Compile the file.
3. Run the program.

Minimax

The Hard difficulty uses Minimax to find the best possible move by checking possible game outcomes.

The computer tries to maximize its score, while the human player tries to minimize it.

Project Files

- `Tic-Tac-Toe.cpp`: Main source code.
- `TTT-ClassUML.png`: Class diagram.
- `Test-Cases.md`: Test cases.
- `Minimax-Explanation.md`: Minimax explanation.
