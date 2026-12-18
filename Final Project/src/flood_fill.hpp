#include <iostream>
#include <queue>
#include <iomanip>
#include <chrono>
#include <thread>

using namespace std;

// Below arrays detail all eight possible movements
int row[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
int col[] = { -1, 0, 1, -1, 1, -1, 0, 1 };

// check if it is possible to go to pixel (x, y) from the
// current pixel. The function returns false if the pixel
// has a different color, or it's not a valid pixel
bool isSafe(vector<vector<string>> const &mat, int x, int y, string target)
{
	return (x >= 0 && x < mat.size()) && (y >= 0 && y < mat[0].size())
		&& mat[x][y][0] == target[0];
}

// Utility function to print a matrix
void printMatrix(vector<vector<string>> const &mat)
{
	for (int i = 0; i < mat.size(); i++)
	{
		for (int j = 0; j < mat[0].size(); j++) {
			cout << mat[i][j];
		}

		cout << flush << endl;
	}
}

// Flood fill using BFS
vector<vector<pair<int, int>>> floodfill(vector<vector<string>> &mat, int x, int y, string replacement, bool benchmarking)
{
	vector<vector<pair<int, int>>> layers; // will be return value used to store layers of changed array for shrinking later

	// base case
	if (mat.size() == 0) {
		return layers;
	}

	vector<pair<int,int>> temp;
	temp.push_back(pair<int,int>(x,y));
	layers.push_back(temp); // store starting node
	// all the extra stuff above the final push_back line is work needed to avoid a sigfault

	// create a queue and enqueue starting pixel
	queue<pair<int, int>> q;

	// get the target color
	string target = mat[x][y];

	// target color is same as replacement
	if (target == replacement) {
		return layers;
	}
	// moving for the sake of not queuing duplicate entries (isSafe() will return false if it is already replaced)
	mat[x][y] = replacement;
	
	if (!benchmarking) {
		cout << "\033[H"; // set cursor home escape sequence found from here: https://gist.github.com/fnky/458719343aabd01cfb17a3a4f7296797
		printMatrix(mat); // prints specifically the first frame before any growing or shrinking happens
	} 
	
	q.push({x, y});


	// break when the queue becomes empty
	while (!q.empty())
	{
		int currentSize = q.size(); // queue grow based on size of the grid so use it to 

		vector<pair<int, int>> cellsChanged; 
		
		for (int i = 0; i < currentSize; i++) // wraps actions into processing one ring of cells around the current point at a time
		{
			// dequeue front node and process it
			pair<int, int> node = q.front();
			q.pop();

			// (x, y) represents the current pixel
			int x = node.first, y = node.second;
			
			// process all eight adjacent pixels of the current pixel and
			// enqueue each valid pixel
			for (int k = 0; k < 8; k++)
			{
				// if the adjacent pixel at position (x + row[k], y + col[k]) is
				// is valid and has the same color as the current pixel
				if (isSafe(mat, x + row[k], y + col[k], target))
				{
					// moving pixel switching to before queuing so duplicate items are not queued. (isSafe() will return false if it is already replaced)
					mat[x +row[k]][y + col[k]] = replacement;
					
					// enqueue adjacent pixel
					q.push({x + row[k], y + col[k]});

					// store all cells changed in layer
					cellsChanged.push_back(pair<int,int>(x+row[k], y+col[k]));
				}
			}
		}

		if (!cellsChanged.empty()) {
			layers.push_back(cellsChanged); // adds all the cells changed in this set into as a layer
		}

		if (!benchmarking) {
			this_thread::sleep_for(100ms); // https://en.cppreference.com/cpp/thread/sleep_for
			cout << "\033[H";
			printMatrix(mat); // prints after 8 cells have been processed
		} 
		
		
	}

	return layers;
}

void move(vector<vector<string>> &mat, int row, int col, int endRow, int endCol, string block, bool benchmarking) 
{
	if (mat.size() == 0) {
		return; // base case
	}

	mat[row][col] = block; // set starting
	
	if(!benchmarking) {
		this_thread::sleep_for(100ms); // prints starting
		cout << "\033[H"; // cursor home
		printMatrix(mat); 
	}
	

	while (row != endRow || col != endCol) {
		int rowStep = 0;
		int colStep = 0;

		if (row != endRow) { // this and the other both check for which direction to step in
			if (row < endRow) rowStep += 1;
			else if (row > endRow) rowStep += -1;
		}

		if (col != endCol) {
			if (col < endCol) colStep += 1;
			else if (col > endCol) colStep += -1;
		}

		mat[row][col] = " "; // erase the current block
		row += rowStep; // step in the direction
		col += colStep;
		mat[row][col] = block; // replace

		if(!benchmarking) {
			this_thread::sleep_for(100ms); // and then print
			cout << "\033[H"; // cursor home
			printMatrix(mat); 
		}
		
		
	}
}

void shrink(vector<vector<string>> &mat, vector<vector<pair<int, int>>> &layers, int layersLeft, bool benchmarking) // shrinks down grid into just one 1 block from what it grew to
{
	if (layersLeft < 0) layersLeft = 0; // negative layer safety check

	for (int i = (layers.size() - 1); i >= layersLeft; i--) {
		for (pair<int,int> p : layers[i]) {
			mat[p.first][p.second] = " ";
		}
		
		if (!benchmarking) {
			this_thread::sleep_for(100ms);
			cout << "\033[H"; // cursor home
			printMatrix(mat);
		}
		 
	}
}

void growAndShrink(vector<vector<string>> &mat, int x, int y, string replacement) // function meant only for benchmarking
{
	vector<vector<pair<int,int>>> l = floodfill(mat, x, x, replacement, true);
	shrink(mat, l, -1, true); // shrink and wipes block
}


