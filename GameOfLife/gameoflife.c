#include "raylib.h"
#include <stdio.h>
#define width 1200
#define height 800
#define cellSize 25
#define rows (height / cellSize)
#define cols (width / cellSize)

int grid[rows][cols];
int nextgrid[rows][cols];

void drawGrid() {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (grid[i][j] == 1) {
				DrawRectangle(j * cellSize, i * cellSize, cellSize-1, cellSize-1, WHITE);
			}
			else {
				DrawRectangle(j * cellSize, i * cellSize, cellSize-1, cellSize-1, BLACK);

			}
		}

	}
}

int countNeighbors(int row, int col) {
	int neighbors = 0;
	for (int i = - 1; i <  2; i++) {
		for (int j = - 1; j <  2; j++) {
			if (i == 0 && j == 0) {
				continue;
			}
			int newrow = row + i;
			int newcol = col + j;
			if (newrow >= 0 && newrow < rows && newcol >= 0 && newcol < cols) {
				if (grid[newrow][newcol] == 1) {
					neighbors++;
				}
			}

		}
	}
	return neighbors;
}
void updateGrid() {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			int neighbors = countNeighbors(i, j);

			if (grid[i][j] == 1) {
				if (neighbors < 2 || neighbors > 3) {
					nextgrid[i][j] = 0;
				}
				else
				{
					nextgrid[i][j] = 1;
				}
			}
			else {
				if (neighbors == 3) {
					nextgrid[i][j] = 1;
				}
				else {
					nextgrid[i][j] = 0;
				}
			}
		}
	}
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			grid[i][j] = nextgrid[i][j];
		}
	}

}

	int main() {

		Color gray = { 29, 29, 29, 255 };


		InitWindow(width, height, "Game of Life");
		SetTargetFPS(60);
		bool run = false;

		while (!WindowShouldClose())
		{
			BeginDrawing();
			ClearBackground(gray);
			drawGrid();

			if (IsKeyPressed(KEY_SPACE)) {
				run = !run;
			}
			if (run==true) {
			updateGrid();
			}
			if (run == false) {

				if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
					int mouserows = GetMouseY() / cellSize;
					int mousecols = GetMouseX() / cellSize;

					if (mouserows >= 0 && mouserows < rows && mousecols >= 0 && mousecols < cols) {
						grid[mouserows][mousecols] = 1;
					}

				}
			}
			EndDrawing();
		}
		CloseWindow();
		return 0;
	}
		