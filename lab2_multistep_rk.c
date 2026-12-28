/* =====================================================================================
 *  lab2_multistep_rk.c     UM4MEF11, class 1, exercise 2        (Moin, Examples 4.5 - 4.7)
 * =====================================================================================
 *
 *  Same model equation as lab1:  dy/dt = f(y) = lambda*y,  y(0) = 1   (slide 8)
 *  Same loop, same idea: ONE function per method. New methods:
 *
 *        AB2  Adams-Bashforth, 2nd order    MULTISTEP    slide 35
 *        RK2  Runge-Kutta, 2nd order        one-step     slide 37
 *        RK4  Runge-Kutta, 4th order        one-step     slide 38
 *
 *  MULTISTEP: remember the past              RUNGE-KUTTA: explore inside the step
 *
 *     y_{n-1}    y_n      y_{n+1}               y_n       (stages)       y_{n+1}
 *       o---------o---------?                    o----k1----k2----k3-----?
 *     f_{n-1}    f_n                           several slopes inside ONE step,
 *     slopes ALREADY computed                  then a weighted average
 *     (1 new f per step: cheap)                (2 or 4 f per step: costly)
 *
 *  THE ALGORITHM: the flowchart of lab1, with ONE change for the multistep method.
 *
 *        +--------------------------+
 *        | y = step(y, h)           |   RK2, RK4: as in lab1
 *        +--------------------------+
 *
 *        +--------------------------+
 *        | y_new = step(y, y_old, h)|   AB2 needs the previous value too...
 *        | y_old = y                |   ...so we keep it: shift the "memory"
 *        | y     = y_new            |      yesterday <- today <- tomorrow
 *        +--------------------------+
 *
 *     and AB2 cannot start alone (at t = 0 there is no y_{-1}): the FIRST step is made
 *     with a one-step method (here RK2), as Moin does.
 *
 *  WHAT YOU HAVE TO DO:  >>> TODO 1, 2, 3 <<<, 2 or 3 candidates each. Same game as lab1.
 *
 *        gcc -Wall -o lab2 lab2_multistep_rk.c -lm
 *        ./lab2
 *        gnuplot -p lab2.gp
 * ===================================================================================== */

#include <stdio.h>
#include <complex.h>

/* ======================== KNOBS: change them, recompile, run ======================== *
 *                     h       lr      li     tmax
 *  Moin Example 4.6   0.15    0.0     4.0     6.0     oscillator: RK2 vs RK4
 *  Moin Example 4.7   0.1     0.0     4.0     6.0     oscillator: AB2
 *  decay              1.0    -0.5     0.0    20.0     compare with lab1                 */
double h    = 0.15;
double lr   = 0.0;
double li   = 4.0;
double tmax = 6.0;
/* ==================================================================================== */

double complex lambda;
double complex f(double complex y) { return lambda * y; }

/* >>> TODO 1 <<<  ADAMS-BASHFORTH 2, slide 35 :
 *                 y_{n+1} = y_n + h [ 3/2 f(y_n) - 1/2 f(y_{n-1}) ]
 *
 *     f_{n-1}      f_n
 *        o----------o- - - - - - >        extrapolate the slope to the middle
 *                                         of the next step: t_n + h/2
 */
double complex step_ab2(double complex y, double complex y_old, double h)
{
    /* (a)  return y + h * (3/2 * f(y) - 1/2 * f(y_old));
     * (b)  return y + h * (1.5 * f(y) - 0.5 * f(y_old));
     * (c)  return y + h * (1.5 * f(y_old) - 0.5 * f(y));
     */
    return y;          /* <- placeholder */
}

/* RK2 (midpoint), slide 37 : two slopes per step
 *
 *     y_n      y_n + h/2 k1        y_{n+1}
 *      o------------x----------------?       k1 at the start, k2 at the MIDDLE,
 *     k1            k2                       then k2 is used for the whole step
 */
