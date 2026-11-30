#!/usr/bin/env python3
"""
Generates all graphs needed for the report (Section 17-18 of the assignment)
from the CSV files produced by run_experiments.py.

Assumes run_experiments.py has already been run and the following files
exist under results/:
    exp1_greedy_vs_sa.csv
    exp2_initial_temperature.csv
    exp3_cooling_rate.csv
    exp4_init_method.csv

Usage:
    python3 generate_graphs.py

Output: PNG files saved under graphs/
"""
import csv
import os
import matplotlib
matplotlib.use("Agg")  # no display needed, just save files
import matplotlib.pyplot as plt

RESULT_DIR = "results"
GRAPH_DIR = "graphs"
os.makedirs(GRAPH_DIR, exist_ok=True)


def read_csv(name):
    path = os.path.join(RESULT_DIR, name)
    with open(path, newline="") as f:
        return list(csv.DictReader(f))


def save(fig, filename):
    path = os.path.join(GRAPH_DIR, filename)
    fig.savefig(path, dpi=150, bbox_inches="tight")
    plt.close(fig)
    print(f"Saved {path}")


# ---------------------------------------------------------------------------
# Experiment 1: Greedy vs SA — grouped bar chart of cost, plus improvement %
# ---------------------------------------------------------------------------
def plot_experiment1():
    rows = read_csv("exp1_greedy_vs_sa.csv")
    instances = [r["instance"] for r in rows]
    greedy_costs = [float(r["greedyCost"]) for r in rows]
    sa_costs = [float(r["saBestCost"]) for r in rows]
    improvements = [float(r["improvementPct"]) for r in rows]

    x = range(len(instances))
    width = 0.35

    # Cost comparison bar chart
    fig, ax = plt.subplots(figsize=(8, 5))
    ax.bar([i - width / 2 for i in x], greedy_costs, width, label="Greedy")
    ax.bar([i + width / 2 for i in x], sa_costs, width, label="Simulated Annealing")
    ax.set_xticks(list(x))
    ax.set_xticklabels(instances, rotation=20, ha="right")
    ax.set_ylabel("Tour Cost")
    ax.set_title("Experiment 1: Greedy vs Simulated Annealing (Tour Cost)")
    ax.legend()
    fig.tight_layout()
    save(fig, "exp1_cost_comparison.png")

    # Improvement percentage
    fig, ax = plt.subplots(figsize=(8, 5))
    bars = ax.bar(instances, improvements, color="seagreen")
    ax.set_ylabel("Improvement (%)")
    ax.set_title("Experiment 1: SA Improvement Over Greedy")
    ax.set_xticks(range(len(instances)))
    ax.set_xticklabels(instances, rotation=20, ha="right")
    for b, v in zip(bars, improvements):
        ax.text(b.get_x() + b.get_width() / 2, v, f"{v:.1f}%",
                 ha="center", va="bottom", fontsize=9)
    fig.tight_layout()
    save(fig, "exp1_improvement_percentage.png")

    # Execution time comparison (log scale, since greedy is much faster)
    greedy_times = [float(r["greedyTime"]) for r in rows]
    sa_times = [float(r["saTime"]) for r in rows]
    fig, ax = plt.subplots(figsize=(8, 5))
    ax.bar([i - width / 2 for i in x], greedy_times, width, label="Greedy")
    ax.bar([i + width / 2 for i in x], sa_times, width, label="Simulated Annealing")
    ax.set_yscale("log")
    ax.set_xticks(list(x))
    ax.set_xticklabels(instances, rotation=20, ha="right")
    ax.set_ylabel("Execution Time (seconds, log scale)")
    ax.set_title("Experiment 1: Execution Time Comparison")
    ax.legend()
    fig.tight_layout()
    save(fig, "exp1_execution_time.png")


# ---------------------------------------------------------------------------
# Experiment 2: Initial temperature — line chart of SA best cost vs T0,
# one line per instance
# ---------------------------------------------------------------------------
def plot_experiment2():
    rows = read_csv("exp2_initial_temperature.csv")
    instances = sorted(set(r["instance"] for r in rows), key=lambda n: int(
        next(r["N"] for r in rows if r["instance"] == n)))

    fig, ax = plt.subplots(figsize=(8, 5))
    for inst in instances:
        sub = [r for r in rows if r["instance"] == inst]
        sub.sort(key=lambda r: float(r["T0"]))
        t0s = [float(r["T0"]) for r in sub]
        costs = [float(r["saBestCost"]) for r in sub]
        ax.plot(t0s, costs, marker="o", label=inst)
    ax.set_xscale("log")
    ax.set_xlabel("Initial Temperature (T0, log scale)")
    ax.set_ylabel("Best SA Cost")
    ax.set_title("Experiment 2: Effect of Initial Temperature on Solution Quality")
    ax.legend()
    fig.tight_layout()
    save(fig, "exp2_temperature_vs_cost.png")

    # Worse-moves-accepted vs T0 (shows exploration behaviour)
    fig, ax = plt.subplots(figsize=(8, 5))
    for inst in instances:
        sub = [r for r in rows if r["instance"] == inst]
        sub.sort(key=lambda r: float(r["T0"]))
        t0s = [float(r["T0"]) for r in sub]
        worse = [int(r["saWorseAccepted"]) for r in sub]
        ax.plot(t0s, worse, marker="o", label=inst)
    ax.set_xscale("log")
    ax.set_xlabel("Initial Temperature (T0, log scale)")
    ax.set_ylabel("Worse Moves Accepted")
    ax.set_title("Experiment 2: Exploration (Worse Moves Accepted) vs T0")
    ax.legend()
    fig.tight_layout()
    save(fig, "exp2_temperature_vs_exploration.png")


