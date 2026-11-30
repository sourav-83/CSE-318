"""
generate_graphs.py

Reads 2205083.csv (Max-Cut heuristic/metaheuristic results) and produces
grouped bar-chart images (Matplotlib) comparing all algorithms across the
54 benchmark graph instances (G1-G54), split into five figures of ten (or
fewer) graphs each, matching the structure used in the LaTeX report
(report_2205083.tex).

Usage:
    python3 generate_graphs.py

Input:
    2205083.csv   (must be in the same folder as this script, or edit CSV_PATH below)

Output (saved into ./images/):
    graphs_G1_G10.png
    graphs_G11_G20.png
    graphs_G21_G30.png
    graphs_G31_G40.png
    graphs_G41_G54.png
    known_best_gap.png   (GRASP vs Known Best/Upper Bound, only for instances where it's known)
"""

import re
import csv
import os
import matplotlib.pyplot as plt
import numpy as np

CSV_PATH = "2205083.csv"
OUT_DIR = "images"
os.makedirs(OUT_DIR, exist_ok=True)


def graph_number(name):
    """Extract the numeric index from a name like 'g23.rud' -> 23."""
    m = re.search(r"g(\d+)", name)
    return int(m.group(1)) if m else 0


def parse_semi_greedy(cell):
    """'47.00 (a=0.50)' -> 47.00"""
    m = re.match(r"\s*(-?\d+\.?\d*)", cell)
    return float(m.group(1)) if m else float("nan")


def load_rows(path):
    rows = []
    with open(path, newline="") as f:
        reader = csv.DictReader(f)
        for row in reader:
            name = row["Name"].strip()
            rows.append({
                "name": name,
                "num": graph_number(name),
                "n": int(row["|V| or n"]),
                "m": int(row["|E| or m"]),
                "rand": float(row["Simple Randomized"]),
                "greedy": float(row["Simple Greedy"]),
                "semi": parse_semi_greedy(row["Semi-Greedy(alpha)"]),
                "ls_greedy": float(row["LocalSearch(from Greedy)"]),
                "ls_semi": float(row["LocalSearch(from Semi-Greedy)"]),
                "grasp_iters": int(row["GRASP Iterations"]),
                "grasp": float(row["GRASP Best Value"]),
                "known": row["Known Best/Upper Bound"].strip(),
            })
    rows.sort(key=lambda r: r["num"])
    return rows


def chunk(lst, size):
    for i in range(0, len(lst), size):
        yield lst[i:i + size]


def plot_group(group, fname, title):
    labels = [r["name"].replace(".rud", "").upper() for r in group]
    rand = [r["rand"] for r in group]
    greedy = [r["greedy"] for r in group]
    semi = [r["semi"] for r in group]
    ls_g = [r["ls_greedy"] for r in group]
    ls_s = [r["ls_semi"] for r in group]
    grasp = [r["grasp"] for r in group]

    x = np.arange(len(labels))
    n_bars = 6
    width = 0.8 / n_bars

    fig, ax = plt.subplots(figsize=(12, 6))

    series = [
        ("Randomized", rand, "#4C72B0"),
        ("Greedy", greedy, "#DD8452"),
        ("Semi-Greedy (\u03b1=0.5)", semi, "#8C8C8C"),
        ("Local Search (from Greedy)", ls_g, "#937860"),
        ("Local Search (from Semi-Greedy)", ls_s, "#8172B2"),
        ("GRASP (50 iters)", grasp, "#CCB974"),
    ]

    for i, (label, values, color) in enumerate(series):
        offset = (i - (n_bars - 1) / 2) * width
        ax.bar(x + offset, values, width, label=label, color=color)

    ax.set_title(title)
    ax.set_ylabel("Max Cut Value")
    ax.set_xticks(x)
    ax.set_xticklabels(labels, rotation=0)
    ax.axhline(0, color="black", linewidth=0.8)
    ax.legend(fontsize=8, ncol=2)
    ax.grid(axis="y", linestyle="--", alpha=0.4)

    fig.tight_layout()
    fig.savefig(os.path.join(OUT_DIR, fname), dpi=200)
    plt.close(fig)
    print(f"Saved {fname}")


def plot_known_gap(rows, fname):
    known_rows = [r for r in rows if r["known"] != ""]
    known_rows.sort(key=lambda r: r["num"])

    labels = [r["name"].replace(".rud", "").upper() for r in known_rows]
    grasp = [r["grasp"] for r in known_rows]
    known = [float(r["known"]) for r in known_rows]

    x = np.arange(len(labels))
    width = 0.38

    fig, ax = plt.subplots(figsize=(13, 5.5))
    ax.bar(x - width / 2, grasp, width, label="GRASP Best", color="#CCB974")
    ax.bar(x + width / 2, known, width, label="Known Best / Upper Bound", color="#55A868")

    ax.set_title("GRASP Best vs. Known Best/Upper Bound (instances with a known value)")
    ax.set_ylabel("Max Cut Value")
    ax.set_xticks(x)
    ax.set_xticklabels(labels, rotation=45, ha="right")
    ax.legend()
    ax.grid(axis="y", linestyle="--", alpha=0.4)

    fig.tight_layout()
    fig.savefig(os.path.join(OUT_DIR, fname), dpi=200)
    plt.close(fig)
    print(f"Saved {fname}")


def main():
    rows = load_rows(CSV_PATH)
    groups = list(chunk(rows, 10))
    fnames = [
        ("graphs_G1_G10.png", "Max-Cut Heuristics Comparison (Graphs G1 - G10)"),
        ("graphs_G11_G20.png", "Max-Cut Heuristics Comparison (Graphs G11 - G20)"),
        ("graphs_G21_G30.png", "Max-Cut Heuristics Comparison (Graphs G21 - G30)"),
        ("graphs_G31_G40.png", "Max-Cut Heuristics Comparison (Graphs G31 - G40)"),
        ("graphs_G41_G54.png", "Max-Cut Heuristics Comparison (Graphs G41 - G54)"),
    ]
    for group, (fname, title) in zip(groups, fnames):
        plot_group(group, fname, title)

    plot_known_gap(rows, "known_best_gap.png")


if __name__ == "__main__":
    main()
