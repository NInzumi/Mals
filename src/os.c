#include "os.h"
#include <stdio.h>
#if defined(__linux)

#include <X11/Xlib.h>

static Display *Disp;
static Window Root;
static int Root_X_Ret, Root_Y_Ret, Win_X_Ret, Win_Y_Ret;
static Window Root_Ret, Child_Ret;
static unsigned int Mask_Ret;
int OS_Init(){
  Disp = XOpenDisplay(NULL);
  if (!Disp) {
    return 0;
  }
  Root = DefaultRootWindow(Disp);
  return 1;
}
void OS_GetMousePosition(int *x, int *y) {
  if (XQueryPointer(Disp, Root, &Root_Ret,&Child_Ret,x,y,&Win_X_Ret,&Win_Y_Ret,&Mask_Ret)) {
    printf("OS mouse %d,%d",*x,*y);
    return;
  }
  printf("Fail Returned\n");
}
void OS_Close() {
  XCloseDisplay(Disp);
};
#endif
