# lab1.gp  --  plots lab1.dat.   Usage:  gnuplot -p lab1.gp
set xlabel "t"
set ylabel "Re(y)"
set grid
set key outside
plot "lab1.dat" u 1:2 w l lw 3 lc "black" t "exact", \
     ""         u 1:3 w lp pt 7 t "explicit Euler", \
     ""         u 1:4 w lp pt 5 t "implicit Euler", \
     ""         u 1:5 w lp pt 9 t "Crank-Nicolson"
