#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int ReadNumber(int min, int max)
{
    int number;
    while (!(cin >> number) || number < min || number > max)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input :( Enter a number from " << min << " to " << max << ": ";
    }
    return number;
}

class Board
{
private:
    char m_Board[3][3];

public:
    Board() { ResetBoard(); }

    void ResetBoard()
    {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                m_Board[i][j] = ' ';
    }

    bool MakeMove(int row, int col, char symbol)
    {
        if (row < 1 || row > 3 || col < 1 || col > 3 ||
            m_Board[row - 1][col - 1] != ' ')
            return false;

        m_Board[row - 1][col - 1] = symbol;
        return true;
    }

    void UndoMove(int row, int col) { m_Board[row][col] = ' '; }
    char GetCell(int row, int col) { return m_Board[row][col]; }

    bool IsCellEmpty(int row, int col)
    {
        return row >= 1 && row <= 3 && col >= 1 && col <= 3 &&
               m_Board[row - 1][col - 1] == ' ';
    }

    bool CheckWinner(char symbol)
    {
        for (int i = 0; i < 3; i++)
            if ((m_Board[i][0] == symbol && m_Board[i][1] == symbol && m_Board[i][2] == symbol) ||
                (m_Board[0][i] == symbol && m_Board[1][i] == symbol && m_Board[2][i] == symbol))
                return true;

        return (m_Board[0][0] == symbol && m_Board[1][1] == symbol && m_Board[2][2] == symbol) ||
               (m_Board[0][2] == symbol && m_Board[1][1] == symbol && m_Board[2][0] == symbol);
    }

    bool IsDraw()
    {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (m_Board[i][j] == ' ')
                    return false;
        return true;
    }

    void DisplayBoard()
    {
        cout << "+---+---+---+" << endl;
        for (int i = 0; i < 3; i++)
        {
            cout << "|";
            for (int j = 0; j < 3; j++)
                cout << " " << m_Board[i][j] << " |";
            cout << endl << "+---+---+---+" << endl;
        }
    }
};

class Player
{
protected:
    char m_Symbol;

public:
    Player(char symbol) { m_Symbol = symbol; }
    char GetSymbol() { return m_Symbol; }
    virtual void ChooseMove(Board& board, int& row, int& col) = 0;
};

class HumanPlayer : public Player
{
public:
    HumanPlayer(char symbol) : Player(symbol) {}

    void ChooseMove(Board& board, int& row, int& col) override
    {
        do
        {
            cout << "Player " << m_Symbol << ", enter row and column (1-3): ";
            if (!(cin >> row >> col))
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input :( Please enter numbers." << endl;
                row = col = 0;
            }
            else if (!board.IsCellEmpty(row, col))
                cout << "Invalid input :( Try again." << endl;
        } while (!board.IsCellEmpty(row, col));
    }
};

class Strategy
{
public:
    virtual void GetMove(Board& board, char symbol, int& row, int& col) = 0;
};

class RandomStrategy : public Strategy
{
public:
    void GetMove(Board& board, char, int& row, int& col) override
    {
        int emptyRows[9], emptyCols[9], count = 0;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board.GetCell(i, j) == ' ')
                {
                    emptyRows[count] = i;
                    emptyCols[count++] = j;
                }

        int choice = rand() % count;
        row = emptyRows[choice] + 1;
        col = emptyCols[choice] + 1;
    }
};

class MediumStrategy : public Strategy
{
public:
    void GetMove(Board& board, char symbol, int& row, int& col) override
    {
        char opponent = (symbol == 'X') ? 'O' : 'X';

        for (int turn = 0; turn < 2; turn++)
        {
            char mark = (turn == 0) ? symbol : opponent;
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    if (board.GetCell(i, j) == ' ')
                    {
                        board.MakeMove(i + 1, j + 1, mark);
                        bool canWin = board.CheckWinner(mark);
                        board.UndoMove(i, j);
                        if (canWin)
                        {
                            row = i + 1;
                            col = j + 1;
                            return;
                        }
                    }
        }

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board.GetCell(i, j) == ' ')
                {
                    row = i + 1;
                    col = j + 1;
                    return;
                }
    }
};

class MinimaxStrategy : public Strategy
{
private:
    int Minimax(Board& board, bool maximizing, char computer, char human, int depth)
    {
        if (board.CheckWinner(computer)) return 10 - depth;
        if (board.CheckWinner(human)) return depth - 10;
        if (board.IsDraw()) return 0;

        int bestScore = maximizing ? -1000 : 1000;
        char mark = maximizing ? computer : human;

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board.GetCell(i, j) == ' ')
                {
                    board.MakeMove(i + 1, j + 1, mark);
                    int score = Minimax(board, !maximizing, computer, human, depth + 1);
                    board.UndoMove(i, j);
                    if (maximizing && score > bestScore) bestScore = score;
                    if (!maximizing && score < bestScore) bestScore = score;
                }
        return bestScore;
    }

