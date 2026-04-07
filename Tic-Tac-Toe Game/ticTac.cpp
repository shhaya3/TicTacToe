#include<iostream>
#include<vector>
#include<string>

using namespace std;

string colorX = "\033[31mX\033[0m";  // Red X
string colorO = "\033[34mO\033[0m";  // Blue O

void resetBoard(vector<vector<char>> &board) {
    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
            board[i][j] = ' ';
}

void printBoard(vector<vector<char>> &board)
{
    for(int i = 0; i<3; i++)
    {
        cout<<" " <<board[i] [0] << " | " << board[i] [1] <<" | " <<board[i] [2] <<endl;
        if(i<2) cout<<"---|---|---" <<endl;
    }
}

bool checkWin(vector<vector<char>> &board, char player)
{
    for(int i = 0; i<3; i++)
    {
        //check row 
        if(board [i] [0] == player && board [i] [1] == player && board [i] [2] == player) 
        return true;

        //check col
        if(board [0] [i] == player && board [1] [i] == player && board [2] [i] == player) 
        return true;

        //check diagonal
        if(board [0] [0] == player && board [1] [1] == player && board [2] [2] == player) 
        return true;

        //check other diagonal
        if(board [0] [2] == player && board [1] [1] == player && board [2] [0] == player) 
        return true;
    }
    return false;
}

bool checkDraw(vector<vector<char>> &board)
{
    for(int i = 0; i<3; i++)
    {
        for(int j =0; j<3; j++)
        {
            if(board[i][j] == ' ') return false;
        }
    }
    return true;
}

void playerMove(vector<vector<char>> &board, char player)
{
    
    int row, col;
    cout<<"player" << player << "enter row(1-3) & col(1-3):";
    cin>>row>>col;
    row--, col--;

    while(true)
    {
    if(row < 0 || row > 2 || col < 0 || col > 2)
    {
        cout<<"Invalid Postion! Type Again"<<endl;
        break;
    }
    else if(board[row] [col] != ' ')
    {
        cout<<"Occupied! Try Again"<<endl;
        break;
    }
    else
    {
        board[row][col] = player;
        break;
    }
    }
}

void playGame(vector<vector<char>> &board)
{
    //vector<vector<char>> board(3, vector<char>(3, ' '));    
    char current = 'X';
    while(true)
    {
        printBoard(board);
        playerMove(board,current);

        if(checkWin(board, current))
        {
            printBoard(board);
            cout<<"player " << current << " wins" << endl;
            break;
        }
        if(checkDraw(board))
        {
            printBoard(board);
            cout<<"Its a Draw"<<endl;
            break;
        }
        current = (current == 'X') ? 'O' : 'X';
    }
}

int main()
{
    vector<vector<char>> board(3, vector<char>(3, ' '));
    char choice;

    do 
    {
        resetBoard(board);
        playGame(board);
        cout<<"play again(y/n): ";
        cin>>choice;
    } 
    while(choice == 'y' || choice == 'Y');
    {
        cout<<"thank you for playing! \n";
    }
    return 0;
}