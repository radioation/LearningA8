#ifndef _THREE_DEE_H_
#define _THREE_DEE_H_
#include <stdint.h>

typedef int16_t fixed8_8_t;

#define FIX8_8_INT_BITS 8
#define FIX8_8_FRAC_BITS ( 16 - FIX8_8_INT_BITS)
#define FIX8_8_ONE   256

#define INT_TO_FIX8_8( val )    ((fixed8_8_t) ((val) * 256L ))
#define FRAK_TO_FIX8_8( val, div  )    ((fixed8_8_t)(int32_t)((val) * 256L )/ (div) )


#define FIX8_8_TO_INT( val )    ((int8_t) ((fixed8_8_t) (val) >> FIX8_8_FRAC_BITS))

#define MAX_VERTICES 20

int16_t fixed8_8_mul( int16_t a, int16_t b ) ;
int16_t fixed8_8_div( int16_t a, int16_t b );



// model spapce just us 8-bit int and keep designes small~ish
typedef struct {
  int8_t x;  // actual integers for model.
  int8_t y;
  int8_t z;
} ModVec3;


// transformed vertices F8.8
// use Vec3 for transformed verticies, world
typedef struct {
  fixed8_8_t x;  // will be F8.8
  fixed8_8_t y;
  fixed8_8_t z;
} Vec3;
// projected vertices F8.8
typedef struct {
  fixed8_8_t x;  // will be F8.8
  fixed8_8_t y;
  //float h; //
} Vec2;


typedef struct {
  uint8_t v0;
  uint8_t v1;
} Edge;   


typedef struct {
  const Vec3 *vertices;
  const Edge *edges;
  int num_vertices;
  int num_triangles;
} Model;


typedef struct {
  Vec3 position;
  uint8_t rotation_y_ind;
} Camera;

/* 
probably don't ever bother with full matrices.  too expensive
void mat4x4_make_translation( Vec3 t, uint16_t *mat );
void mat4x4_make_scaling( uint16_t s, uint16_t *mat );
void mat4x4_make_x_rotation( uint16_t s, uint16_t *mat );
void mat4x4_make_y_rotation( uint16_t s, uint16_t *mat );
void mat4x4_make_z_rotation( uint16_t s, uint16_t *mat );
void mat4x4_make_identity( uint16_t *mat );
void mat4x4_make_transpose( uint16_t *in, uint16_t* transpose  );
*/

Vec3 vec3_add( Vec3 a, Vec3 b );
Vec3 vec3_subtract( Vec3 a,Vec3  b );
void fix8_8_rotate_y( uint8_t s_ind,  const Vec3 *a, Vec3 *b );
// float vec3_dot( Vec3 a, Vec3 b );


//typedef struct{
//  Model *model;
//  Vec3 position;
//  float orientation[16];
//  float scale;
//  float transform[16];
//} Instance;

typedef struct{
  Model *model;
  Vec3 position;
  uint8_t rotation_y_ind;
} Instance;

#endif // _THREE_DEE_H_
