#pragma once
#include <iostream>
#include <omp.h>
#include <vector>
#include <chrono>
using namespace std;

class Cell
{
	public:
		Cell(bool isAlive = false) 
		{
			this->isAlive = isAlive;
		};
		~Cell() {};

		bool operator==(const Cell& other) const {
			return isAlive == other.isAlive;
		};

		void CheckSurroundings(const vector<vector<Cell>>& currentGrid, const int row, const int col);
		bool isAlive = false;
};

class Exercise6
{
	private:
		vector<vector<Cell>> GenerateGrid(int rows, int columns);
		void DisplayGrid();
		int CountAliveCells();

		vector<vector<Cell>> currentGrid;
		int gridSizeX = 20;
		int gridSizeY = 50;
		int initialAlivePercentage = 20;
		static constexpr int iterationTimeMs = 300;
		int threadAmount = 5;

	public:
		void Start();
};