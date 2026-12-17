import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

df = pd.read_csv("timings.csv")
sizes = df["size"].values
ins_time = df["insertion_ns"].values
qs_time = df["quicksort_ns"].values

diff = ins_time - qs_time
cross_indices = np.where(np.diff(np.sign(diff)) > 0)[0]

threshold_n = None
threshold_t = None

if len(cross_indices) > 0:
    idx = cross_indices[0]
    x1, x2 = sizes[idx], sizes[idx + 1]
    y1, y2 = diff[idx], diff[idx + 1]
    threshold_n = x1 - y1 * (x2 - x1) / (y2 - y1)
    threshold_t = np.interp(threshold_n, sizes, ins_time)

plt.figure(figsize=(10, 6))
plt.plot(sizes, ins_time, label="Insertion Sort", color="#1f77b4", linewidth=2.2)
plt.plot(sizes, qs_time, label="QuickSort (Pure)", color="#ff7f0e", linewidth=2.2)

if threshold_n is not None:
    plt.scatter([threshold_n], [threshold_t], color="red", zorder=5, s=80)
    plt.axvline(x=threshold_n, color="red", linestyle="--", alpha=0.6,
                label=f"Threshold Point (N ≈ {threshold_n:.1f})")
    plt.annotate(
        f"Threshold: N ≈ {round(threshold_n)}\n({threshold_t:.1f} ns)",
        xy=(threshold_n, threshold_t),
        xytext=(threshold_n + 6, threshold_t * 0.85),
        arrowprops=dict(facecolor="red", shrink=0.08, width=1.5, headwidth=6),
        fontsize=10,
        fontweight="bold",
        color="darkred"
    )

plt.title("Сравнение производительности: Insertion Sort vs QuickSort", fontsize=14, pad=12)
plt.xlabel("Размер массива (N элементов)", fontsize=12)
plt.ylabel("Среднее время выполнения (наносекунды)", fontsize=12)
plt.grid(True, linestyle=":", alpha=0.7)
plt.legend(fontsize=11)
plt.tight_layout()

plt.savefig("threshold_comparison.png", dpi=300)
plt.show()
