// Project Euler – Problem 23
// Title: Non-Abundant Sums
// Link: https://projecteuler.net/problem=23
//
// Find the sum of all positive integers
// that cannot be written as the sum of two abundant numbers.

#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define LIMIT 28123

bool is_abundant(int n)
{
    int div_sum = 0;
    int sqrt_n = (int)sqrt(n);

    for (int i = 1; i <= sqrt_n; i++)
    {
        if (n % i == 0)
        {
            div_sum += i;

            int other = n / i;
            if (other != i && other != n)
            {
                div_sum += other;
            }
        }
    }
    return div_sum > n;
}

int main(void)
{
    int abundant_nums[7000]; 
    int abundant_count = 0;

    for (int i = 12; i < LIMIT; i++)
    {
        if (is_abundant(i))
        {
            abundant_nums[abundant_count++] = i;
        }
    }

    bool sum_abundant[LIMIT] = { false };

    for (int i = 0; i < abundant_count; i++)
    {
        for (int j = i; j < abundant_count; j++)
        {
            int x = abundant_nums[i] + abundant_nums[j];
            if (x < LIMIT)
            {
                sum_abundant[x] = true;
            }
            else
            {
                break;
            }
        }
    }

    int result = 0;
    for (int i = 0; i < LIMIT; i++)
    {
        if (!sum_abundant[i])
        {
            result += i;
        }
    }

    printf("Sum of all the positive integers which cannot be written as the sum of two abundant numbers: %d\n", result);
    return 0;
}
