#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include "colors.h"
#include "tools.h"
#include "ui.c"

int main(void)
{
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 450;

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Paint App");

	HideCursor();

	RenderTexture2D target = LoadRenderTexture(SCREEN_WIDTH, SCREEN_HEIGHT);
	BeginTextureMode(target);
	ClearBackground(RAYWHITE);
	EndTextureMode();

	int penSize = getThickness();
	int colorIndex = 20; // sets black as default color
	int shapeType = 0;
	setSelectedColor(colorIndex);
	Vector2 lastPos = GetMousePosition();

	while (!WindowShouldClose())
	{
		Vector2 pos = GetMousePosition();
		drawPanels(false, target);

		// cycle palette colors with left/right arrows
		if (IsKeyPressed(KEY_RIGHT)) {
			colorIndex = (colorIndex + 1) % getColorCount();
			setSelectedColor(colorIndex);
		}
		if (IsKeyPressed(KEY_LEFT)) {
			colorIndex = (colorIndex - 1 + getColorCount()) % getColorCount();
			setSelectedColor(colorIndex);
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
		if (IsKeyPressed(KEY_L)){
			LoadFunction(target);
		}

		if (IsKeyPressed(KEY_COMMA)) {
			setThickness(penSize - 1);
		}
		if (IsKeyPressed(KEY_PERIOD)) {
			setThickness(penSize + 1);
		}
		
		Color activeColor = getSelectedColor();
		penSize = getThickness();

		if (CheckCollisionPointRec(pos, getCanvasRegion())) {
			BeginTextureMode(target);

			switch (getActiveTool()) {
				case 0:
					// pen mode
					if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
						lastPos = pos;
					}
					if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
						// connect lastPos to pos to avoid gaps
						DrawCircleV(lastPos, penSize / 2.0f, activeColor);
						DrawCircleV(pos, penSize / 2.0f, activeColor);
						DrawLineEx(lastPos, pos, penSize, activeColor);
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
						DrawCircleV(lastPos, penSize / 2.0f, RAYWHITE);
						DrawCircleV(pos, penSize / 2.0f, RAYWHITE);
						DrawLineEx(lastPos, pos, penSize, RAYWHITE);
						lastPos = pos;
					}
					break;
				case 2:
					// shape mode
					updateShapeTool(&target, pos, shapeType, activeColor);
					break;
				case 3:
					// line mode
					updateShapeTool(&target, pos, 2, activeColor);
					break;
				case 4:
					// fill mode
					if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
						fill(target.texture, (int)pos.x, (int)pos.y, activeColor);
					}
					break;
				case 5:
					// color picker
					if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
						Color color = pick(target.texture, (int)pos.x, (int)pos.y);
						for (int i = 0; i < getColorCount(); i++) {
							if (ColorIsEqual(color, getColorPalette(i))) {
								setSelectedColor(i);
								break;
							}
						}
					}
					break;
				default:
					printf("Invalid Mode\n");
					break;
			}

			EndTextureMode();
		}

		BeginDrawing();

		ClearBackground(RAYWHITE);

		DrawTextureRec(target.texture, (Rectangle){ 0, 0, (float)target.texture.width, (float)-target.texture.height }, (Vector2){ 0, 0 }, WHITE);

		drawPanels(true, target);
		if (CheckCollisionPointRec(pos, getCanvasRegion())) {
			if (getActiveTool() == 0) {
				DrawCircle(pos.x, pos.y, penSize / 2.0f, activeColor);
			} else if (getActiveTool() == 1) {
				DrawCircleLines(pos.x, pos.y, penSize / 2.0f, RAYWHITE);
			}
		}

		EndDrawing();
	}

    CloseWindow();

    return 0;
}
