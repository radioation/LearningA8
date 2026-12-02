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
const Vec3 vertices[] = {
  {1, 1, 1},
  {-1, 1, 1},
  {-1, -1, 1},
  {1, -1, 1},
  {1, 1, -1},
  {-1, 1, -1},
  {-1, -1, -1},
  {1, -1, -1},
};

const Edge edges [] = {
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


  Model cube = { vertices, edges, 8, 12};

  Instance cube0;
  Instance cube1;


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

  // No wasteful  scaling at runtime. Make model space coords map to world space?
  cube0.model = &cube;
  cube0.position.x = -FRAK_TO_FIX8_8( 3, 2 ); // 3 div 2 = 1.5
  cube0.position.y = INT_TO_FIX8_8(  0 );
  cube0.position.z = INT_TO_FIX8_8(  7 );
  cube0.rotation_y_ind = 32; // 32 * 360/256 -> 45

  cube1.model = &cube;
  cube1.position.x = INT_TO_FIX8_8( 1 );
  cube1.position.y = INT_TO_FIX8_8( 2 );
  cube1.position.z = INT_TO_FIX8_8( 7 );
  cube1.rotation_y_ind = 139; // 139*360/256 -> ~195

  //////////////////////////////////////////////
  // model transform. 
  // first rotate cube around Y in model space
  //fix8_8_rotate_y( cube0.rotation_y_ind, &cube0.position, &cube0.position );
  for( i=0 ;i < cube0.model->num_vertices; ++i ) {
     fix8_8_rotate_y( cube0.rotation_y_ind, cube0.model->vertices[i], cube0.model->vertices[i]);


  }
  // translate cube position.


  //////////////////////////////////////////////
  // View transform. 








  while (1) { }

}


