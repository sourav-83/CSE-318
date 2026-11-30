#!/usr/bin/env python3
"""
Driver script for Experiments 1-4 (Section 17 of the assignment).
Calls the compiled ./tsp binary in "csv" mode and aggregates results.

Requires: g++-compiled binary named "tsp" in the same directory
          (build with: g++ -O2 -std=c++17 -o tsp 2205083.cpp)

Outputs (all under results/):
  exp1_greedy_vs_sa.csv       -> Experiment 1: Greedy vs SA per instance
  exp2_initial_temperature.csv-> Experiment 2: T0 = 100, 1000, 5000
  exp3_cooling_rate.csv       -> Experiment 3: alpha = 0.90, 0.95, 0.995
  exp4_init_method.csv        -> Experiment 4: random vs greedy init, 5 runs each
  raw_all_runs.csv            -> every single run logged (for transparency)
"""
import subprocess
import csv
import os
import statistics

BINARY = "./tsp"
INSTANCE_DIR = "instances"
RESULT_DIR = "results"
os.makedirs(RESULT_DIR, exist_ok=True)

INSTANCES = [
    ("small_10", 10),
    ("small_medium_20", 20),
    ("medium_50", 50),
    ("large_100", 100),
    ("larger_200", 200),
]

CSV_FIELDS = [
    "instance", "N", "T0", "alpha", "Tmin", "iterPerTemp", "maxIter", "seed",
    "initMethod", "greedyCost", "greedyTime", "saInitCost", "saBestCost",
    "saIterations", "saAccepted", "saWorseAccepted", "saTime"
]

raw_rows = []  # collect every run for the raw log


def run_once(instance_name, T0=1000, alpha=0.995, tmin=0.001, iter_per_temp=100,
             max_iter=100000, seed=1337, use_greedy_init=0):
    input_path = os.path.join(INSTANCE_DIR, f"{instance_name}.txt")
    cmd = [BINARY, input_path, str(T0), str(alpha), str(tmin), str(iter_per_temp),
           str(max_iter), str(seed), str(use_greedy_init), "csv", instance_name]
    result = subprocess.run(cmd, capture_output=True, text=True, check=True)
    line = result.stdout.strip()
    values = line.split(",")
    row = dict(zip(CSV_FIELDS, values))
    raw_rows.append(row)
    return row


def write_csv(path, fieldnames, rows):
    with open(path, "w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=fieldnames)
        writer.writeheader()
        for r in rows:
            writer.writerow(r)
    print(f"Wrote {path} ({len(rows)} rows)")


# ---------------------------------------------------------------------------
# Experiment 1: Greedy vs SA on all 5 instances (default parameters)
# ---------------------------------------------------------------------------
def experiment1():
    fieldnames = ["instance", "N", "greedyCost", "greedyTime", "saBestCost",
                  "saTime", "improvementPct"]
    rows = []
    for name, n in INSTANCES:
        row = run_once(name, seed=1337, use_greedy_init=0)
        greedy_cost = float(row["greedyCost"])
        sa_cost = float(row["saBestCost"])
        improvement = (greedy_cost - sa_cost) / greedy_cost * 100 if greedy_cost else 0
        rows.append({
            "instance": name, "N": n,
            "greedyCost": row["greedyCost"], "greedyTime": row["greedyTime"],
            "saBestCost": row["saBestCost"], "saTime": row["saTime"],
            "improvementPct": f"{improvement:.2f}"
        })
    write_csv(os.path.join(RESULT_DIR, "exp1_greedy_vs_sa.csv"), fieldnames, rows)


# ---------------------------------------------------------------------------
# Experiment 2: Different initial temperatures (T0 = 100, 1000, 5000)
# Run on a representative subset (small, medium, large) to keep runtime sane.
# ---------------------------------------------------------------------------
def experiment2():
    fieldnames = ["instance", "N", "T0", "saBestCost", "saAccepted",
                  "saWorseAccepted", "saTime"]
    rows = []
    subset = [("small_10", 10), ("medium_50", 50), ("large_100", 100)]
    for name, n in subset:
        for t0 in [100, 1000, 5000]:
            row = run_once(name, T0=t0, seed=1337, use_greedy_init=0)
            rows.append({
                "instance": name, "N": n, "T0": t0,
                "saBestCost": row["saBestCost"],
                "saAccepted": row["saAccepted"],
                "saWorseAccepted": row["saWorseAccepted"],
                "saTime": row["saTime"]
            })
    write_csv(os.path.join(RESULT_DIR, "exp2_initial_temperature.csv"), fieldnames, rows)


# ---------------------------------------------------------------------------
# Experiment 3: Different cooling rates (alpha = 0.90, 0.95, 0.995)
# ---------------------------------------------------------------------------
def experiment3():
    fieldnames = ["instance", "N", "alpha", "saBestCost", "saIterations", "saTime"]
    rows = []
    subset = [("small_10", 10), ("medium_50", 50), ("large_100", 100)]
    for name, n in subset:
        for alpha in [0.90, 0.95, 0.995]:
            row = run_once(name, alpha=alpha, seed=1337, use_greedy_init=0)
            rows.append({
                "instance": name, "N": n, "alpha": alpha,
                "saBestCost": row["saBestCost"],
                "saIterations": row["saIterations"],
                "saTime": row["saTime"]
            })
    write_csv(os.path.join(RESULT_DIR, "exp3_cooling_rate.csv"), fieldnames, rows)


# ---------------------------------------------------------------------------
# Experiment 4: Random vs Greedy initialization, 5 runs each (different seeds)
# ---------------------------------------------------------------------------
def experiment4():
    fieldnames = ["instance", "N", "initMethod", "bestOfRuns", "avgOfRuns",
                  "worstOfRuns", "avgTime"]
    rows = []
    seeds = [1337, 2024, 7, 555, 99991]
    for name, n in INSTANCES:
        for init_method, use_greedy in [("random", 0), ("greedy", 1)]:
            costs, times = [], []
            for s in seeds:
                row = run_once(name, seed=s, use_greedy_init=use_greedy)
                costs.append(float(row["saBestCost"]))
                times.append(float(row["saTime"]))
            rows.append({
                "instance": name, "N": n, "initMethod": init_method,
                "bestOfRuns": min(costs),
                "avgOfRuns": f"{statistics.mean(costs):.2f}",
                "worstOfRuns": max(costs),
                "avgTime": f"{statistics.mean(times):.6f}"
            })
    write_csv(os.path.join(RESULT_DIR, "exp4_init_method.csv"), fieldnames, rows)


if __name__ == "__main__":
    if not os.path.exists(BINARY):
        raise SystemExit(f"Binary '{BINARY}' not found. Build it first with:\n"
                          f"  g++ -O2 -std=c++17 -o tsp 2205083.cpp")

    print("Running Experiment 1: Greedy vs Simulated Annealing ...")
    experiment1()
    print("Running Experiment 2: Different initial temperatures ...")
    experiment2()
    print("Running Experiment 3: Different cooling rates ...")
    experiment3()
    print("Running Experiment 4: Random vs Greedy initialization (5 runs each) ...")
    experiment4()

    write_csv(os.path.join(RESULT_DIR, "raw_all_runs.csv"), CSV_FIELDS, raw_rows)
    print("\nAll experiments complete. See the 'results/' folder for CSV files.")
