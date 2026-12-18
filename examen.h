/* examen.h
   NO modificar este archivo. */

#ifndef EXAMEN_H
#define EXAMEN_H

#include <vector>
#include <string>
using namespace std;

const int TAMANO_PAGINA = 4096;

/* Estados posibles de un proceso: 0=Nuevo, 1=Listo, 2=Ejecucion, 3=Bloqueado, 4=Terminado. */
const int ESTADO_NUEVO = 0;
const int ESTADO_LISTO = 1;
const int ESTADO_EJECUCION = 2;
const int ESTADO_BLOQUEADO = 3;
const int ESTADO_TERMINADO = 4;

/* Dado el estado actual de un proceso y un evento (0=admitir, 1=asignar_cpu,
   2=pedir_io, 3=io_completa, 4=salir), devolver el nuevo estado del proceso. */
int simular_cambio_estado(int estado_actual, int evento);

/* Determinar si existe riesgo de condicion de carrera: dos o mas hilos
   acceden a un recurso compartido y ninguno usa proteccion (mutex). */
bool hay_condicion_de_carrera(int hilos_accediendo_recurso, bool usa_mutex);

/* Dividir una direccion logica en numero de pagina y desplazamiento. */
pair<int, int> dividir_direccion(int direccion_logica);

/* Calcular la direccion fisica a partir de un marco y un desplazamiento. */
int calcular_direccion_fisica(int marco, int desplazamiento);

/* Buscar el marco asignado a una pagina en la tabla de paginas. */
int buscar_marco(const vector<int>& tabla_paginas, int numero_pagina);

/* LRU (Least Recently Used): cuando la memoria esta llena y hay que sacar
   una pagina, se saca la que lleva mas tiempo sin ser usada.
   Dado el historial de acceso a paginas y la cantidad de marcos disponibles,
   devolver la pagina que debe reemplazarse segun el algoritmo LRU. */
int pagina_a_reemplazar_lru(const vector<int>& historial_acceso, int cantidad_marcos);

/* Determinar si existe fragmentacion externa en una lista de huecos libres. */
bool hay_fragmentacion_externa(const vector<int>& huecos_libres, int tamano_proceso);

/* Buscar un marco fisico usando paginacion jerarquica de dos niveles. */
int buscar_marco_jerarquico(
    const vector<int>& tabla_nivel1,
    const vector<vector<int>>& tablas_nivel2,
    int indice_nivel1,
    int indice_nivel2
);

/* Leer directamente un registro de tamano fijo dentro de un archivo. */
string leer_registro_directo(
    const string& contenido_archivo,
    int tamano_registro,
    int numero_registro
);

/* Calcular la cantidad de bloques necesarios para almacenar un archivo. */
int calcular_bloques_necesarios(int tamano_archivo, int tamano_bloque);

#endif
