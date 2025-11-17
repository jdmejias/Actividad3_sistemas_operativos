#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <fstream>

using namespace std;

const int MAX_CILINDRO     = 4999;
const int NUM_SOLICITUDES  = 1000;

// Ejecuta FCFS y guarda la trayectoria del cabezal en 'trayectoria'
long long algoritmoFCFS(const vector<int>& solicitudes, int cabezalInicial, vector<int>& trayectoria) {
    trayectoria.clear();
    trayectoria.push_back(cabezalInicial);  // paso 0: posición inicial

    long long movimientoTotal = 0;
    int posicionActual = cabezalInicial;

    for (int solicitud : solicitudes) {
        movimientoTotal += llabs(solicitud - posicionActual);
        posicionActual = solicitud;

        // Solo guardo si realmente cambia la posición
        if (trayectoria.back() != posicionActual) {
            trayectoria.push_back(posicionActual);
        }
    }

    return movimientoTotal;
}

// Ejecuta SCAN (cabezal se mueve primero hacia arriba) y guarda trayectoria
long long algoritmoSCAN(const vector<int>& solicitudes, int cabezalInicial, vector<int>& trayectoria) {
    trayectoria.clear();
    trayectoria.push_back(cabezalInicial);  // paso 0

    vector<int> solicitudesOrdenadas = solicitudes;
    sort(solicitudesOrdenadas.begin(), solicitudesOrdenadas.end());

    vector<int> ladoIzquierdo;  // cilindros < cabezal
    vector<int> ladoDerecho;    // cilindros >= cabezal

    for (int cil : solicitudesOrdenadas) {
        if (cil < cabezalInicial)
            ladoIzquierdo.push_back(cil);
        else
            ladoDerecho.push_back(cil);
    }

    long long movimientoTotal = 0;
    int posicionActual = cabezalInicial;

    // Primero atendemos las peticiones hacia arriba (ladoDerecho)
    for (int cil : ladoDerecho) {
        movimientoTotal += llabs(cil - posicionActual);
        posicionActual = cil;
        if (trayectoria.back() != posicionActual) {
            trayectoria.push_back(posicionActual);
        }
    }

    // Si hay peticiones a la izquierda, vamos hasta el extremo y regresamos
    if (!ladoIzquierdo.empty()) {
        // Ir del cilindro actual al cilindro máximo
        movimientoTotal += llabs(MAX_CILINDRO - posicionActual);
        posicionActual = MAX_CILINDRO;
        if (trayectoria.back() != posicionActual) {
            trayectoria.push_back(posicionActual);
        }

        // Bajar atendiendo las peticiones restantes de mayor a menor
        for (auto it = ladoIzquierdo.rbegin(); it != ladoIzquierdo.rend(); ++it) {
            movimientoTotal += llabs(posicionActual - *it);
            posicionActual = *it;
            if (trayectoria.back() != posicionActual) {
                trayectoria.push_back(posicionActual);
            }
        }
    }

    return movimientoTotal;
}

// Ejecuta C-SCAN (siempre hacia arriba, salto circular al llegar al final)
long long algoritmoCSCAN(const vector<int>& solicitudes, int cabezalInicial, vector<int>& trayectoria) {
    trayectoria.clear();
    trayectoria.push_back(cabezalInicial);  // paso 0

    vector<int> solicitudesOrdenadas = solicitudes;
    sort(solicitudesOrdenadas.begin(), solicitudesOrdenadas.end());

    vector<int> ladoIzquierdo;  // cilindros < cabezal
    vector<int> ladoDerecho;    // cilindros >= cabezal

    for (int cil : solicitudesOrdenadas) {
        if (cil < cabezalInicial)
            ladoIzquierdo.push_back(cil);
        else
            ladoDerecho.push_back(cil);
    }

    long long movimientoTotal = 0;
    int posicionActual = cabezalInicial;

    // Primera pasada hacia arriba (ladoDerecho)
    for (int cil : ladoDerecho) {
        movimientoTotal += llabs(cil - posicionActual);
        posicionActual = cil;
        if (trayectoria.back() != posicionActual) {
            trayectoria.push_back(posicionActual);
        }
    }

    // Si hay peticiones en la parte baja, vamos al extremo y hacemos salto circular
    if (!ladoIzquierdo.empty()) {
        // Ir del cilindro actual al cilindro máximo
        movimientoTotal += llabs(MAX_CILINDRO - posicionActual);
        posicionActual = MAX_CILINDRO;
        if (trayectoria.back() != posicionActual) {
            trayectoria.push_back(posicionActual);
        }

        // Salto circular desde MAX_CILINDRO a 0
        movimientoTotal += llabs(posicionActual - 0);
        posicionActual = 0;
        if (trayectoria.back() != posicionActual) {
            trayectoria.push_back(posicionActual);
        }

        // Segunda pasada hacia arriba (ladoIzquierdo en orden creciente)
        for (int cil : ladoIzquierdo) {
            movimientoTotal += llabs(cil - posicionActual);
            posicionActual = cil;
            if (trayectoria.back() != posicionActual) {
                trayectoria.push_back(posicionActual);
            }
        }
    }

    return movimientoTotal;
}

