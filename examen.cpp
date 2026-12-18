/* examen.cpp
   Completar el cuerpo de cada funcion. No cambiar el nombre, los
   parametros ni el tipo de retorno de ninguna funcion. */

#include "examen.h"

/* Ej: un proceso en estado Nuevo recibe el evento "admitir" y pasa a Listo. */
int simular_cambio_estado(int estado_actual, int evento) {
    return estado_actual;
}

/* Ej: dos hilos escriben el mismo contador sin mutex, eso es una condicion de carrera. */
bool hay_condicion_de_carrera(int hilos_accediendo_recurso, bool usa_mutex) {
    return false;
}

/* Ej: direccion 8193 -> en que pagina cae y que tan adentro de esa pagina esta. */
pair<int, int> dividir_direccion(int direccion_logica) {
    return {0, 0};
}

/* Ej: lo contrario a la anterior, arma la direccion real a partir del marco y el desplazamiento. */
int calcular_direccion_fisica(int marco, int desplazamiento) {
    return 0;
}

/* Ej: dado el numero de pagina, en que marco de memoria fisica esta guardada. */
int buscar_marco(const vector<int>& tabla_paginas, int numero_pagina) {
    return -1;
}

/* Ej: si la memoria esta llena, cual pagina sacar (la que llevas mas tiempo sin usar). */
int pagina_a_reemplazar_lru(const vector<int>& historial_acceso, int cantidad_marcos) {
    return -1;
}

/* Ej: hay espacio libre en total pero ningun hueco individual alcanza para el proceso. */
bool hay_fragmentacion_externa(const vector<int>& huecos_libres, int tamano_proceso) {
    return false;
}

/* Ej: igual que buscar_marco pero en dos pasos, primero nivel1 y luego nivel2. */
int buscar_marco_jerarquico(
    const vector<int>& tabla_nivel1,
    const vector<vector<int>>& tablas_nivel2,
    int indice_nivel1,
    int indice_nivel2
) {
    return -1;
}

/* Ej: quiero el registro 3 de un archivo con registros de tamano fijo, sin leer todo lo demas. */
string leer_registro_directo(
    const string& contenido_archivo,
    int tamano_registro,
    int numero_registro
) {
    return "";
}

/* Ej: tamano del archivo y tamano de bloque, en cuantos bloques completos se guarda. */
int calcular_bloques_necesarios(int tamano_archivo, int tamano_bloque) {
    return 0;
}
