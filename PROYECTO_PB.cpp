#include <iostream>
#include <fstream>   
#include <string>    
#include <cstring>   
#include <limits>    
#include <cstdio>    

using namespace std;

// --- NOMBRES DE ARCHIVOS GLOBALES ---
const char* ARCHIVO_ESTUDIANTES = "estudiantes.dat";
const char* ARCHIVO_PRODUCTOS = "productos.dat";
const char* ARCHIVO_COMPRAS = "compras.dat";
const char* ARCHIVO_RETIROS = "retiros.txt"; // Archivo de texto

// --- 1. DEFINICIÓN DE ESTRUCTURAS ---

struct Estudiante {
    char cedula[15];
    char nombreCompleto[100];
    char grado[20];
    double saldo;
};

struct Producto {
    char codigo[10];
    char nombre[100];
    double precio;
    int cantidadEnStock;
};

struct Compra {
    char cedulaEstudiante[15];
    char nombreProducto[100];
    double valor;
    char fecha[11]; // Formato "DD/MM/AAAA"
};

// --- 2. PROTOTIPOS DE FUNCIONES ---

// --- Funciones del Menú ---
void mostrarMenu();
void registrarEstudiante();    // Opción 1
void agregarProducto();        // Opción 2
void realizarCompra();         // Opción 3
void recargarSaldo();          // Opción 4
void eliminarEstudiante();     // Opción 5
void menuConsultas();          // Opción 6

// --- Sub-funciones de Consultas (Opción 6) ---
void consultarEstudiante();
void listarProductos();
void estudiantesSaldoBajo();
void mostrarRetiros();

// --- Funciones Auxiliares (Herramientas) ---
void limpiarBufferEntrada();
bool buscarEstudiante(const char* cedula, Estudiante& est);
bool buscarProducto(const char* codigo, Producto& prod);
bool actualizarEstudiante(const char* cedula, const Estudiante& estActualizado);
bool actualizarProducto(const char* codigo, const Producto& prodActualizado);
bool estudianteTieneCompras(const char* cedula);

// --- 3. FUNCIÓN PRINCIPAL (main) ---
int main() {
    int opcion;
    do {
        mostrarMenu();
        cin >> opcion;

        // Validar entrada numérica
        while (cin.fail()) {
            limpiarBufferEntrada();
            cout << "Entrada inválida. Por favor, ingrese un número: ";
            cin >> opcion;
        }
        limpiarBufferEntrada(); // Limpia el 'enter' después del número

        switch (opcion) {
            case 1: registrarEstudiante(); break;
            case 2: agregarProducto(); break;
            case 3: realizarCompra(); break;
            case 4: recargarSaldo(); break;
            case 5: eliminarEstudiante(); break;
            case 6: menuConsultas(); break;
            case 7: cout << "Saliendo del programa 'EstuMercado'. ¡Hasta pronto!\n"; break;
            default: cout << "Opción no válida. Intente de nuevo.\n";
        }
        
        if (opcion != 7) {
            cout << "\nPresione Enter para continuar...";
            cin.get(); // Pausa
        }
    } while (opcion != 7);

    return 0;
}

// --- 4. IMPLEMENTACIÓN DE FUNCIONES DEL MENÚ ---

void mostrarMenu() {
    // system("cls"); // Descomentar en Windows
    // system("clear"); // Descomentar en Linux/Mac
    cout << "--- BIENVENIDO A ESTUMERCADO ---\n";
    cout << "         MENÚ PRINCIPAL\n";
    cout << "---------------------------------\n";
    cout << "1. Registrar estudiante\n";
    cout << "2. Agregar producto al inventario\n";
    cout << "3. Realizar compra\n";
    cout << "4. Recargar saldo estudiante\n";
    cout << "5. Eliminar estudiante\n";
    cout << "6. Consultas\n";
    cout << "7. Salir\n";
    cout << "---------------------------------\n";
    cout << "Seleccione una opción: ";
}

/**
 * @brief (OPCIÓN 1) Registra un nuevo estudiante en 'estudiantes.dat'.
 */