# ---------------------------------------------------------------------------
# Experiment 3: Cooling rate — line chart of SA best cost vs alpha
# ---------------------------------------------------------------------------
def plot_experiment3():
    rows = read_csv("exp3_cooling_rate.csv")
    instances = sorted(set(r["instance"] for r in rows), key=lambda n: int(
        next(r["N"] for r in rows if r["instance"] == n)))

    fig, ax = plt.subplots(figsize=(8, 5))
    for inst in instances:
        sub = [r for r in rows if r["instance"] == inst]
        sub.sort(key=lambda r: float(r["alpha"]))
        alphas = [float(r["alpha"]) for r in sub]
        costs = [float(r["saBestCost"]) for r in sub]
        ax.plot(alphas, costs, marker="o", label=inst)
    ax.set_xlabel("Cooling Rate (alpha)")
    ax.set_ylabel("Best SA Cost")
    ax.set_title("Experiment 3: Effect of Cooling Rate on Solution Quality")
    ax.legend()
    fig.tight_layout()
    save(fig, "exp3_cooling_vs_cost.png")

    # Cooling rate vs execution time (fast cooling = fewer total iterations)
    fig, ax = plt.subplots(figsize=(8, 5))
    for inst in instances:
        sub = [r for r in rows if r["instance"] == inst]
        sub.sort(key=lambda r: float(r["alpha"]))
        alphas = [float(r["alpha"]) for r in sub]
        times = [float(r["saTime"]) for r in sub]
        ax.plot(alphas, times, marker="o", label=inst)
    ax.set_xlabel("Cooling Rate (alpha)")
    ax.set_ylabel("Execution Time (seconds)")
    ax.set_title("Experiment 3: Cooling Rate vs Execution Time")
    ax.legend()
    fig.tight_layout()
    save(fig, "exp3_cooling_vs_time.png")


# ---------------------------------------------------------------------------
# Experiment 4: Random vs Greedy initialization — grouped bar of best/avg/worst
# ---------------------------------------------------------------------------
def plot_experiment4():
    rows = read_csv("exp4_init_method.csv")
    instances = sorted(set(r["instance"] for r in rows), key=lambda n: int(
        next(r["N"] for r in rows if r["instance"] == n)))

    random_avg = []
    greedy_avg = []
    for inst in instances:
        r_row = next(r for r in rows if r["instance"] == inst and r["initMethod"] == "random")
        g_row = next(r for r in rows if r["instance"] == inst and r["initMethod"] == "greedy")
        random_avg.append(float(r_row["avgOfRuns"]))
        greedy_avg.append(float(g_row["avgOfRuns"]))

    x = range(len(instances))
    width = 0.35
    fig, ax = plt.subplots(figsize=(8, 5))
    ax.bar([i - width / 2 for i in x], random_avg, width, label="Random Init (avg of 5 runs)")
    ax.bar([i + width / 2 for i in x], greedy_avg, width, label="Greedy Init (avg of 5 runs)")
    ax.set_xticks(list(x))
    ax.set_xticklabels(instances, rotation=20, ha="right")
    ax.set_ylabel("Average SA Best Cost")
    ax.set_title("Experiment 4: Random vs Greedy Initialization (Average Cost)")
    ax.legend()
    fig.tight_layout()
    save(fig, "exp4_avg_comparison.png")

    # Best / Avg / Worst spread per instance, per init method (error-bar style)
    fig, ax = plt.subplots(figsize=(9, 5))
    offset = 0
    labels = []
    positions = []
    for inst in instances:
        for method, color in [("random", "steelblue"), ("greedy", "darkorange")]:
            row = next(r for r in rows if r["instance"] == inst and r["initMethod"] == method)
            best = float(row["bestOfRuns"])
            avg = float(row["avgOfRuns"])
            worst = float(row["worstOfRuns"])
            ax.errorbar(offset, avg, yerr=[[avg - best], [worst - avg]],
                        fmt="o", color=color, capsize=5,
                        label=method if inst == instances[0] else None)
            positions.append(offset)
            labels.append(f"{inst}\n({method})")
            offset += 1
        offset += 0.5  # gap between instances
    ax.set_xticks(positions)
    ax.set_xticklabels(labels, rotation=45, ha="right", fontsize=8)
    ax.set_ylabel("SA Best Cost (best / avg / worst of 5 runs)")
    ax.set_title("Experiment 4: Best/Avg/Worst Spread by Initialization Method")
    ax.legend()
    fig.tight_layout()
    save(fig, "exp4_best_avg_worst_spread.png")


if __name__ == "__main__":
    for required in ["exp1_greedy_vs_sa.csv", "exp2_initial_temperature.csv",
                      "exp3_cooling_rate.csv", "exp4_init_method.csv"]:
        if not os.path.exists(os.path.join(RESULT_DIR, required)):
            raise SystemExit(
                f"Missing '{RESULT_DIR}/{required}'. Run run_experiments.py first."
            )

    print("Generating Experiment 1 graphs (Greedy vs SA)...")
    plot_experiment1()
    print("Generating Experiment 2 graphs (Initial Temperature)...")
    plot_experiment2()
    print("Generating Experiment 3 graphs (Cooling Rate)...")
    plot_experiment3()
    print("Generating Experiment 4 graphs (Init Method)...")
    plot_experiment4()

    print(f"\nAll graphs saved under '{GRAPH_DIR}/'.")
