/**
 * Set of macros for common math operations
 *
 */
#ifndef _MATH_H
#define _MATH_H

/**
 * Calculate modulo using bitwise operations when using
 * power of two numbers.
 *
 * (Q)uotient.
 * (D)ividend needs to be power of 2.
 *
 */
#define FAST_MODULO(Q, D) (Q & (D - 1))

/**
 *  Multiple using bitwise operations
 *
 * (N)umber.
 * (M)ultiplier needs to be power of 2.
 *
 */
#define FAST_MULTIPLY(N, M) (N << __builtin_clz(M))

/**
 * Calculate division using bitwise operations when
 * using power of two numbers.
 *
 * (Q)uotient.
 * (D)ividend needs to be power of 2.
 *
 */
#define FAST_DIVIDE(Q, D) (Q >> __builtin_ctz(D))

/**
 * Check if number is power of two using bitwise operations
 *
 * (N)umber
 *
 */
#define FAST_IS_POW2(N) ((N > 0) && ((N & (N - 1)) == 0))

/**
 * Round Up given number to next multiple of second number
 *
 */
#define ROUND_UP(n, m) (((n) + (m) - 1) / (m) * (m))

#endif  // _MATH_H