void registrarEstudiante() {
    cout << "\n--- 1. Registrar Nuevo Estudiante ---\n";
    Estudiante nuevoEst;
    string tempStr;

    cout << "Ingrese Cédula: ";
    getline(cin, tempStr);
    strcpy_s(nuevoEst.cedula, tempStr.c_str());

    Estudiante estTemporal; // Variable para validación
    if (buscarEstudiante(nuevoEst.cedula, estTemporal)) {
        cout << "Error: Ya existe un estudiante con esa cédula.\n";
        return;
    }

    cout << "Ingrese Nombre Completo: ";
    getline(cin, tempStr);
    strcpy_s(nuevoEst.nombreCompleto, tempStr.c_str());

    cout << "Ingrese Grado: ";
    getline(cin, tempStr);
    strcpy_s(nuevoEst.grado, tempStr.c_str());

    do {
        cout << "Ingrese Saldo Inicial (mínimo $5.000): ";
        cin >> nuevoEst.saldo;
        if (cin.fail() || nuevoEst.saldo < 5000) {
            cin.clear();
            limpiarBufferEntrada();
            cout << "Saldo inválido. Debe ser >= 5000.\n";
        }
    } while (nuevoEst.saldo < 5000);
    limpiarBufferEntrada();

    // Guardar en Archivo Binario (Modo Append)
    ofstream archivo(ARCHIVO_ESTUDIANTES, ios::app | ios::binary);
    if (!archivo) {
        cout << "Error al abrir el archivo " << ARCHIVO_ESTUDIANTES << endl;
        return;
    }

    archivo.write(reinterpret_cast<const char*>(&nuevoEst), sizeof(Estudiante));
    archivo.close();
    cout << "\n¡Estudiante registrado exitosamente!\n";
}

/**
 * @brief (OPCIÓN 2) Agrega un producto a 'productos.dat'.
 */
void agregarProducto() {
    cout << "\n--- 2. Agregar Producto al Inventario ---\n";
    Producto nuevoProd;
    string tempStr;

    cout << "Ingrese Código del Producto: ";
    getline(cin, tempStr);
    strcpy_s(nuevoProd.codigo, tempStr.c_str());

    Producto prodTemporal;
    if (buscarProducto(nuevoProd.codigo, prodTemporal)) {
        cout << "Error: Ya existe un producto con ese código.\n";
        return;
    }

    cout << "Ingrese Nombre del Producto: ";
    getline(cin, tempStr);
    strcpy_s(nuevoProd.nombre, tempStr.c_str());

    cout << "Ingrese Precio: ";
    cin >> nuevoProd.precio;
    while(cin.fail() || nuevoProd.precio < 0) {
        cin.clear();
        limpiarBufferEntrada();
        cout << "Precio inválido. Ingrese un número positivo: ";
        cin >> nuevoProd.precio;
    }

    cout << "Ingrese Cantidad en Stock: ";
    cin >> nuevoProd.cantidadEnStock;
     while(cin.fail() || nuevoProd.cantidadEnStock < 0) {
        cin.clear();
        limpiarBufferEntrada();
        cout << "Stock inválido. Ingrese un número positivo: ";
        cin >> nuevoProd.cantidadEnStock;
    }
    limpiarBufferEntrada();

    // Guardar en Archivo Binario (Modo Append)
    ofstream archivo(ARCHIVO_PRODUCTOS, ios::app | ios::binary);
    if (!archivo) {
        cout << "Error al abrir el archivo " << ARCHIVO_PRODUCTOS << endl;
        return;
    }

    archivo.write(reinterpret_cast<const char*>(&nuevoProd), sizeof(Producto));
    archivo.close();
    cout << "\n¡Producto agregado exitosamente!\n";
}

/**
 * @brief (OPCIÓN 3) Realiza una compra.
 * Modifica 'estudiantes.dat', 'productos.dat' y añade a 'compras.dat'.
 */
