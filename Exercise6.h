#pragma once
#include <iostream>
#include <omp.h>
#include <vector>
using namespace std;

class Cell
{
	public:
		Cell(bool isAlive = false) 
		{
			this->isAlive = isAlive;
		};
		~Cell() {};

		void CheckSurroundings();
		bool isAlive = false;
};

class Exercise6
{
	private:
		vector<vector<Cell>> GenerateGrid(int rows, int columns);
		void DisplayGrid();

		vector<vector<Cell>> currentGrid;

	public:
		void Start();
};