# lab3.py  --  plots lab3.dat (same as lab3.gp).   Usage:  python3 lab3.py
import numpy as np, matplotlib.pyplot as plt
d = np.loadtxt("lab3.dat")                      # columns: t, theta, theta', E/E0, small-angle theta
fig, (a, b) = plt.subplots(2, 1, sharex=True)
a.plot(d[:, 0], d[:, 1], lw=2, label="computed"); a.plot(d[:, 0], d[:, 4], "--", label="small angles")
a.set_ylabel("theta [rad]"); a.grid(); a.legend()
b.plot(d[:, 0], d[:, 3], lw=2, label="energy"); b.set_ylabel("E / E0"); b.set_xlabel("t [s]"); b.grid(); b.legend()
plt.show()
