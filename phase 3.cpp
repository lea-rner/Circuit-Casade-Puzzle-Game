#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <ctime>
using namespace std;
const int ROWS = 8;
const int COLS = 8;
const int MAX_STAGES = 10;
const int MAX_TRIES = 500;
const int MAX_SCORES = 5;
const int NAME_SIZE = 50;
const int LINE_SIZE = 200;
const int TOKEN_SIZE = 30;
const int MAX_TOKENS = 10;
const int DEV_TEST = 0;
const int TILE_I = 0;
const int TILE_L = 1;
const int TILE_T = 2;
const int TILE_X = 3;
const int TILE_S = 4;
const int TILE_B = 5;

// directions: 0 = Up, 1 = Right, 2 = Down, 3 = Left
const bool BASE_OPEN[6][4] = {
	{ true,  false, true,  false },
	{ true,  true,  false, false },
	{ true,  true,  true,  false },
	{ true,  true,  true,  true },
	{ true,  true,  true,  true },
	{ true,  true,  true,  true }
};
const char LEVEL_NAMES[4][20] = {
	"",
	"First Spark",
	"Twin Cells",
	"Power Grid"
};
const int LEVEL_MOVES[4] = { 0, 25, 22, 20 };
const int LEVEL_TARGET[4] = { 0, 400, 1000, 1800 };
const int LEVEL_HINTS[4] = { 0, 3, 3, 2 };
const char LAYOUTS[4][8][9] = {
	{ "" },
	{
		"????????",
		"????????",
		"????????",
		"S??????B",
		"????????",
		"????????",
		"????????",
		"????????"
	},
	{
		"???????B",
		"????????",
		"????????",
		"????????",
		"S???????",
		"????????",
		"????????",
		"???????B"
	},
	{
		"B??????B",
		"????????",
		"????????",
		"???S????",
		"????????",
		"????????",
		"????????",
		"???B????"
	}
};
const char TEST_BOARDS[5][8][17] = {
	{ "" },
	{ // V1
		"L1I1L0L1L0I1L0L1",
		"I0L1I1I0I0L2L3I0",
		"L3I0L2T1L1L0L3L0",
		"S0I1I1I0I1I1I1B0",
		"L1I0X0I0L3L1I0L1",
		"I0L3L2I0I0L0L2I0",
		"L3I1L0I0L3I1L1L2",
		"L0I1L3I1L0I1L0L3"
	},
	{ // V2
		"L1I1L0L1L0I1L0L1",
		"I0L1I1I0I0L2L3I0",
		"L3I0L2I1L1L0L3L0",
		"S0I1I1I0I1I1I1B0",
		"L1I0X0I0L3L1I0L1",
		"I0L3L2I0I0L0L2I0",
		"L3I1L0I0L3I1L1L2",
		"L0I1L3I1L0I1L0L3"
	},
	{ // V3
		"L1I1L0L1L0L2L1B0",
		"I0L1I1I0I0L1I0L1",
		"L3I0L2I0L1I1L3L0",
		"S0I1I1I0T3I1I1B0",
		"L1I0X0I0L3L1I0L1",
		"I0L3L2I0I0L0L2I0",
		"L3I1L0I0L3I1L1L2",
		"L0I1L3I1L0I1L0L3"
	},
	{ // V4
		"L1I1L0L1L0I1L0L1",
		"I0L1I1I0I0L2L3I0",
		"L3I0L2L0L1L0L3L0",
		"L0I0L1I0L1L1I1L1",
		"S0I1L1I1I1L2I0L1",
		"L1L1I0I0I0L0L2I0",
		"L3I1L0I1L1I1L1L2",
		"L0I1L3I1L0I1L0B0"
	}
};
//FUNCTION PROTOTYPES
bool readLine(char line[]);
void trimSpaces(char text[]);
int splitTokens(const char line[], char tokens[][TOKEN_SIZE]);
void toUpperText(char text[]);
bool parseInt(const char text[], int& value);
bool isValidName(const char name[]);
bool readPlayerName(char name[]);
int readMenuChoice(int low, int high);
int parseDirection(const char token[]);
// Board and network functions 
bool isInside(int r, int c);
bool opensToward(int type, int rot, int dir);
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir);
void randomTile(int& type, int& rot);
void copyBoard(const int srcType[][COLS], const int srcRot[][COLS], int dstType[][COLS], int dstRot[][COLS]);
void startLevel(int level, int type[][COLS], int rot[][COLS], int& sourceRow, int& sourceCol);
int findNetwork(const int type[][COLS], const int rot[][COLS], int sourceRow, int sourceCol, bool powered[][COLS], int& batteries);
// Moves, scoring and hints 
bool checkRotate(const int type[][COLS], int r, int c, char message[]);
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[]);
void doRotate(int rot[][COLS], int r, int c);
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir);
int resolveCascades(int type[][COLS], int rot[][COLS], int sourceRow, int sourceCol, int& score, int& bestStage);
bool findHint(const int type[][COLS], const int rot[][COLS], int sourceRow, int sourceCol, char message[]);
// Screens, high scores and game loop 
void showTitle();
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS]);
void displayScreen(int level, const char name[], int movesLeft, int totalMoves, int score, int target, int hintsLeft,
	const int type[][COLS], const int rot[][COLS], const bool powered[][COLS], const char message[]);
