#include "threedee.h"

extern int8_t sin_tab[];

int16_t fixed8_8_mul( int16_t a, int16_t b ) 
{
    return (int16_t)(( (int32_t) a * b) >> FIX8_8_INT_BITS );;
}

int16_t fixed8_8_div( int16_t a, int16_t b ) 
{
    return (int16_t)(((int32_t)a * FIX8_8_ONE ) / b);
}


//Vec3 vec3_add( Vec3 a, Vec3 b ) {
//  return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
//}
//Vec3 vec3_subtract( Vec3 a,Vec3  b ) {
//  return (Vec3){a.x - b.x, a.y - b.y, a.z - b.z};
//}

void fix8_8_rotate_y( uint8_t s_ind,  const Vec3 *a, Vec3 *b ) {
    fixed8_8_t x = a->x;
    fixed8_8_t z = a->z;
    fixed8_8_t c = sin_tab[ s_ind + 64];
    fixed8_8_t s = sin_tab[ s_ind ];
    b->y = a->y;

    // https://en.wikipedia.org/wiki/Rotation_matrix
    // x' = x * cos(theta) - y * sin(theta)
    // y' = x * sin(theta) + y * cos(theta)
    // but really Z here
    b->x = fixed8_8_mul( x, c) - fixed8_8_mul( z, s );
    b->z = fixed8_8_mul( x, s) + fixed8_8_mul( z, c );

}


