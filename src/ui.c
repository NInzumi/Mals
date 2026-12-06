#include "raylib.h"
#include "ui.h"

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
  Rectangle Box = (Rectangle){Pos.x - Text->padding, Pos.y - Text->padding, Size.x + (Text->padding * 2),Size.y + (Text->padding * 2)};  
  //case rect
  if (BoxStyle->Type == BOXSTYLE_RECTANGLE) {
    DrawRectangleRec(Box, BoxStyle->BackGroundColor);
    if (BoxStyle->Use_Outline) DrawRectangleLinesEx(Box, BoxStyle->OutlineThickness,BoxStyle->OutlineColor);
  }
    //case roundrect
  else if (BoxStyle->Type == BOXSTYLE_ROUND_RECTANGLE) {
    DrawRectangleRounded(Box, BoxStyle->roundness ,BoxStyle->Smoothness, BoxStyle->BackGroundColor);
    if (BoxStyle->Use_Outline) DrawRectangleRoundedLinesEx(Box, BoxStyle->roundness, BoxStyle->Smoothness, BoxStyle->OutlineThickness, BoxStyle->OutlineColor);
  }
  //draw text
  if (Text->Text[0] != '\0') {
    DrawTextEx(Text->font, Text->Text, Pos, Text->Size, Text->Spacing, Text->Color);
  }
}
