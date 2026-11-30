import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

# plt.style.use("seaborn-v0_8-whitegrid")

# ============================================================
# FILE SETTINGS
# ============================================================

INPUT_CSV = "mancala_results.csv"
OUTPUT_DIR = Path("graphs")

OUTPUT_DIR.mkdir(parents=True, exist_ok=True)


# ============================================================
# READ CSV
# ============================================================

df = pd.read_csv(INPUT_CSV)

required_columns = [
    "ConfigID",
    "P1Heuristic",
    "P2Heuristic",
    "P1Depth",
    "P2Depth",
    "Winner",
    "TimeSec"
]

for column in required_columns:
    if column not in df.columns:
        raise ValueError(
            f"Column '{column}' is missing from {INPUT_CSV}"
        )


print(f"Loaded {len(df)} configurations.")


# ============================================================
# ALL HEURISTICS AND DEPTHS
#
# Nothing is hard-coded.
# Every heuristic/depth present in the CSV will be shown.
# ============================================================

all_heuristics = sorted(
    set(df["P1Heuristic"].dropna().unique())
    | set(df["P2Heuristic"].dropna().unique())
)

all_depths = sorted(
    set(df["P1Depth"].dropna().unique())
    | set(df["P2Depth"].dropna().unique())
)

print("Heuristics:", all_heuristics)
print("Depths:", all_depths)


# ============================================================
# SAVE GRAPH
# ============================================================

def save_graph(filename):
    path = OUTPUT_DIR / filename

    plt.tight_layout()
    plt.savefig(
        path,
        dpi=300,
        bbox_inches="tight"
    )

    plt.close()

    print(f"Saved: {path}")


# ============================================================
# 1. OVERALL RESULTS
# ============================================================

p1_wins = (df["Winner"] == 1).sum()
p2_wins = (df["Winner"] == 2).sum()
draws = (df["Winner"] == 0).sum()

labels = [
    "Player 1",
    "Player 2",
    "Draw"
]

values = [
    p1_wins,
    p2_wins,
    draws
]

plt.figure(figsize=(8, 6))

plt.bar(
    labels,
    values
)

plt.title("Overall Results")
plt.xlabel("Result")
plt.ylabel("Number of Games")

save_graph("01_overall_results.png")


# ============================================================
# 2. PLAYER 1 AND PLAYER 2 WINNERS BY HEURISTIC
#
# Both players are shown in ONE graph.
# Every heuristic appearing in the CSV is included.
# ============================================================

p1_wins_heuristic = (
    df[df["Winner"] == 1]
    .groupby("P1Heuristic")
    .size()
    .reindex(
        all_heuristics,
        fill_value=0
    )
)

p2_wins_heuristic = (
    df[df["Winner"] == 2]
    .groupby("P2Heuristic")
    .size()
    .reindex(
        all_heuristics,
        fill_value=0
    )
)

x = list(range(len(all_heuristics)))

bar_width = 0.35

plt.figure(figsize=(10, 6))

plt.bar(
    [i - bar_width / 2 for i in x],
    p1_wins_heuristic.values,
    width=bar_width,
    label="Player 1 Wins"
)

plt.bar(
    [i + bar_width / 2 for i in x],
    p2_wins_heuristic.values,
    width=bar_width,
    label="Player 2 Wins"
)

plt.xticks(
    x,
    [str(h) for h in all_heuristics]
)

plt.xlabel("Heuristic")
plt.ylabel("Number of Wins")
plt.title("Player 1 and Player 2 Wins by Heuristic")

plt.legend()

save_graph("02_wins_by_heuristic.png")


# ============================================================
# RESULT SCORE FOR PLAYER 1
#
# P1 win = 1
# Draw   = 0.5
# P2 win = 0
# ============================================================

df["P1Score"] = df["Winner"].map({
    1: 1.0,
    0: 0.5,
    2: 0.0
})


# ============================================================
# 3. HEURISTIC VS HEURISTIC
#
# Row    = Player 1 heuristic
# Column = Player 2 heuristic
#
# The matrix contains the average P1 score.
# ============================================================

heuristic_matrix = (
    df.pivot_table(
        index="P1Heuristic",
        columns="P2Heuristic",
        values="P1Score",
        aggfunc="mean"
    )
    .reindex(
        index=all_heuristics,
        columns=all_heuristics
    )
)

plt.figure(figsize=(10, 8))

