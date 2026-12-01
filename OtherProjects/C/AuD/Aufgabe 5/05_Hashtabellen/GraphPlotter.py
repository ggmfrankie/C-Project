from math import log

import matplotlib.pyplot as plt
import numpy as np

def plot_file(file: str):
    with open(file, "r") as f:
        plot_data(f.read())

def plot_data():
    datas = [1,2,3,
4,
5,
6,
7,
8,
9,
11,
12,
15,
17,
27,
31,
34,
37,
42,
50,
62,
88,
126,
127,
132,
156,
179,
205,
210,
241,
320,
515,
522,
530,
571,
596,
696,
713,
735,
748,
826,
1185,
1466,
1735,
1823,
1922,
2064,
2306,
2411,
3183,
3196,
3595,
3932,
4341,
4855,
5427,
5675,
5953,
6258,
6511,
6545]

    plt.figure(figsize=(12, 6))
    plt.bar(data["CollisionDepth"], data["Frequency"])

    plt.xlabel("Collision depth")
    plt.ylabel("Frequency")
    plt.title("Collision depth frequency distribution")

    plt.grid(axis="y", alpha=0.3)
    plt.tight_layout()
    plt.show()

def main():
    plot_data()

if __name__ == "__main__":
    main()