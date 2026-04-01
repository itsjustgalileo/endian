#include <stdio.h>
#include <assert.h>

#include "endian.h"

int main(void)
{
    uint32_t x = 0x12345678;

    assert(le32(x) == 0x12345678);
    assert(be32(x) == 0x78563412);

    printf("All tests passed successfully!\n");

    return 0;
}
