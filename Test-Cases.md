Test Cases

1. Winning Conditions

TC01: X completes a row.
Expected: X wins.

TC02: X completes a column.
Expected: X wins.

TC03: X completes the main diagonal.
Expected: X wins.

TC04: X completes the opposite diagonal.
Expected: X wins.

TC05: O completes a row.
Expected: O wins.

TC06: O completes a column.
Expected: O wins.

TC07: O completes the main diagonal.
Expected: O wins.

TC08: O completes the opposite diagonal.
Expected: O wins.

2. Draw Condition

TC09: The board is full with no winner.
Expected: The game ends in a draw.

3. Input Validation

TC10: Enter a row or column outside the range 1–3.
Expected: The game asks for valid input.

TC11: Choose an occupied cell.
Expected: The game asks for another move.

4. Game Modes

TC12: Select Player vs Player.
Expected: Both players can play.

TC13: Select Player vs Computer.
Expected: The computer makes its moves.

TC14: Choose X or O.
Expected: The selected symbol is assigned correctly.

TC15: Choose who plays first.
Expected: The selected player starts.

TC16: Select Easy difficulty.
Expected: The computer makes random moves.

TC17: Select Medium difficulty.
Expected: The computer tries to win or block.

TC18: Select Hard difficulty.
Expected: The computer uses Minimax.

5. Score and Replay

TC19: A player wins a round.
Expected: The winner's score increases by one.

TC20: A round ends in a draw.
Expected: The draw score increases by one.

TC21: Start another round.
Expected: The board resets and scores remain unchanged.

TC22: Choose to reset the score.
Expected: All scores return to zero.

TC23: Choose not to play again.
Expected: The game exits.


