# lab4.py  --  distance between the two double pendulums (same as lab4.gp).   Usage:  python3 lab4.py
import numpy as np, matplotlib.pyplot as plt
d = np.loadtxt("lab4.dat")                      # columns: t, distance, then the bead positions
plt.semilogy(d[:, 0], d[:, 1], lw=2, label="two pendulums, eps apart at t = 0")
plt.xlabel("t [s]"); plt.ylabel("distance |a - b| [rad]"); plt.grid(which="both"); plt.legend()
plt.show()
