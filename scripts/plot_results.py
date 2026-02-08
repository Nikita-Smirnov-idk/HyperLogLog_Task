#!/usr/bin/env python3
"""
Скрипт визуализации результатов HyperLogLog (Этап 2).
График 1: сравнение N_t и F_t^0 (одна реализация).
График 2: E(N_t) и область E ± σ.
"""
import csv
import os
import sys
import glob

try:
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    import numpy as np
except ImportError:
    print("Install matplotlib and numpy: pip install matplotlib numpy")
    sys.exit(1)

def find_data_dir():
    for d in ["data", "build/data", "../data"]:
        if os.path.isdir(d) and glob.glob(os.path.join(d, "graph1_*.csv")):
            return d
    return "data"

def load_graph1(path):
    steps, sizes, exact, estimate = [], [], [], []
    with open(path, newline="") as f:
        r = csv.DictReader(f)
        for row in r:
            steps.append(int(row["step"]))
            sizes.append(int(row["size"]))
            exact.append(float(row["exact"]))
            estimate.append(float(row["estimate"]))
    return steps, sizes, exact, estimate

def load_graph2(path):
    steps, sizes, mean_est, std_est, mean_exact = [], [], [], [], []
    with open(path, newline="") as f:
        r = csv.DictReader(f)
        for row in r:
            steps.append(int(row["step"]))
            sizes.append(int(row["size"]))
            mean_est.append(float(row["mean_estimate"]))
            std_est.append(float(row["std_estimate"]))
            mean_exact.append(float(row["mean_exact"]))
    return steps, sizes, mean_est, std_est, mean_exact

def main():
    data_dir = sys.argv[1] if len(sys.argv) > 1 else find_data_dir()
    if not os.path.isdir(data_dir):
        os.makedirs(data_dir, exist_ok=True)
        print("No data yet. Run hyperloglog_experiment first.")
        return

    graph1_files = sorted(glob.glob(os.path.join(data_dir, "graph1_*.csv")))
    graph2_files = sorted(glob.glob(os.path.join(data_dir, "graph2_*.csv")))
    # Стандартный HLL: graph1_n10000.csv; улучшенный: improved_graph1_n10000.csv
    graph1_files = [f for f in graph1_files if not os.path.basename(f).startswith("improved_")] + \
                   [f for f in graph1_files if os.path.basename(f).startswith("improved_")]
    graph2_files = [f for f in graph2_files if not os.path.basename(f).startswith("improved_")] + \
                   [f for f in graph2_files if os.path.basename(f).startswith("improved_")]
    if not graph1_files or not graph2_files:
        print("No graph CSV files in", data_dir)
        return

    os.makedirs("plots", exist_ok=True)

    for g1, g2 in zip(graph1_files, graph2_files):
        base = os.path.basename(g1)
        name = base.replace("graph1_", "").replace("improved_", "").replace(".csv", "")
        suffix = "_improved" if "improved" in base else ""
        # Graph 1: N_t vs F_t^0
        steps, sizes, exact, estimate = load_graph1(g1)
        fig, ax = plt.subplots(figsize=(8, 5))
        ax.plot(steps, exact, "b-", label=r"$F_t^0$ (точное)", linewidth=2)
        ax.plot(steps, estimate, "r--", label=r"$N_t$ (оценка HLL)", linewidth=1.5)
        ax.set_xlabel("Номер шага (момент времени t)")
        ax.set_ylabel("Количество уникальных элементов")
        ax.set_title(f"График 1: Сравнение оценки и точного значения (поток {name}){suffix}")
        ax.legend()
        ax.grid(True, alpha=0.3)
        fig.tight_layout()
        fig.savefig(os.path.join("plots", f"graph1_{name}{suffix}.png"), dpi=150)
        plt.close()

        # Graph 2: E(N_t) and band
        steps, sizes, mean_est, std_est, mean_exact = load_graph2(g2)
        fig, ax = plt.subplots(figsize=(8, 5))
        steps_a = np.array(steps)
        mean_a = np.array(mean_est)
        std_a = np.array(std_est)
        ax.plot(steps, mean_est, "b-", label=r"$\mathbb{E}(N_t)$", linewidth=2)
        ax.fill_between(steps_a, mean_a - std_a, mean_a + std_a, alpha=0.3, label=r"$\mathbb{E}(N_t) \pm \sigma_{N_t}$")
        ax.plot(steps, mean_exact, "k:", label=r"$\mathbb{E}(F_t^0)$", linewidth=1)
        ax.set_xlabel("Номер шага (момент времени t)")
        ax.set_ylabel("Количество уникальных элементов")
        ax.set_title(f"График 2: Статистики оценки (поток {name}){suffix}")
        ax.legend()
        ax.grid(True, alpha=0.3)
        fig.tight_layout()
        fig.savefig(os.path.join("plots", f"graph2_{name}{suffix}.png"), dpi=150)
        plt.close()

    print("Plots saved to plots/")

if __name__ == "__main__":
    main()
