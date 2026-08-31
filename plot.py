import pandas as pd
import matplotlib.pyplot as plt

# =====================================================
# GRAPH 1 : Domain Wall Length vs Time
# =====================================================

wall = pd.read_csv("wall_length.csv")

plt.figure(figsize=(8,5))
plt.plot(wall["time"], wall["length"], color="navy", linewidth=2)

plt.title("Domain Wall Length vs Time", fontsize=14)
plt.xlabel("Time", fontsize=12)
plt.ylabel("Wall Length", fontsize=12)

plt.grid(True, linestyle="--", alpha=0.6)
plt.tight_layout()

plt.savefig("graph1.png", dpi=300)
plt.close()


# =====================================================
# GRAPH 2 : 2D Scalar Field (Domain Walls)
# =====================================================

field = pd.read_csv("field.csv", header=None)

plt.figure(figsize=(6,6))

img = plt.imshow(
    field,
    cmap="seismic",      # Blue = +1, Red = -1
    origin="lower",
    vmin=-1,
    vmax=1
)

plt.title("2D Domain Wall Structure", fontsize=14)
plt.xlabel("X")
plt.ylabel("Y")

cbar = plt.colorbar(img)
cbar.set_label("Field φ")

plt.tight_layout()

plt.savefig("graph2.png", dpi=300)
plt.close()


print("="*40)
print("Graphs created successfully!")
print("Saved files:")
print("  graph1.png")
print("  graph2.png")
print("="*40)