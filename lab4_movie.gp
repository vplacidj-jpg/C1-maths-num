# lab4_movie.gp  --  a movie of the two double pendulums (blue = a, red = b).
# Usage:  gnuplot lab4_movie.gp        (press Ctrl-C in the terminal to stop)
set size square
set xrange [-2.2:2.2]
set yrange [-2.2:2.2]
unset key
do for [i=0:9999:10] {
    plot "lab4.dat" every ::i::i u (0):(0):3:4 w vectors nohead lw 4 lc "blue", \
         ""         every ::i::i u 3:4:($5-$3):($6-$4) w vectors nohead lw 4 lc "blue", \
         ""         every ::i::i u 3:4 w p pt 7 ps 2.5 lc "blue", \
         ""         every ::i::i u 5:6 w p pt 7 ps 2.5 lc "blue", \
         ""         every ::i::i u (0):(0):7:8 w vectors nohead lw 2 lc "red", \
         ""         every ::i::i u 7:8:($9-$7):($10-$8) w vectors nohead lw 2 lc "red", \
         ""         every ::i::i u 7:8 w p pt 7 ps 1.5 lc "red", \
         ""         every ::i::i u 9:10 w p pt 7 ps 1.5 lc "red"
    pause 0.02
}
