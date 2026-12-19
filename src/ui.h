#ifndef UI_H
#define UI_H
#include "raylib.h"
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
bool DrawTriangleButton(TriangleButton *trg, bool shrink, int shrink_count);
void DrawTextBoxStyle(TextInfo *Text, BoxStyle *BoxStyle, bool BoxStyleAsReference);
#endif
