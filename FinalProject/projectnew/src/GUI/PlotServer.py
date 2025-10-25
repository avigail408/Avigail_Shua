
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D
import threading
import socket
import json

PORT = 14785 
HOST = 'localhost'

type_styles = {
    0: {'color': '#0072BD', 'marker': 'o', 'linestyle': '-',  'label': 'original',    'size': 1, 'width': 1.0},
    1: {'color': '#D95319', 'marker': 's', 'linestyle': '--', 'label': 'kalman',      'size': 1, 'width': 1.0},
    2: {'color': '#80CC1D', 'marker': '*', 'linestyle': '-.', 'label': 'interceptor', 'size': 1, 'width': 1.0},
    3: {'color': '#EC0E0E', 'marker': 'o', 'linestyle': ':',  'label': 'ground',      'size': 3, 'width': 1.0},  # קצת יותר גדול
}

tracks = {}

def plot_thread():
    plt.ion()
    fig = plt.figure("SKYDOME 🚀")
    ax = fig.add_subplot(111, projection='3d')

    seen_labels = set()

    while True:
        ax.clear()
        ax.set_xlabel('X Position', fontsize=12)
        ax.set_ylabel('Y Position', fontsize=12)
        ax.set_zlabel('Z Position', fontsize=12)
        ax.set_title('SKYDOME', fontsize=18)
        seen_labels.clear()

        for key, data in tracks.items():
            id_, type_ = key
            style = type_styles.get(type_, type_styles[0])
            marker_size = style.get('size', 1) * 3  # גודל סביר

            if data:
                xs, ys, zs = zip(*data)
                label = f"{style['label']} (id={id_})"
                if label in seen_labels:
                    label = None
                else:
                    seen_labels.add(label)

                if type_ == 3:
                    ax.scatter([xs[-1]], [ys[-1]], [zs[-1]],
                               color=style['color'],
                               s=marker_size,
                               marker=style['marker'],
                               label=label)
                else:
                    ax.plot(xs, ys, zs,
                            linestyle=style['linestyle'],
                            color=style['color'],
                            linewidth=style['width'],
                            marker=style['marker'],
                            markersize=marker_size/3,
                            label=label)

        if seen_labels:
            ax.legend(fontsize=8, loc='upper left')
        plt.pause(0.05)

def server_thread():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
        s.bind((HOST, PORT))
        print(f"Python plot server listening on {HOST}:{PORT}")
        while True:
            msg, _ = s.recvfrom(1024)
            try:
                point = json.loads(msg.decode())
                key = (point['id'], point['type'])
                if key not in tracks:
                    tracks[key] = []
                tracks[key].append((point['x'], point['y'], point['z']))
            except Exception as e:
                print("Error parsing message:", e)

if __name__ == "__main__":
    threading.Thread(target=plot_thread, daemon=True).start()
    server_thread()