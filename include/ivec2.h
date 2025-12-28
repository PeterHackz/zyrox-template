#ifndef IVEC2_H
#define IVEC2_H

typedef struct
{
    int x;
    int y;
} IVec2;

IVec2 ivec2(int x, int y);

IVec2 ivec2_add(IVec2 a, IVec2 b);
IVec2 ivec2_sub(IVec2 a, IVec2 b);

int ivec2_dot(IVec2 a, IVec2 b);
int ivec2_len_sq(IVec2 v);

void ivec_test(IVec2 a, IVec2 b);

#endif
