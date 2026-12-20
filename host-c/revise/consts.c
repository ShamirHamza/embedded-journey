#include <stdio.h>

int main(void)
{
    int x = 7;
    int y = 5;

    /* Row 1: int *p */
    int *p1 = &x;
    *p1 = 100;      /* expect: OK */
    p1 = &y;        /* expect: OK */

    /* Row 2: const int *p   —  */
    const int *p2 = &x;
    *p2 = 100;      /* expect: error */
    p2 = &y;   /*expect ok  */
    /* Row 3: int *const p   — write it */
    int *const p3 = &x;
    *p3 = 100;      /* expect: ok */
    p3 = &y;       /*error- */
    /* Row 4: const int *const p — write it */
    const int *const p4 = &x;
    *p4 = 100;      /* expect: error */
    p4 = &y;        /* expect: error */
    return 0;
}