#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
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
const int DEV_TEST = 0;

const int TILE_I = 0;
const int TILE_L = 1;
const int TILE_T = 2;
const int TILE_X = 3;
const int TILE_S = 4;
const int TILE_B = 5;

// directions : 0 = Up, 1 = Right, 2 = Down, 3 = Left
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
int main()
{
	srand((unsigned)time(0));
	char name[NAME_SIZE];
	char line[LINE_SIZE];
	char message[LINE_SIZE];
	bool valid = false;
	int letters = 0;
	int choice = -1;
	int level = 0;
	bool ok = false;
	char names[MAX_SCORES][NAME_SIZE];
	int scores[MAX_SCORES];
	int levels[MAX_SCORES];
	int hsCount = 0;
	int type[ROWS][COLS];
	int rotation[ROWS][COLS];
	bool powered[ROWS][COLS];
	int qRow[ROWS * COLS];
	int qCol[ROWS * COLS];
	int rowchange[4] = { -1, 0, 1, 0 };
	int colchange[4] = { 0, 1, 0, -1 };
	cout << "====================================================================\n";
	cout << "  C I R C U I T   C A S C A D E\n";
	cout << "  Connect the source to the batteries. Trigger cascades.\n";
	cout << "====================================================================\n";

	//  NAME INPUT 
	valid = false;
	while (valid == false)
	{
		cout << "Enter your name: ";
		if (!cin.getline(line, LINE_SIZE))
		{
			return 0;
		}
		// remove spaces from start and end
		int start = 0;
		int end = (int)strlen(line) - 1;
		while (start <= end && line[start] == ' ')
		{
			start++;
		}
		while (end >= start && line[end] == ' ')
		{
			end--;
		}
		int len = end - start + 1;
		valid = true;
		letters = 0;
		//check the length 
		if (len < 1 || len > 20)
		{
			valid = false;
			len = 0;
		}
		for (int i = 0; i < len; i++)
		{
			name[i] = line[start + i];
		}
		name[len] = '\0';
		for (int i = 0; i < len; i++)
		{
			bool isLetter = (name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z');
			bool isDigit = (name[i] >= '0' && name[i] <= '9');
			bool isSpace = (name[i] == ' ');
			if (!isLetter && !isDigit && !isSpace)
			{
				valid = false;
			}
			if (isLetter)
			{
				letters = letters + 1;
			}
		}
		if (letters < 1)
		{
			valid = false;
		}
		if (valid == false)
		{
			cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
		}
	}
	cout << "Welcome, " << name << "!\n";
	choice = -1;
	// MAIN MENU 
	while (choice != 0)
	{
		cout << "\nMAIN MENU\n";
		cout << "  1 Play a level\n";
		cout << "  2 How to play\n";
		cout << "  3 High scores\n";
		cout << "  0 Exit\n";
		ok = false;
		while (ok == false)
		{
			cout << "Choice: ";
			if (!cin.getline(line, LINE_SIZE))
			{
				return 0;
			}
			int s = 0;
			int e = (int)strlen(line) - 1;
			while (s <= e && line[s] == ' ')
			{
				s++;
			}
			while (e >= s && line[e] == ' ')
			{
				e--;
			}
			int len = e - s + 1;
			int digits = 0;
			for (int i = s; i <= e; i++)
			{
				if (line[i] >= '0' && line[i] <= '9')
				{
					digits++;
				}
			}
			if (len <= 0 || digits != len)
			{
				cout << "Please type a number.\n";
			}
			else
			{
				int val = 0;
				for (int i = s; i <= e; i++)
				{
					if (val < 100)
					{
						val = val * 10 + (line[i] - '0');
					}
				}
				if (val < 0 || val > 3)
				{
					cout << "Please choose a number from 0 to 3.\n";
				}
				else
				{
					choice = val;
					ok = true;
				}
			}
		}
		if (choice == 1)
		{
			//  LEVEL MENU 
			cout << "\nCHOOSE A LEVEL\n";
			for (int lv = 1; lv <= 3; lv++)
			{
				cout << "  " << lv << " " << left << setw(14) << LEVEL_NAMES[lv]
					<< " moves " << setw(4) << LEVEL_MOVES[lv]
					<< " target " << setw(6) << LEVEL_TARGET[lv]
					<< " hints " << LEVEL_HINTS[lv] << "\n";
			}
			cout << "  0 Back\n";
			ok = false;
			while (ok == false)
			{
				cout << "Choice: ";
				if (!cin.getline(line, LINE_SIZE))
				{
					return 0;
				}
				int s = 0;
				int e = (int)strlen(line) - 1;
				while (s <= e && line[s] == ' ')
				{
					s++;
				}
				while (e >= s && line[e] == ' ')
				{
					e--;
				}
				int len = e - s + 1;
				int digits = 0;
				for (int i = s; i <= e; i++)
				{
					if (line[i] >= '0' && line[i] <= '9')
					{
						digits++;
					}
				}
				if (len <= 0 || digits != len)
				{
					cout << "Please type a number.\n";
				}
				else
				{
					int val = 0;
					for (int i = s; i <= e; i++)
					{
						if (val < 100)
						{
							val = val * 10 + (line[i] - '0');
						}
					}
					if (val < 0 || val > 3)
					{
						cout << "Please choose a number from 0 to 3.\n";
					}
					else
					{
						level = val;
						ok = true;
					}
				}
			}
			if (level != 0)
			{
				// LEVEL START 
				int movesLeft = LEVEL_MOVES[level];
				int totalMoves = LEVEL_MOVES[level];
				int target = LEVEL_TARGET[level];
				int hintsLeft = LEVEL_HINTS[level];
				int score = 0;
				int bestStage = 0;
				int cascades = 0;
				int sourceRow = 0;
				int sourceCol = 0;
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
							rotation[r][c] = rCh - '0';
						}
					}
				}
				else
				{
					int tries = 0;
					bool circuit = true;
					while (circuit == true && tries < MAX_TRIES)
					{
						tries = tries + 1;
						for (int r = 0; r < ROWS; r++)
						{
							for (int c = 0; c < COLS; c++)
							{
								if (LAYOUTS[level][r][c] == 'S')
								{
									type[r][c] = TILE_S;
									rotation[r][c] = 0;
									sourceRow = r;
									sourceCol = c;
								}
								else if (LAYOUTS[level][r][c] == 'B')
								{
									type[r][c] = TILE_B;
									rotation[r][c] = 0;
								}
								else
								{
									int pick = rand() % 100;
									if (pick < 30)
									{
										type[r][c] = TILE_I;
									}
									else if (pick < 65)
									{
										type[r][c] = TILE_L;
									}
									else if (pick < 90)
									{
										type[r][c] = TILE_T;
									}
									else
									{
										type[r][c] = TILE_X;
									}
									rotation[r][c] = rand() % 4;
								}
							}
						}
						// find the network 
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
								if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS)
								{
									bool open1 = BASE_OPEN[type[r][c]][(d - rotation[r][c] + 4) % 4];
									bool open2 = BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rotation[nr][nc] + 4) % 4];
									if (open1 == true && open2 == true && powered[nr][nc] == false)
									{
										powered[nr][nc] = true;
										qRow[rear] = nr;
										qCol[rear] = nc;
										rear++;
									}
								}
							}
						}
						int batteries = 0;
						for (int r = 0; r < ROWS; r++)
						{
							for (int c = 0; c < COLS; c++)
							{
								if (powered[r][c] == true && type[r][c] == TILE_B)
								{
									batteries = batteries + 1;
								}
							}
						}
						if (batteries > 0)
						{
							circuit = true;
						}
						else
						{
							circuit = false;
						}
					}
				}
				strcpy(message, "OK. Build a path from S to a battery B.");
				bool levelOver = false;
				bool levelWon = false;
				// LEVEL LOOP 
				while (levelOver == false)
				{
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
							if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS)
							{
								bool open1 = BASE_OPEN[type[r][c]][(d - rotation[r][c] + 4) % 4];
								bool open2 = BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rotation[nr][nc] + 4) % 4];
								if (open1 == true && open2 == true && powered[nr][nc] == false)
								{
									powered[nr][nc] = true;
									qRow[rear] = nr;
									qCol[rear] = nc;
									rear++;
								}
							}
						}
					}
					// SHOWING THE SCREEN 
					cout << "\n====================================================================\n";
					cout << "LEVEL " << level << ": " << LEVEL_NAMES[level] << "      Player: " << name << "\n";
					cout << "Moves left: " << movesLeft << "/" << totalMoves
						<< "   Score: " << score << " / " << target
						<< "   Hints: " << hintsLeft << "\n";
					cout << "====================================================================\n\n";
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
							{
								cout << "  " << (r + 1) << "  ";
							}
							else
							{
								cout << "     ";
							}
							for (int c = 0; c < COLS; c++)
							{
								if (subLine == 1)
								{
									if (BASE_OPEN[type[r][c]][(0 - rotation[r][c] + 4) % 4])
									{
										cout << "  |  ";
									}
									else
									{
										cout << "     ";
									}
								}
								else if (subLine == 2)
								{
									char symbol = '+';
									if (type[r][c] == TILE_S)
									{
										symbol = 'S';
									}
									else if (type[r][c] == TILE_B)
									{
										symbol = 'B';
									}
									else if (powered[r][c] == true)
									{
										symbol = '*';
									}
									else if (type[r][c] == TILE_I)
									{
										if (rotation[r][c] % 2 == 0)
										{
											symbol = '|';
										}
										else
										{
											symbol = '-';
										}
									}
									else
									{
										symbol = '+';
									}
									if (BASE_OPEN[type[r][c]][(3 - rotation[r][c] + 4) % 4])
									{
										cout << "--";
									}
									else
									{
										cout << "  ";
									}
									cout << symbol;
									if (BASE_OPEN[type[r][c]][(1 - rotation[r][c] + 4) % 4])
									{
										cout << "--";
									}
									else
									{
										cout << "  ";
									}
								}
								else
								{
									if (BASE_OPEN[type[r][c]][(2 - rotation[r][c] + 4) % 4])
									{
										cout << "  |  ";
									}
									else
									{
										cout << "     ";
									}
								}
							}
							if (subLine == 2)
							{
								cout << "  " << (r + 1);
							}
							cout << "\n";
						}
					}
					cout << "     ";
					for (int c = 1; c <= COLS; c++)
					{
						cout << "  " << c << "  ";
					}
					cout << "\n\n";
					cout << message << "\n\n";
					cout << "Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit\n";
					cout << "> ";
					// READING AND CHECKING COMMANDS 
					if (!cin.getline(line, LINE_SIZE))
					{
						return 0;
					}
					char word[10][30];
					int count = 0;
					int idx = 0;
					int lineLen = (int)strlen(line);
					while (idx < lineLen && count < 10)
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
						while (idx < lineLen && line[idx] != ' ' && wIdx < 29)
						{
							char ch = line[idx];
							if (ch >= 'a' && ch <= 'z')
							{
								ch = (char)(ch - 'a' + 'A');
							}
							word[count][wIdx] = ch;
							wIdx++;
							idx++;
						}
						word[count][wIdx] = '\0';
						count++;
					}
					bool acceptedMove = false;
					if (count == 0)
					{
						strcpy(message, "Type a command. HELP shows the list.");
						continue;
					}
					else if (strcmp(word[0], "R") == 0 || strcmp(word[0], "ROTATE") == 0)
					{
						bool num1Ok = false;
						bool num2Ok = false;
						int r = 0;
						int c = 0;
						if (count == 3)
						{
							num1Ok = true;
							for (int k = 0; word[1][k] != '\0'; k++)
							{
								if (word[1][k] < '0' || word[1][k] > '9')
								{
									num1Ok = false;
								}
								else if (r < 1000)
								{
									r = r * 10 + (word[1][k] - '0');
								}
							}
							num2Ok = true;
							for (int k = 0; word[2][k] != '\0'; k++)
							{
								if (word[2][k] < '0' || word[2][k] > '9')
								{
									num2Ok = false;
								}
								else if (c < 1000)
								{
									c = c * 10 + (word[2][k] - '0');
								}
							}
						}
						if (count != 3 || !num1Ok || !num2Ok)
						{
							strcpy(message, "Usage: R row col");
							continue;
						}
						else if (r < 1 || r > 8 || c < 1 || c > 8)
						{
							strcpy(message, "Row and column must be 1 to 8.");
							continue;
						}
						else if (type[r - 1][c - 1] == TILE_S || type[r - 1][c - 1] == TILE_B)
						{
							strcpy(message, "That tile is fixed and cannot be rotated.");
							continue;
						}
						else if (type[r - 1][c - 1] == TILE_X)
						{
							strcpy(message, "A cross looks the same in every direction.");
							continue;
						}
						else
						{
							rotation[r - 1][c - 1] = (rotation[r - 1][c - 1] + 1) % 4;
							sprintf(message, "OK. Rotated the tile at row %d, column %d.", r, c);
							acceptedMove = true;
						}
					}
					else if (strcmp(word[0], "S") == 0 || strcmp(word[0], "SWAP") == 0)
					{
						bool num1Ok = false;
						bool num2Ok = false;
						bool dirOk = false;
						int r = 0;
						int c = 0;
						if (count == 4)
						{
							num1Ok = true;
							for (int k = 0; word[1][k] != '\0'; k++)
							{
								if (word[1][k] < '0' || word[1][k] > '9')
								{
									num1Ok = false;
								}
								else if (r < 1000)
								{
									r = r * 10 + (word[1][k] - '0');
								}
							}
							num2Ok = true;
							for (int k = 0; word[2][k] != '\0'; k++)
							{
								if (word[2][k] < '0' || word[2][k] > '9')
								{
									num2Ok = false;
								}
								else if (c < 1000)
								{
									c = c * 10 + (word[2][k] - '0');
								}
							}
							if (strcmp(word[3], "U") == 0 || strcmp(word[3], "UP") == 0 ||
								strcmp(word[3], "D") == 0 || strcmp(word[3], "DOWN") == 0 ||
								strcmp(word[3], "L") == 0 || strcmp(word[3], "LEFT") == 0 ||
								strcmp(word[3], "R") == 0 || strcmp(word[3], "RIGHT") == 0)
							{
								dirOk = true;
							}
						}
						if (count != 4 || !num1Ok || !num2Ok || !dirOk)
						{
							strcpy(message, "Usage: S row col U/D/L/R");
							continue;
						}
						else
						{
							char dir = word[3][0];
							int r2 = r;
							int c2 = c;
							if (dir == 'U')
							{
								r2 = r - 1;
							}
							if (dir == 'D')
							{
								r2 = r + 1;
							}
							if (dir == 'L')
							{
								c2 = c - 1;
							}
							if (dir == 'R')
							{
								c2 = c + 1;
							}
							if (r < 1 || r > 8 || c < 1 || c > 8 ||
								r2 < 1 || r2 > 8 || c2 < 1 || c2 > 8)
							{
								strcpy(message, "Both tiles must be on the board.");
								continue;
							}
							else if (type[r - 1][c - 1] == TILE_S || type[r - 1][c - 1] == TILE_B ||
								type[r2 - 1][c2 - 1] == TILE_S || type[r2 - 1][c2 - 1] == TILE_B)
							{
								strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
								continue;
							}
							else
							{
								bool same = true;
								for (int d = 0; d <= 3; d++)
								{
									bool o1 = BASE_OPEN[type[r - 1][c - 1]][(d - rotation[r - 1][c - 1] + 4) % 4];
									bool o2 = BASE_OPEN[type[r2 - 1][c2 - 1]][(d - rotation[r2 - 1][c2 - 1] + 4) % 4];
									if (o1 != o2)
									{
										same = false;
									}
								}
								if (same == true)
								{
									strcpy(message, "The two tiles are identical.");
									continue;
								}
								else
								{
									int tempType = type[r - 1][c - 1];
									type[r - 1][c - 1] = type[r2 - 1][c2 - 1];
									type[r2 - 1][c2 - 1] = tempType;
									int tempRot = rotation[r - 1][c - 1];
									rotation[r - 1][c - 1] = rotation[r2 - 1][c2 - 1];
									rotation[r2 - 1][c2 - 1] = tempRot;
									sprintf(message, "OK. Swapped (%d,%d) with (%d,%d).", r, c, r2, c2);
									acceptedMove = true;
								}
							}
						}
					}
					else if (strcmp(word[0], "H") == 0 || strcmp(word[0], "HINT") == 0)
					{
						// HINT 
						if (hintsLeft == 0)
						{
							strcpy(message, "No hints left in this level.");
						}
						else
						{
							hintsLeft = hintsLeft - 1;
							int tiles = 0;
							for (int r = 0; r < ROWS; r++)
							{
								for (int c = 0; c < COLS; c++)
								{
									if (powered[r][c] == true && type[r][c] != TILE_S && type[r][c] != TILE_B)
									{
										tiles = tiles + 1;
									}
								}
							}
							int bestSize = tiles;
							bool found = false;
							char hintMove[30] = "";
							char bestMove[30] = "";
							int copyType[ROWS][COLS];
							int copyRot[ROWS][COLS];
							bool copyPow[ROWS][COLS];
							for (int r = 0; r < ROWS; r++)
							{
								for (int c = 0; c < COLS; c++)
								{
									// 0 = rotate, 1 = swap right, 2 = swap down
									for (int moveOpt = 0; moveOpt < 3; moveOpt++)
									{
										bool legal = false;
										char thisMove[30] = "";
										for (int i = 0; i < ROWS; i++)
										{
											for (int j = 0; j < COLS; j++)
											{
												copyType[i][j] = type[i][j];
												copyRot[i][j] = rotation[i][j];
											}
										}
										if (moveOpt == 0)
										{
											if (copyType[r][c] != TILE_S && copyType[r][c] != TILE_B && copyType[r][c] != TILE_X)
											{
												legal = true;
												copyRot[r][c] = (copyRot[r][c] + 1) % 4;
												sprintf(thisMove, "R %d %d", r + 1, c + 1);
											}
										}
										else if (moveOpt == 1)
										{
											if (c + 1 < COLS &&
												copyType[r][c] != TILE_S && copyType[r][c] != TILE_B &&
												copyType[r][c + 1] != TILE_S && copyType[r][c + 1] != TILE_B)
											{
												bool same = true;
												for (int d = 0; d <= 3; d++)
												{
													bool o1 = BASE_OPEN[copyType[r][c]][(d - copyRot[r][c] + 4) % 4];
													bool o2 = BASE_OPEN[copyType[r][c + 1]][(d - copyRot[r][c + 1] + 4) % 4];
													if (o1 != o2)
													{
														same = false;
													}
												}
												if (same == false)
												{
													legal = true;
													int tt = copyType[r][c];
													copyType[r][c] = copyType[r][c + 1];
													copyType[r][c + 1] = tt;
													int tr = copyRot[r][c];
													copyRot[r][c] = copyRot[r][c + 1];
													copyRot[r][c + 1] = tr;
													sprintf(thisMove, "S %d %d R", r + 1, c + 1);
												}
											}
										}
										else if (moveOpt == 2)
										{
											if (r + 1 < ROWS &&
												copyType[r][c] != TILE_S && copyType[r][c] != TILE_B &&
												copyType[r + 1][c] != TILE_S && copyType[r + 1][c] != TILE_B)
											{
												bool same = true;
												for (int d = 0; d <= 3; d++)
												{
													bool o1 = BASE_OPEN[copyType[r][c]][(d - copyRot[r][c] + 4) % 4];
													bool o2 = BASE_OPEN[copyType[r + 1][c]][(d - copyRot[r + 1][c] + 4) % 4];
													if (o1 != o2)
													{
														same = false;
													}
												}
												if (same == false)
												{
													legal = true;
													int tt = copyType[r][c];
													copyType[r][c] = copyType[r + 1][c];
													copyType[r + 1][c] = tt;
													int tr = copyRot[r][c];
													copyRot[r][c] = copyRot[r + 1][c];
													copyRot[r + 1][c] = tr;
													sprintf(thisMove, "S %d %d D", r + 1, c + 1);
												}
											}
										}
										if (found == false && legal == true)
										{
											for (int i = 0; i < ROWS; i++)
											{
												for (int j = 0; j < COLS; j++)
												{
													copyPow[i][j] = false;
												}
											}
											int f = 0;
											int rr = 0;
											copyPow[sourceRow][sourceCol] = true;
											qRow[rr] = sourceRow;
											qCol[rr] = sourceCol;
											rr++;
											while (f < rr)
											{
												int cr = qRow[f];
												int cc = qCol[f];
												f++;
												for (int d = 0; d < 4; d++)
												{
													int nr = cr + rowchange[d];
													int nc = cc + colchange[d];
													if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS)
													{
														bool open1 = BASE_OPEN[copyType[cr][cc]][(d - copyRot[cr][cc] + 4) % 4];
														bool open2 = BASE_OPEN[copyType[nr][nc]][((d + 2) % 4 - copyRot[nr][nc] + 4) % 4];
														if (open1 == true && open2 == true && copyPow[nr][nc] == false)
														{
															copyPow[nr][nc] = true;
															qRow[rr] = nr;
															qCol[rr] = nc;
															rr++;
														}
													}
												}
											}
											int cTiles = 0;
											int cBatteries = 0;
											for (int i = 0; i < ROWS; i++)
											{
												for (int j = 0; j < COLS; j++)
												{
													if (copyPow[i][j] == true)
													{
														if (copyType[i][j] == TILE_B)
														{
															cBatteries = cBatteries + 1;
														}
														else if (copyType[i][j] != TILE_S)
														{
															cTiles = cTiles + 1;
														}
													}
												}
											}
											if (cBatteries > 0)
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
							if (found == true)
							{
								sprintf(message, "Hint: %s completes a circuit.", hintMove);
							}
							else if (bestMove[0] != '\0')
							{
								sprintf(message, "Hint: %s grows the powered network to %d tiles.", bestMove, bestSize);
							}
							else
							{
								strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
							}
						}
						continue;
					}
					else if (strcmp(word[0], "HELP") == 0)
					{
						cout << "\n--- COMMANDS & SYMBOLS ---\n";
						cout << "R row col      : Rotate tile clockwise (uses 1 move)\n";
						cout << "S row col dir  : Swap tile with U, D, L, or R neighbour (uses 1 move)\n";
						cout << "H              : Hint (free)\n";
						cout << "HELP           : Show command list (free)\n";
						cout << "Q              : Quit level (free)\n";
						cout << "Symbols: S = Source, B = Battery, * = Powered wire, | - + = Unpowered wire\n";
						strcpy(message, "OK. Help shown.");
						continue;
					}
					else if (strcmp(word[0], "Q") == 0 || strcmp(word[0], "QUIT") == 0)
					{
						cout << "Quit this level? Your score will not be saved. (Y/N): ";
						char answerLine[LINE_SIZE];
						if (!cin.getline(answerLine, LINE_SIZE))
						{
							return 0;
						}
						int s = 0;
						int e = (int)strlen(answerLine) - 1;
						while (s <= e && answerLine[s] == ' ')
						{
							s++;
						}
						while (e >= s && answerLine[e] == ' ')
						{
							e--;
						}
						char answer[20];
						int aIdx = 0;
						for (int i = s; i <= e && aIdx < 19; i++)
						{
							char ch = answerLine[i];
							if (ch >= 'a' && ch <= 'z')
							{
								ch = (char)(ch - 'a' + 'A');
							}
							answer[aIdx] = ch;
							aIdx++;
						}
						answer[aIdx] = '\0';
						if (strcmp(answer, "Y") == 0 || strcmp(answer, "YES") == 0)
						{
							levelOver = true;
							levelWon = false;
						}
						else
						{
							strcpy(message, "OK. Back to the game.");
						}
						continue;
					}
					else
					{
						strcpy(message, "Unknown command. Type HELP for the list.");
						continue;
					}
					// CASCADE, SCORE, WIN, LOSE 
					if (acceptedMove == true)
					{
						movesLeft = movesLeft - 1;
						int stage = 0;
						for (int r = 0; r < ROWS; r++)
						{
							for (int c = 0; c < COLS; c++)
							{
								powered[r][c] = false;
							}
						}
						front = 0;
						rear = 0;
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
								if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS)
								{
									bool open1 = BASE_OPEN[type[r][c]][(d - rotation[r][c] + 4) % 4];
									bool open2 = BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rotation[nr][nc] + 4) % 4];
									if (open1 == true && open2 == true && powered[nr][nc] == false)
									{
										powered[nr][nc] = true;
										qRow[rear] = nr;
										qCol[rear] = nc;
										rear++;
									}
								}
							}
						}
						int tiles = 0;
						int batteries = 0;
						for (int r = 0; r < ROWS; r++)
						{
							for (int c = 0; c < COLS; c++)
							{
								if (powered[r][c] == true)
								{
									if (type[r][c] == TILE_B)
									{
										batteries = batteries + 1;
									}
									else if (type[r][c] != TILE_S)
									{
										tiles = tiles + 1;
									}
								}
							}
						}
						while (batteries > 0 && stage < MAX_STAGES)
						{
							stage = stage + 1;
							int multiplier = 3;
							if (stage < 3)
							{
								multiplier = stage;
							}
							else
							{
								multiplier = 3;
							}
							int points = tiles * 10 * multiplier + batteries * 100;
							score = score + points;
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
							// replace every powered wire tile with a random tile and rotation
							for (int r = 0; r < ROWS; r++)
							{
								for (int c = 0; c < COLS; c++)
								{
									if (powered[r][c] == true && type[r][c] != TILE_S && type[r][c] != TILE_B)
									{
										int pick = rand() % 100;
										if (pick < 30)
										{
											type[r][c] = TILE_I;
										}
										else if (pick < 65)
										{
											type[r][c] = TILE_L;
										}
										else if (pick < 90)
										{
											type[r][c] = TILE_T;
										}
										else
										{
											type[r][c] = TILE_X;
										}
										rotation[r][c] = rand() % 4;
									}
								}
							}
							for (int r = 0; r < ROWS; r++)
							{
								for (int c = 0; c < COLS; c++)
								{
									powered[r][c] = false;
								}
							}
							front = 0;
							rear = 0;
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
									if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS)
									{
										bool open1 = BASE_OPEN[type[r][c]][(d - rotation[r][c] + 4) % 4];
										bool open2 = BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rotation[nr][nc] + 4) % 4];
										if (open1 == true && open2 == true && powered[nr][nc] == false)
										{
											powered[nr][nc] = true;
											qRow[rear] = nr;
											qCol[rear] = nc;
											rear++;
										}
									}
								}
							}
							tiles = 0;
							batteries = 0;
							for (int r = 0; r < ROWS; r++)
							{
								for (int c = 0; c < COLS; c++)
								{
									if (powered[r][c] == true)
									{
										if (type[r][c] == TILE_B)
										{
											batteries = batteries + 1;
										}
										else if (type[r][c] != TILE_S)
										{
											tiles = tiles + 1;
										}
									}
								}
							}
						}
						if (stage == 0)
						{
							strcat(message, " No circuit yet.");
						}
						if (stage > bestStage)
						{
							bestStage = stage;
						}
						if (stage >= 2)
						{
							cascades = cascades + 1;
						}
						if (score >= target)
						{
							int bonus = movesLeft * 10;
							score = score + bonus;
							cout << "\n*** LEVEL COMPLETE! ***\n";
							cout << "Score: " << (score - bonus) << " + Bonus: " << bonus
								<< " (" << movesLeft << " moves left x 10) = " << score << "\n";
							cout << "Moves used: " << (totalMoves - movesLeft)
								<< "   Best stage: " << bestStage
								<< "   Cascades: " << cascades << "\n";
							levelOver = true;
							levelWon = true;
						}
						else if (movesLeft == 0)
						{
							cout << "\n*** OUT OF MOVES ***\n";
							cout << "Final score: " << score << "   Target: " << target << "\n";
							levelOver = true;
							levelWon = false;
						}
					}
				}
				// INSERT INTO HIGH SCORE TABLE IF WON 
				if (levelWon == true)
				{
					if (hsCount < MAX_SCORES || score > scores[MAX_SCORES - 1])
					{
						int pos = 0;
						while (pos < hsCount && scores[pos] >= score)
						{
							pos = pos + 1;
						}
						if (hsCount < MAX_SCORES)
						{
							hsCount = hsCount + 1;
						}
						for (int i = hsCount - 1; i >= pos + 1; i--)
						{
							strcpy(names[i], names[i - 1]);
							scores[i] = scores[i - 1];
							levels[i] = levels[i - 1];
						}
						strcpy(names[pos], name);
						scores[pos] = score;
						levels[pos] = level;
						cout << "Your score is in the high-score table!\n";
					}
				}
			}
		}
		else if (choice == 2)
		{
			cout << "\n--- HOW TO PLAY ---\n";
			cout << "Rotate and swap wire tiles to build a path from Source (S) to a Battery (B).\n";
			cout << "When a battery is powered, the circuit clears and scores points.\n";
			cout << "New random tiles replace the cleared wires; if another battery connects, you get a CASCADE!\n";
			cout << "Commands:\n";
			cout << "  R row col      - Rotate tile clockwise\n";
			cout << "  S row col dir  - Swap tile with U, D, L, or R neighbour\n";
			cout << "  H              - Get a hint\n";
			cout << "  HELP           - Show command list\n";
			cout << "  Q              - Quit level\n";
		}
		else if (choice == 3)
		{
			//SHOW HIGH SCORES 
			cout << "\n--- HIGH SCORES ---\n";
			if (hsCount == 0)
			{
				cout << "No levels completed yet.\n";
			}
			else
			{
				cout << left << setw(6) << "Rank" << setw(22) << "Name" << setw(10) << "Score" << "Level\n";
				for (int i = 0; i < hsCount; i++)
				{
					cout << left << setw(6) << (i + 1)
						<< setw(22) << names[i]
						<< setw(10) << scores[i]
						<< levels[i] << "\n";
				}
			}
		}
	}
	cout << "Good bye\n";
#ifdef _WIN32
	system("pause");
#endif
	system("pause");
}