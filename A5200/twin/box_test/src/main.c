#include <atari5200.h>
#include <string.h>
#include <stdint.h>

#include "display.h"
#include "fs1line.h"
#include "threedee.h"

extern int8_t sin_tab[256];

extern unsigned char _FS1CODE_LOAD__[];
extern unsigned char _FS1CODE_RUN__[];
extern unsigned char _FS1CODE_SIZE__[];

void fs_load_code()
{
  memcpy(
      _FS1CODE_RUN__,
      _FS1CODE_LOAD__,
      (uint16_t)_FS1CODE_SIZE__
      );
}

// setup model
static const Vec3 verticies[] = {
  {1, 1, 1},
  {-1, 1, 1},
  {-1, -1, 1},
  {1, -1, 1},
  {1, 1, -1},
  {-1, 1, -1},
  {-1, -1, -1},
  {1, -1, -1},
};

static const Edge edges [] = {
  // Front 
  {0, 1},
  {1, 2},
  {2, 3},
  {3, 0},

  // Back 
  {4, 5},
  {5, 6},
  {6, 7},
  {7, 4},

  // Connecting edges 
  {0, 4},
  {1, 5},
  {2, 6},
  {3, 7}
};

int main(void)
{
  uint8_t i, j;
  const uint8_t center_x_byte =  20;
  const uint8_t center_y =  40;
  const uint8_t center_px =  80;


  Model cube = { verticies, edges, 8, 12};


  fs_load_code();
  init_dlist();
  fs1_fb_hi = 0x20;  // using buffer0 
  fs1_clear_0();

  OS.color0 = 0x14; 
  OS.color1 = 0x0F; 
  OS.color2 = 0x48;
  OS.color3 = 0x28;
  OS.color4 = 0x00;


  fs1_setcol( 1 );
  //fs1_line( 10, 10, 149, 10 );
  //fs1_x1 = 10; fs1_y1 = 10, fs1_x2 = 150, fs1_y2 = 10; fs1_plotl();

  // model orientation
  // identity matrix for CUBE
 
  // apply rotation


  // setup camera




  while (1) { }

}


