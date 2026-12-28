# lab3.gp  --  plots lab3.dat.   Usage:  gnuplot -p lab3.gp
set multiplot layout 2,1
set grid
set xlabel "t [s]"
set ylabel "theta [rad]"
plot "lab3.dat" u 1:2 w l lw 2 t "computed", "" u 1:5 w l dt 2 t "small angles"
set ylabel "E / E0"
plot "lab3.dat" u 1:4 w l lw 2 t "energy"
unset multiplot
