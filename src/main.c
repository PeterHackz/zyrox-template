#include "ivec2.h"
#include <stdio.h>

int main(void)
{
    IVec2 a = ivec2(3, 4);
    IVec2 b = ivec2(1, -2);

    IVec2 sum = ivec2_add(a, b);
    IVec2 diff = ivec2_sub(a, b);

    const char *stackStrSample = "/stack:a = (%d, %d)\n";

    printf(stackStrSample, a.x, a.y);
    printf("b = (%d, %d)\n", b.x, b.y);

    printf("a + b = (%d, %d)\n", sum.x, sum.y);
    printf("a - b = (%d, %d)\n", diff.x, diff.y);

    printf("dot(a, b) = %d\n", ivec2_dot(a, b));
    printf("|a|^2 = %d\n", ivec2_len_sq(a));

    ivec_test(a, b);

    return 0;
}