void realizarCompra() {
    cout << "\n--- 3. Realizar Compra ---\n";
    char cedula[15];
    char codigo[10];
    string tempStr;

    cout << "Ingrese Cédula del Estudiante: ";
    getline(cin, tempStr);
    strcpy_s(cedula, tempStr.c_str());

    Estudiante est;
    if (!buscarEstudiante(cedula, est)) {
        cout << "Error: Estudiante no encontrado.\n";
        return;
    }

    cout << "Ingrese Código del Producto: ";
    getline(cin, tempStr);
    strcpy_s(codigo, tempStr.c_str());

    Producto prod;
    if (!buscarProducto(codigo, prod)) {
        cout << "Error: Producto no encontrado.\n";
        return;
    }

    // Validaciones
    if (prod.cantidadEnStock <= 0) {
        cout << "Error: Producto agotado (sin stock).\n";
        return;
    }
    if (est.saldo < prod.precio) {
        cout << "Error: Saldo insuficiente. Saldo actual: $" << est.saldo << "\n";
        return;
    }

    // --- Transacción Aprobada ---

    // 1. Actualizar datos en memoria
    est.saldo -= prod.precio;
    prod.cantidadEnStock--;

    // 2. Sobrescribir en archivos
    if (!actualizarEstudiante(est.cedula, est)) {
        cout << "Error crítico al actualizar el saldo del estudiante.\n";
        return;
    }
    if (!actualizarProducto(prod.codigo, prod)) {
        cout << "Error crítico al actualizar el stock del producto.\n";
        return;
    }

    // 3. Registrar la compra
    Compra nuevaCompra;
    strcpy_s(nuevaCompra.cedulaEstudiante, est.cedula);
    strcpy_s(nuevaCompra.nombreProducto, prod.nombre);
    nuevaCompra.valor = prod.precio;
    
    // Pedir fecha (simple, se puede automatizar con <ctime>)
    cout << "Ingrese la fecha (DD/MM/AAAA): ";
    getline(cin, tempStr);
    strcpy_s(nuevaCompra.fecha, tempStr.c_str());

    ofstream archivoCompras(ARCHIVO_COMPRAS, ios::app | ios::binary);
    if (!archivoCompras) {
        cout << "Error al abrir el archivo de compras.\n";
        return;
    }
    archivoCompras.write(reinterpret_cast<const char*>(&nuevaCompra), sizeof(Compra));
    archivoCompras.close();

    cout << "\n¡Compra realizada exitosamente!\n";
    cout << "Nuevo saldo de " << est.nombreCompleto << ": $" << est.saldo << "\n";
    cout << "Nuevo stock de " << prod.nombre << ": " << prod.cantidadEnStock << "\n";
}

/**
 * @brief (OPCIÓN 4) Recarga saldo a un estudiante en 'estudiantes.dat'.
 */
void recargarSaldo() {
    cout << "\n--- 4. Recargar Saldo Estudiante ---\n";
    char cedula[15];
    string tempStr;
    double valorRecarga;

    cout << "Ingrese Cédula del Estudiante: ";
    getline(cin, tempStr);
    strcpy_s(cedula, tempStr.c_str());

    Estudiante est;
    if (!buscarEstudiante(cedula, est)) {
        cout << "Error: Estudiante no encontrado.\n";
        return;
    }

    cout << "Estudiante: " << est.nombreCompleto << " | Saldo Actual: $" << est.saldo << endl;
    
    do {
        cout << "Ingrese Valor de la Recarga (max $500.000): ";
        cin >> valorRecarga;
        if (cin.fail() || valorRecarga <= 0 || valorRecarga > 500000) {
            cin.clear();
            limpiarBufferEntrada();
            cout << "Valor inválido. Debe ser entre 1 y 500.000.\n";
        }
    } while (valorRecarga <= 0 || valorRecarga > 500000);
    limpiarBufferEntrada();

    // Actualizar saldo
    est.saldo += valorRecarga;

    // Sobrescribir en archivo
    if (actualizarEstudiante(est.cedula, est)) {
        cout << "\n¡Recarga exitosa!\n";
        cout << "Nuevo saldo: $" << est.saldo << endl;
    } else {
        cout << "Error al actualizar el saldo en el archivo.\n";
    }
}

/**
 * @brief (OPCIÓN 5) Elimina un estudiante de 'estudiantes.dat'.
 * Usa la técnica del archivo temporal.
 */
