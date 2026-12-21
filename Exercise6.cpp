#include "Exercise6.h"


vector<vector<Cell>> Exercise6::GenerateGrid(int rows, int columns)
{
	vector<vector<Cell>> matrix(rows, vector<Cell>(columns));
	for (int row = 0; row < rows; row++) {
		for (int column = 0; column < columns; column++) {
			matrix[row][column] = Cell(true);
		}
	}
	return matrix;
}

void Exercise6::DisplayGrid()
{
	for (int row = 0; row < currentGrid.size(); row++) {
		for (int column = 0; column < currentGrid[row].size(); column++) {
			printf("%d", currentGrid[row][column].isAlive);
		}
		printf("\n");
	}
}

void Exercise6::Start()
{
	currentGrid = GenerateGrid(20, 50);
	DisplayGrid();
}

void Cell::CheckSurroundings()
{
}
