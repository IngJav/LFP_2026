#pragma once
#include <vector>
#include "Estudiante.h"
#include "Curso.h"
#include "Nota.h"

using namespace std;

class Sistema {
    private:

        vector<Estudiante> estudiantes;
        vector<Curso> cursos;
        vector<Nota> notas;
        //Métodos Auxiliares
        double PromedioEstudiante(int carnet);
        Curso* BuscarCurso(int codigo);
        Estudiante* BuscarEstudiante(int carnet);
        
    public:
        void CargarEstudiantes();
        void CargarCursos();
        void CargarNotas();
        void mostrarEstudiantes();
        void mostrarCursos();
        void mostrarNotas();
        //Reportes
        void ReporteTop10MejoresEstudiantes();
        void ReporteRendimientoEstudiante();
        void ReporteEstadisticasCurso();
        void ReporteCursosReprobados();
        void ReporteAcademico();
        int EstudiantesCargados = 0;
        int CursosCargados = 0;
        int NotasCargados = 0;
};

