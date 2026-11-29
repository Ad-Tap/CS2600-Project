#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include "colors.h"
#include "tools.c"
#include "ui.c"

int main(void)
{
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 450;

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Paint App");

	HideCursor();

	RenderTexture2D target = LoadRenderTexture(SCREEN_WIDTH, SCREEN_HEIGHT);

	int penSize = 2;
	int colorIndex = 0;
	int shapeType = 0;
	setSelectedColor(colorIndex);
	Vector2 lastPos = GetMousePosition();

	while (!WindowShouldClose())
	{
		Vector2 pos = GetMousePosition();
		drawPanels(false);

		// cycle palette colors with left/right arrows
		if (IsKeyPressed(KEY_RIGHT)) {
			colorIndex = (colorIndex + 1) % getColorCount();
			setSelectedColor(colorIndex);
		}
		if (IsKeyPressed(KEY_LEFT)) {
			colorIndex = (colorIndex - 1 + getColorCount()) % getColorCount();
			setSelectedColor(colorIndex);
		}

		// cycle modes with number keys
		if (IsKeyPressed(KEY_ONE)) {
			strcpy(mode, "pen");
			lastPos = pos;
		}
		if (IsKeyPressed(KEY_TWO)) {
			strcpy(mode, "eraser");
		}
		if (IsKeyPressed(KEY_THREE)) {
			strcpy(mode, "shapes");
		}
		if (IsKeyPressed(KEY_FOUR)) {
			strcpy(mode, "line");
		}
		if (IsKeyPressed(KEY_FIVE)) {
			strcpy(mode, "fill");
		}
		// cycle shape types with letters
		if (IsKeyPressed(KEY_Q)) {
			shapeType = 0;
		}
		if (IsKeyPressed(KEY_W)) {
			shapeType = 1;
		}
		if (IsKeyPressed(KEY_E)) {
			shapeType = 2;
		}
		if (IsKeyPressed(KEY_R)) {
			shapeType = 3;
		}

		if (IsKeyPressed(KEY_S)){
			SaveFunction(target);
		}
		
		Color activeColor = getSelectedColor();

		BeginTextureMode(target);

		switch (getActiveTool()) {
			case 0: 
				// pen mode
				if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					lastPos = pos;
				}
				if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
					// connect lastPos to pos to avoid gaps
					DrawLineEx(lastPos, pos, penSize * 2.0f, activeColor);
					lastPos = pos;
				}
				break;
			case 1:
				// eraser
				if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					lastPos = pos;
				}
				if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
					// connect lastPos to pos to avoid gaps
					DrawLineEx(lastPos, pos, penSize * 2.0f, RAYWHITE);
					lastPos = pos;
				}
				break;
			case 2:
				// shape mode
				updateShapeTool(&target, pos, shapeType, activeColor);
				break;
			case 4:
				// fill mode
				if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
					fill(target.texture, (int)pos.x, (int)pos.y, activeColor);
				}
				break;
			default: 
				printf("Invalid Mode\n");
				break;
		}

		EndTextureMode();

		BeginDrawing();

		ClearBackground(RAYWHITE);

		DrawTextureRec(target.texture, (Rectangle){ 0, 0, (float)target.texture.width, (float)-target.texture.height }, (Vector2){ 0, 0 }, WHITE);

		drawPanels(true);
		DrawCircle(pos.x, pos.y, penSize, activeColor);

		EndDrawing();
	}

    CloseWindow();

    return 0;
}
