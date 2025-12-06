//import libraries
#include <stdio.h>
#include <tchar.h>
#include <string>
#include <conio.h>
#include <iostream>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

//removes the need to add the std:: prefix
using namespace std;

//function prototypes / forward declarations
void DisplayGrid();
void DisplayInput();
void FillSquare(int row, int col);
void CheckInput();
void CheckStatus();
void Init();
int MainMenu();
int HowToplay();

//string variables
string playerOne = " ";
string playerTwo = " ";

//globals
const int ROWS = 3;			//const - num of rows
const int COLS = 3;			//const - num of columns
char grid[ROWS][COLS];		//noughts and crosses grid
int filledSquares = 0;		//var to hold number of squares filled
char input = ' ';			//var to hold user input
int currentPlayer = 1;		//var to hold current player number
int menuOption;

int main()
{	
	//changes the colour of the text and background of the terminal
	system("color F0");

	//adds background music
	PlaySound(TEXT("epicmusic.wav"), NULL, SND_FILENAME | SND_ASYNC);


	//call Init method to clear grid and
	//set player 1
	Init();

	bool runProg = true;

	//welcome menu displayed at the start and takes input from players to enter their names
	cout << "\t\t" << "------------------------------------------------" << endl;
	cout << "\t\t" << "|  XX    XX                       dd   OOOOO   |" << endl;
	cout << "\t\t" << "|   XX  XX     aa aa nn nnn       dd  OO   OO  |" << endl;
	cout << "\t\t" << "|    XXXX     aa aaa nnn  nn  dddddd  OO   OO  |" << endl;
	cout << "\t\t" << "|   XX  XX   aa  aaa nn   nn dd   dd  OO   OO  |" << endl;
	cout << "\t\t" << "|  XX    XX   aaa aa nn   nn  dddddd   OOOOO   |" << endl;
	cout << "\t\t" << "------------------------------------------------" << endl;
	cout << "\t\t" << "|        Welcome to Noughts and Crosses!       |" << endl;
	cout << "\t\t" << "------------------------------------------------" << endl;
	cout << "\t\t"; system("pause");
	cout << "\t\t" << "------------------------------------------------" << endl;
	cout << "\t\t" << "| Enter the name of player one                 |" << endl;
	cout << "\t\t" << " >>";
	cin >> playerOne;
	cout << "\t\t" << "| Enter the name of player two                 |" << endl;
	cout << "\t\t" << " >>";
	cin >> playerTwo;

	//do at least once - contains 'game loop'
	do {
		MainMenu();
		switch (menuOption)
		{
		case 1:
			do {
				//clear console display and show message
				system("color F0");
				system("cls");
				DisplayGrid();		//displays the grid
				DisplayInput();		//displays the input options
				CheckInput();		//checks player input
				CheckStatus();		//checks if win / draw
				system("cls");
			} while (toupper(input) != 'F' && toupper(input) != 'M');
			break;
		case 2:
			HowToplay();
			break;
		case 3:
			runProg = false;
			return 0;
			break;

		default:
			cout << "Please enter a valid choice" << endl;
		}
	} while (toupper(input) != 'F');
	//the above line checks that the player hasn't qut by typing F
	return 0;

	system("pause");
}

//displays the main menu
int MainMenu() {
	system("cls");
	cout << "\t\t------------------------------------------------" << endl;
	cout << "\t\t|               Welcome to the game            |" << endl;
	cout << "\t\t\t\t" << playerOne << " and " << playerTwo << endl;
	cout << "\t\t|               1. Play a game                 |" << endl;
	cout << "\t\t|               2. Learn how to play           |" << endl;
	cout << "\t\t|               3. Quit the game               |" << endl;
	cout << "\t\t------------------------------------------------" << endl;
	cout << "\t\t>> ";

	cin >> menuOption;
	return menuOption;
}


