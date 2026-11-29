#include "raylib.h"
#include "GLFW/glfw3.h"
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <stdio.h>

const int gap = 20;
typedef struct {
  Vector2 PointTop;
  Vector2 PointBottomLeft;
  Vector2 PointBottomRight;
  Color BackgroundColor;
} TriangleButton;
typedef enum {WindowState_MainMenu,WindowState_Select,WindowState_Edit} WindowState;

void UpdatePoint (Vector2 *PointA,Vector2 *PointB,Vector2 *PointC) {
  int CurrentWindowSizeX = GetScreenWidth();
  int currentWindowSizeY = GetScreenHeight();
  *PointA = (Vector2){(float) CurrentWindowSizeX/2,(float) currentWindowSizeY};
  *PointB = (Vector2){(float) CurrentWindowSizeX * 3 / 4,(float)currentWindowSizeY / 2};
  *PointC = (Vector2){(float) CurrentWindowSizeX / 4, (float)currentWindowSizeY / 2};
}
bool DrawTriangleButton(TriangleButton *trg, bool shrink, int shrink_count) {
  Vector2 trgTop = trg->PointTop;
  Vector2 trgBotLef = trg->PointBottomLeft;
  Vector2 trgBotRig = trg->PointBottomRight;
  if (shrink) {
    trgTop = (Vector2){trg->PointTop.x ,trg->PointTop.y + shrink_count};
    trgBotLef = (Vector2){trg->PointBottomLeft.x + shrink_count, trg->PointBottomLeft.y - shrink_count};
    trgBotRig = (Vector2){trg->PointBottomRight.x - shrink_count, trg->PointBottomRight.y - shrink_count};
  }
  bool click = CheckCollisionPointTriangle(GetMousePosition(), trgBotLef, trgTop, trgBotRig) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON) ? true :false;
  DrawTriangle(trgTop, trgBotLef,trgBotRig,trg->BackgroundColor);
  return click;
};
int main() {
  
  SetConfigFlags(FLAG_WINDOW_TOPMOST | FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TRANSPARENT);
  InitWindow(200, 200, "food");
  Vector2 PointA = (Vector2){.x = (float)GetScreenWidth()/2,.y = (float)GetScreenHeight()};
  Vector2 PointB = (Vector2){.x = (float)GetScreenWidth() * 3 / 4,.y = (float)GetScreenHeight() / 2};
  Vector2 PointC = (Vector2){.x = (float)GetScreenWidth() / 4,.y = (float)GetScreenHeight() / 2};
  SetWindowMinSize(32, 32);
  GLFWwindow* w = glfwGetCurrentContext();
  WindowState CurrentWindowState = WindowState_MainMenu;
  SetTargetFPS(20);
  TriangleButton Start = (TriangleButton){
    .PointTop = (Vector2){(float)GetScreenWidth()/2,(float)0},
    .PointBottomLeft = PointC,
    .PointBottomRight = PointB,
    .BackgroundColor = GREEN
  };

  TriangleButton Exit = (TriangleButton){
    .PointTop = PointB,
    .PointBottomLeft = PointA,
    .PointBottomRight = (Vector2){(float)GetScreenWidth(),(float)GetScreenHeight()},
    .BackgroundColor = RED
  };
  TriangleButton Edit = (TriangleButton) {
    .PointTop = PointC,
    .PointBottomLeft = (Vector2){(float)0,(float)GetScreenHeight()},
    .PointBottomRight = PointA,
    .BackgroundColor = BLUE
  };
  TriangleButton Select = (TriangleButton) {
    .PointTop = PointA,
    .PointBottomLeft = PointC,
    .PointBottomRight = PointB
  };
  Vector2 DisplayScale = GetWindowScaleDPI();
  while (!WindowShouldClose()) {
    //st
    if (CurrentWindowState == WindowState_MainMenu) {
      //printf("PointA:%f, %f PointB:%f, %f PointC:%f, %f\n",PointA.x,PointA.y,PointB.x,PointB.y,PointC.x,PointC.y);
      //printf("PointTop:%f, %f\n",Start.PointTop.x,Start.PointTop.y);
      if (IsWindowResized()) {
        UpdatePoint(&PointA, &PointB, &PointC);
        //start update
        Start.PointTop = (Vector2){(float)GetScreenWidth()/2,(float)0};
        Start.PointBottomLeft = PointC;
        Start.PointBottomRight = PointB;
        //exit update
        Exit.PointTop = PointB;
        Exit.PointBottomLeft = PointA;
        Exit.PointBottomRight = (Vector2){(float)GetScreenWidth(),(float)GetScreenHeight()},
        //Edit update
        Edit.PointTop = PointC,
        Edit.PointBottomLeft = (Vector2){(float)0,(float)GetScreenHeight()},
        Edit.PointBottomRight = PointA,
        printf("RESIZED\n");
        //Select update
        Select.PointTop = PointA;
        Select.PointBottomLeft = PointC;
        Select.PointBottomRight = PointB;
        
      };
      BeginDrawing();
      ClearBackground(BLANK);
      if (DrawTriangleButton(&Start,true, gap)) {
        printf("START PRESSED\n",true, gap);
      }
      if (DrawTriangleButton(&Exit, false, gap)) {
        printf("EXIT PRESSED\n");
      }
      if (DrawTriangleButton(&Edit,true, gap)) {
        printf("EDIT PRESSED\n");
      }
      if (DrawTriangleButton(&Select, false, gap)) {
        printf("SELECT PRESSED\n");
      }
      EndDrawing();
    }
    //en
  }
}
