#pragma once
#include <string>

using namespace std;

class Curso {
    public:
        int codigo;
        string nombre;
        int creditos;
        int semestre;
        string carrera;

        Curso(int c, string n, int cr, int s, string car) {
            codigo = c;
            nombre = n;
            creditos = cr;
            semestre = s;
            carrera = car;
        }
};