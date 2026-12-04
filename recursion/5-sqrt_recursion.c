#include "main.h"

/**
 * sqrt_helper - Finds the natural square root.
 * @n: The number.
 * @i: The current candidate.
 *
 * Return: Square root or -1.
 */
int sqrt_helper(int n, long i)
{
	if (i * i == n)
		return (i);

	if (i * i > n)
		return (-1);

	return (sqrt_helper(n, i + 1));
}

/**
 * _sqrt_recursion - Returns the natural square root.
 * @n: The number.
 *
 * Return: Square root or -1.
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	return (sqrt_helper(n, 0));
}
