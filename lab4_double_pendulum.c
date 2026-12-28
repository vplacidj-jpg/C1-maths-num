/* =====================================================================================
 *  lab4_double_pendulum.c   UM4MEF11, class 1, exercise 4: CHAOS, 4 unknowns
 * =====================================================================================
 *
 *  THE PHYSICS (slide 46)
 *
 *            O  pivot
 *             \  L1        y[0] = th1   angle of the upper rod
 *              \ th1       y[1] = th2   angle of the lower rod
 *               O  m1      y[2] = w1    = th1'
 *               |          y[3] = w2    = th2'
 *               |  L2
 *          th2  |          The equations (Lagrange) are long, but they have the SAME
 *               O  m2      shape as before:   dy/dt = f(y),  with 4 unknowns.
 *
 *  THE BIG LESSON: the method does not care. Your step_rk4 of lab3 works here UNCHANGED.
 *  Only f changed, and N went from 2 to 4.
 *
 *  THE ALGORITHM: the flowchart of lab1, run TWICE, for two double pendulums that start
 *  a tiny bit apart (knob eps):
 *
 *        +-------------------------+
 *        | ya = start              |
 *        | yb = start + eps        |
 *        +------------+------------+
 *                     |
 *        +------------v------------+
 *        | step_rk4(ya, h)         |       same method, same h,
 *        | step_rk4(yb, h)         |       same equations...
 *        +------------+------------+
 *                     |
 *        +------------v------------+
 *        | write  t, |ya - yb|     |       ...how far apart are they?
 *        +-------------------------+
 *
 *  WHAT YOU HAVE TO DO
 *    TODO 1: paste YOUR step_rk4 from lab3. Change nothing (N is now 4: it adapts alone).
 *    Then play with the knobs: small angles (10 deg) and large angles (120 deg).
 *
 *        gcc -Wall -o lab4 lab4_double_pendulum.c -lm
 *        ./lab4
 *        gnuplot -p lab4.gp           (distance between the two pendulums, log scale)
 *        gnuplot lab4_movie.gp        (a movie of both pendulums!)
 * ===================================================================================== */

#include <stdio.h>
#include <math.h>

/* ======================== KNOBS: change them, recompile, run ======================== */
double h    = 0.002;    /* time step [s]                                     */
double th0  = 120.0;    /* initial angle of BOTH rods [degrees]: try 10, 120  */
double eps  = 1e-9;     /* difference between the two pendulums [rad]         */
double tmax = 20.0;     /* final time [s]                                     */
/* ==================================================================================== */

#define N  4
#define PI 3.14159265358979
double g = 9.81, L1 = 1.0, L2 = 1.0, m1 = 1.0, m2 = 1.0;

/* ---- the ODE: given (you do not need to derive it today, only to USE it) -------------- */
void f(double y[], double dydt[])
{
    double th1 = y[0], th2 = y[1], w1 = y[2], w2 = y[3];
    double d = th1 - th2;
    double D = 2*m1 + m2 - m2 * cos(2*d);

    dydt[0] = w1;
    dydt[1] = w2;
    dydt[2] = ( -g * (2*m1 + m2) * sin(th1) - m2 * g * sin(th1 - 2*th2)
                - 2 * sin(d) * m2 * (w2*w2*L2 + w1*w1*L1*cos(d)) ) / (L1 * D);
    dydt[3] = ( 2 * sin(d) * ( w1*w1*L1*(m1 + m2) + g*(m1 + m2)*cos(th1)
                + w2*w2*L2*m2*cos(d) ) ) / (L2 * D);
}

/* >>> TODO 1 <<<  paste here YOUR function step_rk4 of lab3 (slide 38)
 *                 and delete this empty one.                                            */
void step_rk4(double y[], double h)
{
}

int main(void)
{
    double ya[N], yb[N];
    ya[0] = th0 * PI / 180;   ya[1] = th0 * PI / 180;   ya[2] = 0;   ya[3] = 0;
    yb[0] = ya[0] + eps;      yb[1] = ya[1];            yb[2] = 0;   yb[3] = 0;
    double t = 0.0;

    FILE *out = fopen("lab4.dat", "w");
    fprintf(out, "# t  distance  xa1 ya1 xa2 ya2  xb1 yb1 xb2 yb2   (positions of the masses)\n");
    while (t < tmax + 0.5 * h) {
        double dist = fabs(ya[0] - yb[0]) + fabs(ya[1] - yb[1]);
        fprintf(out, "%10.4f %12.4e  %8.4f %8.4f %8.4f %8.4f  %8.4f %8.4f %8.4f %8.4f\n", t, dist,
                L1*sin(ya[0]), -L1*cos(ya[0]), L1*sin(ya[0]) + L2*sin(ya[1]), -L1*cos(ya[0]) - L2*cos(ya[1]),
                L1*sin(yb[0]), -L1*cos(yb[0]), L1*sin(yb[0]) + L2*sin(yb[1]), -L1*cos(yb[0]) - L2*cos(yb[1]));
        step_rk4(ya, h);
        step_rk4(yb, h);
        t = t + h;
    }
    fclose(out);
    printf("written: lab4.dat     now type:  gnuplot -p lab4.gp   or   gnuplot lab4_movie.gp\n");

    /* questions for your notebook
     *  Q1  th0 = 10 deg: the distance stays ~1e-9. th0 = 120 deg: it grows like exp(t)
     *      until it is of order 1. After how many seconds?
     *  Q2  Halve h. Does the time of Q1 change? Is the computation wrong, or the physics?
     *  Q3  So what can a numerical method promise for a chaotic system?
     *      (hint: energy, statistics, "it looks right": that is what films and games need) */
    return 0;
}
