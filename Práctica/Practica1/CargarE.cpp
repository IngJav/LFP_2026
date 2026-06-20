#include <iostream>
#include <fstream>
#include <sstream>
#include "Sistema.h"

using namespace std;

void Sistema::CargarEstudiantes() {
    ifstream archivo("./Archivos/estudiantes.lfp");

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo estudiantes.lfp\n";
        return;
    }
    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        string carnetStr, nombre, apellido, carrera, semestreStr;

        if (getline(ss, carnetStr, ',') &&
            getline(ss, nombre, ',') &&
            getline(ss, apellido, ',') &&
            getline(ss, carrera, ',') &&
            getline(ss, semestreStr)) {

            try {
                int carnet = stoi(carnetStr);
                int semestre = stoi(semestreStr);

                Estudiante estudiante(carnet, nombre, apellido, carrera, semestre);

                estudiantes.push_back(estudiante);
            }
            catch (...) {
                cout << "Error al convertir datos en la linea: " << linea << endl;
            }
        }
    }

    archivo.close();
    cout << "\nEstudiantes cargados correctamente.\n";
}

void Sistema::mostrarEstudiantes() {
    if (estudiantes.empty()) {
        cout << "No hay estudiantes cargados.\n";
        return;
    }
    cout << "\n===== LISTA DE ESTUDIANTES =====\n";
    for (const Estudiante& e : estudiantes) {
        cout << "Carnet: " << e.carnet
            << " | Nombre: " << e.nombre
            << " " << e.apellido
            << " | Carrera: " << e.carrera
            << " | Semestre: " << e.semestre
            << endl;
            EstudiantesCargados++;
    }
    cout << "================================\n";
}