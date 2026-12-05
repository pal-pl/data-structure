#include <stdio.h>

int main(void)
{
    float f;
    float c;

    scanf("%f", &f);
    c = 5.0f / 9.0f * (f - 32.0f);

    printf("c=%.1f\n", c);
    return 0;
}
