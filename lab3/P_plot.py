import matplotlib.pyplot as plt
import matplotlib.animation as animation

def create_animation(history_file, output_file):
    print("Wczytywanie danych z historii...")
    frames = []
    curr_x, curr_y = [], []
    
    # Wczytywanie klatek rozdzielonych przez "---"
    try:
        with open(history_file, 'r') as f:
            for line in f:
                line = line.strip()
                if line == "---":
                    if curr_x:
                        frames.append((curr_x, curr_y))
                        curr_x, curr_y = [], []
                else:
                    parts = line.split()
                    if len(parts) == 2:
                        curr_x.append(float(parts[0]))
                        curr_y.append(float(parts[1]))
    except FileNotFoundError:
        print(f"Błąd: Nie znaleziono pliku {history_file}.")
        return

    if not frames:
        print("Brak klatek do animacji.")
        return

    print(f"Wczytano {len(frames)} klatek. Generowanie animacji...")

    # Przygotowanie wykresu
    fig, ax = plt.subplots(figsize=(10, 6))
    line, = ax.plot([], [], marker='o', linestyle='-', color='#1f77b4', markersize=4, alpha=0.8)
    start_point, = ax.plot([], [], marker='s', color='red', markersize=8, label='Start')
    
    ax.set_title("Animacja Symulowanego Wyżarzania (TSP)", fontsize=14)
    ax.grid(True, linestyle='--', alpha=0.6)
    
    # Ustalenie stałych granic osi (aby wykres nie skakał)
    all_x = [x for frame in frames for x in frame[0]]
    all_y = [y for frame in frames for y in frame[1]]
    ax.set_xlim(min(all_x) - 100, max(all_x) + 100)
    ax.set_ylim(min(all_y) - 100, max(all_y) + 100)

    # Funkcja inicjalizująca animację
    def init():
        line.set_data([], [])
        start_point.set_data([], [])
        return line, start_point

    # Funkcja aktualizująca każdą klatkę
    def update(frame_idx):
        x, y = frames[frame_idx]
        line.set_data(x, y)
        if x and y:
            start_point.set_data([x[0]], [y[0]])
        return line, start_point

    # Tworzenie animacji (interval=50 oznacza 50ms na klatkę)
    ani = animation.FuncAnimation(fig, update, frames=len(frames), 
                                  init_func=init, blit=True, interval=50)

    # Zapisywanie jako GIF
    ani.save(output_file, writer='pillow', fps=20)
    print(f"Gotowe! Animacja zapisana jako: {output_file}")

if __name__ == "__main__":
    # Zakładając że plik history.txt wygenerował się w folderze build/
    create_animation("build/history.txt", "sa_animation.gif")