// Guarda la trayectoria en un archivo CSV: step,head_position
void guardarCSV(const string& nombreArchivo, const vector<int>& trayectoria) {
    ofstream archivoSalida(nombreArchivo);
    if (!archivoSalida.is_open()) {
        cerr << "No se pudo abrir el archivo " << nombreArchivo << " para escribir.\n";
        return;
    }

    archivoSalida << "step,head_position\n";
    for (size_t i = 0; i < trayectoria.size(); ++i) {
        archivoSalida << i << "," << trayectoria[i] << "\n";
    }
    archivoSalida.close();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " <posicion_inicial_cabezal>\n";
        cerr << "Ejemplo: " << argv[0] << " 2150\n";
        return 1;
    }

    int posicionInicialCabezal = atoi(argv[1]);
    if (posicionInicialCabezal < 0 || posicionInicialCabezal > MAX_CILINDRO) {
        cerr << "Error: la posicion inicial debe estar entre 0 y "
             << MAX_CILINDRO << ".\n";
        return 1;
    }

    // Generar solicitudes aleatorias
    srand(static_cast<unsigned int>(time(nullptr)));

    vector<int> solicitudes;
    solicitudes.reserve(NUM_SOLICITUDES);

    for (int i = 0; i < NUM_SOLICITUDES; ++i) {
        int cilindroAleatorio = rand() % (MAX_CILINDRO + 1); // 0..4999
        solicitudes.push_back(cilindroAleatorio);
    }

    // Guardar las solicitudes en un CSV (por si quiero graficarlas luego)
    ofstream archivoSolicitudes("requests.csv");
    if (archivoSolicitudes.is_open()) {
        archivoSolicitudes << "index,cylinder\n";
        for (size_t i = 0; i < solicitudes.size(); ++i) {
            archivoSolicitudes << i << "," << solicitudes[i] << "\n";
        }
        archivoSolicitudes.close();
    }

    vector<int> trayectoriaFCFS;
    vector<int> trayectoriaSCAN;
    vector<int> trayectoriaCSCAN;

    long long movFCFS  = algoritmoFCFS (solicitudes, posicionInicialCabezal, trayectoriaFCFS);
    long long movSCAN  = algoritmoSCAN (solicitudes, posicionInicialCabezal, trayectoriaSCAN);
    long long movCSCAN = algoritmoCSCAN(solicitudes, posicionInicialCabezal, trayectoriaCSCAN);

    cout << "Posicion inicial del cabezal: " << posicionInicialCabezal << "\n";
    cout << "Numero de solicitudes generadas: " << NUM_SOLICITUDES << "\n\n";

    cout << "Movimiento total del cabezal (en cilindros):\n";
    cout << "  FCFS  : " << movFCFS  << "\n";
    cout << "  SCAN  : " << movSCAN  << "\n";
    cout << "  C-SCAN: " << movCSCAN << "\n";

    // Guardar datos para las graficas
    guardarCSV("fcfs_data.csv",  trayectoriaFCFS);
    guardarCSV("scan_data.csv",  trayectoriaSCAN);
    guardarCSV("cscan_data.csv", trayectoriaCSCAN);

    cout << "\nSe han generado los archivos:\n";
    cout << "  requests.csv   (lista de solicitudes)\n";
    cout << "  fcfs_data.csv  (trayectoria del cabezal con FCFS)\n";
    cout << "  scan_data.csv  (trayectoria del cabezal con SCAN)\n";
    cout << "  cscan_data.csv (trayectoria del cabezal con C-SCAN)\n";

    return 0;
}
