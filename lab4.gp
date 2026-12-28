# lab4.gp  --  distance between the two double pendulums.   gnuplot -p lab4.gp
set logscale y
set grid
set xlabel "t [s]"
set ylabel "distance |a - b| [rad]"
plot "lab4.dat" u 1:2 w l lw 2 t "two pendulums, eps apart at t = 0"
