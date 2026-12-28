/* =====================================================================================
 *  lab1_one_step.c        UM4MEF11, class 1, exercise 1         (Moin, Examples 4.1 - 4.3)
 * =====================================================================================
 *
 *  WHAT THIS PROGRAM DOES
 *  ----------------------
 *  It solves the MODEL EQUATION (slide 8)
 *
 *        dy/dt = f(y) = lambda * y ,      y(0) = 1 ,      lambda = lr + i*li  (complex)
 *
 *  with THREE one-step methods, side by side:
 *        EE  explicit Euler     (slide 16)
 *        IE  implicit Euler     (slide 21)
 *        CN  Crank-Nicolson     (slide 24)
 *  and writes a table of numbers, lab1.dat, that gnuplot draws (lab1.gp).
 *  We know the EXACT solution y(t) = exp(lambda t) (slide 13): we can see at a
 *  glance which method is right, which is wrong, and HOW it is wrong.
 *
 *  THE ALGORITHM  (every time-marching code of this course looks like this)
 *  -------------
 *
 *               ( start )
 *                   |
 *        +----------v-----------+
 *        | read h, lambda, tmax |
 *        | y = y(0) ,  t = 0    |
 *        +----------+-----------+
 *                   |
 *                   v
 *              /---------\    no     +------------------+
 *        +---> | t < tmax | -------> | close file, stop |
 *        |     \---------/           +------------------+
 *        |          | yes
 *        |   +------v-------+
 *        |   | write t, y   |   to lab1.dat
 *        |   +------+-------+
 *        |          |
 *        |   +------v-------------+
 *        |   | y = step(y, h)     |   <-- THE METHOD: one function, called once per step
 *        |   +------+-------------+
 *        |          |
 *        |   +------v-------+
 *        +---| t = t + h    |
 *            +--------------+
 *
 *  The method lives ENTIRELY in the function step_...(). The loop does not care which
 *  method it is. A new method = a new step function, plugged into the same loop.
 *
 *  WHAT YOU HAVE TO DO
 *  -------------------
 *  The three step functions are EMPTY:  >>> TODO 1, 2, 3 <<<.
 *  Each one offers 2 or 3 candidate lines. Only one is right.
 *  Try them ONE AT A TIME: uncomment, compile, run, plot, look, think.
 *  Some will not compile, some compile but give a wrong curve. Find out why!
 *
 *  COMPILE, RUN, PLOT  (three commands, in a terminal, in this folder)
 *  ------------------
 *        gcc -Wall -o lab1 lab1_one_step.c -lm      compile (-lm: maths library, for exp)
 *        ./lab1                                     run: writes lab1.dat
 *        gnuplot -p lab1.gp                         plot
 *  To change h, lambda or tmax: edit the KNOBS just below, save, and do the 3 commands again.
 *
 *  COMPLEX NUMBERS IN C
 *  --------------------
 *  #include <complex.h> gives the type "double complex" and the imaginary unit I.
 *  z = 1.0 + 2.0*I;   then  + - * /  work as on paper.
 *  creal(z) real part, cimag(z) imaginary part, cabs(z) modulus, cexp(z) exponential.
 *  Why complex? The pendulum theta'' = -omega^2 theta is ONE complex equation,
 *  y' = i omega y with y = theta + i theta'/omega   (slide 11).
 * ===================================================================================== */

#include <stdio.h>      /* printf, fopen, fprintf                 */
#include <complex.h>    /* double complex, I, creal, cimag, cabs   */

/* ======================== KNOBS: change them, recompile, run ======================== *
 *                     h       lr      li     tmax
 *  Moin Example 4.1   1.0    -0.5     0.0    20.0     EE with a small step
 *  Moin Example 4.2   4.2    -0.5     0.0    20.0     EE with a big step... and IE
 *  Moin Example 4.3   0.15    0.0     4.0     6.0     an oscillator, omega = 4         */
double h    = 1.0;      /* time step                                       */
double lr   = -0.5;     /* real part of lambda:      decay (<0), growth (>0) */
double li   = 0.0;      /* imaginary part of lambda: oscillation             */
double tmax = 20.0;     /* final time                                      */
/* ==================================================================================== */

/* ---- the ODE: dy/dt = f(y) ------------------------------------------------------------ */
double complex lambda;                 /* global: every function can read it */

double complex f(double complex y)
{
    return lambda * y;                 /* the model equation, slide 8 */
}

/* ---- the methods: ONE STEP each.   input y_n  ->  output y_{n+1} ---------------------- */

/* >>> TODO 1 <<<  EXPLICIT EULER, slide 16 :   y_{n+1} = y_n + h f(y_n)
 *
 *      y_n                  y_{n+1}
 *       o - - - - - - - - - - x        the slope is taken at the LEFT end: it is known.
 *        \_ slope f(y_n)
 */
