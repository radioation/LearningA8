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




