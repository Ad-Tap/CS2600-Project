// File for Toolbar, buttons, and mouse interactions

#include <stdio.h>
#include "colors.h"
#include "tools.h"

static const Color PANEL_COLOR = {32, 37, 47, 255};
static const Rectangle COLORS_PANEL = {580, 32, 220, 394};
static const Rectangle TOOLS_PANEL = {0, 32, 64, 394};
static const Rectangle TOPBAR_PANEL = {0, 0, 800, 32};
static const Rectangle STATUS_PANEL = {0, 426, 800, 24};
static const Rectangle VIEWPORT = {64, 32, 516, 394};

static const int COLOR_ID = 0;
static const int TOOL_ID = 100;
static const int TOPBAR_ID = 200;

static const char *TOOL_NAMES[] = {"Pencil", "Eraser", "Shapes", "Line", "Fill"};
static const char *TOPBAR_NAMES[] = {"Save", "Load", "Clear"};

static int uiSelectedId = -1;
static int activeTool = 0;

static void topbarPanel(bool shouldRender, RenderTexture2D target);
static void colorsPanel(bool shouldRender);
static void toolsPanel(bool shouldRender);
static void statusPanel(bool shouldRender);

void drawPanels(bool shouldRender, RenderTexture2D target) {
  if (shouldRender) {
    DrawRectangleRec(COLORS_PANEL, PANEL_COLOR);
    DrawRectangleRec(TOOLS_PANEL, PANEL_COLOR);
    DrawRectangleRec(TOPBAR_PANEL, PANEL_COLOR);
    DrawRectangleRec(STATUS_PANEL, PANEL_COLOR);
  }

  topbarPanel(shouldRender, target);
  toolsPanel(shouldRender);
  colorsPanel(shouldRender);
  statusPanel(shouldRender);
}

Rectangle getCanvasRegion() {
  return VIEWPORT;
}

static bool uiButton(int id, Rectangle r, const char *label, bool shouldRender) {
  bool isHovering = CheckCollisionPointRec(GetMousePosition(), r);

  if (shouldRender) {
    Color bg = uiSelectedId == id ? (Color){71, 94, 123, 255} : isHovering ? (Color){61, 70, 86, 255} : (Color){43, 49, 61, 255};
    DrawRectangleRec(r, bg);
    DrawRectangleLinesEx(r, 1, (Color){72, 81, 97, 255});

    int width = MeasureText(label, 14);
    DrawText(label, (int)(r.x + (r.width - width) / 2), (int)(r.y + (r.height - 14) / 2), 14, RAYWHITE);

    return false;
  }

  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isHovering && uiSelectedId == -1) {
    uiSelectedId = id;
  }
  if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && uiSelectedId == id) {
    uiSelectedId = -1;
    return isHovering;
  }

  return false;
}

static void colorsPanel(bool shouldRender) {
  int x = COLORS_PANEL.x + 12, y = COLORS_PANEL.y + 12, w = COLORS_PANEL.width - 24;

  DrawRectangleRec((Rectangle){x, y, w - 3, 30}, getSelectedColor());
  y += 42;

  for (int i = 0; i < getColorCount(); i++) {
    Rectangle box = {x + (i % 2) * (w / 2), y + (i / 2) * 30, w / 2 - 4, 26};
    if (uiButton(COLOR_ID + i, box, "", shouldRender)) {
      setSelectedColor(i);
    }
    if (shouldRender) {
      DrawRectangleRec((Rectangle){box.x + 3, box.y + 3, box.width - 6, box.height - 6}, getColorPalette(i));
    }
  }
}

static void toolsPanel(bool shouldRender) {
  int count = sizeof(TOOL_NAMES) / sizeof(TOOL_NAMES[0]);
  for (int i = 0; i < count; i++) {
    Rectangle box = {4, TOOLS_PANEL.y + 6 + i * 32, 56, 28};
    if (uiButton(TOOL_ID + i, box, TOOL_NAMES[i], shouldRender)) {
      activeTool = i;
    }
    if (shouldRender && activeTool == i) {
      DrawRectangleLinesEx(box, 2, SKYBLUE);
    }
  }
}

static void topbarPanel(bool shouldRender, RenderTexture2D target) {
  int count = sizeof(TOPBAR_NAMES) / sizeof(TOPBAR_NAMES[0]);
  for (int i = 0; i < count; i++) {
    Rectangle box = {4 + 64 * i, 3, 60, 26};
    if (uiButton(TOPBAR_ID + i, box, TOPBAR_NAMES[i], shouldRender)) {
      if (i == 0) {
        SaveFunction(target);
      } else if (i == 1) {
        LoadFunction(target);
      } else if (i == 2) {
        BeginTextureMode(target);
        ClearBackground(RAYWHITE);
        EndTextureMode();
      }
    }
  }
}

static void statusPanel(bool shouldRender) {
  if (!shouldRender) {
    return;
  }

  char text[16];
  if (activeTool == 0) {
    snprintf(text, sizeof(text), "%s", "Pencil");
  } else if (activeTool == 1) {
    snprintf(text, sizeof(text), "%s", "Eraser");
  } else if (activeTool == 2) {
    int shapeMode = getShapeTool();
    if (shapeMode == 0) {
      snprintf(text, sizeof(text), "%s", "Rectangle");
    } else if (shapeMode == 1) {
      snprintf(text, sizeof(text), "%s", "Circle");
    } else if (shapeMode == 2) {
      snprintf(text, sizeof(text), "%s", "Line");
    } else if (shapeMode == 3) {
      snprintf(text, sizeof(text), "%s", "Triangle");
    }
  } else if (activeTool == 3) {
    snprintf(text, sizeof(text), "%s", "Line");
  } else if (activeTool == 4) {
    snprintf(text, sizeof(text), "%s", "Fill");
  }

  BeginScissorMode(0, STATUS_PANEL.y, 800, STATUS_PANEL.height);
  DrawText(text, 8, STATUS_PANEL.y + 5, 12, GRAY);
  EndScissorMode();
}

static int getActiveTool() {
	return activeTool;
}
