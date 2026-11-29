#ifndef _THREE_DEE_H_
#define _THREE_DEE_H_
#include <stdint.h>


// modle spapce just us 8-bit int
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

//typedef struct{
//  Model *model;
//  Vec3 position;
//  float orientation[16];
//  float scale;
//  float transform[16];
//} Instance;



#endif // _THREE_DEE_H_
