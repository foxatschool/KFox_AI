#include "raylib.h"
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

#include <vector>


const int screenWidth = 800;
const int screenHeight = 800;

const int gridWidth = 80;
const int gridHeight = 80;

const float cellWidth = screenWidth / (float)gridWidth;
const float cellHeight = screenHeight / (float)gridHeight;

float timeBetweenFrames = 0.1f;

using Cells = std::vector<bool>;

bool ReadCell(int x, int y, const Cells& cells)
{
	if (x < 0) x = gridWidth - 1;
	else if (x > gridWidth - 1) x = 0;

	if (y < 0) y = gridHeight - 1;
	else if (y > gridHeight) y = 0;

	return cells[x + (y * gridWidth)];
}

void WriteCell(int x, int y, Cells& cells, bool value)
{
	cells[x + (y * gridWidth)] = value;
}

void RandomizeCells(Cells& cells)
{
	for (int i = 0; i < cells.size(); i++)
	{
		cells[i] = GetRandomValue(0, 1);
	}
}

int countLiveNeigbors(int x, int y, const Cells& cells)
{
	int count = 0;

	if (ReadCell(x - 1, y - 1, cells)) count++;
	if (ReadCell(x - 0, y - 1, cells)) count++;
	if (ReadCell(x + 1, y - 1, cells)) count++;

	if (ReadCell(x - 1, y - 0, cells)) count++;
	if (ReadCell(x + 1, y - 0, cells)) count++;

	if (ReadCell(x - 1, y + 1, cells)) count++;
	if (ReadCell(x - 0, y + 1, cells)) count++;
	if (ReadCell(x + 1, y + 1, cells)) count++;

	return count;
}

static long lastTime = 0;
static double GetDeltaTime()
{
	long now = GetTime(); // GetTime() returns seconds as float, convert to ms
	double deltaTime = (now - lastTime);
	lastTime = now;
	return deltaTime;
}

int main ()
{
	

	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(screenWidth, screenHeight, "Game Of Life");

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");

	Cells currentGeneration(gridWidth * gridHeight);
	Cells nextGeneration(gridWidth * gridHeight);
	
	//RandomizeCells(currentGeneration);
	
	WriteCell(4, 2, currentGeneration, true);
	WriteCell(4, 3, currentGeneration, true);
	WriteCell(4, 4, currentGeneration, true);
	WriteCell(3, 4, currentGeneration, true);
	WriteCell(2, 3, currentGeneration, true);

	WriteCell(40, 10, currentGeneration, true);
	WriteCell(40, 11, currentGeneration, true);
	WriteCell(41, 10, currentGeneration, true);
	WriteCell(41, 11, currentGeneration, true);

	WriteCell(70, 70, currentGeneration, true);
	WriteCell(70, 71, currentGeneration, true);
	WriteCell(70, 72, currentGeneration, true);

	WriteCell(0, 80, currentGeneration, true);

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		std::fill(nextGeneration.begin(), nextGeneration.end(), false);
		// drawing
		BeginDrawing();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(BLACK);

		for (int y = 0; y < gridHeight - 1; y++)
		{
			for (int x = 0; x < gridWidth; x++)
			{
				if (ReadCell(x, y, currentGeneration) && countLiveNeigbors(x,y, currentGeneration) == 2 || countLiveNeigbors(x,y, currentGeneration) == 3)
				{
					WriteCell(x, y, nextGeneration, true);
					DrawRectangle((int)(x * cellWidth), (int)(y * cellHeight), cellWidth, cellHeight, WHITE);
				}
				else
				{
					WriteCell(x, y, nextGeneration, false);
				}

				if (!ReadCell(x, y, currentGeneration) && countLiveNeigbors(x, y, currentGeneration) == 3)
				{
					WriteCell(x, y, nextGeneration, true);
					DrawRectangle((int)(x * cellWidth), (int)(y * cellHeight), cellWidth, cellHeight, WHITE);
				}
				
			}
		}
		currentGeneration = nextGeneration;


		// draw some text using the default font
		DrawText("Space: Randomize", 40, 20, 20, WHITE);
		DrawFPS(40, 40);
		
		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
		while (timeBetweenFrames > 0)
		{
			timeBetweenFrames -= GetDeltaTime();
		}
		timeBetweenFrames = 0.1f;
	}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}
