# lab4_movie.py  --  a movie of the two double pendulums (blue = a, red = b).   Usage:  python3 lab4_movie.py
import numpy as np, matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
d = np.loadtxt("lab4.dat")[::10]                # columns 3..10: x1a y1a x2a y2a x1b y1b x2b y2b
fig, ax = plt.subplots(); ax.set_aspect("equal"); ax.set_xlim(-2.2, 2.2); ax.set_ylim(-2.2, 2.2)
la, = ax.plot([], [], "o-", color="blue", lw=4, ms=12)
lb, = ax.plot([], [], "o-", color="red", lw=2, ms=7)
def frame(i):
    r = d[i]
    la.set_data([0, r[2], r[4]], [0, r[3], r[5]]); lb.set_data([0, r[6], r[8]], [0, r[7], r[9]])
    return la, lb
anim = FuncAnimation(fig, frame, frames=len(d), interval=20, blit=True)
plt.show()
