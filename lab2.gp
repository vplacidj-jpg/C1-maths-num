# lab2.gp  --  plots lab2.dat.   Usage:  gnuplot -p lab2.gp
set xlabel "t"
set ylabel "Re(y)"
set grid
set key outside
plot "lab2.dat" u 1:2 w l lw 3 lc "black" t "exact", \
     ""         u 1:3 w lp pt 5 t "AB2", \
     ""         u 1:4 w lp pt 9 t "RK2", \
     ""         u 1:5 w lp pt 13 t "RK4"
