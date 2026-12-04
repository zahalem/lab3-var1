import matplotlib.pyplot as plt
import csv



with open("timings.csv") as f:
    arr = []
    arrn = []
    arr1 =[]
    arr2 = []
    for row in csv.DictReader(f, skipinitialspace=True):
        print(row)
        n, selec_sec, hoar_sec = int(row["n"]), float(row["selection_sec"]), float(row["hoare_sec"])
        arr.append((n, selec_sec, hoar_sec))
        arrn.append(n)
        arr1.append(selec_sec)
        arr2.append(hoar_sec)
fig, axes = plt.subplots(2,1,sharex=True)
axes[0].plot(arrn,arr1)
axes[1].plot(arrn,arr2)
axes[0].set_title("Прямой выбор")
axes[1].set_title("Хоар")
axes[0].set_ylabel("Время, с")
axes[1].set_ylabel("Время, с")
axes[1].set_xlabel("Число элементов")
fig.savefig("graph.png")