plt.imshow(
    heuristic_matrix,
    aspect="auto",
    interpolation="nearest"
)

plt.xticks(
    range(len(all_heuristics)),
    [str(h) for h in all_heuristics]
)

plt.yticks(
    range(len(all_heuristics)),
    [str(h) for h in all_heuristics]
)

plt.xlabel("Player 2 Heuristic")
plt.ylabel("Player 1 Heuristic")
plt.title("Heuristic vs Heuristic")

plt.colorbar(
    label="P1 Score"
)

# Display matrix values
for i in range(len(all_heuristics)):
    for j in range(len(all_heuristics)):

        value = heuristic_matrix.iloc[i, j]

        if pd.isna(value):
            text = "N/A"
        else:
            text = f"{value:.2f}"

        plt.text(
            j,
            i,
            text,
            ha="center",
            va="center"
        )

save_graph("03_heuristic_vs_heuristic.png")


# ============================================================
# 4. DEPTH VS DEPTH
#
# Row    = Player 1 depth
# Column = Player 2 depth
# ============================================================

depth_matrix = (
    df.pivot_table(
        index="P1Depth",
        columns="P2Depth",
        values="P1Score",
        aggfunc="mean"
    )
    .reindex(
        index=all_depths,
        columns=all_depths
    )
)

plt.figure(figsize=(10, 8))

plt.imshow(
    depth_matrix,
    aspect="auto",
    interpolation="nearest"
)

plt.xticks(
    range(len(all_depths)),
    [str(d) for d in all_depths]
)

plt.yticks(
    range(len(all_depths)),
    [str(d) for d in all_depths]
)

plt.xlabel("Player 2 Depth")
plt.ylabel("Player 1 Depth")
plt.title("Depth vs Depth")

plt.colorbar(
    label="P1 Score"
)

# Display matrix values
for i in range(len(all_depths)):
    for j in range(len(all_depths)):

        value = depth_matrix.iloc[i, j]

        if pd.isna(value):
            text = "N/A"
        else:
            text = f"{value:.2f}"

        plt.text(
            j,
            i,
            text,
            ha="center",
            va="center"
        )

save_graph("04_depth_vs_depth.png")


# ============================================================
# 5. TIME VS DEPTH
#
# We use:
#
# Total Depth = P1Depth + P2Depth
#
# For each total depth, average execution time is calculated.
# ============================================================

df["TotalDepth"] = (
    df["P1Depth"] +
    df["P2Depth"]
)

time_vs_depth = (
    df.groupby("TotalDepth")["TimeSec"]
    .mean()
    .sort_index()
)

plt.figure(figsize=(10, 6))

plt.plot(
    time_vs_depth.index,
    time_vs_depth.values,
    marker="o"
)

plt.xlabel(
    "Total Search Depth (P1 Depth + P2 Depth)"
)

plt.ylabel(
    "Average Execution Time (seconds)"
)

plt.title(
    "Execution Time vs Total Search Depth"
)

plt.grid(True)

save_graph("05_time_vs_depth.png")


# ============================================================
# 6. PLAYER 1 AND PLAYER 2 WINNERS BY DEPTH
#
# Both players are shown in ONE graph.
# Every depth appearing in the CSV is included.
# ============================================================

p1_wins_depth = (
    df[df["Winner"] == 1]
    .groupby("P1Depth")
    .size()
    .reindex(
        all_depths,
        fill_value=0
    )
)

p2_wins_depth = (
    df[df["Winner"] == 2]
    .groupby("P2Depth")
    .size()
    .reindex(
        all_depths,
        fill_value=0
    )
)

x = list(range(len(all_depths)))

bar_width = 0.35

plt.figure(figsize=(10, 6))

plt.bar(
    [i - bar_width / 2 for i in x],
    p1_wins_depth.values,
    width=bar_width,
    label="Player 1 Wins"
)

plt.bar(
    [i + bar_width / 2 for i in x],
    p2_wins_depth.values,
    width=bar_width,
    label="Player 2 Wins"
)

plt.xticks(
    x,
    [str(d) for d in all_depths]
)

plt.xlabel("Search Depth")
plt.ylabel("Number of Wins")
plt.title("Player 1 and Player 2 Wins by Depth")

plt.legend()

save_graph("06_wins_by_depth.png")


# ============================================================
# FINISHED
# ============================================================

print()
print("All 6 graphs have been generated.")
print(f"Graphs are saved in: {OUTPUT_DIR.resolve()}")