double complex step_ee(double complex y, double h)
{
    /* uncomment ONE line, and delete "return y;" below
     * (a)  return y + f(y);
     * (b)  return y + h * f(y);
     * (c)  return y + h f(y);
     */
    return y;          /* <- placeholder: does nothing, so that the code compiles */
}

/* >>> TODO 2 <<<  IMPLICIT EULER, slide 21 :   y_{n+1} = y_n + h f(y_{n+1})
 *
 *      y_n                  y_{n+1}
 *       x - - - - - - - - - - o        the slope is taken at the RIGHT end: UNKNOWN!
 *                   slope f(y_{n+1}) _/
 *
 *  f(y_{n+1}) is unknown, so we cannot "call f". Do it on paper first:
 *      y_{n+1} = y_n + h lambda y_{n+1}   ->   collect y_{n+1} on the left   ->  ?
 */
double complex step_ie(double complex y, double h)
{
    /* (a)  return y + h * f(y);
     * (b)  return y * (1.0 - h * lambda);
     * (c)  return y / (1.0 - h * lambda);
     */
    return y;          /* <- placeholder */
}

/* >>> TODO 3 <<<  CRANK-NICOLSON, slide 24 :   y_{n+1} = y_n + h/2 [ f(y_n) + f(y_{n+1}) ]
 *
 *      y_n                  y_{n+1}
 *       o - - - - - - - - - - o        the AVERAGE of the slopes at both ends
 *
 *  On paper: y_{n+1} on the left, y_n on the right, then divide.
 */
double complex step_cn(double complex y, double h)
{
    /* (a)  return y * (1.0 + h*lambda/2) / (1.0 - h*lambda/2);
     * (b)  return y * (1 + 1/2*h*lambda) / (1 - 1/2*h*lambda);
     * (c)  return y * (1.0 + h*lambda/2) / (1.0 + h*lambda/2);
     * Hint for (b): what is 1/2 in C?  Try  printf("%d\n", 1/2);
     */
    return y;          /* <- placeholder */
}

/* ---- the main program: the loop of the flowchart ---------------------------------------- */
int main(void)
{
    /* 1. lambda, from the knobs */
    lambda = lr + li * I;

    /* 2. a PREDICTION before computing: the amplification factors (y_{n+1} = sigma y_n).
     *    |sigma| > 1: the numerical solution grows at every step.
     *    Slides 13 (exact solution), 18 (EE), 21 (IE), 24 (CN).        */
    double complex z = lambda * h;
    printf("lambda = %g %+g i,   h = %g\n", lr, li, h);
    printf("|sigma| of the exact solution : %8.4f\n", cabs(cexp(z)));
    printf("|sigma| of explicit Euler     : %8.4f\n", cabs(1.0 + z));
    printf("|sigma| of implicit Euler     : %8.4f\n", cabs(1.0 / (1.0 - z)));
    printf("|sigma| of Crank-Nicolson     : %8.4f\n", cabs((1.0 + z/2) / (1.0 - z/2)));

    /* 3. initial condition */
    double complex y_ee = 1.0, y_ie = 1.0, y_cn = 1.0;
    double t = 0.0;
    FILE *out = fopen("lab1.dat", "w");
    fprintf(out, "# t  Re(exact)  Re(EE)  Re(IE)  Re(CN)  |EE|  |IE|  |CN|\n");

    /* 4. the time loop */
    while (t < tmax + 0.5 * h) {
        double complex y_exact = cexp(lambda * t);
        fprintf(out, "%10.4f %14.6e %14.6e %14.6e %14.6e %14.6e %14.6e %14.6e\n", t,
                creal(y_exact), creal(y_ee), creal(y_ie), creal(y_cn),
                cabs(y_ee), cabs(y_ie), cabs(y_cn));

        y_ee = step_ee(y_ee, h);       /* one step of each method */
        y_ie = step_ie(y_ie, h);
        y_cn = step_cn(y_cn, h);
        t = t + h;
    }
    fclose(out);
    printf("written: lab1.dat     now type:  gnuplot -p lab1.gp\n");

    /* 5. questions for your notebook
     *  Q1  Example 4.1 (h = 1): which method is closest to the exact curve?
     *  Q2  Example 4.2 (h = 4.2): EE changes sign at every step. Why? (compute sigma)
     *  Q3  lambda = -0.5: the largest h for which EE does not blow up? Predict it with
     *      slide 18, then run h = 3.9, 4.0, 4.1.
     *  Q4  Example 4.3, the pendulum: which method gains energy, which loses it, which
     *      keeps it? Columns |EE| |IE| |CN| (6, 7, 8) of lab1.dat, slide 25.
     *  Q5  Halve h: by how much does the error of EE at t = tmax go down? And of CN?    */
    return 0;
}
