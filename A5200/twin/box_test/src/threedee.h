#ifndef _THREE_DEE_H_
#define _THREE_DEE_H_
#include <stdint.h>

#define FIX8_8_INT_BITS 8
#define FIX8_8_FRAC_BITS ( 16 - FIX8_8_INT_BITS)

#define FIX8_8( val )    ((int16_t) ((val) * (1 << FIX8_8_FRAC_BITS)))
#define FIX8_8_TO_INT( val )    ((int16_t) ((val) * (1 >> FIX8_8_FRAC_BITS)))


int16_t fix8_8_mul( int16_t a, int16_t b ) 
{
    return (int16_t)(( (int32_t) a * b) >> FIX8_8_INT_BITS );;
}
int16_t fix8_8_div( int16_t a, int16_t b ) 
{
    return (int16_t)(((int32_t)a << FRAC_BITS) / b);
}



// model spapce just us 8-bit int and keep designes small~ish
typedef struct {
  int8_t x;  // actual integers for model.
  int8_t y;
  int8_t z;
} Modt3;


// transformed vertices F8.8
// use Vec3 for transformed verticies, world
typedef struct {
  int16_t x;  // will be F8.8
  int16_t y;
  int16_t z;
} Vec3;
// projected vertices F8.8
typedef struct {
  int16_t x;  // will be F8.8
  int16_t y;
  //float h; //
} Vec2;


typedef struct {
  uint8_t v0;
  uint8_t v1;
} Edge;   


typedef struct {
  Vec3 *vertices;
  Edge *edges;
  int num_verticies;
  int num_triangles;
} Model;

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
