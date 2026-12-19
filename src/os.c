#include "os.h"
#include <X11/X.h>
#include <stdio.h>
#if defined(__linux)

#include <X11/Xlib.h>

static Display *Disp;
static Window Root;
static int *Root_X_Ret, *Root_Y_Ret, *Win_X_Ret, *Win_Y_Ret;
static Window *Root_Ret, *Child_Ret;
static unsigned int *Mask_Ret;
int OS_Init(){
  Disp = XOpenDisplay(NULL);
  if (Disp) {
    return 0;
  }
  Root = DefaultRootWindow(Disp);
  return 1;
}
void OS_GetMousePosition(int *x, int *y) {
  if (XQueryPointer(Disp, Root, Root_Ret,Child_Ret,Root_X_Ret,Root_Y_Ret,Win_X_Ret,Win_Y_Ret,Mask_Ret)) {
    x = Root_X_Ret;
    y = Root_Y_Ret;
  }
  printf("Returned\n");
}

#endif
