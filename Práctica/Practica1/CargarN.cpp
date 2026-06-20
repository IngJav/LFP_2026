#include <iostream>
#include <fstream>
#include <sstream>
#include "Sistema.h"

using namespace std;

void Sistema::CargarNotas() {
    ifstream archivo("./Archivos/notas.lfp");

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo notas.lfp\n";
        return;
    }
    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        string carnetStr, codigoCursoStr, notaStr, ciclo, anioStr;

        if (getline(ss, carnetStr, ',') &&
            getline(ss, codigoCursoStr, ',') &&
            getline(ss, notaStr, ',') &&
            getline(ss, ciclo, ',') &&
            getline(ss, anioStr)) {
            try {
                int carnet = stoi(carnetStr);
                int codigoCurso = stoi(codigoCursoStr);
                float nota1 = stof(notaStr);
                int anio = stoi(anioStr);

                Nota nota(carnet, codigoCurso, nota1, ciclo, anio);

                notas.push_back(nota);
            }
            catch (...) {
                cout << "Error al convertir datos en la linea: " << linea << endl;
            }
        }
    }

    archivo.close();
    cout << "\nNotas cargadas correctamente.\n";
}

void Sistema::mostrarNotas() {
    if (notas.empty()) {
        cout << "No hay notas cargadas.\n";
        return;
    }
    cout << "\n===== LISTA DE NOTAS =====\n";
    for (const Nota& n : notas) {
        cout << "Carnet: " << n.carnet
            << " | Codigo Curso: " << n.codigo_curso
            << " | Nota: " << n.nota
            << " | Ciclo: " << n.ciclo
            << " | Anio: " << n.anio
            << endl;
            NotasCargados++;
    }
    cout << "================================\n";
}