# lab1.py  --  plots lab1.dat (same as lab1.gp).   Usage:  python3 lab1.py
import numpy as np, matplotlib.pyplot as plt
d = np.loadtxt("lab1.dat")                      # columns: t, exact, then one per method
plt.plot(d[:, 0], d[:, 1], "k-", lw=3, label="exact")
for col, name, mk in zip((2, 3, 4), ("explicit Euler","implicit Euler","Crank-Nicolson"), ("o", "s", "^")):
    plt.plot(d[:, 0], d[:, col], marker=mk, ms=4, label=name)
plt.xlabel("t"); plt.ylabel("Re(y)"); plt.grid(); plt.legend()
plt.show()
