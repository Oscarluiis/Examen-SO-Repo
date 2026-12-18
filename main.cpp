// main.cpp
// NO modificar este archivo.

#include <iostream>
#include <vector>
#include <string>
#include "examen.h"
using namespace std;

struct Funcion {
    string nombre;
    double puntos_totales;
    int pruebas_pasadas = 0;
    int pruebas_totales = 0;
    bool fallo_inesperado = false;
};

vector<Funcion> funciones;
Funcion* funcion_actual = nullptr;

void iniciar_funcion(const string& nombre, double puntos) {
    funciones.push_back({nombre, puntos});
    funcion_actual = &funciones.back();
}

void verificar(bool condicion, const string& descripcion) {
    funcion_actual->pruebas_totales++;
    if (condicion) {
        funcion_actual->pruebas_pasadas++;
        cout << "  [OK] " << descripcion << endl;
    } else {
        cout << "  [FALLO] " << descripcion << endl;
    }
}

template <typename F>
void correr_pruebas_de(const string& nombre, double puntos, F pruebas) {
    iniciar_funcion(nombre, puntos);
    cout << nombre << ":" << endl;
    try {
        pruebas();
    } catch (...) {
        funcion_actual->fallo_inesperado = true;
        cout << "  [ERROR] excepcion o fallo durante la ejecucion" << endl;
    }
    cout << endl;
}

