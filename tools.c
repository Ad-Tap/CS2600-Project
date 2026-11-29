#include "raylib.h"
#include <stdlib.h>

void fill(Texture texture, int x, int y, Color fillColor);
//void fillHelper(Image* image, int x, int y, Color fillColor, Color originalPixelColor);

// Helper function for main function with the logic to build the shapes dynamically
void DrawShapeOnImage(Image *dst, Vector2 start, Vector2 end, int shapeType, Color color){
  // This first converts the screen coordinates to the raylib coordinates
  int x1 = (int)start.x;
  int y1 = (int)start.y;
  int x2 = (int)end.x;
  int y2 = (int)end.y;

  int x = x1;
  int y = y1;
  int width = x2 - x1;
  int height = y2 - y1;
  // This handles the dragging backwards with negative width or height
  if (width < 0){
    x = x2;
    width = -width;
  }
  if (height <0){
    y = y2;
    height = -height;
  }
  switch (shapeType){
    // Rectangles
    case 0:
      ImageDrawRectangle(dst, x, y, width, height, color);
      break;
    // Circles
    case 1:
    {
      int centerX = x + width / 2;
      int centerY = y + height / 2;
      int radius = (width < height ? width: height) / 2;
      ImageDrawCircle(dst, centerX, centerY, radius, color);
    }
    break;
    // Lines
    case 2:
      ImageDrawLine(dst, x1, y1, x2, y2, color);
      break;
    // Triangles
    case 3:
    {
      Vector2 v1 = { x + width / 2.0f, (float)y };
      Vector2 v2 = { (float)x, (float)(y + height) };
      Vector2 v3 = { (float)(x + width), (float)(y + height) };
      ImageDrawTriangle(dst, v1, v2, v3, color);
    }
      break;
    default:
      break;
  }
}

// This function lets us update the shape tool and handles the actual mouse output
void updateShapeTool(RenderTexture2D *target, Vector2 pos, int shapeType, Color color) {
    static Vector2 shapeStart = {0};
    static bool draggingShape = false;

		pos.y = 450 - pos.y; // y coordinates are inverted for images normally so this is neccessary. this works but not a great solution.
	
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        shapeStart = pos;
        draggingShape = true;
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && draggingShape) {
        Image canvasImg = LoadImageFromTexture(target->texture);
        DrawShapeOnImage(&canvasImg, shapeStart, pos, shapeType, color);
        UpdateTexture(target->texture, canvasImg.data);
        UnloadImage(canvasImg);
        draggingShape = false;
    }
}


// new fill, iterative instead of recursive
struct Point{
	int x;
	int y;
	struct Point *next;
};

void fill(Texture texture, int x, int y, Color fillColor) {
	Image image = LoadImageFromTexture(texture);
	y = image.height - y; // convert to coordinate system of image

	Color originalPixelColor = GetImageColor(image, x, y);
	Color *pixel = image.data;
	Color targetPixel = pixel[x + y * (int)image.width];

	// early return if fill is used on pixel of same color
	if (ColorIsEqual(originalPixelColor, fillColor)) {
		UnloadImage(image);
		return;
	}

	// allocate memory for queue
	int maxPixels = image.width * image.height;
	struct Point *startNode = malloc(sizeof(struct Point));
	startNode->x = x;
	startNode->y = y;
	startNode->next = NULL;

	struct Point *head = startNode;
	struct Point *tail = startNode;
	
	while(head != NULL) {
		struct Point *cur = head;
		
		// early return if targetPixel is out of range/memory
		if ((cur->x<0) || (cur->x>=image.width) || (cur->y<0) || (cur->y>=image.height)) {
			head = cur->next;
			free(cur);
			continue;
		}
		
		// check color of self
		if (ColorIsEqual(pixel[cur->x + cur->y * (int)image.width], fillColor) ) { 
			head = cur->next;
			free(cur);
			continue;
		}
		
		// change color of target
		pixel[cur->x + cur->y * (int)image.width] = fillColor;


		// add neighbors to queue
		struct Point *newNodeUp = malloc(sizeof(struct Point));
		newNodeUp->x = (cur->x);
		newNodeUp->y = (cur->y)+1;
		newNodeUp->next = NULL;

		if (head == NULL) { // if queue is empty
			head = newNodeUp;
			tail = newNodeUp;
		} else {
			tail->next = newNodeUp;
			tail = newNodeUp;
		}

		struct Point *newNodeDn = malloc(sizeof(struct Point));
		newNodeDn->x = (cur->x);
		newNodeDn->y = (cur->y)-1;
		newNodeDn->next = NULL;

		tail->next = newNodeDn;
		tail = newNodeDn;
		
		struct Point *newNodeRt = malloc(sizeof(struct Point));
		newNodeRt->x = (cur->x)+1;
		newNodeRt->y = cur->y;
		newNodeRt->next = NULL;

		tail->next = newNodeRt;
		tail = newNodeRt;

		struct Point *newNodeLt = malloc(sizeof(struct Point));
		newNodeLt->x = (cur->x)-1;
		newNodeLt->y = cur->y;
		newNodeLt->next = NULL;

		tail->next = newNodeLt;
		tail = newNodeLt;

		// free current pointer
		head = cur->next;
		free(cur);
	}
		

	// changes clicked pixel to the desired color 
	//fillHelper(&image, x, y, fillColor, originalPixelColor);

	UpdateTexture(texture, image.data);
	UnloadImage(image);
}

//this is basically the basic logic for saving, expansions or add ons can be added later
//implement the gui in the main and connect the button to here i think
void SaveFunction(RenderTexture2D target){

        //if (CheckCollisionPointRec(mousePos, btnSaveRec)) btnSaveMouseHover = true;
        //else btnSaveMouseHover = false;
		//do this for gui, this shouldn't belong here i believe
	
	if (/*(btnSaveMouseHover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) ||*/ IsKeyPressed(KEY_S))
        {
            Image image = LoadImageFromTexture(target.texture); //consider passing an argument for this 
            ImageFlipVertical(&image);
            ExportImage(image, "saved_image.png");
            UnloadImage(image);
            //showSaveMessage = true; if we wanna use this for verification
        }
}