void showHelp();
void showHowToPlay();
bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int& count, const char name[], int score, int level);
void showHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count);
bool loadHighScores(char names[][NAME_SIZE], int scores[], int levels[], int& count);
void saveHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count);
int playLevel(int level, const char name[], int& finalScore);
bool playFromMenu(const char name[], char names[][NAME_SIZE], int scores[], int levels[], int& hsCount);

//  MAIN 
int main()
{
	srand((unsigned)time(0));
	char name[NAME_SIZE];
	char names[MAX_SCORES][NAME_SIZE];
	int scores[MAX_SCORES];
	int levels[MAX_SCORES];
	int hsCount = 0;
	loadHighScores(names, scores, levels, hsCount);
	showTitle();
	if (!readPlayerName(name))
		return 0;
	int choice = -1;
	while (choice != 0)
	{
		cout << "\nMAIN MENU\n  1 Play a level\n  2 How to play\n  3 High scores\n  0 Exit\n";
		choice = readMenuChoice(0, 3);
		if (choice == -1)
			return 0;
		if (choice == 1)
		{
			if (!playFromMenu(name, names, scores, levels, hsCount))
				return 0;
		}
		else if (choice == 2)
			showHowToPlay();
		else if (choice == 3)
			showHighScores(names, scores, levels, hsCount);
	}
	cout << "Good bye\n";
	return 0;
}
// FUNCTION DEFINITIONS 
// Reads a full line 
bool readLine(char line[])
{
	if (!cin.getline(line, LINE_SIZE))
	{
		return false;
	}
	return true;
}
// Removes spaces from text
void trimSpaces(char text[])
{
	int start = 0;
	int end = (int)strlen(text) - 1;
	while (start <= end && text[start] == ' ')
	{
		start++;
	}
	while (end >= start && text[end] == ' ')
	{
		end--;
	}

	int len = 0;
	for (int i = start; i <= end; i++)
	{
		text[len] = text[i];
		len++;
	}
	text[len] = '\0';
}
// Splits line into tokens and returns token count
int splitTokens(const char line[], char tokens[][TOKEN_SIZE])
{
	int count = 0;
	int idx = 0;
	int lineLen = (int)strlen(line);

	while (idx < lineLen && count < MAX_TOKENS)
	{
		while (idx < lineLen && line[idx] == ' ')
		{
			idx++;
		}
		if (idx >= lineLen)
		{
			break;
		}
		int wIdx = 0;
		while (idx < lineLen && line[idx] != ' ' && wIdx < TOKEN_SIZE - 1)
		{
			tokens[count][wIdx] = line[idx];
			wIdx++;
			idx++;
		}
		tokens[count][wIdx] = '\0';
		count++;
	}
	return count;
}
// Converts all lowercase letters into uppercase
void toUpperText(char text[])
{
	for (int i = 0; text[i] != '\0'; i++)
	{
		if (text[i] >= 'a' && text[i] <= 'z')
		{
			text[i] = (char)(text[i] - 'a' + 'A');
		}
	}
}
// Converts digit-only text into an integer 
bool parseInt(const char text[], int& value)
{
	int len = (int)strlen(text);
	if (len == 0)
	{
		return false;
	}
	int result = 0;
	for (int i = 0; i < len; i++)
	{
		if (text[i] < '0' || text[i] > '9')
		{
			return false;
		}
		if (result < 100000)
		{
			result = result * 10 + (text[i] - '0');
		}
	}
	value = result;
	return true;
}
// Checks player name 
bool isValidName(const char name[])
{
	int len = (int)strlen(name);
	if (len < 1 || len > 20)
	{
		return false;
	}
	int letters = 0;
	for (int i = 0; i < len; i++)
	{
		bool isLetter = (name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z');
		bool isDigit = (name[i] >= '0' && name[i] <= '9');
		bool isSpace = (name[i] == ' ');
		if (!isLetter && !isDigit && !isSpace)
		{
			return false;
		}
		if (isLetter)
		{
			letters++;
		}
	}
	if (letters < 1)
	{
		return false;
	}
	return true;
}
// Prompts and reads player name until valid
bool readPlayerName(char name[])
{
	char line[LINE_SIZE];
	bool valid = false;
	while (valid == false)
	{
		cout << "Enter your name: ";
		if (!readLine(line))
		{
			return false;
		}
		trimSpaces(line);
		if (isValidName(line))
		{
			strcpy(name, line);
			valid = true;
		}
		else
		{
			cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
		}
	}
	cout << "Welcome, " << name << "!\n";
	return true;
}
// Prompts and reads a menu number 
int readMenuChoice(int low, int high)
{
	char line[LINE_SIZE];
	int choice = -1;
	bool ok = false;
	while (ok == false)
	{
		cout << "Choice: ";
		if (!readLine(line))
		{
			return -1;
		}
		trimSpaces(line);
		int val = 0;
		if (!parseInt(line, val))
		{
			cout << "Please type a number.\n";
		}
		else if (val < low || val > high)
		{
			cout << "Please choose a number from " << low << " to " << high << ".\n";
		}
		else
		{
			choice = val;
			ok = true;
		}
	}
	return choice;
}
// Converts U/UP, R/RIGHT, D/DOWN, L/LEFT to 0, 1, 2, 3
int parseDirection(const char token[])
{
	if (strcmp(token, "U") == 0 || strcmp(token, "UP") == 0) return 0;
	if (strcmp(token, "R") == 0 || strcmp(token, "RIGHT") == 0) return 1;
	if (strcmp(token, "D") == 0 || strcmp(token, "DOWN") == 0) return 2;
	if (strcmp(token, "L") == 0 || strcmp(token, "LEFT") == 0) return 3;
	return -1;           // if invalid
}
// Returns true if cell is inside the board
bool isInside(int r, int c)
{
	return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}
// Returns true if a tile of given type and rotation has an open arm towards that direction
bool opensToward(int type, int rot, int dir)
{
	return BASE_OPEN[type][(dir - rot + 4) % 4];
}
// Returns true if cell connects to its neighbour in that direction
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir)
{
	int rowchange[4] = { -1, 0, 1, 0 };
	int colchange[4] = { 0, 1, 0, -1 };
	int nr = r + rowchange[dir];
	int nc = c + colchange[dir];
	if (!isInside(nr, nc))
	{
		return false;
	}
	bool open1 = opensToward(type[r][c], rot[r][c], dir);
	bool open2 = opensToward(type[nr][nc], rot[nr][nc], (dir + 2) % 4);
	return open1 && open2;
}
// Picks a weighted random wire tile and random rotation 
void randomTile(int& type, int& rot)
{
	int pick = rand() % 100;
	if (pick < 30)
	{
		type = TILE_I;
	}
	else if (pick < 65)
	{
		type = TILE_L;
	}
	else if (pick < 90)
	{
		type = TILE_T;
	}
	else
	{
		type = TILE_X;
	}
	rot = rand() % 4;
}
// Copies type and rotation arrays into destination arrays
void copyBoard(const int srcType[][COLS], const int srcRot[][COLS], int dstType[][COLS], int dstRot[][COLS])
{
	for (int r = 0; r < ROWS; r++)
	{
		for (int c = 0; c < COLS; c++)
		{
			dstType[r][c] = srcType[r][c];
			dstRot[r][c] = srcRot[r][c];
		}
	}
}
// Initializes board from layout 
void startLevel(int level, int type[][COLS], int rot[][COLS], int& sourceRow, int& sourceCol)
{
	if (DEV_TEST >= 1 && DEV_TEST <= 4)
	{
		for (int r = 0; r < ROWS; r++)
		{
			for (int c = 0; c < COLS; c++)
			{
				char tCh = TEST_BOARDS[DEV_TEST][r][c * 2];
				char rCh = TEST_BOARDS[DEV_TEST][r][c * 2 + 1];
				if (tCh == 'I') type[r][c] = TILE_I;
				else if (tCh == 'L') type[r][c] = TILE_L;
				else if (tCh == 'T') type[r][c] = TILE_T;
				else if (tCh == 'X') type[r][c] = TILE_X;
				else if (tCh == 'S') { type[r][c] = TILE_S; sourceRow = r; sourceCol = c; }
				else if (tCh == 'B') type[r][c] = TILE_B;
				rot[r][c] = rCh - '0';
			}
		}
		return;
	}
	int tries = 0;
	bool circuit = true;
	bool tempPowered[ROWS][COLS];
	while (circuit == true && tries < MAX_TRIES)
	{
		tries++;
		for (int r = 0; r < ROWS; r++)
		{
			for (int c = 0; c < COLS; c++)
			{
				if (LAYOUTS[level][r][c] == 'S')
				{
					type[r][c] = TILE_S;
					rot[r][c] = 0;
					sourceRow = r;
					sourceCol = c;
				}
				else if (LAYOUTS[level][r][c] == 'B')
				{
					type[r][c] = TILE_B;
					rot[r][c] = 0;
				}
				else
				{
					randomTile(type[r][c], rot[r][c]);
				}
			}
		}
		int batteries = 0;
		findNetwork(type, rot, sourceRow, sourceCol, tempPowered, batteries);
		circuit = (batteries > 0);
	}
}
// Finds all cells powered from source; returns powered wire tiles count
int findNetwork(const int type[][COLS], const int rot[][COLS], int sourceRow, int sourceCol, bool powered[][COLS], int& batteries)
{
	int qRow[ROWS * COLS];
	int qCol[ROWS * COLS];
	int rowchange[4] = { -1, 0, 1, 0 };
	int colchange[4] = { 0, 1, 0, -1 };
	for (int r = 0; r < ROWS; r++)
	{
		for (int c = 0; c < COLS; c++)
		{
			powered[r][c] = false;
		}
	}
	int front = 0;
	int rear = 0;
	powered[sourceRow][sourceCol] = true;
	qRow[rear] = sourceRow;
	qCol[rear] = sourceCol;
	rear++;
	while (front < rear)
	{
		int r = qRow[front];
		int c = qCol[front];
		front++;
		for (int d = 0; d < 4; d++)
		{
			int nr = r + rowchange[d];
			int nc = c + colchange[d];
			if (isInside(nr, nc) && isConnected(type, rot, r, c, d) && powered[nr][nc] == false)
			{
				powered[nr][nc] = true;
				qRow[rear] = nr;
				qCol[rear] = nc;
				rear++;
			}
		}
	}
	int tiles = 0;
	batteries = 0;
	for (int r = 0; r < ROWS; r++)
	{
		for (int c = 0; c < COLS; c++)
		{
			if (powered[r][c] == true)
			{
				if (type[r][c] == TILE_B)
				{
					batteries++;
				}
				else if (type[r][c] != TILE_S)
				{
					tiles++;
				}
			}
		}
	}
	return tiles;
}
// Checks if rotating cell  is valid; sets error message if not
bool checkRotate(const int type[][COLS], int r, int c, char message[])
{
	if (!isInside(r, c))
	{
		strcpy(message, "Row and column must be 1 to 8.");
		return false;
	}
	if (type[r][c] == TILE_S || type[r][c] == TILE_B)
	{
		strcpy(message, "That tile is fixed and cannot be rotated.");
		return false;
	}
	if (type[r][c] == TILE_X)
	{
		strcpy(message, "A cross looks the same in every direction.");
		return false;
	}
	return true;
}
// Checks if swapping in given direction is valid 
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[])
{
	int rowchange[4] = { -1, 0, 1, 0 };
	int colchange[4] = { 0, 1, 0, -1 };
	int r2 = r + rowchange[dir];
	int c2 = c + colchange[dir];
	if (!isInside(r, c) || !isInside(r2, c2))
	{
		strcpy(message, "Both tiles must be on the board.");
		return false;
	}
	if (type[r][c] == TILE_S || type[r][c] == TILE_B ||
		type[r2][c2] == TILE_S || type[r2][c2] == TILE_B)
	{
		strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
		return false;
	}
	bool same = true;
	for (int d = 0; d < 4; d++)
	{
		if (opensToward(type[r][c], rot[r][c], d) != opensToward(type[r2][c2], rot[r2][c2], d))
		{
			same = false;
		}
	}
	if (same == true)
	{
		strcpy(message, "The two tiles are identical.");
		return false;
	}
	return true;
}
// Rotates tile at one quarter turn clockwise
void doRotate(int rot[][COLS], int r, int c)
{
	rot[r][c] = (rot[r][c] + 1) % 4;
}
// Swaps type and rotation between and its neighbour in required direction
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir)
{
	int rowchange[4] = { -1, 0, 1, 0 };
	int colchange[4] = { 0, 1, 0, -1 };
	int r2 = r + rowchange[dir];
	int c2 = c + colchange[dir];
	int tempType = type[r][c];
	type[r][c] = type[r2][c2];
	type[r2][c2] = tempType;
	int tempRot = rot[r][c];
	rot[r][c] = rot[r2][c2];
	rot[r2][c2] = tempRot;
}
// Runs circuit and cascade stages after a move 
int resolveCascades(int type[][COLS], int rot[][COLS], int sourceRow, int sourceCol, int& score, int& bestStage)
{
	bool powered[ROWS][COLS];
	int batteries = 0;
	int tiles = findNetwork(type, rot, sourceRow, sourceCol, powered, batteries);
	int stage = 0;
	while (batteries > 0 && stage < MAX_STAGES)
	{
		stage++;
		int multiplier = (stage < 3) ? stage : 3;
		int points = tiles * 10 * multiplier + batteries * 100;
		score += points;
		if (stage == 1)
		{
			cout << "\nCIRCUIT! ";
		}
		else
		{
			cout << "CASCADE! ";
		}
		cout << "Stage " << stage << " (x" << multiplier << "): "
			<< tiles << " tiles x 10 x" << multiplier
			<< " + " << batteries << " battery x 100 = "
			<< points << " points\n";
		for (int r = 0; r < ROWS; r++)
		{
			for (int c = 0; c < COLS; c++)
			{
				if (powered[r][c] == true && type[r][c] != TILE_S && type[r][c] != TILE_B)
				{
					randomTile(type[r][c], rot[r][c]);
				}
			}
		}
		tiles = findNetwork(type, rot, sourceRow, sourceCol, powered, batteries);
	}
	if (stage > bestStage)
	{
		bestStage = stage;
	}
	return stage;
}
// Searches for moves on the board and writes the best hint message
bool findHint(const int type[][COLS], const int rot[][COLS], int sourceRow, int sourceCol, char message[])
{
	bool curPow[ROWS][COLS];
	int curBatts = 0;
	int bestSize = findNetwork(type, rot, sourceRow, sourceCol, curPow, curBatts);
	bool found = false;
	char hintMove[TOKEN_SIZE] = "";
	char bestMove[TOKEN_SIZE] = "";
	char dummyMsg[LINE_SIZE];
	int copyType[ROWS][COLS];
	int copyRot[ROWS][COLS];
	bool copyPow[ROWS][COLS];
	for (int r = 0; r < ROWS && !found; r++)
	{
		for (int c = 0; c < COLS && !found; c++)
		{
			for (int opt = 0; opt < 3 && !found; opt++)
			{
				copyBoard(type, rot, copyType, copyRot);
				bool legal = false;
				char thisMove[TOKEN_SIZE] = "";
				if (opt == 0 && checkRotate(copyType, r, c, dummyMsg))
				{
					legal = true;
					doRotate(copyRot, r, c);
					sprintf(thisMove, "R %d %d", r + 1, c + 1);
				}
				else if (opt == 1 && checkSwap(copyType, copyRot, r, c, 1, dummyMsg))
				{
					legal = true;
					doSwap(copyType, copyRot, r, c, 1);
					sprintf(thisMove, "S %d %d R", r + 1, c + 1);
				}
				else if (opt == 2 && checkSwap(copyType, copyRot, r, c, 2, dummyMsg))
				{
					legal = true;
					doSwap(copyType, copyRot, r, c, 2);
					sprintf(thisMove, "S %d %d D", r + 1, c + 1);
				}
				if (legal)
				{
					int cBatts = 0;
					int cTiles = findNetwork(copyType, copyRot, sourceRow, sourceCol, copyPow, cBatts);
					if (cBatts > 0)
					{
						found = true;
						strcpy(hintMove, thisMove);
					}
					else if (cTiles > bestSize)
					{
						bestSize = cTiles;
						strcpy(bestMove, thisMove);
					}
				}
			}
		}
	}
	if (found)
	{
		sprintf(message, "Hint: %s completes a circuit.", hintMove);
		return true;
	}
	if (bestMove[0] != '\0')
	{
		sprintf(message, "Hint: %s grows the powered network to %d tiles.", bestMove, bestSize);
		return true;
	}
	strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
	return false;
}
// Prints the game title 
void showTitle()
{
	cout << "====================================================================\n";
	cout << "  C I R C U I T   C A S C A D E\n";
	cout << "  Connect the source to the batteries. Trigger cascades.\n";
	cout << "====================================================================\n";
}
// Draws the 8x8 board with row and column numbers
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS])
{
	cout << "     ";
	for (int c = 1; c <= COLS; c++)
	{
		cout << "  " << c << "  ";
	}
	cout << "\n";
	for (int r = 0; r < ROWS; r++)
	{
		for (int subLine = 1; subLine <= 3; subLine++)
		{
			if (subLine == 2)
				cout << "  " << (r + 1) << "  ";
			else
				cout << "     ";
			for (int c = 0; c < COLS; c++)
			{
				if (subLine == 1)
				{
					cout << (opensToward(type[r][c], rot[r][c], 0) ? "  |  " : "     ");
				}
				else if (subLine == 2)
				{
					char symbol = '+';
					if (type[r][c] == TILE_S) symbol = 'S';
					else if (type[r][c] == TILE_B) symbol = 'B';
					else if (powered[r][c]) symbol = '*';
					else if (type[r][c] == TILE_I) symbol = (rot[r][c] % 2 == 0) ? '|' : '-';
					cout << (opensToward(type[r][c], rot[r][c], 3) ? "--" : "  ");
					cout << symbol;
					cout << (opensToward(type[r][c], rot[r][c], 1) ? "--" : "  ");
				}
				else
				{
					cout << (opensToward(type[r][c], rot[r][c], 2) ? "  |  " : "     ");
				}
			}
			if (subLine == 2)
				cout << "  " << (r + 1);
			cout << "\n";
		}
	}
	cout << "     ";
	for (int c = 1; c <= COLS; c++)
	{
		cout << "  " << c << "  ";
	}
	cout << "\n\n";
}
// Draws the header, board, last message, and command prompt
void displayScreen(int level, const char name[], int movesLeft, int totalMoves, int score, int target, int hintsLeft,
	const int type[][COLS], const int rot[][COLS], const bool powered[][COLS], const char message[])
{
	cout << "\n====================================================================\n";
	cout << "LEVEL " << level << ": " << LEVEL_NAMES[level] << "      Player: " << name << "\n";
	cout << "Moves left: " << movesLeft << "/" << totalMoves
		<< "   Score: " << score << " / " << target
		<< "   Hints: " << hintsLeft << "\n";
	cout << "====================================================================\n\n";
	displayBoard(type, rot, powered);
	cout << message << "\n\n";
	cout << "Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit\n";
	cout << "> ";
}
// Prints the command list and symbols
void showHelp()
{
	cout << "\n--- COMMANDS & SYMBOLS ---\n";
	cout << "R row col      : Rotate tile clockwise (uses 1 move)\n";
	cout << "S row col dir  : Swap tile with U, D, L, or R neighbour (uses 1 move)\n";
	cout << "H              : Hint (free)\n";
	cout << "HELP           : Show command list (free)\n";
	cout << "Q              : Quit level (free)\n";
	cout << "Symbols: S = Source, B = Battery, * = Powered wire, | - + = Unpowered wire\n";
}
// Prints the rules and command list from the main menu
void showHowToPlay()
{
	cout << "\n--- HOW TO PLAY ---\n";
	cout << "Rotate and swap wire tiles to build a path from Source (S) to a Battery (B).\n";
	cout << "When a battery is powered, the circuit clears and scores points.\n";
	cout << "New random tiles replace the cleared wires; if another battery connects, you get a CASCADE!\n";
	showHelp();
}
// Inserts a won score into top-5 table (returns true if added)
bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int& count, const char name[], int score, int level)
{
	if (count == MAX_SCORES && score <= scores[MAX_SCORES - 1])
	{
		return false;
	}
	int pos = 0;
	while (pos < count && scores[pos] >= score)
	{
		pos++;
	}
	if (count < MAX_SCORES)
	{
		count++;
	}
	for (int i = count - 1; i >= pos + 1; i--)
	{
		strcpy(names[i], names[i - 1]);
		scores[i] = scores[i - 1];
		levels[i] = levels[i - 1];
	}
	strcpy(names[pos], name);
	scores[pos] = score;
	levels[pos] = level;
	return true;
}
// Prints the top-5 high score table
void showHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count)
{
	cout << "\n--- HIGH SCORES ---\n";
	if (count == 0)
	{
		cout << "No levels completed yet.\n";
	}
	else
	{
		cout << left << setw(6) << "Rank" << setw(22) << "Name" << setw(10) << "Score" << "Level\n";
		for (int i = 0; i < count; i++)
		{
			cout << left << setw(6) << (i + 1)
				<< setw(22) << names[i]
				<< setw(10) << scores[i]
				<< levels[i] << "\n";
		}
	}
}
// Loads highscores.txt 
bool loadHighScores(char names[][NAME_SIZE], int scores[], int levels[], int& count)
{
	count = 0;
	ifstream in("highscores.txt");
	if (!in)
	{
		return false;
	}
	int fileCount = 0;
	in >> fileCount;
	if (in.fail() || fileCount < 0 || fileCount > MAX_SCORES)
	{
		cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
		return false;
	}
	in.ignore(1000, '\n');
	char tempNames[MAX_SCORES][NAME_SIZE];
	int tempScores[MAX_SCORES];
	int tempLevels[MAX_SCORES];
	for (int i = 0; i < fileCount; i++)
	{
		char nameBuf[LINE_SIZE];
		if (!in.getline(nameBuf, LINE_SIZE))
		{
			cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
			return false;
		}
		trimSpaces(nameBuf);
		if (!isValidName(nameBuf))
		{
			cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
			return false;
		}
		int sc = 0;
		int lv = 0;
		in >> sc >> lv;
		if (in.fail() || sc < 0 || lv < 1 || lv > 3)
		{
			cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
			return false;
		}
		in.ignore(1000, '\n');
		strcpy(tempNames[i], nameBuf);
		tempScores[i] = sc;
		tempLevels[i] = lv;
	}
	for (int i = 0; i < fileCount; i++)
	{
		addHighScore(names, scores, levels, count, tempNames[i], tempScores[i], tempLevels[i]);
	}
	return true;
}
// Saves the high-score table to highscores.txt
void saveHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count)
{
	ofstream out("highscores.txt");
	if (!out)
	{
		return;
	}
	out << count << "\n";
	for (int i = 0; i < count; i++)
	{
		out << names[i] << "\n";
		out << scores[i] << " " << levels[i] << "\n";
	}
}
// Shows the level menu, plays the chosen level and records a winning score
bool playFromMenu(const char name[], char names[][NAME_SIZE], int scores[], int levels[], int& hsCount)
{
	cout << "\nCHOOSE A LEVEL\n";
	for (int lv = 1; lv <= 3; lv++)
	{
		cout << "  " << lv << " " << left << setw(14) << LEVEL_NAMES[lv] << " moves " << setw(4) << LEVEL_MOVES[lv]
			<< " target " << setw(6) << LEVEL_TARGET[lv] << " hints " << LEVEL_HINTS[lv] << "\n";
	}
	cout << "  0 Back\n";

	int level = readMenuChoice(0, 3);
	if (level == -1)
	{
		return false;
	}

	int finalScore = 0;
	if (level != 0 && playLevel(level, name, finalScore) == 1)
	{
		if (addHighScore(names, scores, levels, hsCount, name, finalScore, level))
		{
			cout << "Your score is in the high-score table!\n";
		}
		saveHighScores(names, scores, levels, hsCount);
	}
	return true;
}
// Plays one complete level
// returns 1 on win, 0 on loss, -1 on quit
int playLevel(int level, const char name[], int& finalScore)
{
	int type[ROWS][COLS];
	int rot[ROWS][COLS];
	bool powered[ROWS][COLS];
	int movesLeft = LEVEL_MOVES[level];
	int totalMoves = LEVEL_MOVES[level];
	int target = LEVEL_TARGET[level];
	int hintsLeft = LEVEL_HINTS[level];
	int score = 0;
	int bestStage = 0;
	int cascades = 0;
	int sourceRow = 0;
	int sourceCol = 0;
	startLevel(level, type, rot, sourceRow, sourceCol);
	char message[LINE_SIZE];
	strcpy(message, "OK. Build a path from S to a battery B.");
	char line[LINE_SIZE];
	char word[MAX_TOKENS][TOKEN_SIZE];
	while (true)
	{
		int batts = 0;
		findNetwork(type, rot, sourceRow, sourceCol, powered, batts);
		displayScreen(level, name, movesLeft, totalMoves, score, target, hintsLeft, type, rot, powered, message);
		if (!readLine(line))
		{
			return -1;
		}
		int count = splitTokens(line, word);
		for (int i = 0; i < count; i++)
		{
			toUpperText(word[i]);
		}
		if (count == 0)
		{
			strcpy(message, "Type a command. HELP shows the list.");
			continue;
		}
		bool acceptedMove = false;
		if (strcmp(word[0], "R") == 0 || strcmp(word[0], "ROTATE") == 0)
		{
			int r = 0, c = 0;
			if (count != 3 || !parseInt(word[1], r) || !parseInt(word[2], c))
			{
				strcpy(message, "Usage: R row col");
				continue;
			}
			if (!checkRotate(type, r - 1, c - 1, message))
			{
				continue;
			}
			doRotate(rot, r - 1, c - 1);
			sprintf(message, "OK. Rotated the tile at row %d, column %d.", r, c);
			acceptedMove = true;
		}
		else if (strcmp(word[0], "S") == 0 || strcmp(word[0], "SWAP") == 0)
		{
			int r = 0, c = 0;
			int dir = (count == 4) ? parseDirection(word[3]) : -1;
			if (count != 4 || !parseInt(word[1], r) || !parseInt(word[2], c) || dir == -1)
			{
				strcpy(message, "Usage: S row col U/D/L/R");
				continue;
			}
			if (!checkSwap(type, rot, r - 1, c - 1, dir, message))
			{
				continue;
			}
			doSwap(type, rot, r - 1, c - 1, dir);
			int rowchange[4] = { -1, 0, 1, 0 };
			int colchange[4] = { 0, 1, 0, -1 };
			sprintf(message, "OK. Swapped (%d,%d) with (%d,%d).", r, c, r + rowchange[dir], c + colchange[dir]);
			acceptedMove = true;
		}
		else if (strcmp(word[0], "H") == 0 || strcmp(word[0], "HINT") == 0)
		{
			if (hintsLeft == 0)
			{
				strcpy(message, "No hints left in this level.");
			}
			else
			{
				hintsLeft--;
				findHint(type, rot, sourceRow, sourceCol, message);
			}
			continue;
		}
		else if (strcmp(word[0], "HELP") == 0)
		{
			showHelp();
			strcpy(message, "OK. Help shown.");
			continue;
		}
		else if (strcmp(word[0], "Q") == 0 || strcmp(word[0], "QUIT") == 0)
		{
			cout << "Quit this level? Your score will not be saved. (Y/N): ";
			char ans[LINE_SIZE];
			if (!readLine(ans))
			{
				return -1;
			}
			trimSpaces(ans);
			toUpperText(ans);
			if (strcmp(ans, "Y") == 0 || strcmp(ans, "YES") == 0)
			{
				return -1;
			}
			strcpy(message, "OK. Back to the game.");
			continue;
		}
		else
		{
			strcpy(message, "Unknown command. Type HELP for the list.");
			continue;
		}
		if (acceptedMove)
		{
			movesLeft--;
			int stage = resolveCascades(type, rot, sourceRow, sourceCol, score, bestStage);
			if (stage == 0)
			{
				strcat(message, " No circuit yet.");
			}
			if (stage >= 2)
			{
				cascades++;
			}
			if (score >= target)
			{
				int bonus = movesLeft * 10;
				score += bonus;
				cout << "\n*** LEVEL COMPLETE! ***\n";
				cout << "Score: " << (score - bonus) << " + Bonus: " << bonus
					<< " (" << movesLeft << " moves left x 10) = " << score << "\n";
				cout << "Moves used: " << (totalMoves - movesLeft)
					<< "   Best stage: " << bestStage
					<< "   Cascades: " << cascades << "\n";
				finalScore = score;
				return 1;
			}
			else if (movesLeft == 0)
			{
				cout << "\n*** OUT OF MOVES ***\n";
				cout << "Final score: " << score << "   Target: " << target << "\n";
				finalScore = score;
				return 0;
			}
		}
	}
}