int main() {

    correr_pruebas_de("simular_cambio_estado", 1.5, [] {
        verificar(simular_cambio_estado(ESTADO_NUEVO, 0) == ESTADO_LISTO,
            "Nuevo + admitir -> Listo");
        verificar(simular_cambio_estado(ESTADO_LISTO, 1) == ESTADO_EJECUCION,
            "Listo + asignar_cpu -> Ejecucion");
        verificar(simular_cambio_estado(ESTADO_EJECUCION, 2) == ESTADO_BLOQUEADO,
            "Ejecucion + pedir_io -> Bloqueado");
        verificar(simular_cambio_estado(ESTADO_EJECUCION, 4) == ESTADO_TERMINADO,
            "Ejecucion + salir -> Terminado");
    });

    correr_pruebas_de("hay_condicion_de_carrera", 2.0, [] {
        verificar(hay_condicion_de_carrera(2, false) == true,
            "2 hilos accediendo sin mutex -> hay riesgo de condicion de carrera");
        verificar(hay_condicion_de_carrera(2, true) == false,
            "2 hilos accediendo con mutex -> protegido, no hay riesgo");
        verificar(hay_condicion_de_carrera(1, false) == false,
            "solo 1 hilo accediendo -> no hay condicion de carrera posible");
        verificar(hay_condicion_de_carrera(5, false) == true,
            "varios hilos sin mutex -> hay riesgo de condicion de carrera");
    });

    correr_pruebas_de("dividir_direccion", 1.5, [] {
        auto r1 = dividir_direccion(0);
        verificar(r1.first == 0 && r1.second == 0, "direccion 0 -> pagina 0, desplazamiento 0");

        auto r2 = dividir_direccion(4096);
        verificar(r2.first == 1 && r2.second == 0, "direccion 4096 -> pagina 1, desplazamiento 0");

        auto r3 = dividir_direccion(4100);
        verificar(r3.first == 1 && r3.second == 4, "direccion 4100 -> pagina 1, desplazamiento 4");

        auto r4 = dividir_direccion(8193);
        verificar(r4.first == 2 && r4.second == 1, "direccion 8193 -> pagina 2, desplazamiento 1");
    });

    correr_pruebas_de("calcular_direccion_fisica", 1.0, [] {
        verificar(calcular_direccion_fisica(0, 0) == 0, "marco 0, desplazamiento 0 -> 0");
        verificar(calcular_direccion_fisica(1, 0) == 4096, "marco 1, desplazamiento 0 -> 4096");
        verificar(calcular_direccion_fisica(1, 100) == 4196, "marco 1, desplazamiento 100 -> 4196");
        verificar(calcular_direccion_fisica(3, 50) == 12338, "marco 3, desplazamiento 50 -> 12338");
    });

    correr_pruebas_de("buscar_marco", 1.5, [] {
        vector<int> tabla = {5, 2, -1, 7};
        verificar(buscar_marco(tabla, 0) == 5, "pagina 0 -> marco 5");
        verificar(buscar_marco(tabla, 1) == 2, "pagina 1 -> marco 2");
        verificar(buscar_marco(tabla, 2) == -1, "pagina 2 sin marco asignado -> -1");
        verificar(buscar_marco(tabla, 10) == -1, "pagina fuera de rango -> -1");
    });

    correr_pruebas_de("pagina_a_reemplazar_lru", 3.5, [] {
        verificar(pagina_a_reemplazar_lru({1, 2, 3}, 3) == 1,
            "3 marcos, sin repetidos -> se reemplaza la primera usada (1)");

        verificar(pagina_a_reemplazar_lru({1, 2, 3, 1}, 3) == 2,
            "tras reusar la pagina 1, la menos reciente pasa a ser 2");

        verificar(pagina_a_reemplazar_lru({1, 2, 3, 1, 2}, 3) == 3,
            "tras reusar 1 y 2, la menos reciente es 3");

        verificar(pagina_a_reemplazar_lru({4, 1, 2, 3, 4}, 3) == 2,
            "con historial mas largo que marcos, solo importan las ultimas accedidas");
    });

    correr_pruebas_de("hay_fragmentacion_externa", 1.5, [] {
        verificar(hay_fragmentacion_externa({10, 15, 20}, 40) == true,
            "suma de huecos (45) alcanza pero ningun hueco individual -> hay fragmentacion");

        verificar(hay_fragmentacion_externa({10, 15, 30}, 30) == false,
            "un hueco individual (30) si alcanza el proceso -> no hay fragmentacion");

        verificar(hay_fragmentacion_externa({5, 5, 5}, 50) == false,
            "ni siquiera la suma de huecos alcanza -> no es fragmentacion externa");

        verificar(hay_fragmentacion_externa({20, 25}, 25) == false,
            "un hueco exacto alcanza el proceso -> no hay fragmentacion");
    });

    correr_pruebas_de("buscar_marco_jerarquico", 3.0, [] {
        vector<int> nivel1 = {0, 1, -1};
        vector<vector<int>> nivel2 = {
            {10, 11, 12},
            {20, 21, 22}
        };
        verificar(buscar_marco_jerarquico(nivel1, nivel2, 0, 1) == 11,
            "tabla nivel1[0]=0 -> nivel2[0][1] = 11");
        verificar(buscar_marco_jerarquico(nivel1, nivel2, 1, 2) == 22,
            "tabla nivel1[1]=1 -> nivel2[1][2] = 22");
        verificar(buscar_marco_jerarquico(nivel1, nivel2, 0, 0) == 10,
            "tabla nivel1[0]=0 -> nivel2[0][0] = 10");
        verificar(buscar_marco_jerarquico(nivel1, nivel2, 2, 0) == -1,
            "nivel1[2] = -1, no hay tabla de nivel2 asignada -> -1");
    });

    correr_pruebas_de("leer_registro_directo", 3.0, [] {
        string contenido = "AAAABBBBCCCCDDDD";
        verificar(leer_registro_directo(contenido, 4, 0) == "AAAA", "registro 0 de tamano 4");
        verificar(leer_registro_directo(contenido, 4, 1) == "BBBB", "registro 1 de tamano 4");
        verificar(leer_registro_directo(contenido, 4, 3) == "DDDD", "registro 3 de tamano 4");
        verificar(leer_registro_directo(contenido, 8, 1) == "CCCCDDDD", "registro 1 de tamano 8");
    });

    correr_pruebas_de("calcular_bloques_necesarios", 1.5, [] {
        verificar(calcular_bloques_necesarios(4096, 4096) == 1, "archivo exacto a un bloque -> 1");
        verificar(calcular_bloques_necesarios(4097, 4096) == 2, "un byte mas de un bloque -> 2");
        verificar(calcular_bloques_necesarios(8192, 4096) == 2, "archivo de 2 bloques exactos -> 2");
        verificar(calcular_bloques_necesarios(1, 4096) == 1, "archivo pequeno -> 1 bloque");
    });

    double puntos_obtenidos_total = 0;
    double puntos_totales_total = 0;

    cout << "===== Resultado =====" << endl;
    for (auto& f : funciones) {
        bool paso_todas = !f.fallo_inesperado
                           && f.pruebas_totales > 0
                           && f.pruebas_pasadas == f.pruebas_totales;
        double puntos_funcion = paso_todas ? f.puntos_totales : 0;

        puntos_obtenidos_total += puntos_funcion;
        puntos_totales_total += f.puntos_totales;

        cout << f.nombre << ": " << f.pruebas_pasadas << "/" << f.pruebas_totales << " pruebas";
        if (f.fallo_inesperado) {
            cout << " (no implementada o con error, 0 puntos)";
        } else {
            cout << " -> " << puntos_funcion << " de " << f.puntos_totales << " puntos";
        }
        cout << endl;
    }

    cout << endl;
    cout << "Puntaje total: " << puntos_obtenidos_total << " de " << puntos_totales_total << endl;

    return 0;
}
