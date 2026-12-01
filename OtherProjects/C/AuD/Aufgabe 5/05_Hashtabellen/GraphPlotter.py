from math import log

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

def plot_file(file: str):
    with open(file, "r") as f:
        plot_data(f.read())

def plot_data():
    df = pd.read_csv("collisions32768.txt")

    plt.figure(figsize=(12, 6))
    plt.bar(df["Depth"], df["Frequency"], width=0.8, edgecolor="black")

    plt.xlabel("Collision depth")
    plt.ylabel("Frequency")
    plt.title("Collision depth frequency distribution")

    plt.grid(axis="y", alpha=0.3)
    plt.yscale("log")
    plt.tight_layout()
    plt.show()

def main():
    plot_data()

if __name__ == "__main__":
    main()