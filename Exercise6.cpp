#include "Exercise6.h"
#include <thread>

vector<vector<Cell>> Exercise6::GenerateGrid(int rows, int columns)
{
	vector<vector<Cell>> matrix(rows, vector<Cell>(columns));
	for (int row = 0; row < rows; row++) {
		for (int column = 0; column < columns; column++) {
			bool isAlive = (rand() % 100) < initialAlivePercentage;
			matrix[row][column] = Cell(isAlive);
		}
	}
	return matrix;
}

void Exercise6::DisplayGrid()
{
	system("cls");

	for (int row = 0; row < currentGrid.size(); row++) {
		for (int column = 0; column < currentGrid[row].size(); column++) {
			if (currentGrid[row][column].isAlive) {
				printf("%s", "X");
			}
			else {
				printf("%s", " ");
			}
		}
		printf("\n");
	}
}

int Exercise6::CountAliveCells()
{
	int aliveCells = 0;

	#pragma omp parallel num_threads(threadAmount)
	{
		#pragma omp for collapse(2) reduction(+:aliveCells)
		for (int row = 0; row < currentGrid.size(); row++) {
			for (int column = 0; column < currentGrid[row].size(); column++) {
				if (currentGrid[row][column].isAlive) {
					aliveCells += 1;
				}
			}
		}
	}
	printf("\n --------------- Cells alive: %i ---------------\n", aliveCells);
	return aliveCells;
}

void Exercise6::Start()
{
	cout << "Insert thread amount" << endl;
	cin >> threadAmount;
	cout << "Enter Grid Rows" << endl;
	cin >> gridSizeX;
	cout << "Enter Grid Columns" << endl;
	cin >> gridSizeY;


	currentGrid = GenerateGrid(gridSizeX, gridSizeY);
	DisplayGrid();

	while (CountAliveCells() > 0)
	{
		this_thread::sleep_for(chrono::milliseconds(iterationTimeMs));

		const vector<vector<Cell>> gridCopy = currentGrid;
		
		#pragma omp parallel num_threads(threadAmount)
		{
			#pragma omp for collapse(2)
			for (int row = 0; row < currentGrid.size(); row++) {
				for (int column = 0; column < currentGrid[row].size(); column++) {
					currentGrid[row][column].CheckSurroundings(gridCopy, row, column);
				}
			}
		}

		if (currentGrid == gridCopy) {
			printf("No changes detected");
			break;
		}

		DisplayGrid();
	}
	printf("============== Game Ended ==============");
}



void Cell::CheckSurroundings(const vector<vector<Cell>>& mainGrid, const int cellRow, const int cellCol)
{
	int aliveNeighbors = 0;

	for (int row = 0; row < mainGrid.size(); row++) {
		for (int column = 0; column < mainGrid[row].size(); column++) {
			if (row == cellRow && (column == cellCol + 1 || column == cellCol - 1)) {
				if(mainGrid[row][column].isAlive) aliveNeighbors += 1;
			}
			else if (column == cellCol && (row == cellRow + 1 || row == cellRow - 1)) {
				if (mainGrid[row][column].isAlive) aliveNeighbors += 1;
			}
			else if (column == cellCol - 1 && (row == cellRow + 1 || row == cellRow - 1)) {
				if (mainGrid[row][column].isAlive) aliveNeighbors += 1;
			}
			else if (column == cellCol + 1 && (row == cellRow + 1 || row == cellRow - 1)) {
				if (mainGrid[row][column].isAlive) aliveNeighbors += 1;
			}
		}
	}



	if (isAlive) {
		if (aliveNeighbors < 2) {
			isAlive = false;
		}
		else if (aliveNeighbors > 1 && aliveNeighbors < 4) {
			isAlive = true;
		}
		else if (aliveNeighbors > 3) {
			isAlive = false;
		}
	}
	else {
		if (aliveNeighbors == 3) {
			isAlive = true;
		}
	}
}
