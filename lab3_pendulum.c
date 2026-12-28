/* =====================================================================================
 *  lab3_pendulum.c        UM4MEF11, class 1, exercise 3: a REAL pendulum, 2 unknowns
 * =====================================================================================
 *
 *  THE PHYSICS (slide 42)
 *
 *            O  pivot                      theta'' = -(g/L) sin(theta)
 *            |\
 *            | \  L                        A second-order ODE = TWO first-order ODEs:
 *            |  \                              y[0] = theta      (angle)
 *            |th \                             y[1] = theta'     (angular velocity)
 *            |    O  mass m
 *                 |                        d y[0]/dt = y[1]
 *                 v  m g                   d y[1]/dt = -(g/L) sin(y[0])
 *
 *  Now y is a VECTOR (an array of 2 numbers, real) and f is a function that fills a vector.
 *  sin(theta) makes it NONLINEAR: no exact solution any more (except for small angles,
 *  where sin(theta) ~ theta and we are back to lab1 with lambda = +/- i omega).
 *
 *  THE ALGORITHM: the flowchart of lab1, unchanged. Only "y" became an array.
 *
 *        +---------------------+
 *        | y = step(y, h)      |      step_ee  :  1 call of f
 *        +---------------------+      step_rk4 :  4 calls of f
 *
 *        and inside f:      y[0], y[1]  --->  [ f ]  --->  dydt[0], dydt[1]
 *
 *  IN C, A FUNCTION CANNOT RETURN AN ARRAY. We pass the array, and the function writes in it:
 *        void f(double y[], double dydt[])      reads y, writes dydt
 *        void step_rk4(double y[], double h)     reads y_n, overwrites it with y_{n+1}
 *
 *  WHAT YOU HAVE TO DO
 *    TODO 1: the second equation inside f.
 *    TODO 2: the last line of RK4, for a vector: a loop over the components.
 *    Then: compare EE and RK4 (method = 1 or 4), small and large angles, and the ENERGY.
 *
 *        gcc -Wall -o lab3 lab3_pendulum.c -lm
 *        ./lab3
 *        gnuplot -p lab3.gp
 * ===================================================================================== */

#include <stdio.h>
#include <math.h>       /* sin, cos, sqrt */

/* ======================== KNOBS: change them, recompile, run ======================== */
int    method = 4;      /* 1 = explicit Euler,  4 = RK4               */
double h      = 0.05;   /* time step [s]                              */
double theta0 = 30.0;   /* initial angle [degrees]: try 5, 90, 170    */
double tmax   = 20.0;   /* final time [s]                             */
double g = 9.81;        /* gravity [m/s^2]                            */
double L = 1.0;         /* length [m]                                 */
/* ==================================================================================== */

#define N  2                        /* number of unknowns: theta and theta' */
#define PI 3.14159265358979

/* ---- the ODE: dy/dt = f(y) ------------------------------------------------------------ */
void f(double y[], double dydt[])
{
    dydt[0] = y[1];                    /* d theta / dt  = theta'                */
    /* >>> TODO 1 <<<   d theta' / dt = -(g/L) sin(theta)     (slide 42)
     * (a)  dydt[1] = -(g/L) * sin(y[1]);
     * (b)  dydt[1] = -(g/L) * sin(y[0]);
     * (c)  dydt[1] = -(g/L) * y[0];          (this one is not "wrong": what is it?)
     */
    dydt[1] = 0.0;     /* <- placeholder: no gravity! */
}

/* ---- explicit Euler for a vector: given, as an example ------------------------------- */
void step_ee(double y[], double h)
{
    double k[N];
    f(y, k);                                    /* k = f(y_n)            */
    for (int i = 0; i < N; i++)
        y[i] = y[i] + h * k[i];                 /* y_{n+1} = y_n + h k   */
}

/* ---- RK4 for a vector, slide 38: the same four stages as lab2, component by component */
void step_rk4(double y[], double h)
{
    double k1[N], k2[N], k3[N], k4[N], tmp[N];

    f(y, k1);
    for (int i = 0; i < N; i++) tmp[i] = y[i] + 0.5 * h * k1[i];
    f(tmp, k2);
    for (int i = 0; i < N; i++) tmp[i] = y[i] + 0.5 * h * k2[i];
    f(tmp, k3);
    for (int i = 0; i < N; i++) tmp[i] = y[i] + h * k3[i];
    f(tmp, k4);

    /* >>> TODO 2 <<<  y_{n+1} = y_n + h/6 (k1 + 2 k2 + 2 k3 + k4), for every component i
     * (a)  for (int i = 0; i < N; i++) y[i] = y[i] + h / 6 * (k1[i] + 2*k2[i] + 2*k3[i] + k4[i]);
     * (b)  y = y + h / 6 * (k1 + 2*k2 + 2*k3 + k4);
     * (c)  for (int i = 1; i <= N; i++) y[i] = y[i] + h / 6 * (k1[i] + 2*k2[i] + 2*k3[i] + k4[i]);
     * (b) is what you would write in Python/Matlab. What does the C compiler say?
     * (c) may even run... and write OUTSIDE the array. C does not check. Be careful.
     */
}

/* ---- energy per unit mass: kinetic + potential. Exactly constant for the true pendulum */
double energy(double y[])
{
    return 0.5 * L * L * y[1] * y[1] + g * L * (1.0 - cos(y[0]));
}

int main(void)
{

    double y[N];
    y[0] = theta0 * PI / 180.0;      /* degrees -> radians        */
    y[1] = 0.0;                        /* released with no velocity */
    double E0 = energy(y), t = 0.0;
    double omega = sqrt(g / L);        /* small-angle pulsation     */

    FILE *out = fopen("lab3.dat", "w");
    fprintf(out, "# t  theta  theta'  E/E0  theta_small_angles\n");
    while (t < tmax + 0.5 * h) {
        fprintf(out, "%10.4f %14.6e %14.6e %14.6e %14.6e\n", t, y[0], y[1],
                energy(y) / E0, theta0 * PI / 180.0 * cos(omega * t));
        if (method == 1) step_ee(y, h);       /* <- plug in the method you want */
        else             step_rk4(y, h);
        t = t + h;
    }
    fclose(out);
    printf("written: lab3.dat     now type:  gnuplot -p lab3.gp\n");

    /* questions for your notebook
     *  Q1  theta0 = 5 deg: RK4 and the small-angle solution (column 5) agree. And at 90 deg?
     *      At 170 deg? Which one is wrong, and why?
     *  Q2  Column 4 is the energy E/E0, exactly 1 for the true pendulum. Plot it for EE and
     *      RK4. EE gains energy at every step: you have seen why in lab1, Example 4.3.
     *  Q3  Change only f, not the methods: add friction, dydt[1] = ... - c * y[1].
     *      Nothing else changes. This is the power of "a method is a function".            */
    return 0;
}