double complex step_rk2(double complex y, double h)
{
    double complex k1 = f(y);
    double complex k2 = f(y + 0.5 * h * k1);
    /* >>> TODO 2 <<<
     * (a)  return y + h * k1;
     * (b)  return y + h * k2;
     * (c)  return y + h / 2 * (k1 + k2);
     * One is explicit Euler, one is our midpoint RK2, one mixes them and is only 1st order.
     * Which is which? Try all three, halve h, and watch the error at t = tmax.
     */
    return y;          /* <- placeholder. The compiler warns "unused variable k2": of course! */
}

/* RK4, slide 38 : four slopes, weights 1/6, 2/6, 2/6, 1/6 (Simpson's rule!)
 *
 *     y_n            t_n + h/2             y_{n+1}
 *      o-----------------x--------------------?
 *     k1              k2, k3                  k4
 */
double complex step_rk4(double complex y, double h)
{
    double complex k1 = f(y);
    double complex k2 = f(y + 0.5 * h * k1);
    double complex k3 = f(y + 0.5 * h * k2);
    double complex k4 = f(y + h * k3);
    /* >>> TODO 3 <<<
     * (a)  return y + h / 6 * (k1 + 2*k2 + 2*k3 + k4);
     * (b)  return y + h / 4 * (k1 + k2 + k3 + k4);
     * (c)  return y + h * (k1 + 2*k2 + 2*k3 + k4) / 6;
     * Two are right! Why? And the wrong one: which order is it? (measure it: halve h)
     */
    return y;          /* <- placeholder. The compiler warns "unused variable k4": of course! */
}

int main(void)
{
    lambda = lr + li * I;

    double complex y_rk2 = 1.0, y_rk4 = 1.0;
    double complex y_ab2_old = 1.0;                    /* y_0                           */
    double complex y_ab2 = step_rk2(y_ab2_old, h);     /* y_1: the starting step, RK2   */
    double t = 0.0;

    FILE *out = fopen("lab2.dat", "w");
    fprintf(out, "# t Re(exact) Re(AB2) Re(RK2) Re(RK4) |AB2| |RK2| |RK4|\n");
    fprintf(out, "%10.4f %14.6e %14.6e %14.6e %14.6e %14.6e %14.6e %14.6e\n",
            t, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0);     /* t = 0: everybody starts at 1 */

    while (t < tmax - 0.5 * h) {
        /* one step of each method */
        double complex y_new = step_ab2(y_ab2, y_ab2_old, h);
        y_ab2_old = y_ab2;                 /* shift the memory: yesterday <- today */
        y_ab2     = y_new;                 /*                   today <- tomorrow  */
        y_rk2 = step_rk2(y_rk2, h);
        y_rk4 = step_rk4(y_rk4, h);
        t = t + h;

        double complex y_exact = cexp(lambda * t);
        /* careful: y_ab2 is one step AHEAD (it started at y_1), so we print y_ab2_old */
        fprintf(out, "%10.4f %14.6e %14.6e %14.6e %14.6e %14.6e %14.6e %14.6e\n",
                t, creal(y_exact), creal(y_ab2_old), creal(y_rk2), creal(y_rk4),
                cabs(y_ab2_old), cabs(y_rk2), cabs(y_rk4));
    }
    fclose(out);
    printf("written: lab2.dat     now type:  gnuplot -p lab2.gp\n");

    /* questions for your notebook
     *  Q1  Example 4.6 (h = 0.15): amplitude |y| of RK2 and RK4 at t = 6. Compare with
     *      the amplitude errors of slides 37 and 39.
     *  Q2  Example 4.7 (h = 0.1): AB2 slowly GROWS (column |AB2|). Slide 36.
     *  Q3  RK4 calls f 4 times per step, AB2 only once. At the SAME cost, RK4 can use
     *      a step 4 times larger. Who wins then?
     *  Q4  With h = 0.8 and lambda = 4i (knobs), RK4 is unstable, with h = 0.7 it is not. Why?
     *      (slide 38: the RK4 stability region reaches 2.83 on the imaginary axis)  */
    return 0;
}