void eliminarEstudiante() {
    cout << "\n--- 5. Eliminar Estudiante ---\n";
    char cedula[15];
    string tempStr;

    cout << "Ingrese Cédula del Estudiante a eliminar: ";
    getline(cin, tempStr);
    strcpy_s(cedula, tempStr.c_str());

    Estudiante est;
    if (!buscarEstudiante(cedula, est)) {
        cout << "Error: Estudiante no encontrado.\n";
        return;
    }

    // Validar que no tenga compras
    if (estudianteTieneCompras(cedula)) {
        cout << "Error: El estudiante tiene compras registradas. No se puede eliminar.\n";
        // Nota: La política de "compras pendientes" es ambigua.
        // Asumimos que si tiene CUALQUIER compra, no se elimina.
        return;
    }

    const char* ARCHIVO_TEMP = "temp.dat";
    ifstream archivoOriginal(ARCHIVO_ESTUDIANTES, ios::in | ios::binary);
    ofstream archivoTemp(ARCHIVO_TEMP, ios::out | ios::binary);
    
    // Archivo de texto para retiros
    ofstream archivoRetiros(ARCHIVO_RETIROS, ios::app); // Modo texto

    if (!archivoOriginal || !archivoTemp || !archivoRetiros) {
        cout << "Error al abrir archivos para eliminación.\n";
        return;
    }

    bool encontrado = false;
    Estudiante estTemp;
    while (archivoOriginal.read(reinterpret_cast<char*>(&estTemp), sizeof(Estudiante))) {
        if (strcmp(estTemp.cedula, cedula) == 0) {
            encontrado = true;
            // Escribir en el archivo de texto retiros.txt
            archivoRetiros << "Cedula: " << estTemp.cedula 
                           << ", Nombre: " << estTemp.nombreCompleto 
                           << ", Grado: " << estTemp.grado << endl;
        } else {
            // Escribir en el archivo binario temporal
            archivoTemp.write(reinterpret_cast<const char*>(&estTemp), sizeof(Estudiante));
        }
    }

    archivoOriginal.close();
    archivoTemp.close();
    archivoRetiros.close();

    if (encontrado) {
        remove(ARCHIVO_ESTUDIANTES); // Borra el original
        rename(ARCHIVO_TEMP, ARCHIVO_ESTUDIANTES); // Renombra el temp
        cout << "\n¡Estudiante eliminado exitosamente!\n";
        cout << "Los datos del estudiante fueron guardados en " << ARCHIVO_RETIROS << endl;
    } else {
        remove(ARCHIVO_TEMP); // Borra el temporal, no se usó
        cout << "Error: No se encontró al estudiante (esto no debería pasar si la búsqueda inicial funcionó).\n";
    }
}

/**
 * @brief (OPCIÓN 6) Muestra el sub-menú de consultas.
 */
void menuConsultas() {
    char opcion;
    do {
        // system("cls");
        cout << "\n--- 6. Menú de Consultas ---\n";
        cout << "a. Consultar un estudiante\n";
        cout << "b. Listar todos los productos en inventario\n";
        cout << "c. Estudiantes con saldo menor a $5.000\n";
        cout << "d. Mostrar estudiantes eliminados\n";
        cout << "e. Volver al Menú Principal\n";
        cout << "---------------------------------\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;
        limpiarBufferEntrada();

        switch (opcion) {
            case 'a': consultarEstudiante(); break;
            case 'b': listarProductos(); break;
            case 'c': estudiantesSaldoBajo(); break;
            case 'd': mostrarRetiros(); break;
            case 'e': cout << "Volviendo al menú principal...\n"; break;
            default: cout << "Opción no válida.\n";
        }
        if (opcion != 'e') {
            cout << "\nPresione Enter para continuar...";
            cin.get();
        }
    } while (opcion != 'e');
}

// --- 5. IMPLEMENTACIÓN DE SUB-FUNCIONES DE CONSULTAS ---

/**
 * @brief (OPCIÓN 6a) Muestra datos de un estudiante y sus compras.
 */
void consultarEstudiante() {
    cout << "\n--- 6a. Consultar Estudiante ---\n";
    char cedula[15];
    string tempStr;

    cout << "Ingrese Cédula del Estudiante: ";
    getline(cin, tempStr);
    strcpy_s(cedula, tempStr.c_str());

    Estudiante est;
    if (!buscarEstudiante(cedula, est)) {
        cout << "Estudiante no encontrado.\n";
        return;
    }

    // Mostrar datos del estudiante
    cout << "\n--- Datos del Estudiante ---\n";
    cout << "Nombre: " << est.nombreCompleto << endl;
    cout << "Grado:  " << est.grado << endl;
    cout << "Saldo:  $" << est.saldo << endl;

    // Buscar y mostrar sus compras
    cout << "\n--- Compras Realizadas ---\n";
    ifstream archivoCompras(ARCHIVO_COMPRAS, ios::in | ios::binary);
    if (!archivoCompras) {
        cout << "Aún no hay compras registradas.\n";
        return;
    }

    Compra compraTemp;
    int contadorCompras = 0;
    while (archivoCompras.read(reinterpret_cast<char*>(&compraTemp), sizeof(Compra))) {
        if (strcmp(compraTemp.cedulaEstudiante, cedula) == 0) {
            cout << "  Fecha: " << compraTemp.fecha 
                 << " | Producto: " << compraTemp.nombreProducto
                 << " | Valor: $" << compraTemp.valor << endl;
            contadorCompras++;
        }
    }
    archivoCompras.close();

    if (contadorCompras == 0) {
        cout << "El estudiante no ha realizado compras.\n";
    }
}

