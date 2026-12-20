import matplotlib.pyplot as plt
import csv

arrn = []
arr1 = []
arr2 = []

smalln = []
small1 = []
small2 = []

with open("timings.csv") as f:
    for row in csv.DictReader(f, skipinitialspace=True):
        n = int(row["n"])
        selec_sec = float(row["selection_sec"])
        hoar_sec = float(row["hoare_sec"])

        arrn.append(n)
        arr1.append(selec_sec)
        arr2.append(hoar_sec)

        if n <= 20:
            smalln.append(n)
            small1.append(selec_sec)
            small2.append(hoar_sec)

fig, axes = plt.subplots()
axes.plot(smalln, small1, ".-", label="Прямой выбор")
axes.plot(smalln, small2, ".-", label="Хоар")
axes.set_ylabel("Время, с")
axes.set_xlabel("Число элементов")
axes.legend()
axes.grid()
fig.savefig("graphshow.png")
plt.close(fig)

fig, axes = plt.subplots(2, 1, sharex=True)
axes[0].plot(arrn, arr1)
axes[1].plot(arrn, arr2)
axes[0].set_title("Прямой выбор")
axes[1].set_title("Хоар")
axes[0].set_ylabel("Время, с")
axes[1].set_ylabel("Время, с")
axes[1].set_xlabel("Число элементов")
fig.tight_layout()
fig.savefig("graph.png")
plt.close(fig)
