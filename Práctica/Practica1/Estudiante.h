#pragma once
#include <string>

using namespace std;

class Estudiante {
    public:
        int carnet;
        string nombre;
        string apellido;
        string carrera;
        int semestre;

        Estudiante(int c, string n, string a, string car, int s) {
            carnet = c;
            nombre = n;
            apellido = a;
            carrera = car;
            semestre = s;
        }
};