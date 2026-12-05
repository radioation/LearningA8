#include <conio.h>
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

// setup model (using 8.8 for now)
const Vec3 vertices[] = {
  {INT_TO_FIX8_8( 1), INT_TO_FIX8_8( 1), INT_TO_FIX8_8( 1)},
  {INT_TO_FIX8_8(-1), INT_TO_FIX8_8( 1), INT_TO_FIX8_8( 1)},
  {INT_TO_FIX8_8(-1), INT_TO_FIX8_8(-1), INT_TO_FIX8_8( 1)},
  {INT_TO_FIX8_8( 1), INT_TO_FIX8_8(-1), INT_TO_FIX8_8( 1)},
  {INT_TO_FIX8_8( 1), INT_TO_FIX8_8( 1), INT_TO_FIX8_8(-1)},
  {INT_TO_FIX8_8(-1), INT_TO_FIX8_8( 1), INT_TO_FIX8_8(-1)},
  {INT_TO_FIX8_8(-1), INT_TO_FIX8_8(-1), INT_TO_FIX8_8(-1)},
  {INT_TO_FIX8_8( 1), INT_TO_FIX8_8(-1), INT_TO_FIX8_8(-1)},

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
  fixed8_8_t rel_x, rel_z;
  fixed8_8_t view_x, view_z; // view as in view-space not screen projection
  fixed8_8_t rotated_x, rotated_z;  
  fixed8_8_t transformed_x, transformed_y, transformed_z;


  Camera cam;
  uint8_t theta= 0;
  const uint8_t center_x_byte =  20;
  const uint8_t center_y =  40;
  const uint8_t center_px =  80;

  // arrays for screen/projected verticies 
  uint8_t screen_x[MAX_VERTICES];
  uint8_t screen_y[MAX_VERTICES];

  Model cube = { vertices, edges, 8, 12};

  Instance cube0;
  //Instance cube1; don't bother for this test.


//  fs_load_code();
//  init_dlist();
//  fs1_fb_hi = 0x20;  // using buffer0 
//  fs1_clear_0();

//  OS.color0 = 0x14; 
//  OS.color1 = 0x0F; 
//  OS.color2 = 0x48;
//  OS.color3 = 0x28;
//  OS.color4 = 0x00;
//
//
//  fs1_setcol( 1 );

clrscr();


  // No wasteful  scaling at runtime. Make model space coords map to world space?
  cube0.model = &cube;
  cube0.position.x = -FRAK_TO_FIX8_8( 3, 2 ); // 3 div 2 = 1.5
  cube0.position.y = INT_TO_FIX8_8(  0 );
  cube0.position.z = INT_TO_FIX8_8(  7 );
  cube0.rotation_y_ind = 32; // 32 * 360/256 -> 45

  //cube1.model = &cube;
  //cube1.position.x = INT_TO_FIX8_8( 1 );
  //cube1.position.y = INT_TO_FIX8_8( 2 );
  //cube1.position.z = INT_TO_FIX8_8( 7 );
  //cube1.rotation_y_ind = 139; // 139*360/256 -> ~195

  //////////////////////////////////////////////
  // View transform. 
  cam.position.x = INT_TO_FIX8_8( -3 );
  cam.position.y = INT_TO_FIX8_8( 1 );
  cam.position.z = INT_TO_FIX8_8( 2 );
  // float degrees = -30.f  ( 255 - 30*360/256)
  cam.rotation_y_ind = 213;

  //`rel_X = obj_world_X - viewer_X`
  //`rel_Z = obj_world_Z - viewer_Z`
  rel_x = cube0.position.x - cam.position.x;
  rel_z = cube0.position.z - cam.position.z;

  //view_X = rel_X * cos(theta) - rel_Z * sin(theta)
  //view_Z = rel_X * sin(theta) + rel_Z * cos(theta)
  theta = cam.rotation_y_ind;
  view_x = ((int32_t)rel_x * sin_tab[theta+64] - (int32_t)rel_z * sin_tab[ theta ]) >>7;
  view_z = ((int32_t)rel_x * sin_tab[theta] + (int32_t)rel_z    * sin_tab[ theta +64]) >>7;

  // NO CULL for this test/demo. real games would need it.

  //////////////////////////////////////////////
  // model transform. 
  // first rotate cube around Y in model space
  //fix8_8_rotate_y( cube0.rotation_y_ind, &cube0.position, &cube0.position );
  theta = cube0.rotation_y_ind;
  for( i=0 ;i < cube0.model->num_vertices; ++i ) {
     //fix8_8_rotate_y( cube0.rotation_y_ind, cube0.model->vertices[i], cube0.model->vertices[i]);
cprintf("x:%d y:%d z:%d\r\n",
/*
        (cube0.model->vertices[i].x),
        (cube0.model->vertices[i].y),
        (cube0.model->vertices[i].z));
*/
        FIX8_8_TO_INT(cube0.model->vertices[i].x),
        FIX8_8_TO_INT(cube0.model->vertices[i].y),
        FIX8_8_TO_INT(cube0.model->vertices[i].z));

    rotated_z = ((int32_t)cube0.model->vertices[i].x * sin_tab[theta] + (int32_t)cube0.model->vertices[i].z * sin_tab[theta+64] )>>7; // rotate
    transformed_z = rotated_z + view_z; // translate
    rotated_x = ((int32_t)cube0.model->vertices[i].x * sin_tab[theta+64] - (int32_t)cube0.model->vertices[i].z * sin_tab[theta] )>>7; // rotate
    transformed_x = rotated_x + view_x; // translate
    screen_x[i] = (transformed_x/transformed_z)>>8;
    transformed_y = cube0.model->vertices[i].y + cube0.position.y; // translate
    screen_y[i] = (transformed_x/transformed_z)>>8;

  }










  while (1) { }

}