/**
 * @brief (OPCIÓN 6b) Lista todos los productos de 'productos.dat'.
 */
void listarProductos() {
    cout << "\n--- 6b. Listado de Productos en Inventario ---\n";
    ifstream archivo(ARCHIVO_PRODUCTOS, ios::in | ios::binary);
    if (!archivo) {
        cout << "No hay productos registrados.\n";
        return;
    }

    Producto prodTemp;
    int contador = 0;
    cout << "-----------------------------------------------------------------\n";
    cout.width(10); cout << left << "CÓDIGO";
    cout.width(30); cout << left << "NOMBRE";
    cout.width(15); cout << left << "PRECIO";
    cout.width(10); cout << left << "STOCK" << endl;
    cout << "-----------------------------------------------------------------\n";

    while (archivo.read(reinterpret_cast<char*>(&prodTemp), sizeof(Producto))) {
        cout.width(10); cout << left << prodTemp.codigo;
        cout.width(30); cout << left << prodTemp.nombre;
        cout.width(15); cout << left << prodTemp.precio;
        cout.width(10); cout << left << prodTemp.cantidadEnStock << endl;
        contador++;
    }
    archivo.close();

    if (contador == 0) {
        cout << "No hay productos en el inventario.\n";
    } else {
        cout << "-----------------------------------------------------------------\n";
        cout << "Total de productos: " << contador << endl;
    }
}

/**
 * @brief (OPCIÓN 6c) Lista estudiantes con saldo < $5.000.
 */
void estudiantesSaldoBajo() {
    cout << "\n--- 6c. Estudiantes con Saldo Menor a $5.000 ---\n";
    ifstream archivo(ARCHIVO_ESTUDIANTES, ios::in | ios::binary);
    if (!archivo) {
        cout << "No hay estudiantes registrados.\n";
        return;
    }

    Estudiante estTemp;
    int contador = 0;
    cout << "---------------------------------------------------\n";
    cout.width(15); cout << left << "CÉDULA";
    cout.width(30); cout << left << "NOMBRE";
    cout.width(10); cout << left << "SALDO" << endl;
    cout << "---------------------------------------------------\n";

    while (archivo.read(reinterpret_cast<char*>(&estTemp), sizeof(Estudiante))) {
        if (estTemp.saldo < 5000) {
            cout.width(15); cout << left << estTemp.cedula;
            cout.width(30); cout << left << estTemp.nombreCompleto;
            cout.width(10); cout << left << estTemp.saldo << endl;
            contador++;
        }
    }
    archivo.close();

    if (contador == 0) {
        cout << "Ningún estudiante tiene saldo bajo.\n";
    }
}

/**
 * @brief (OPCIÓN 6d) Muestra el contenido de 'retiros.txt'.
 */
void mostrarRetiros() {
    cout << "\n--- 6d. Listado de Estudiantes Eliminados (Retiros) ---\n";
    // Abre el archivo de texto
    ifstream archivo(ARCHIVO_RETIROS, ios::in); 
    if (!archivo) {
        cout << "Aún no se ha eliminado ningún estudiante.\n";
        return;
    }

    string linea;
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }
    archivo.close();
}


// --- 6. IMPLEMENTACIÓN DE FUNCIONES AUXILIARES ---

/**
 * @brief Limpia el buffer de entrada (cin).
 */
void limpiarBufferEntrada() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

/**
 * @brief Busca un estudiante por cédula.
 * @param cedula Cédula a buscar.
 * @param est Variable (pasada por referencia) donde se guardarán los datos si se encuentra.
 * @return true si se encuentra, false si no.
 */
