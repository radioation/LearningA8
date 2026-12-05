# Box drawing tests
My GBA 3D tests used structs for 3d vectors and triangles

```c
typedef struct {
  uint16_t v0;
  uint16_t v1;
  uint16_t v2;
  uint16_t color;
} Triangle;

typedef struct {
  Vec3 *vertices;
  Triangle *triangles;
  int num_verticies;
  int num_triangles;
} Model;

typedef struct{
  Model *model;
  Vec3 position;
  float orientation[16];
  float scale;
  float transform[16];
} Instance;

typedef struct {
  Vec3 position;
  float orientation[16];
}  Camera;
  // setup model
  Vec3 verticies[] = {
    {1, 1, 1},
    {-1, 1, 1},
    {-1, -1, 1},
    {1, -1, 1},
    {1, 1, -1},
    {-1, 1, -1},
    {-1, -1, -1},
    {1, -1, -1},
  };

  Triangle triangles[] = {
    {0, 1, 2, RED},
    {0, 2, 3, RED},
    {4, 0, 3, GREEN},
    {4, 3, 7, GREEN},
    {5, 4, 7, BLUE},
    {5, 7, 6, BLUE},
    {1, 5, 6, YELLOW},
    {1, 6, 2, YELLOW},
    {4, 5, 1, PURPLE},
    {4, 1, 0, PURPLE},
    {2, 6, 7, CYAN},
    {2, 7, 3, CYAN}
  };
  Model cube = { verticies, triangles, 8, 12};

```
But I suspect this might be asking too much out of a 6502 at 1.79Mhz
* Using the  generalized rotation + translation (4x4 matrices) from 
  GBA looks very expensive. 
  * Reduce to just 2x2 rotation on X/Z around Y
  * apply translation as a step afterwards.

# Atari Mathbox
* apparently, battlezone had a dedicated [mathbox](https://6502disassembly.com/va-battlezone/mathbox.html)
* THey also restricted rotation around Y
* Did a quick view transform at the start to eliminate some calculations altogther

> Battlezone rearranges this a bit. It performs the View translation and
> rotation first, so that it can detect when objects are completely off-screen
> and exclude them from further consideration.

Nothing special, just translation relative to camera followed by 2d rotation 
using the camera viewing angle.

a. did view transform on object center points
  `rel_X = obj_world_X - viewer_X`
  `rel_Z = obj_world_Z - viewer_Z`

`view_X = rel_X * cos(theta) - rel_Z * sin(theta)`
  `view_Z = rel_X * sin(theta) + rel_Z * cos(theta)`

*IMP* w/ different fixed formats (8.8 and 1.7) we're essentially
 gettin  2^8 & 2^7 = 2^15 and will need to shift down 7 to get
 back to 8.8


b. cull objects on near/far plane
c. cull any object where abs(x) > abs(z) (fast 90-dgree FOV clip)
   again on center points

  `rotated_Z = vertex_X * sin(theta) + vertex_Z * cos(theta)`
  `model_Z = rotated_Z + object_Z                           `
                              
  `rotated_X = vertex_X * cos(theta) - vertex_Z * sin(theta)`
  `model_X = rotated_X + object_X`
                             
  `screen_X = model_X / model_Z`
                            
  `model_Y = vertex_Y + object_Y`
  `screen_Y = model_Y / model_Z`
d. they do a model transform and perspective transform.













  


