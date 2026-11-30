#include "raylib.h"
#include "GLFW/glfw3.h"
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <stdio.h>

const int gap = 20;

typedef enum {BOXSTYLE_CIRCLE,BOXSTYLE_RECTANGLE,BOXSTYLE_ROUND_RECTANGLE,BOXSTYLE_NONE} BoxStyle_Type;
typedef struct {
  Vector2 Position;
  Vector2 Size;
  BoxStyle_Type Type;
  Color BackGroundColor;
  bool UseOutline;
  float OutlineThickness;
  Color OutlineColor;
  bool CenterAsPosition;
} BoxStyle;
typedef struct {
  char *Text;
  Vector2 Position;
  float Size;
  float Spacing; 
  Color Color;
} Text;
typedef struct {
  Vector2 PointTop;
  Vector2 PointBottomLeft;
  Vector2 PointBottomRight;
  Color BackgroundColor;
  bool isHovered;
  bool isFlipped;
} TriangleButton;

typedef enum {WindowState_MainMenu,WindowState_Select,WindowState_Edit} WindowState;

inline static float PercentOf(float Value,float Percent_Value) {
  return Value * Percent_Value / 100;
}

void UpdatePoint (Vector2 *PointA,Vector2 *PointB,Vector2 *PointC, Vector2 *WorkingArea) {
  int CurrentWindowSizeX = WorkingArea->x;
  int currentWindowSizeY = WorkingArea->y;
  *PointA = (Vector2){(float) CurrentWindowSizeX/2,(float) currentWindowSizeY};
  *PointB = (Vector2){(float) CurrentWindowSizeX * 3 / 4,(float)currentWindowSizeY / 2};
  *PointC = (Vector2){(float) CurrentWindowSizeX / 4, (float)currentWindowSizeY / 2};
}
bool DrawTriangleButton(TriangleButton *trg, bool shrink, int shrink_count) {
  Vector2 trgTop = trg->PointTop;
  Vector2 trgBotLef = trg->PointBottomLeft;
  Vector2 trgBotRig = trg->PointBottomRight;
  if (shrink) {
    if (!trg->isFlipped) {
    trgTop = (Vector2){trgTop.x ,trgTop.y + shrink_count};
    trgBotLef = (Vector2){trgBotLef.x + shrink_count, trgBotLef.y - shrink_count};
    trgBotRig = (Vector2){trgBotRig.x - shrink_count, trgBotRig.y - shrink_count};
    }
    else {
    trgTop = (Vector2){trgTop.x,trgTop.y - shrink_count};
    trgBotLef = (Vector2){trgBotLef.x - shrink_count, trgBotLef.y + shrink_count};
    trgBotRig = (Vector2){trgBotRig.x + shrink_count, trgBotRig.y + shrink_count};
    }
  }
  trg->isHovered = CheckCollisionPointTriangle(GetMousePosition(), trgTop, trgBotLef, trgBotRig);
  bool click = trg->isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON) ? true :false;
  DrawTriangle(trgTop, trgBotLef,trgBotRig,trg->BackgroundColor);
  return click;
};
void DrawTextBoxStyle(Text *Text, BoxStyle *BoxStyle){
  Vector2 Pos = BoxStyle->Position;
  if(BoxStyle->Type == BOXSTYLE_CIRCLE) {
    //get radius if size x /= y use (x + y) / 2
    float Radius = 0;
    if (BoxStyle->Size.x == BoxStyle->Size.y) Radius = BoxStyle->Size.x;
    else Radius = (BoxStyle->Size.x + BoxStyle->Size.y) / 2;
    
    if (BoxStyle->CenterAsPosition) {
      DrawCircleV(Pos, Radius, BoxStyle->BackGroundColor);
      if (BoxStyle->UseOutline) DrawCircleLinesEx(Pos, Radius, BoxStyle->OutlineThickness, BoxStyle->OutlineColor);
    }
    else {
      Pos = (Vector2){Pos.x + Radius, Pos.y + Radius};
      DrawCircleV(Pos, Radius, BoxStyle->BackGroundColor);
      if (BoxStyle->UseOutline) DrawCircleLinesEx(Pos, Radius, BoxStyle->OutlineThickness, BoxStyle->OutlineColor); 
    }
  }
  
}
int main() {
  
  SetConfigFlags(FLAG_WINDOW_TOPMOST | FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TRANSPARENT);
  InitWindow(400, 400, "food");
  SetWindowSize(PercentOf(GetMonitorWidth(GetCurrentMonitor()), 15), PercentOf(GetMonitorWidth(GetCurrentMonitor()), 15));
  
  Vector2 WorkingWindowSize = (Vector2){PercentOf(GetScreenWidth(), 75), PercentOf(GetScreenHeight(), 75)};
  Vector2 PointA = (Vector2){.x = WorkingWindowSize.x,.y = WorkingWindowSize.y};
  Vector2 PointB = (Vector2){.x = WorkingWindowSize.x * 3 / 4,.y = WorkingWindowSize.y / 2};
  Vector2 PointC = (Vector2){.x = WorkingWindowSize.x / 4,.y = WorkingWindowSize.y / 2};
  WindowState CurrentWindowState = WindowState_MainMenu;
  SetTargetFPS(60);
  TriangleButton Start = (TriangleButton){
    .PointTop = (Vector2){WorkingWindowSize.x/2,(float)0},
    .PointBottomLeft = PointC,
    .PointBottomRight = PointB,
    .BackgroundColor = GREEN
  };

  TriangleButton Exit = (TriangleButton){
    .PointTop = PointB,
    .PointBottomLeft = PointA,
    .PointBottomRight = (Vector2){WorkingWindowSize.x,WorkingWindowSize.y},
    .BackgroundColor = RED
  };
  TriangleButton Edit = (TriangleButton) {
    .PointTop = PointC,
    .PointBottomLeft = (Vector2){(float)0,WorkingWindowSize.y},
    .PointBottomRight = PointA,
    .BackgroundColor = BLUE
  };
  float HalfGap = (float)gap / 2;
  TriangleButton Select = (TriangleButton) {
    .PointTop = (Vector2){PointA.x,PointA.y - HalfGap},
    .PointBottomLeft = (Vector2){PointB.x,PointB.y - HalfGap},
    .PointBottomRight = (Vector2){PointC.x,PointC.y - HalfGap},
    .BackgroundColor = YELLOW,
    .isFlipped = true
  };
  Vector2 DisplayScale = GetWindowScaleDPI();
  while (!WindowShouldClose()) {
    //st
    if (CurrentWindowState == WindowState_MainMenu) {
      //printf("PointA:%f, %f PointB:%f, %f PointC:%f, %f\n",PointA.x,PointA.y,PointB.x,PointB.y,PointC.x,PointC.y);
      //printf("PointTop:%f, %f\n",Start.PointTop.x,Start.PointTop.y);
      if (IsWindowResized()) {
        WorkingWindowSize = (Vector2){PercentOf(GetScreenWidth(), 75), PercentOf(GetScreenHeight(), 75)};
        UpdatePoint(&PointA, &PointB, &PointC, &WorkingWindowSize);
        //start update
        Start.PointTop = (Vector2){WorkingWindowSize.x / 2,0};
        Start.PointBottomLeft = PointC;
        Start.PointBottomRight = PointB;
        //exit update
        Exit.PointTop = PointB;
        Exit.PointBottomLeft = PointA;
        Exit.PointBottomRight = (Vector2){WorkingWindowSize.x,WorkingWindowSize.y},
        //Edit update
        Edit.PointTop = PointC,
        Edit.PointBottomLeft = (Vector2){(float)0,WorkingWindowSize.y},
        Edit.PointBottomRight = PointA,
        printf("RESIZED\n");
        //Select update
        Select.PointTop = (Vector2){PointA.x,PointA.y - HalfGap};
        Select.PointBottomLeft = (Vector2){PointB.x, PointB.y - HalfGap};
        Select.PointBottomRight = (Vector2){PointC.x,PointC.y - HalfGap};
        
      };
      BeginDrawing();
      ClearBackground(BLANK);
      if (DrawTriangleButton(&Start,!Start.isHovered, gap)) {
        printf("START PRESSED\n",true, gap);
      }
      if (DrawTriangleButton(&Exit, !Exit.isHovered, gap)) {
        printf("EXIT PRESSED\n");
      }
      if (DrawTriangleButton(&Edit,!Edit.isHovered, gap)) {
        printf("EDIT PRESSED\n");
      }
      if (DrawTriangleButton(&Select, !Select.isHovered, gap)) {
        printf("SELECT PRESSED\n");
      }
      EndDrawing();
    }
    //en
  }
}
