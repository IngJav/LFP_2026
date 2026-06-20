#pragma once
#include <string>

using namespace std;

class Nota{
    public:
        int carnet;
        int codigo_curso;
        float nota;
        string ciclo;
        int anio;

        Nota(int c, int cc, float n, string ci, int a) {
            carnet = c;
            codigo_curso = cc;
            nota = n;
            ciclo = ci;
            anio = a;
        }
};