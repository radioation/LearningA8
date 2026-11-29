#ifndef _THREE_DEE_H_
#define _THREE_DEE_H_
#include <stdint.h>


typedef struct {
  int16_t x;  // will be F8.8
  int16_t y;
  int16_t z;
} Vec3;
typedef struct {
  int16_t x;  // will be F8.8
  int16_t y;
  //float h; //
} Point2;

//typedef struct {
//  uint16_t x; // will be f8.8
//  uint16_t y;
//  uint16_t z;
//  uint16_t w;
//} Vec4;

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