//displays rules of the game
int HowToplay() {
	system("cls");
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "|This is the game of rules of the game Naughts and Crosses. |" << endl;
	cout << "\t\t" << "|The aim of the game is to take turns between two players   |" << endl;
	cout << "\t\t" << "|(Player 1 is X and Player 2 is O) each player takes turns  |" << endl;
	cout << "\t\t" << "|filling in a square on the 3x3 grid, you are not allowed to|" << endl;
	cout << "\t\t" << "|pick a square that has already been filled.                |" << endl;
	cout << "\t\t" << "|To win, the player has to have a line of three of their    |" << endl;
	cout << "\t\t" << "|correspoding symbol (X or O) in a row, the line of three   |" << endl;
	cout << "\t\t" << "|can be vertical, horizontal or diagonal (as demonstrated   |" << endl;
	cout << "\t\t" << "|in the examples below. If all squares are filled and no    |" << endl;
	cout << "\t\t" << "|winner is decided, then the game will end in a draw.       |" << endl;
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "|Vertical:                                                  |" << endl;
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "|   | X |   |   |   /   |   | O |   |   /   |   |   | X |   |" << endl;
	cout << "\t\t" << "|   -------------   /   -------------   /   -------------   |" << endl;
	cout << "\t\t" << "|   | X |   |   |   /   |   | O |   |   /   |   |   | X |   |" << endl;
	cout << "\t\t" << "|   -------------   /   -------------   /   -------------   |" << endl;
	cout << "\t\t" << "|   | X |   |   |   /   |   | O |   |   /   |   |   | X |   |" << endl;
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "|Horizontal:                                                |" << endl;
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "|   | O | O | O |   /   |   |   |   |   /   |   |   |   |   |" << endl;
	cout << "\t\t" << "|   -------------   /   -------------   /   -------------   |" << endl;
	cout << "\t\t" << "|   |   |   |   |   /   | X | X | X |   /   |   |   |   |   |" << endl;
	cout << "\t\t" << "|   -------------   /   -------------   /   -------------   |" << endl;
	cout << "\t\t" << "|   |   |   |   |   /   |   |   |   |   /   | O | O | O |   |" << endl;
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "|Diagonal:                                                  |" << endl;
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "|   | X |   |   |   /                   /   |   |   | O |   |" << endl;
	cout << "\t\t" << "|   -------------   /                   /   -------------   |" << endl;
	cout << "\t\t" << "|   |   | X |   |   /                   /   |   | O |   |   |" << endl;
	cout << "\t\t" << "|   -------------   /                   /   -------------   |" << endl;
	cout << "\t\t" << "|   |   |   | X |   /                   /   | O |   |   |   |" << endl;
	cout << "\t\t" << "-------------------------------------------------------------" << endl;
	cout << "\t\t" << "Enter any key to go back to the main menu." << endl;
	cin >> input;
	return input;
}

//function to display grid to the user
void DisplayGrid()
{
	//displays the grid with current values
	cout << grid[0][0] << "|" << grid[0][1] << "|" << grid[0][2] << endl;
	cout << "-" << "|" << "-" << "|" << "-" << endl;
	cout << grid[1][0] << "|" << grid[1][1] << "|" << grid[1][2] << endl;
	cout << "-" << "|" << "-" << "|" << "-" << endl;
	cout << grid[2][0] << "|" << grid[2][1] << "|" << grid[2][2] << endl;
	cout << endl;
}

//displays the input and current player to the user
void DisplayInput()
{
	if (currentPlayer == 1)
	{
		cout << "\t\t" << playerOne << " it's your turn [your piece is X]" << endl;
	}
	else
	{
		cout << "\t\t" << playerTwo << " it's your turn [your piece is O]" << endl;
	}

	//displays current player's go and then a grid of input keys
	//cout << "Player" << currentPlayer << " it's your go!" << endl;
	//cout << "Enter the key as shown below to correspond with the grid!" << endl;

	cout << endl;
	cout << "Q" << "|" << "W" << "|" << "E" << endl;
	cout << "-" << "|" << "-" << "|" << "-" << endl;
	cout << "A" << "|" << "S" << "|" << "D" << endl;
	cout << "-" << "|" << "-" << "|" << "-" << endl;
	cout << "Z" << "|" << "X" << "|" << "C" << endl;
}

