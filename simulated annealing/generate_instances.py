#!/usr/bin/env python3
"""
Generates TSP test instances required by Section 16 of the assignment:
Small (10), Small-Medium (20), Medium (50), Large (100), Larger (200).

Costs are generated from random 2D Euclidean coordinates (a common, easily
justified way to build a TSP instance) and rounded to integers, matching the
assignment's requirement that costs be positive integers with cost(i,i)=0.
The matrix is symmetric (Euclidean distances), which the assignment allows.
"""
import random
import math
import os

OUT_DIR = "instances"
os.makedirs(OUT_DIR, exist_ok=True)

SIZES = {
    "small_10": 10,
    "small_medium_20": 20,
    "medium_50": 50,
    "large_100": 100,
    "larger_200": 200,
}

SEED = 42 

def generate_instance(n, seed):
    rng = random.Random(seed)
    coords = [(rng.uniform(0, 1000), rng.uniform(0, 1000)) for _ in range(n)]
    matrix = [[0] * n for _ in range(n)]
    for i in range(n):
        for j in range(n):
            if i == j:
                matrix[i][j] = 0
            else:
                dx = coords[i][0] - coords[j][0]
                dy = coords[i][1] - coords[j][1]
                d = int(round(math.hypot(dx, dy)))
                matrix[i][j] = max(d, 1) 
    return matrix

def write_instance(path, n, matrix):
    with open(path, "w") as f:
        f.write(f"{n}\n")
        for row in matrix:
            f.write(" ".join(str(v) for v in row) + "\n")

if __name__ == "__main__":
    for name, n in SIZES.items():
        matrix = generate_instance(n, SEED + n)  
        path = os.path.join(OUT_DIR, f"{name}.txt")
        write_instance(path, n, matrix)
        print(f"Generated {path} (N={n})")
