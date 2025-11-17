#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>   // abs

using namespace std;

// -------------------------
// Funciones genéricas
// -------------------------

// FCFS: recorre las solicitudes en el orden que llegan
long long calcularFCFS(const vector<int>& solicitudes, int cabezalInicial) {
    long long movimientoTotal = 0;
    int posicionActual = cabezalInicial;

    for (int cilindro : solicitudes) {
        int distancia = abs(cilindro - posicionActual);
        movimientoTotal += distancia;
        posicionActual = cilindro;
    }

    return movimientoTotal;
}

// SSTF: cilindro más cercano (Closest Cylinder Next)
long long calcularSSTF(const vector<int>& solicitudes, int cabezalInicial) {
    vector<int> pendientes = solicitudes;
    long long movimientoTotal = 0;
    int posicionActual = cabezalInicial;

    while (!pendientes.empty()) {
        int indiceMasCercano = 0;
        int mejorDistancia = abs(pendientes[0] - posicionActual);

        for (size_t i = 1; i < pendientes.size(); ++i) {
            int distancia = abs(pendientes[i] - posicionActual);
            if (distancia < mejorDistancia) {
                mejorDistancia = distancia;
                indiceMasCercano = static_cast<int>(i);
            }
        }

        movimientoTotal += mejorDistancia;
        posicionActual = pendientes[indiceMasCercano];
        pendientes.erase(pendientes.begin() + indiceMasCercano);
    }

    return movimientoTotal;
}

// SCAN "simple": solo recorre entre el mínimo y máximo de las solicitudes
// (sirve para el primer ejercicio, donde no se da el rango físico del disco)
long long calcularSCANsimple(const vector<int>& solicitudes, int cabezalInicial) {
    vector<int> ladoArriba;  // cilindros >= cabezal
    vector<int> ladoAbajo;   // cilindros <  cabezal

    for (int cilindro : solicitudes) {
        if (cilindro >= cabezalInicial)
            ladoArriba.push_back(cilindro);
        else
            ladoAbajo.push_back(cilindro);
    }

    sort(ladoArriba.begin(), ladoArriba.end()); // ascendente
    sort(ladoAbajo.begin(), ladoAbajo.end());   // ascendente

    long long movimientoTotal = 0;
    int posicionActual = cabezalInicial;

    // Subir (hacia cilindros mayores)
    for (int cilindro : ladoArriba) {
        int distancia = abs(cilindro - posicionActual);
        movimientoTotal += distancia;
        posicionActual = cilindro;
    }

    // Bajar (hacia cilindros menores)
    for (auto it = ladoAbajo.rbegin(); it != ladoAbajo.rend(); ++it) {
        int distancia = abs(*it - posicionActual);
        movimientoTotal += distancia;
        posicionActual = *it;
    }

    return movimientoTotal;
}

// SCAN "de disco completo": llega hasta el cilindro máximo (por ejemplo 4999)
// y luego baja atendiendo el resto (para el segundo ejercicio)
long long calcularSCANdisco(const vector<int>& solicitudes, int cabezalInicial, int maxCilindro) {
    vector<int> ladoArriba;
    vector<int> ladoAbajo;

    for (int cilindro : solicitudes) {
        if (cilindro >= cabezalInicial)
            ladoArriba.push_back(cilindro);
        else
            ladoAbajo.push_back(cilindro);
    }

    sort(ladoArriba.begin(), ladoArriba.end());
    sort(ladoAbajo.begin(), ladoAbajo.end());

    long long movimientoTotal = 0;
    int posicionActual = cabezalInicial;

    // Subir atendiendo las solicitudes por encima de la posición actual
    for (int cilindro : ladoArriba) {
        int distancia = abs(cilindro - posicionActual);
        movimientoTotal += distancia;
        posicionActual = cilindro;
    }

    // Si quedan solicitudes por debajo, vamos hasta el extremo y bajamos
    if (!ladoAbajo.empty()) {
        int distancia = abs(maxCilindro - posicionActual);
        movimientoTotal += distancia;
        posicionActual = maxCilindro;

        // Bajar desde el extremo máximo
        for (auto it = ladoAbajo.rbegin(); it != ladoAbajo.rend(); ++it) {
            distancia = abs(*it - posicionActual);
            movimientoTotal += distancia;
            posicionActual = *it;
        }
    }

    return movimientoTotal;
}

