#include "raylib.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

const int gap = 20;

typedef enum {BOXSTYLE_RECTANGLE,BOXSTYLE_ROUND_RECTANGLE} BoxStyle_Type;
typedef struct {
  Vector2 Position;
  Vector2 Size;
  BoxStyle_Type Type;
  float roundness;
  float Smoothness;
  Color BackGroundColor;
  bool Use_Outline;
  float OutlineThickness;
  Color OutlineColor;
  bool CenterAsPosition;
} BoxStyle;
typedef struct {
  char *Text;
  Font font;
  Vector2 Position;
  int padding;
  float Size;
  float Spacing; 
  Color Color;
} TextInfo;
typedef struct {
  Vector2 PointTop;
  Vector2 PointBottomLeft;
  Vector2 PointBottomRight;
  Color BackgroundColor;
  bool isHovered;
  bool isFlipped;
  bool Use_Outline;
  float OutlineThickness;
  Color OutlineColor;
} TriangleButton;

typedef enum {WindowState_MainMenu,WindowState_Select,WindowState_Edit} WindowState;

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
  if (trg->Use_Outline) DrawTriangleLinesEx(trgTop, trgBotLef, trgBotRig, trg->OutlineThickness, trg->OutlineColor);
  return click;
};
/*If BoxStylwAsReference false then function based on text size and position*/
void DrawTextBoxStyle(TextInfo *Text, BoxStyle *BoxStyle, bool BoxStyleAsReference){
  Vector2 Pos = Text->Position;
  Vector2 Size = MeasureTextEx(Text->font, Text->Text, Text->Size, Text->Spacing);
  if (BoxStyleAsReference) {  
    Pos = BoxStyle->Position;
    Size = BoxStyle->Size;
  }
  //draw box
  if (BoxStyle->CenterAsPosition) Pos = (Vector2){Pos.x - (Size.x / 2), Pos.y - (Size.y / 2)};
  Rectangle Box = (Rectangle){Pos.x - Text->padding, Pos.y - Text->padding, Size.x + Text->padding,Size.y + Text->padding};  
  //case rect
  if (BoxStyle->Type == BOXSTYLE_RECTANGLE) {
    DrawRectangleRec(Box, BoxStyle->BackGroundColor);
    if (BoxStyle->Use_Outline) DrawRectangleLinesEx(Box, BoxStyle->OutlineThickness,BoxStyle->OutlineColor);
  }
    //case roundrect
  else if (BoxStyle->Type == BOXSTYLE_ROUND_RECTANGLE) {
    DrawRectangleRounded(Box, BoxStyle->roundness ,BoxStyle->Smoothness, BoxStyle->OutlineColor);
    if (BoxStyle->Use_Outline) DrawRectangleRoundedLinesEx(Box, BoxStyle->roundness, BoxStyle->Smoothness, BoxStyle->OutlineThickness, BoxStyle->OutlineColor);
  }
  //draw text
  if (Text->Text[0] != '\0') {
    DrawTextEx(Text->font, Text->Text, Pos, Text->Size, Text->Spacing, Text->Color);
  }
}
int main() {
  //  SetConfigFlags(NULL);
  InitWindow(600, 600, "food");
  //SetWindowSize(PercentOf(GetMonitorWidth(GetCurrentMonitor()), 15), PercentOf(GetMonitorWidth(GetCurrentMonitor()), 15));
  Vector2 WorkingWindowPosition = (Vector2){20,20};  
  Vector2 WorkingWindowSize = (Vector2){PercentOf(GetScreenWidth(), 75), PercentOf(GetScreenHeight(), 75)};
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
    .Size = 24,
    .font = LoadFont("assets/Manrope/static/Manrope-Regular.ttf") 
  };
  BoxStyle HoverText_BoxStyle = (BoxStyle){
    .Type = BOXSTYLE_ROUND_RECTANGLE,
    .roundness = 0.5f,
    .Use_Outline = true,
    .OutlineThickness = 2,
    .BackGroundColor = (Color){39,55,77,255},
    .OutlineColor =  (Color){82,109,130},
  };
  Vector2 DisplayScale = GetWindowScaleDPI();
  Vector2 Mouse = (Vector2){0.0};
  while (!WindowShouldClose()) {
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
      if (DrawTriangleButton(&Start,!Start.isHovered, gap)) {
          printf("START PRESSED\n");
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
          HoverText.Position = Mouse;
          HoverText.Text = HoverTextStart;
          DrawTextBoxStyle(&HoverText,&HoverText_BoxStyle, false);
        }
        if (Exit.isHovered) {
          HoverText.Position = Mouse;
          HoverText.Text = HoverTextExit;
          DrawTextBoxStyle(&HoverText,&HoverText_BoxStyle, false);
        }
        if (Edit.isHovered) {
          HoverText.Position = Mouse;
          HoverText.Text = HoverTextEdit;
          DrawTextBoxStyle(&HoverText,&HoverText_BoxStyle, false);
        }
        if (Select.isHovered) {
          HoverText.Position = Mouse;
          HoverText.Text = HoverTextSelect;
          DrawTextBoxStyle(&HoverText,&HoverText_BoxStyle, false);
        }
      EndDrawing();
    }
    //en
  }
  UnloadFont(HoverText.font);
}
