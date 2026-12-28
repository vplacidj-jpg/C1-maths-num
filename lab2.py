# lab2.py  --  plots lab2.dat (same as lab2.gp).   Usage:  python3 lab2.py
import numpy as np, matplotlib.pyplot as plt
d = np.loadtxt("lab2.dat")                      # columns: t, exact, then one per method
plt.plot(d[:, 0], d[:, 1], "k-", lw=3, label="exact")
for col, name, mk in zip((2, 3, 4), ("AB2","RK2","RK4"), ("o", "s", "^")):
    plt.plot(d[:, 0], d[:, col], marker=mk, ms=4, label=name)
plt.xlabel("t"); plt.ylabel("Re(y)"); plt.grid(); plt.legend()
plt.show()
