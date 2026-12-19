#include "raylib.h"
#include <complex.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "ui.h"
#include "os.h"
const int gap = 20;

typedef enum {WindowState_MainMenu,WindowState_Select,WindowState_Edit, WindowState_Play} WindowState;

inline static float PercentOf(float Value,float Percent_Value) {
  return Value * Percent_Value / 100;
}

void UpdatePoint (Vector2 *PointA,Vector2 *PointB,Vector2 *PointC, Vector2 *WorkingAreaPosition ,Vector2 *WorkingArea) {
  int CurrentWindowSizeX = WorkingArea->x;
  int CurrentWindowSizeY = WorkingArea->y;
  int CurrentWindowPositionX = WorkingAreaPosition->x;
  int CurrentWindowPositionY = WorkingAreaPosition->y;
  *PointA = (Vector2){.x = (float)CurrentWindowSizeX / 2 + CurrentWindowPositionX,.y = (float)CurrentWindowSizeY + CurrentWindowPositionY};
  *PointB = (Vector2){.x = (float)CurrentWindowSizeX * 3 / 4 + CurrentWindowPositionX,.y = (float)CurrentWindowSizeY /  2 + CurrentWindowPositionY};
  *PointC = (Vector2){.x = (float)CurrentWindowSizeX / 4 + CurrentWindowPositionX,.y = (float)CurrentWindowSizeY / 2 + CurrentWindowPositionY};
}
int main() {
  SetConfigFlags(FLAG_WINDOW_TRANSPARENT|FLAG_WINDOW_UNDECORATED|FLAG_WINDOW_UNDECORATED);
  InitWindow(600, 600, "food");


  OS_Init();


  //SetWindowSize(PercentOf(GetMonitorWidth(GetCurrentMonitor()), 15), PercentOf(GetMonitorWidth(GetCurrentMonitor()), 15));
  Vector2 WorkingWindowSize = (Vector2){(float)GetScreenWidth() / 3, (float)GetScreenWidth() / 3};
  Vector2 WorkingWindowPosition = (Vector2){((float)GetScreenWidth() / 2) - (WorkingWindowSize.x / 2),20};  
  Vector2 PointA = (Vector2){.x = (float)WorkingWindowSize.x / 2 + WorkingWindowPosition.x,.y = (float)WorkingWindowSize.y + WorkingWindowPosition.y};
  Vector2 PointB = (Vector2){.x = (float)WorkingWindowSize.x * 3 / 4 + WorkingWindowPosition.x,.y = (float)WorkingWindowSize.y /  2 + WorkingWindowPosition.y};
  Vector2 PointC = (Vector2){.x = (float)WorkingWindowSize.x / 4 + WorkingWindowPosition.x,.y = (float)WorkingWindowSize.y / 2 + WorkingWindowPosition.y};
  WindowState CurrentWindowState = WindowState_MainMenu;
  SetTargetFPS(60);
  TriangleButton Edit = (TriangleButton){
    .PointTop = (Vector2){WorkingWindowSize.x/2 + WorkingWindowPosition.x,WorkingWindowPosition.y},
    .PointBottomLeft = PointC,
    .PointBottomRight = PointB,
    .BackgroundColor = BLUE
  };
  // init triangle
  TriangleButton Start = (TriangleButton){
    .PointTop = PointB,
    .PointBottomLeft = PointA,
    .PointBottomRight = (Vector2){WorkingWindowSize.x + WorkingWindowPosition.x,WorkingWindowSize.y + WorkingWindowPosition.y},
    .BackgroundColor = GREEN
  };
  TriangleButton Exit = (TriangleButton) {
    .PointTop = PointC,
    .PointBottomLeft = (Vector2){(float)WorkingWindowPosition.x,WorkingWindowSize.y + WorkingWindowPosition.y},
    .PointBottomRight = PointA,
    .BackgroundColor = RED
  };
  float HalfGap = (float)gap / 2;
  TriangleButton Select = (TriangleButton) {
    .PointTop = (Vector2){PointA.x,PointA.y - HalfGap},
    .PointBottomLeft = (Vector2){PointB.x,PointB.y - HalfGap},
    .PointBottomRight = (Vector2){PointC.x,PointC.y - HalfGap},
    .BackgroundColor = YELLOW,
    .isFlipped = true
  };
  char HoverTextStart[16] = "PRESS TO START";
  char HoverTextExit[16] = "PRESS TO EDIT";
  char HoverTextEdit[16] = "PRESS TO EXIT";
  char HoverTextSelect[] = "PRESS TO SELECT CHARACTER";
  TextInfo HoverText = (TextInfo) {
    .Text = NULL,
    .Color = WHITE,
    .Spacing = 2,
    .padding = 10,
    .Size = 20,
    .font = LoadFont("assets/Manrope/static/Manrope-Regular.ttf") 
  };
  BoxStyle HoverText_BoxStyle = (BoxStyle){
    .Type = BOXSTYLE_ROUND_RECTANGLE,
    .roundness = 0.5f,
    .Use_Outline = true,
    .OutlineThickness = 10,
    .BackGroundColor = (Color){39,55,77,255},
    .OutlineColor =  (Color){82,109,130},
  };
  Vector2 HoverTextMouseOffset = (Vector2){20,20};
  Vector2 DisplayScale = GetWindowScaleDPI();
  Vector2 Mouse = (Vector2){0.0};
  int MouseX;
  int MouseY;
  while (!WindowShouldClose()) {
    //test
    OS_GetMousePosition(&MouseX, &MouseY);
    Vector2 WindowPos = GetWindowPosition();
    MouseX -= WindowPos.x;
    MouseY -= WindowPos.y;
    printf("Mouse OS -> Window %d,%d, Offset -> %f,%f\n", MouseX, MouseY,WindowPos.x,WindowPos.y);

    Mouse = GetMousePosition();
    //st
    if (CurrentWindowState == WindowState_MainMenu) {
      //printf("PointA:%f, %f PointB:%f, %f PointC:%f, %f\n",PointA.x,PointA.y,PointB.x,PointB.y,PointC.x,PointC.y);
      //printf("PointTop:%f, %f\n",Edit.PointTop.x,Edit.PointTop.y);
      //printf("W Top: %f, %f BotL: %f, %f BotR: %f, %f\n", Select.PointTop.x,Select.PointTop.y, Select.PointBottomLeft.x,Select.PointBottomLeft.y, Select.PointBottomRight.x,Select.PointBottomRight.y);
      //printf("Win %f, %f\n", WorkingWindowSize.x, WorkingWindowSize.y);
      if (IsWindowResized()) {
        WorkingWindowSize = (Vector2){PercentOf(GetScreenWidth(), 75), PercentOf(GetScreenHeight(), 75)};
        UpdatePoint(&PointA, &PointB, &PointC, &WorkingWindowPosition,&WorkingWindowSize);
        Edit.PointTop = (Vector2){WorkingWindowSize.x/2 + WorkingWindowPosition.x,WorkingWindowPosition.y};
        Edit.PointBottomLeft = (Vector2){PointC.x + WorkingWindowPosition.x,PointC.y + WorkingWindowPosition.y};
        Edit.PointBottomRight = (Vector2){PointB.x + WorkingWindowPosition.x,PointB.y + WorkingWindowPosition.y};

        Start.PointTop = PointB;
        Start.PointBottomLeft = PointA;
        Start.PointBottomRight = (Vector2){WorkingWindowSize.x + WorkingWindowPosition.x,WorkingWindowSize.y + WorkingWindowPosition.y};

        Exit.PointTop = PointC;
        Exit.PointBottomLeft = (Vector2){WorkingWindowPosition.x,WorkingWindowSize.y + WorkingWindowPosition.y};
        Exit.PointBottomRight = PointA;
        
        Select.PointTop = PointA;
        Select.PointBottomLeft = PointB;
        Select.PointBottomRight = PointC;
        printf("RESIZED\n");
      };
      BeginDrawing();
      ClearBackground(BLANK);
      DrawCircleV((Vector2){MouseX,MouseY}, 5, YELLOW);
      if (DrawTriangleButton(&Start,!Start.isHovered, gap)) {
          printf("START PRESSED\n");
          ToggleBorderlessWindowed();
          CurrentWindowState = WindowState_Play;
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
        if (Start.isHovered) {
          HoverText.Position = (Vector2){Mouse.x + HoverTextMouseOffset.x,Mouse.y + HoverTextMouseOffset.y};
          HoverText.Text = HoverTextStart;
          DrawTextBoxStyle(&HoverText,&HoverText_BoxStyle, false);
        }
        if (Exit.isHovered) {
          HoverText.Position = (Vector2){Mouse.x + HoverTextMouseOffset.x,Mouse.y + HoverTextMouseOffset.y};
          HoverText.Text = HoverTextExit;
          DrawTextBoxStyle(&HoverText,&HoverText_BoxStyle, false);
        }
        if (Edit.isHovered) {
          HoverText.Position = (Vector2){Mouse.x + HoverTextMouseOffset.x, Mouse.y + HoverTextMouseOffset.y};
          HoverText.Text = HoverTextEdit;
          DrawTextBoxStyle(&HoverText,&HoverText_BoxStyle, false);
        }
        if (Select.isHovered) {
          HoverText.Position = (Vector2){Mouse.x + HoverTextMouseOffset.x, Mouse.y + HoverTextMouseOffset.y};
          HoverText.Text = HoverTextSelect;
          DrawTextBoxStyle(&HoverText,&HoverText_BoxStyle, false);
        }
      EndDrawing();
    }
    else if (CurrentWindowState == WindowState_Play) {
      BeginDrawing();
      ClearBackground(BLANK);
      DrawLine(0,0, 100, 200, RED);
      EndDrawing();      
    }
    //en
  }
  UnloadFont(HoverText.font);
  CloseWindow();
  OS_Close();
}