// C-SCAN: siempre escanea en la misma dirección y salta del final al inicio
long long calcularCSCANdisco(const vector<int>& solicitudes, int cabezalInicial, int maxCilindro) {
    vector<int> ladoArriba;
    vector<int> ladoAbajo;

    for (int cilindro : solicitudes) {
        if (cilindro >= cabezalInicial)
            ladoArriba.push_back(cilindro);
        else
            ladoAbajo.push_back(cilindro);
    }

    sort(ladoArriba.begin(), ladoArriba.end());
    sort(ladoAbajo.begin(), ladoAbajo.end());

    long long movimientoTotal = 0;
    int posicionActual = cabezalInicial;

    // Primera pasada hacia arriba
    for (int cilindro : ladoArriba) {
        int distancia = abs(cilindro - posicionActual);
        movimientoTotal += distancia;
        posicionActual = cilindro;
    }

    if (!ladoAbajo.empty()) {
        // Ir desde donde quedamos hasta el cilindro máximo
        int distancia = abs(maxCilindro - posicionActual);
        movimientoTotal += distancia;
        posicionActual = maxCilindro;

        // Salto circular desde maxCilindro hasta 0
        distancia = abs(posicionActual - 0);
        movimientoTotal += distancia;
        posicionActual = 0;

        // Subir de nuevo atendiendo las solicitudes "de abajo"
        for (int cilindro : ladoAbajo) {
            distancia = abs(cilindro - posicionActual);
            movimientoTotal += distancia;
            posicionActual = cilindro;
        }
    }

    return movimientoTotal;
}

// -------------------------
// Programa principal
// -------------------------

int main() {
    // --------- Primer ejercicio ---------
    // Disk requests: 10, 22, 20, 2, 40, 6, 38
    // Cabezal inicial: 20, 6 ms por cilindro
    vector<int> solicitudesP1 = {10, 22, 20, 2, 40, 6, 38};
    int cabezalInicialP1 = 20;
    int tiempoPorCilindroMs = 6;

    long long fcfsP1  = calcularFCFS(solicitudesP1, cabezalInicialP1);
    long long sstfP1  = calcularSSTF(solicitudesP1, cabezalInicialP1);
    long long scanP1  = calcularSCANsimple(solicitudesP1, cabezalInicialP1);

    cout << "=== Ejercicio 1 ===" << endl;
    cout << "Solicitudes: 10, 22, 20, 2, 40, 6, 38" << endl;
    cout << "Cabezal inicial: " << cabezalInicialP1 << endl;
    cout << "Tiempo por cilindro: " << tiempoPorCilindroMs << " ms" << endl << endl;

    cout << "FCFS:" << endl;
    cout << "  Cilindros recorridos: " << fcfsP1 << endl;
    cout << "  Tiempo total: " << fcfsP1 * tiempoPorCilindroMs << " ms" << endl << endl;

    cout << "Cilindro mas cercano (SSTF):" << endl;
    cout << "  Cilindros recorridos: " << sstfP1 << endl;
    cout << "  Tiempo total: " << sstfP1 * tiempoPorCilindroMs << " ms" << endl << endl;

    cout << "SCAN (elevador, inicialmente hacia arriba):" << endl;
    cout << "  Cilindros recorridos: " << scanP1 << endl;
    cout << "  Tiempo total: " << scanP1 * tiempoPorCilindroMs << " ms" << endl << endl;

    // --------- Segundo ejercicio ---------
    // Disco 0..4999, cabezal actual 2150, anterior 1805 -> se mueve hacia arriba
    // Cola FIFO: 2069; 1212; 2296; 2800; 544; 1618; 356; 1523; 4965; 3681
    vector<int> solicitudesP2 = {2069, 1212, 2296, 2800, 544, 1618, 356, 1523, 4965, 3681};
    int cabezalInicialP2 = 2150;
    int maxCilindro = 4999;

    long long fcfsP2  = calcularFCFS     (solicitudesP2, cabezalInicialP2);
    long long scanP2  = calcularSCANdisco(solicitudesP2, cabezalInicialP2, maxCilindro);
    long long cscanP2 = calcularCSCANdisco(solicitudesP2, cabezalInicialP2, maxCilindro);

    cout << "=== Ejercicio 2 ===" << endl;
    cout << "Disco: 0 .. " << maxCilindro << endl;
    cout << "Cabezal actual: " << cabezalInicialP2 << " (movimiento inicial hacia arriba)" << endl;
    cout << "Cola FIFO: 2069, 1212, 2296, 2800, 544, 1618, 356, 1523, 4965, 3681" << endl << endl;

    cout << "FCFS:" << endl;
    cout << "  Distancia total (cilindros): " << fcfsP2 << endl << endl;

    cout << "SCAN:" << endl;
    cout << "  Distancia total (cilindros): " << scanP2 << endl << endl;

    cout << "C-SCAN:" << endl;
    cout << "  Distancia total (cilindros): " << cscanP2 << endl << endl;

    return 0;
}
