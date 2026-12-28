UM4MEF11 - Class 1 - Solving ODEs in time

THE EXERCISES OF TODAY (one simple C file each, the test cases of the slides):

  lab1_one_step.c        explicit Euler, implicit Euler, Crank-Nicolson on y' = lambda y
                         test cases: Moin Ex. 4.1 (h=1, lambda=-0.5), 4.2 (h=4.2), 4.3 (h=0.15, lambda=4i)
  lab2_multistep_rk.c    AB2, RK2, RK4 on the same test cases
  lab3_pendulum.c        the pendulum, 2 unknowns, with RK4
  lab4_double_pendulum.c HOMEWORK: the double pendulum (chaos)

  Each code compiles and runs as it is, but does nothing useful until you fill its blank
  (the comment gives the slide number and 2-3 candidate lines). Change the test case in the
  KNOBS at the top of the file (h, lambda, tmax).

  1. compile:   gcc -Wall -o lab1 lab1_one_step.c -lm
  2. run:       ./lab1                      (writes lab1.dat)
  3. plot:      python3 lab1.py             or   gnuplot -p lab1.gp
  (same for lab2, lab3, lab4; python3 lab4_movie.py animates the double pendulum)

  A warning "unused variable" just means the blank is still empty.

bonus_hair_homework/   OPTIONAL, at home: the hair simulation of the slides. Not needed today.