public:
    void GetMove(Board& board, char symbol, int& row, int& col) override
    {
        char human = (symbol == 'X') ? 'O' : 'X';
        int bestScore = -1000;

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board.GetCell(i, j) == ' ')
                {
                    board.MakeMove(i + 1, j + 1, symbol);
                    int score = Minimax(board, false, symbol, human, 0);
                    board.UndoMove(i, j);
                    if (score > bestScore)
                    {
                        bestScore = score;
                        row = i + 1;
                        col = j + 1;
                    }
                }
    }
};

class ComputerPlayer : public Player
{
private:
    Strategy* m_Strategy;

public:
    ComputerPlayer(char symbol, Strategy* strategy) : Player(symbol)
    {
        m_Strategy = strategy;
    }

    void ChooseMove(Board& board, int& row, int& col) override
    {
        m_Strategy->GetMove(board, m_Symbol, row, col);
        cout << "Computer chose: " << row << " " << col << endl;
    }
};

class Game
{
private:
    Board m_Board;
    int m_XScore, m_OScore, m_DrawScore;

    void PlayRound(Player& playerX, Player& playerO, bool xFirst)
    {
        m_Board.ResetBoard();
        Player* current = xFirst ? &playerX : &playerO;

        while (true)
        {
            m_Board.DisplayBoard();
            int row = 0, col = 0;
            current->ChooseMove(m_Board, row, col);
            m_Board.MakeMove(row, col, current->GetSymbol());

            if (m_Board.CheckWinner(current->GetSymbol()))
            {
                m_Board.DisplayBoard();
                cout << "Player " << current->GetSymbol() << " Wins! ( ˶>ᴗ<˶)" << endl;
                if (current->GetSymbol() == 'X') m_XScore++;
                else m_OScore++;
                break;
            }
            if (m_Board.IsDraw())
            {
                m_Board.DisplayBoard();
                cout << "It's a Draw! :3" << endl;
                m_DrawScore++;
                break;
            }
            current = (current == &playerX) ? &playerO : &playerX;
        }
    }

    void DisplayScore()
    {
        cout << endl << "========== SCORE ==========" << endl;
        cout << "Player X: " << m_XScore << endl;
        cout << "Player O: " << m_OScore << endl;
        cout << "Draws: " << m_DrawScore << endl;
        cout << "===========================" << endl;
    }

    void PlayRounds(Player& playerX, Player& playerO, bool xFirst)
    {
        char choice = 'y';
        while (choice == 'y' || choice == 'Y')
        {
            PlayRound(playerX, playerO, xFirst);
            DisplayScore();
            cout << "Play another round? (y/n): ";
            cin >> choice;
        }

        cout << "Reset score? (1 = Yes, 0 = No): ";
        if (ReadNumber(0, 1) == 1)
        {
            m_XScore = m_OScore = m_DrawScore = 0;
            cout << "Score has been reset! :3" << endl;
            DisplayScore();
        }
        cout << "Thanks for playing! Bye! <3" << endl;
    }

public:
    Game() { m_XScore = m_OScore = m_DrawScore = 0; }

    void Start()
    {
        cout << "Welcome to Tic-Tac-Toe! :3" << endl;
        cout << "1. Player vs Player" << endl << "2. Player vs Computer" << endl;
        cout << "Choose game mode: ";
        int mode = ReadNumber(1, 2);

        if (mode == 1)
        {
            HumanPlayer playerX('X'), playerO('O');
            cout << "Who plays first?\n1. X\n2. O\nChoose: ";
            bool xFirst = (ReadNumber(1, 2) == 1);
            PlayRounds(playerX, playerO, xFirst);
        }
        else
        {
            cout << "Choose difficulty:\n1. Easy\n2. Medium\n3. Hard\nChoose: ";
            int difficulty = ReadNumber(1, 3);
            cout << "Choose your symbol:\n1. X\n2. O\nChoose: ";
            char humanSymbol = (ReadNumber(1, 2) == 1) ? 'X' : 'O';

            RandomStrategy easy;
            MediumStrategy medium;
            MinimaxStrategy hard;
            Strategy* selected = (difficulty == 1) ? (Strategy*)&easy :
                                 (difficulty == 2) ? (Strategy*)&medium : (Strategy*)&hard;

            HumanPlayer human(humanSymbol);
            ComputerPlayer computer((humanSymbol == 'X') ? 'O' : 'X', selected);
            cout << "Who plays first?\n1. You\n2. Computer\nChoose: ";
            bool humanFirst = (ReadNumber(1, 2) == 1);
            bool xFirst = (humanSymbol == 'X') ? humanFirst : !humanFirst;
            PlayRounds(humanSymbol == 'X' ? (Player&)human : (Player&)computer,
                       humanSymbol == 'O' ? (Player&)human : (Player&)computer, xFirst);
        }
    }
};

int main()
{
    srand(static_cast<unsigned int>(time(0)));
    Game game;
    game.Start();
    return 0;
}
