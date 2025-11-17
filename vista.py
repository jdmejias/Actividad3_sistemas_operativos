import os
import argparse
import matplotlib.pyplot as plt

# Constantes
ALGORITMOS = {
    "FCFS": "fcfs_data.csv",
    "SCAN": "scan_data.csv",
    "C-SCAN": "cscan_data.csv",
}
REQUESTS_FILE = "requests.csv"


def leer_trayectoria_csv(path_csv):
    """
    Lee un archivo CSV con columnas: step,head_position
    Devuelve dos listas: pasos, posiciones.
    """
    if not os.path.exists(path_csv):
        raise FileNotFoundError(f"No se encontró el archivo: {path_csv}")
    pasos = []
    posiciones = []
    with open(path_csv, "r", encoding="utf-8") as f:
        header = True
        for line in f:
            if header:
                header = False
                continue
            line = line.strip()
            if not line:
                continue
            step_str, pos_str = line.split(",")
            pasos.append(int(step_str))
            posiciones.append(int(pos_str))
    return pasos, posiciones


def leer_solicitudes_csv(path_csv):
    """
    Lee requests.csv con columnas: index,cylinder
    Devuelve dos listas: indices, cilindros.
    """
    if not os.path.exists(path_csv):
        raise FileNotFoundError(f"No se encontró el archivo: {path_csv}")
    indices = []
    cilindros = []
    with open(path_csv, "r", encoding="utf-8") as f:
        header = True
        for line in f:
            if header:
                header = False
                continue
            line = line.strip()
            if not line:
                continue
            idx_str, cyl_str = line.split(",")
            indices.append(int(idx_str))
            cilindros.append(int(cyl_str))
    return indices, cilindros


def calcular_movimiento_total(posiciones):
    """
    Calcula el movimiento total del cabezal a partir de la trayectoria.
    Movimiento = suma de |posicion[i] - posicion[i-1]|
    """
    if len(posiciones) < 2:
        return 0
    total = 0
    for i in range(1, len(posiciones)):
        total += abs(posiciones[i] - posiciones[i - 1])
    return total


def graficar_trayectorias(trayectorias, output_dir):
    """
    Genera una gráfica de posiciones del cabezal vs. paso para cada algoritmo.
    'trayectorias' es un dict: nombre_algoritmo -> (pasos, posiciones)
    """
    plt.figure(figsize=(10, 6))

    for nombre, (pasos, posiciones) in trayectorias.items():
        plt.plot(pasos, posiciones, label=nombre)

    plt.xlabel("Paso (step)")
    plt.ylabel("Posición del cabezal (cilindro)")
    plt.title("Movimiento del cabezal por algoritmo de planificación de disco")
    plt.legend()
    plt.grid(True)

    os.makedirs(output_dir, exist_ok=True)
    out_path = os.path.join(output_dir, "trayectorias_cabezal.png")
    plt.tight_layout()
    plt.savefig(out_path, dpi=150)
    plt.close()
    print(f"Gráfico de trayectorias guardado en: {out_path}")


def graficar_comparacion_movimiento(movimientos, output_dir):
    """
    Genera un gráfico de barras comparando el movimiento total del cabezal
    para cada algoritmo.
    'movimientos' es un dict: nombre_algoritmo -> movimiento_total
    """
    nombres = list(movimientos.keys())
    valores = [movimientos[n] for n in nombres]

    plt.figure(figsize=(8, 5))
    bars = plt.bar(nombres, valores, color=["tab:blue", "tab:orange", "tab:green"])

    plt.xlabel("Algoritmo")
    plt.ylabel("Movimiento total del cabezal (cilindros)")
    plt.title("Comparación de rendimiento: movimiento total del cabezal")

    # Etiquetas encima de cada barra
    for bar, val in zip(bars, valores):
        plt.text(bar.get_x() + bar.get_width() / 2, bar.get_height(),
                 f"{val:.0f}", ha="center", va="bottom")

    os.makedirs(output_dir, exist_ok=True)
    out_path = os.path.join(output_dir, "comparacion_movimiento_total.png")
    plt.tight_layout()
    plt.savefig(out_path, dpi=150)
    plt.close()
    print(f"Gráfico de comparación guardado en: {out_path}")


def graficar_solicitudes(indices, cilindros, output_dir):
    """
    Gráfico opcional: distribución de las solicitudes de cilindros.
    """
    plt.figure(figsize=(10, 4))
    plt.scatter(indices, cilindros, s=5, alpha=0.6)
    plt.xlabel("Índice de solicitud")
    plt.ylabel("Cilindro solicitado")
    plt.title("Distribución de solicitudes de cilindros")
    plt.grid(True)

    os.makedirs(output_dir, exist_ok=True)
    out_path = os.path.join(output_dir, "solicitudes_cilindros.png")
    plt.tight_layout()
    plt.savefig(out_path, dpi=150)
    plt.close()
    print(f"Gráfico de solicitudes guardado en: {out_path}")


def main():
    parser = argparse.ArgumentParser(
        description="Visualización de algoritmos de planificación de disco (FCFS, SCAN, C-SCAN)"
    )
    parser.add_argument(
        "--data-dir",
        type=str,
        default=".",
        help="Directorio donde se encuentran los archivos CSV generados por el programa en C++",
    )
    parser.add_argument(
        "--output-dir",
        type=str,
        default="figuras",
        help="Directorio donde se guardarán las imágenes generadas (PNG)",
    )

    args = parser.parse_args()

    data_dir = args.data_dir
    output_dir = args.output_dir

    # Leer solicitudes (para graficar si se desea)
    req_path = os.path.join(data_dir, REQUESTS_FILE)
    try:
        indices_req, cilindros_req = leer_solicitudes_csv(req_path)
    except Exception as e:
        print(f"Advertencia: no se pudo leer {REQUESTS_FILE}: {e}")
        indices_req, cilindros_req = None, None

    # Leer trayectorias de cada algoritmo
    trayectorias = {}
    movimientos_totales = {}

    for nombre_alg, filename in ALGORITMOS.items():
        path_csv = os.path.join(data_dir, filename)
        try:
            pasos, posiciones = leer_trayectoria_csv(path_csv)
        except Exception as e:
            print(f"Error leyendo {filename} para {nombre_alg}: {e}")
            continue

        trayectorias[nombre_alg] = (pasos, posiciones)
        movimientos_totales[nombre_alg] = calcular_movimiento_total(posiciones)

    if not trayectorias:
        print("No se pudo cargar ninguna trayectoria. Verifica que los CSV existan.")
        return

    # Gráfico 1: trayectorias del cabezal
    graficar_trayectorias(trayectorias, output_dir)

    # Gráfico 2: comparación de movimiento total
    graficar_comparacion_movimiento(movimientos_totales, output_dir)

    # Gráfico 3 (opcional): distribución de solicitudes
    if indices_req is not None and cilindros_req is not None:
        graficar_solicitudes(indices_req, cilindros_req, output_dir)

    print("\nResumen de movimiento total del cabezal (a partir de las trayectorias):")
    for alg, mov in movimientos_totales.items():
        print(f"  {alg:6s}: {mov:.0f} cilindros")


if __name__ == "__main__":
    main()