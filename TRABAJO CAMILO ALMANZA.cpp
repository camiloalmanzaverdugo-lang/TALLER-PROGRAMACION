#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

struct Estudiante {
    string nombre;
    string id;
    string tipoDocumento;
    int edad;
    string carrera;
};

vector<Estudiante> estudiantes;

//------------------------------------
// UTILIDADES
//------------------------------------
void limpiarEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool leerEntero(int& valor) {
    cin >> valor;

    if (cin.fail()) {
        limpiarEntrada();
        return false;
    }

    return true;
}

//------------------------------------
// VALIDACIONES
//------------------------------------
bool textoValido(const string& texto, int maxLen = 30) {

    if (texto.empty() || texto.length() > maxLen) {
        return false;
    }

    for (char c : texto) {
        if (!isspace(static_cast<unsigned char>(c))) {
            return true;
        }
    }

    return false;
}

bool idValido(const string& id) {

    if (id.empty() || id.length() > 10) {
        return false;
    }

    bool soloCeros = true;

    for (char c : id) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            return false;
        }

        if (c != '0') {
            soloCeros = false;
        }
    }

    return !soloCeros;
}

bool idExiste(const string& id) {
    for (const auto& estudiante : estudiantes) {
        if (estudiante.id == id) {
            return true;
        }
    }
    return false;
}

bool tipoDocumentoValido(const string& tipo) {
    return tipo == "TI" || tipo == "CC" || tipo == "CE";
}

//------------------------------------
// CRUD
//------------------------------------
void registrarEstudiante() {

    Estudiante e;

    cout << "\n--- Registrar Estudiante ---\n";

    cout << "Numero de identidad: ";
    cin >> e.id;

    if (!idValido(e.id)) {
        cout << "ID invalido.\n";
        return;
    }

    if (idExiste(e.id)) {
        cout << "Ese ID ya esta registrado.\n";
        return;
    }

    limpiarEntrada();

    cout << "Nombre: ";
    getline(cin, e.nombre);

    if (!textoValido(e.nombre)) {
        cout << "Nombre invalido.\n";
        return;
    }

    cout << "Tipo de documento (TI / CC / CE): ";
    cin >> e.tipoDocumento;

    if (!tipoDocumentoValido(e.tipoDocumento)) {
        cout << "Tipo de documento invalido.\n";
        return;
    }

    cout << "Edad: ";
    if (!leerEntero(e.edad) || e.edad < 1 || e.edad > 120) {
        cout << "Edad invalida.\n";
        return;
    }

    limpiarEntrada();

    cout << "Carrera: ";
    getline(cin, e.carrera);

    if (!textoValido(e.carrera)) {
        cout << "Carrera invalida.\n";
        return;
    }

    estudiantes.push_back(e);

    cout << "Estudiante registrado correctamente.\n";
}

void listarEstudiantes() {

    cout << "\n--- Lista de Estudiantes ---\n";

    if (estudiantes.empty()) {
        cout << "No hay estudiantes registrados.\n";
        return;
    }

    for (const auto& e : estudiantes) {
        cout << "ID: " << e.id
             << " | Nombre: " << e.nombre
             << " | Tipo: " << e.tipoDocumento
             << " | Edad: " << e.edad
             << " | Carrera: " << e.carrera
             << endl;
    }
}

void buscarEstudiante() {

    string id;

    cout << "Ingrese ID a buscar: ";
    cin >> id;

    for (const auto& e : estudiantes) {
        if (e.id == id) {
            cout << "\nEncontrado:\n";
            cout << "Nombre: " << e.nombre << endl;
            cout << "Tipo Documento: " << e.tipoDocumento << endl;
            cout << "Edad: " << e.edad << endl;
            cout << "Carrera: " << e.carrera << endl;
            return;
        }
    }

    cout << "Estudiante no encontrado.\n";
}

void editarEstudiante() {

    string id;

    cout << "Ingrese ID del estudiante a editar: ";
    cin >> id;

    for (auto& e : estudiantes) {

        if (e.id == id) {

            limpiarEntrada();

            string nuevoNombre, nuevaCarrera, nuevoTipo;
            int nuevaEdad;

            cout << "Nuevo nombre: ";
            getline(cin, nuevoNombre);

            if (!textoValido(nuevoNombre)) {
                cout << "Nombre invalido.\n";
                return;
            }

            cout << "Nuevo tipo documento (TI / CC / CE): ";
            cin >> nuevoTipo;

            if (!tipoDocumentoValido(nuevoTipo)) {
                cout << "Tipo invalido.\n";
                return;
            }

            cout << "Nueva edad: ";
            if (!leerEntero(nuevaEdad) || nuevaEdad < 1 || nuevaEdad > 120) {
                cout << "Edad invalida.\n";
                return;
            }

            limpiarEntrada();

            cout << "Nueva carrera: ";
            getline(cin, nuevaCarrera);

            if (!textoValido(nuevaCarrera)) {
                cout << "Carrera invalida.\n";
                return;
            }

            e.nombre = nuevoNombre;
            e.tipoDocumento = nuevoTipo;
            e.edad = nuevaEdad;
            e.carrera = nuevaCarrera;

            cout << "Estudiante actualizado correctamente.\n";
            return;
        }
    }

    cout << "Estudiante no encontrado.\n";
}

void eliminarEstudiante() {

    string id;

    cout << "Ingrese ID a eliminar: ";
    cin >> id;

    for (size_t i = 0; i < estudiantes.size(); i++) {

        if (estudiantes[i].id == id) {
            estudiantes.erase(estudiantes.begin() + i);
            cout << "Estudiante eliminado correctamente.\n";
            return;
        }
    }

    cout << "Estudiante no encontrado.\n";
}

//------------------------------------
// MENU
//------------------------------------
void menu() {

    int op;

    do {
        cout << "\n===== MENU ESTUDIANTES =====\n";
        cout << "1. Registrar Estudiante\n";
        cout << "2. Listar Estudiantes\n";
        cout << "3. Buscar Estudiante\n";
        cout << "4. Editar Estudiante\n";
        cout << "5. Eliminar Estudiante\n";
        cout << "0. Salir\n";
        cout << "Seleccione: ";

        if (!leerEntero(op)) {
            cout << "Opcion invalida.\n";
            continue;
        }

        switch (op) {

            case 1:
                registrarEstudiante();
                break;

            case 2:
                listarEstudiantes();
                break;

            case 3:
                buscarEstudiante();
                break;

            case 4:
                editarEstudiante();
                break;

            case 5:
                eliminarEstudiante();
                break;

            case 0:
                cout << "Saliendo...\n";
                break;

            default:
                cout << "Opcion no valida.\n";
        }

    } while (op != 0);
}

//------------------------------------
// MAIN
//------------------------------------
int main() {
    menu();
    return 0;
}