bool buscarEstudiante(const char* cedula, Estudiante& est) {
    ifstream archivo(ARCHIVO_ESTUDIANTES, ios::in | ios::binary);
    if (!archivo) {
        return false; // Archivo no existe
    }

    Estudiante temp;
    while (archivo.read(reinterpret_cast<char*>(&temp), sizeof(Estudiante))) {
        if (strcmp(temp.cedula, cedula) == 0) {
            est = temp; // Copia los datos al parámetro de referencia
            archivo.close();
            return true;
        }
    }
    archivo.close();
    return false;
}

/**
 * @brief Busca un producto por código.
 * @param codigo Código a buscar.
 * @param prod Variable (pasada por referencia) donde se guardarán los datos si se encuentra.
 * @return true si se encuentra, false si no.
 */
bool buscarProducto(const char* codigo, Producto& prod) {
    ifstream archivo(ARCHIVO_PRODUCTOS, ios::in | ios::binary);
    if (!archivo) {
        return false;
    }

    Producto temp;
    while (archivo.read(reinterpret_cast<char*>(&temp), sizeof(Producto))) {
        if (strcmp(temp.codigo, codigo) == 0) {
            prod = temp; // Copia los datos
            archivo.close();
            return true;
        }
    }
    archivo.close();
    return false;
}

/**
 * @brief Actualiza un registro de estudiante existente (sobrescribe).
 * @param cedula Cédula del estudiante a actualizar.
 * @param estActualizado El struct 'Estudiante' con los NUEVOS datos.
 * @return true si tuvo éxito, false si no.
 */
bool actualizarEstudiante(const char* cedula, const Estudiante& estActualizado) {
    // Abre en modo Lectura Y Escritura
    fstream archivo(ARCHIVO_ESTUDIANTES, ios::in | ios::out | ios::binary);
    if (!archivo) {
        cout << "Error: No se pudo abrir el archivo para actualizar.\n";
        return false;
    }

    Estudiante temp;
    long posicion = -1;

    // 1. Encontrar la posición del registro
    while (archivo.read(reinterpret_cast<char*>(&temp), sizeof(Estudiante))) {
        if (strcmp(temp.cedula, cedula) == 0) {
            // Guarda la posición DONDE EMPIEZA el registro
            posicion = static_cast<long>(archivo.tellg()) - sizeof(Estudiante);
            break;
        }
    }

    // 2. Si se encontró, mover el puntero y sobrescribir
    if (posicion != -1) {
        archivo.clear(); // Limpia flags de EOF (fin de archivo)
        archivo.seekp(posicion, ios::beg); // Mueve el puntero de ESCRITURA
        archivo.write(reinterpret_cast<const char*>(&estActualizado), sizeof(Estudiante));
        archivo.close();
        return true;
    } else {
        archivo.close();
        cout << "Error: No se encontró el estudiante para actualizar (actualizarEstudiante).\n";
        return false;
    }
}

/**
 * @brief Actualiza un registro de producto existente (sobrescribe).
 * (Lógica idéntica a actualizarEstudiante)
 */
bool actualizarProducto(const char* codigo, const Producto& prodActualizado) {
    fstream archivo(ARCHIVO_PRODUCTOS, ios::in | ios::out | ios::binary);
    if (!archivo) {
        return false;
    }

    Producto temp;
    long posicion = -1;

    while (archivo.read(reinterpret_cast<char*>(&temp), sizeof(Producto))) {
        if (strcmp(temp.codigo, codigo) == 0) {
            posicion = static_cast<long>(archivo.tellg()) - sizeof(Producto);
            break;
        }
    }

    if (posicion != -1) {
        archivo.clear();
        archivo.seekp(posicion, ios::beg);
        archivo.write(reinterpret_cast<const char*>(&prodActualizado), sizeof(Producto));
        archivo.close();
        return true;
    } else {
        archivo.close();
        return false;
    }
}

/**
 * @brief Verifica si un estudiante tiene compras registradas.
 * @param cedula Cédula a buscar en 'compras.dat'.
 * @return true si encuentra al menos una compra, false si no.
 */
bool estudianteTieneCompras(const char* cedula) {
    ifstream archivo(ARCHIVO_COMPRAS, ios::in | ios::binary);
    if (!archivo) {
        return false; // No hay archivo de compras, ergo, no tiene compras
    }

    Compra temp;
    while (archivo.read(reinterpret_cast<char*>(&temp), sizeof(Compra))) {
        if (strcmp(temp.cedulaEstudiante, cedula) == 0) {
            archivo.close();
            return true; // Encontramos una
        }
    }
    archivo.close();
    return false; // No encontramos ninguna
}