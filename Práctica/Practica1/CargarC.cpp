#include <iostream>
#include <fstream>
#include <sstream>
#include "Sistema.h"

using namespace std;

void Sistema::CargarCursos() {
    ifstream archivo("./Archivos/cursos.lfp");

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo cursos.lfp\n";
        return;
    }
    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        string codigoStr, nombre, creditosStr, semestreStr, carrera;

        if (getline(ss, codigoStr, ',') &&
            getline(ss, nombre, ',') &&
            getline(ss, creditosStr, ',') &&
            getline(ss, semestreStr, ',') &&
            getline(ss, carrera)) {

            try {
                int codigo = stoi(codigoStr);
                int creditos = stoi(creditosStr);
                int semestre = stoi(semestreStr);

                Curso curso(codigo, nombre, creditos, semestre, carrera);

                cursos.push_back(curso);
            }
            catch (...) {
                cout << "Error al convertir datos en la linea: " << linea << endl;
            }
        }
    }

    archivo.close();
    cout << "\nCursos cargados correctamente.\n";
}

void Sistema::mostrarCursos() {
    if (cursos.empty()) {
        cout << "No hay cursos cargados.\n";
        return;
    }
    cout << "\n===== LISTA DE CURSOS =====\n";
    for (const Curso& c : cursos) {
        cout << "Codigo: " << c.codigo
            << " | Nombre: " << c.nombre
            << " | Creditos: " << c.creditos
            << " | Semestre: " << c.semestre
            << " | Carrera: " << c.carrera
            << endl;
            CursosCargados++;
    }
    cout << "================================\n";
}