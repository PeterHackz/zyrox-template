#include "ivec2.h"
#include <stdio.h>

IVec2 ivec2(int x, int y)
{
    IVec2 v;
    v.x = x;
    v.y = y;
    return v;
}

IVec2 ivec2_add(IVec2 a, IVec2 b) { return ivec2(a.x + b.x, a.y + b.y); }

IVec2 ivec2_sub(IVec2 a, IVec2 b) { return ivec2(a.x - b.x, a.y - b.y); }

int ivec2_dot(IVec2 a, IVec2 b) { return a.x * b.x + a.y * b.y; }

int ivec2_len_sq(IVec2 v) { return v.x * v.x + v.y * v.y; }

__attribute__((annotate("ibr:1,100"))) void
ivec_test(IVec2 a, IVec2 b)
{
    if (ivec2_dot(a, b) > 0)
    {
        IVec2 c = ivec2_add(a, b);
        printf("ivec_test: dot(a, b) > 0, a + b = (%d, %d)\n", c.x, c.y);
    }
    else
    {
        IVec2 c = ivec2_sub(a, b);
        printf("ivec_test: dot(a, b) <= 0, a - b = (%d, %d)\n", c.x, c.y);
    }
}