import matplotlib.pyplot as plt


def plot_path(filename):
    x_coords = []
    y_coords = []

    try:
        with open(filename, 'r') as file:
            for line in file:
                parts = line.strip().split()
                if len(parts) == 2:
                    x_coords.append(float(parts[0]))
                    y_coords.append(float(parts[1]))
    except FileNotFoundError:
        print(f"Błąd: Nie znaleziono pliku {filename}.")
        print("Upewnij się, że program C++ zakończył działanie i zapisał plik.")
        return

    plt.figure(figsize=(10, 6))

    plt.plot(x_coords, y_coords, marker='o', linestyle='-', color='#1f77b4',
             markersize=5, linewidth=1.5, alpha=0.8, label='Trasa komwojażera')

    plt.plot(x_coords[0], y_coords[0], marker='s', color='red',
             markersize=8, label='Start / Koniec')

    plt.title('Wizualizacja trasy TSP (Simulated Annealing)', fontsize=14)
    plt.xlabel('Współrzędna X')
    plt.ylabel('Współrzędna Y')
    plt.grid(True, linestyle='--', alpha=0.6)
    plt.legend()

    plt.tight_layout()
    plt.show()


def load_metrics(metrics_file):
    iterations = []
    temperatures = []
    distances = []

    with open(metrics_file, 'r') as file:
        for line in file:
            parts = line.strip().split()
            if len(parts) == 3:
                iterations.append(int(parts[0]))
                temperatures.append(float(parts[1]))
                distances.append(float(parts[2]))
            elif len(parts) == 2:
                iterations.append(len(iterations))
                temperatures.append(float(parts[0]))
                distances.append(float(parts[1]))

    return iterations, temperatures, distances


def plot_temperature_vs_iteration(metrics_file, output_file='temperature_vs_iteration.png'):
    """Rzeczywisty harmonogram chłodzenia T(k) zapisany przez SA (po każdej iteracji)."""
    try:
        iterations, temperatures, _ = load_metrics(metrics_file)
    except FileNotFoundError:
        print(f"Błąd: Nie znaleziono pliku {metrics_file}.")
        print("Uruchom najpierw program C++ (./build/tsp), aby wygenerować sa_metrics.txt.")
        return

    if not iterations:
        print(f"Błąd: Plik {metrics_file} jest pusty.")
        return

    plt.figure(figsize=(10, 6))
    plt.plot(iterations, temperatures, color='#d62728', linewidth=1.2,
             label='T — pomiar z algorytmu')
    plt.xlabel('Iteracja')
    plt.ylabel('Temperatura')
    plt.title('Rzeczywisty przebieg temperatury: T(iteracja)', fontsize=14)
    plt.grid(True, linestyle='--', alpha=0.6)
    plt.legend()
    plt.tight_layout()
    plt.savefig(output_file, dpi=150)
    print(f"Zapisano wykres: {output_file}")
    plt.show()


def plot_distance_vs_iteration(metrics_file, output_file='distance_vs_iteration.png'):
    """Długość trasy vs iteracja; punkty tylko gdy L się zmieniło (bez pozornej gładkości)."""
    try:
        iterations, _, distances = load_metrics(metrics_file)
    except FileNotFoundError:
        print(f"Błąd: Nie znaleziono pliku {metrics_file}.")
        return

    if not iterations:
        return

    changed_k = [iterations[0]]
    changed_L = [distances[0]]
    for i in range(1, len(distances)):
        if distances[i] != distances[i - 1]:
            changed_k.append(iterations[i])
            changed_L.append(distances[i])

    plt.figure(figsize=(10, 6))
    plt.plot(changed_k, changed_L, color='#1f77b4', linewidth=1.0, alpha=0.9,
             marker='.', markersize=2, label='Zmiana długości trasy')
    plt.xlabel('Iteracja')
    plt.ylabel('Długość trasy')
    plt.title('Zbieżność SA: długość trasy (tylko przy akceptacji ruchu)', fontsize=14)
    plt.grid(True, linestyle='--', alpha=0.6)
    plt.legend()
    plt.tight_layout()
    plt.savefig(output_file, dpi=150)
    print(f"Zapisano wykres: {output_file}")
    plt.show()


if __name__ == "__main__":
    metrics = "./build/sa_metrics.txt"
    plot_path("./build/best_path.txt")
    plot_temperature_vs_iteration(metrics)
    plot_distance_vs_iteration(metrics)