//takes in the row and column of the square to fill
void FillSquare(int row, int col)
{
	//if the selected square is not empty
	if (grid[row][col] != ' ')
	{
		//give message to player and call CheckInput again to retry
		//some recursion between functions here
		//will rack up memory issues if player consistently selects taken squares!
		//(stck overflow - advanced: code a way to avoid this)
		cout << "That square is filled, please try again" << endl;
		CheckInput();
	}
	else
	{
		//otherwise we filled the selected square with the right letter
		//X for player 1 and O for player 2
		if (currentPlayer == 1)
			grid[row][col] = 'X';
		else
			grid[row][col] = 'O';

		//increment the filledSquares var as we've filled one
		filledSquares++;
	}
}

//checks the user input character and attempts to fill a square
static void CheckInput()
{
	//gets the character entered (as a char)
	cin >> input;

	//checks is actually a char
	if (cin.fail())
	{
		//more recursion, could cause issues
		//could you find another way?
		cout << "Invalid character, try again!" << endl;
		CheckInput();
	}

	//converts te char to upper case
	input = toupper(input);

	//check the input character
	//maps the input keys to the grid reference
	//calling the FillSqaure method
	switch (input)
	{
	case 'Q': FillSquare(0, 0); break;	//top-left
	case 'W': FillSquare(0, 1); break;	//top-centre
	case 'E': FillSquare(0, 2); break;	//top-right
	case 'A': FillSquare(1, 0); break;	//middle-left
	case 'S': FillSquare(1, 1); break;	//middle-centre
	case 'D': FillSquare(1, 2); break;	//middle-right
	case 'Z': FillSquare(2, 0); break;	//bottom-left
	case 'X': FillSquare(2, 1); break;	//bottom-centre
	case 'C': FillSquare(2, 2); break;	//bottom-right
										//if not any of the above...
	default:
	{
		//more recursion, could cause issues
		//could you find another way?
		cout << "Invalid character, try again!" << endl;
		CheckInput();
	}
	break;
	}
}

//this function checks for a winning combo or a draw
static void CheckStatus()
{
	//character to check (small var name for sake of if statement)
	//initialise to X, but changes to O if currently player 2
	char xo = 'X';
	if (currentPlayer == 2)
		xo = 'O';

	//flag for if we are still in play mode
	// to set to false if there is a win / draw
	bool inPlay = true;

	//check for winning combo based on last player's char entered
	//xo will either be X or O
	if (
		//row matches
		grid[0][0] == xo && grid[0][1] == xo && grid[0][2] == xo ||
		grid[1][0] == xo && grid[1][1] == xo && grid[1][2] == xo ||
		grid[2][0] == xo && grid[2][1] == xo && grid[2][2] == xo ||

		//column matches
		grid[0][0] == xo && grid[1][0] == xo && grid[2][0] == xo ||
		grid[0][1] == xo && grid[1][1] == xo && grid[2][1] == xo ||
		grid[0][2] == xo && grid[1][2] == xo && grid[2][2] == xo ||

		//diagonal matches
		grid[0][0] == xo && grid[1][1] == xo && grid[2][2] == xo ||
		grid[0][2] == xo && grid[1][1] == xo && grid[2][0] == xo

		)
	{
		//this means there's a win, so display which player and unset flag
		if (currentPlayer == 1)
			cout << playerOne << " wins!" << endl;
		else
			cout << playerTwo << " wins!" << endl;


		inPlay = false;

	}
	else if (filledSquares == ROWS * COLS)
	{
		//if the filledSquares is the same as the grid length (9)
		//it's a draw (all squares are filled) so message user and unset flag
		cout << "It' a draw!" << endl;
		inPlay = false;
	}

	//if we are not in play (a win / draw)
	if (!inPlay)
	{
		//display the complete grid
		DisplayGrid();
		//clear the grid and set to player 1
		Init();
		//message to user, if the key is F then it will
		//violate the while condition in Main and hence close app
		cout << "Player again? Any key, F to quit." << endl;
		cin >> input;
	}
	else
	{
		//otherwise we are still in play so switch player
		if (currentPlayer == 1)
			currentPlayer = 2;
		else
			currentPlayer = 1;
	}
}

//function to set update grid with space chars and set
//player 1, read for new game
static void Init()
{
	currentPlayer = 1;
	filledSquares = 0;

	//nested loop through all rows and columns
	//to set each square in the grid to a space char
	for (int row = 0; row < ROWS; row++)
	{
		for (int col = 0; col < COLS; col++)
		{
			grid[row][col] = ' ';
		}
	}
}