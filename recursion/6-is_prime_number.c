#include "main.h"
/**
 *
 *
 */
int check_divisor(int n, int d)
{
    if (d * d > n)
        return (1);
    if (n % d == 0)
        return (0);
    return (check_divisor(n, d + 1));
}

int is_prime_number(int n)
{
    if (n < 2)
        return (0);
    return (check_divisor(n, 2));
}
