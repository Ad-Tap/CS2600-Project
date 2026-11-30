#ifndef __TOOLS
#define __TOOLS

void updateShapeTool(RenderTexture2D *target, Vector2 pos, int shapeType, Color color);
void fill(Texture texture, int x, int y, Color fillColor);
Color pick(Texture texture, int x, int y);
void SaveFunction(RenderTexture2D target);
void LoadFunction(RenderTexture2D target);
int getShapeTool();
int getThickness();
void setThickness(int thickness);
int getMaxThickness();

#endif
