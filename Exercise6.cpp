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
	for (int row = 0; row < currentGrid.size(); row++) {
		for (int column = 0; column < currentGrid[row].size(); column++) {
			if (currentGrid[row][column].isAlive) {
				aliveCells += 1;
			}
		}
	};
	printf("\n --------------- Cells alive: %i ---------------\n", aliveCells);
	return aliveCells;
}

void Exercise6::Start()
{
	currentGrid = GenerateGrid(gridSizeX, gridSizeY);
	DisplayGrid();

	while (CountAliveCells() > 0)
	{
		this_thread::sleep_for(chrono::seconds(1));
		
		for (int row = 0; row < currentGrid.size(); row++) {
			for (int column = 0; column < currentGrid[row].size(); column++) {
				currentGrid[row][column].CheckSurroundings(row, column);
			}
		};
	}
	printf("Game Ended");
}



void Cell::CheckSurroundings(int row, int col)
{
	int aliveNeighbors = 0; //TODO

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
