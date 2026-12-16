import pandas as pd
import matplotlib
matplotlib.use("QtAgg")
import matplotlib.pyplot as plt

df = pd.read_csv("output/test.csv")

plt.figure(figsize=(8, 5))
plt.plot(df["n"], df["time_ms_i"], label="insertionSort (Iterative)", color="crimson", linewidth=2)
plt.plot(df["n"], df["time_ms_m"], label="mergeSort (Recursive)", color="blue", linewidth=2)

plt.title("C++ Function Time Complexity")
plt.xlabel("Input Size (n)")
plt.ylabel("Runtime (ms)")
plt.grid(True, linestyle="--", alpha=0.6)
plt.legend()
plt.tight_layout()
plt.savefig("output/test.png", dpi=300)
plt.show()
