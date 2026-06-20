#include <iostream>
#include "Sistema.h"
using namespace std;

int main(){
    Sistema sistema;
    int opcion;
    do {
        cout << "======================================================\n";
        cout << "             SISTEMA DE ANALISIS ACADEMICO            \n";
        cout << "======================================================\n";
        cout << "1. Cargar archivo de estudiantes\n";
        cout << "2. Cargar archivo de cursos\n";
        cout << "3. Cargar archivo de notas\n";
        cout << "4. Generar Reporte: Estadisticas por Curso\n";
        cout << "5. Generar Reporte: Rendimiento por Estudiante\n";
        cout << "6. Generar Reporte: Top 10 Mejores Estudiantes\n";
        cout << "7. Generar Reporte: Cursos con Mayor Reprobacion\n";
        cout << "8. Generar Reporte: Analisis por Carrera\n";
        cout << "9. Salir\n";
        cout << "Seleccione una opcion: ";
        while (true) {
            cin >> opcion;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "\nCaracteres no permitidos. Ingrese una opcion valida\n";
            } else if (opcion < 1 || opcion > 9) {
                cout << "\nIngrese una opcion valida\n";
                cout << "Seleccione una opcion: ";
            } else {
                break;
            }
        }
        switch(opcion){
            case 1:
                sistema.CargarEstudiantes();
                sistema.mostrarEstudiantes();
                break;
            case 2:
                sistema.CargarCursos();
                sistema.mostrarCursos();
                break;  
            case 3:
                sistema.CargarNotas();
                sistema.mostrarNotas();
                break;
            case 4:
                sistema.ReporteEstadisticasCurso();
                break;
            case 5:
                sistema.ReporteRendimientoEstudiante();
                break;
            case 6:
                sistema.ReporteTop10MejoresEstudiantes();
                break;
            case 7:
                sistema.ReporteCursosReprobados();
                break;
            case 8:
                sistema.ReporteAcademico();
                break;
            case 9:
                cout << "Saliendo del programa...\n";
                cout << "La cantidad de estudiantes cargados es: " << sistema.EstudiantesCargados << endl;
                cout << "La cantidad de cursos cargados es: " << sistema.CursosCargados << endl;
                cout << "La cantidad de notas cargadas es: " << sistema.NotasCargados << endl;
                break;
        }
    } while(opcion != 10);
    return 0;
}