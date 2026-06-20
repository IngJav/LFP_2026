#include "Sistema.h"

#include <iostream>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>

using namespace std;

double promedio(vector<double> notas) {
    double suma = 0.0;
    for (double nota : notas) {
        suma += nota;
    }
    return notas.empty() ? 0.0 : suma / notas.size();
}

double notaMax (vector<double> notas) {
    return notas.empty() ? 0.0 : *max_element(notas.begin(), notas.end());
}

double notaMin (vector<double> notas) {
    return notas.empty() ? 0.0 : *min_element(notas.begin(), notas.end());
}

double Mediana(vector<double> notas) {
    if (notas.empty()) return 0.0;
    sort(notas.begin(), notas.end());
    size_t n = notas.size();
    if (n % 2 == 0) {
        return (notas[n / 2 - 1] + notas[n / 2]) / 2.0;
    } else {
        return notas[n / 2];
    }
}

double DesviacionEstandar(vector<double> notas) {
    if (notas.empty()) return 0.0;
    double media = promedio(notas);
    double sumaCuadrados = 0.0;
    for (double nota : notas) {
        sumaCuadrados += pow(nota - media, 2);
    }
    return sqrt(sumaCuadrados / notas.size());
}

//----------------------------Estadísticas Generales Por Curso ----------------------------
void Sistema::ReporteEstadisticasCurso(){
    if(cursos.empty() || notas.empty()){
        cout << "\nError: Faltan Cargar Datos.\n";
        return;
    }

    ofstream archivo("Reporte_Estadisticas_Por_Curso.html");

    if(!archivo.is_open()){
        cout << "Error al crear el archivo HTML\n";
        return;
    }

    archivo << "<!DOCTYPE html>\n<html>\n<head>\n";
    archivo << "<meta charset='UTF-8'>\n";
    archivo << "<title>Estadísticas por Curso</title>\n";

    archivo << "<style>\n";
    archivo << "body { font-family: Arial; background:#f4f4f4; }\n";
    archivo << "table { border-collapse: collapse; width: 95%; margin: 20px auto; background:white; }\n";
    archivo << "th, td { border:1px solid #ddd; padding:8px; text-align:center; }\n";
    archivo << "th { background:#4CAF50; color:white; }\n";
    archivo << "h2 { text-align:center; }\n";
    archivo << "</style>\n";

    archivo << "</head>\n<body>\n";
    archivo << "<h2>Estadísticas Generales por Curso</h2>\n";

    archivo << "<table>\n";
    archivo << "<tr>\n";
    archivo << "<th>Código</th>\n";
    archivo << "<th>Nombre</th>\n";
    archivo << "<th>Cantidad Estudiantes</th>\n";
    archivo << "<th>Promedio</th>\n";
    archivo << "<th>Máxima</th>\n";
    archivo << "<th>Mínima</th>\n";
    archivo << "<th>Mediana</th>\n";
    archivo << "<th>Desviación Estándar</th>\n";
    archivo << "</tr>\n";

    for(Curso c : cursos){

        vector<double> notasCurso;

        for(Nota n : notas){
            if(n.codigo_curso == c.codigo){
                notasCurso.push_back(n.nota);
            }
        }

        if(!notasCurso.empty()){

            double prom = promedio(notasCurso);
            double max = notaMax(notasCurso);
            double min = notaMin(notasCurso);
            double med = Mediana(notasCurso);
            double desv = DesviacionEstandar(notasCurso);

            archivo << "<tr>\n";
            archivo << "<td>" << c.codigo << "</td>\n";
            archivo << "<td>" << c.nombre << "</td>\n";
            archivo << "<td>" << notasCurso.size() << "</td>\n";
            archivo << "<td>" << prom << "</td>\n";
            archivo << "<td>" << max << "</td>\n";
            archivo << "<td>" << min << "</td>\n";
            archivo << "<td>" << med << "</td>\n";
            archivo << "<td>" << desv << "</td>\n";
            archivo << "</tr>\n";
        }
    }

    archivo << "</table>\n";
    archivo << "</body>\n</html>";

    archivo.close();

    cout << "\nReporte Generado Correctamente.\n";
}

//----------------------------Rendimiento por Estudiante-----------------------------------
Curso* Sistema::BuscarCurso(int codigo) {
    for (Curso& c : cursos) {
        if (c.codigo == codigo) {
            return &c;
        }
    }
    return nullptr;
}

void Sistema::ReporteRendimientoEstudiante(){
    if(estudiantes.empty() || notas.empty() || cursos.empty()){
        cout << "\nError: Faltan Cargar Datos.\n";
        return;
    }

    ofstream archivo("Reporte_Rendimiento_Estudiantes.html");

    if(!archivo.is_open()){
        cout << "Error al crear el archivo HTML\n";
        return;
    }

    archivo << "<!DOCTYPE html>\n<html>\n<head>\n";
    archivo << "<meta charset='UTF-8'>\n";
    archivo << "<title>Rendimiento por Estudiante</title>\n";

    archivo << "<style>\n";
    archivo << "body { font-family: Arial; background:#f4f4f4; }\n";
    archivo << "table { border-collapse: collapse; width: 95%; margin: 20px auto; background:white; }\n";
    archivo << "th, td { border:1px solid #ddd; padding:8px; text-align:center; }\n";
    archivo << "th { background:#2196F3; color:white; }\n";
    archivo << "h2 { text-align:center; }\n";
    archivo << "</style>\n";

    archivo << "</head>\n<body>\n";
    archivo << "<h2>Rendimiento por Estudiante</h2>\n";

    for(Estudiante e : estudiantes){

        vector<double> notasEstudiante;
        int aprobados = 0;
        int reprobados = 0;
        int creditos = 0;

        archivo << "<h3>" << e.nombre << " " << e.apellido 
                << " - Carnet: " << e.carnet << "</h3>\n";

        archivo << "<p>Carrera: " << e.carrera 
                << " | Semestre Actual: " << e.semestre << "</p>\n";

        archivo << "<table>\n";
        archivo << "<tr>\n";
        archivo << "<th>Curso</th>\n";
        archivo << "<th>Semestre del Curso</th>\n";
        archivo << "<th>Nota</th>\n";
        archivo << "<th>Estado</th>\n";
        archivo << "</tr>\n";

        for(Nota n : notas){
            if(n.carnet == e.carnet){
                notasEstudiante.push_back(n.nota);
                Curso* curso = BuscarCurso(n.codigo_curso);
                string estado;

                if(n.nota >= 61){
                    aprobados++;
                    creditos += 4;  
                    estado = "Aprobado";
                } else {
                    reprobados++;
                    estado = "Reprobado";
                }

                archivo << "<tr>\n";
                archivo << "<td>" << (curso ? curso->nombre : "Desconocido") << "</td>\n";
                archivo << "<td>" << (curso ? curso->semestre : 0) << "</td>\n";
                archivo << "<td>" << n.nota << "</td>\n";
                archivo << "<td>" << estado << "</td>\n";
                archivo << "</tr>\n";
            }
        }

        double prom = promedio(notasEstudiante);
        archivo << "</table>\n";

        archivo << "<p><b>Promedio General:</b> " << prom << "</p>\n";
        archivo << "<p><b>Aprobados:</b> " << aprobados 
                << " | <b>Reprobados:</b> " << reprobados 
                << " | <b>Créditos Acumulados:</b> " << creditos 
                << "</p>\n";

        archivo << "<hr>\n";
    }

    archivo << "</body>\n</html>";
    archivo.close();

    cout << "\nReporte Generado Correctamente.\n";
}

//----------------------------Reporte Top 10 Mejores Estudiantes----------------------------
double Sistema::PromedioEstudiante(int carnet) {
    vector<double> notasEstudiante;
    for (Nota n : notas) {
        if (n.carnet == carnet) {
            notasEstudiante.push_back(n.nota);
        }
    }
    return promedio(notasEstudiante);
}

void Sistema::ReporteTop10MejoresEstudiantes(){
    if(estudiantes.empty() || notas.empty()){
        cout << "\nError: Falta Cargar Datos\n";
        return;
    }

    struct Resultado{
        Estudiante estudiante;
        double promedio;
    };

    vector<Resultado> TopEstudiantes;

    for(Estudiante e : estudiantes){
        double prom = PromedioEstudiante(e.carnet);
        if(prom > 0){
            TopEstudiantes.push_back({e, prom});
        }
    }

    sort(TopEstudiantes.begin(), TopEstudiantes.end(),
        [](Resultado a, Resultado b){
            return a.promedio > b.promedio;
        }
    );

    ofstream archivo("Reporte_Top10_Mejores_Estudiantes.html");

    if(!archivo.is_open()){
        cout << "Error al crear el archivo HTML\n";
        return;
    }

    archivo << "<!DOCTYPE html>\n";
    archivo << "<html>\n<head>\n";
    archivo << "<meta charset='UTF-8'>\n";
    archivo << "<title>Top 10 Mejores Estudiantes</title>\n";

    archivo << "<style>\n";
    archivo << "body { font-family: Arial; background-color: #f4f4f4; }\n";
    archivo << "table { border-collapse: collapse; width: 85%; margin: 20px auto; background: white; }\n";
    archivo << "th, td { padding: 10px; text-align: center; border: 1px solid #ddd; }\n";
    archivo << "th { background-color: #4CAF50; color: white; }\n";
    archivo << "h1 { text-align: center; }\n";
    archivo << "</style>\n";

    archivo << "</head>\n<body>\n";
    archivo << "<h1>Top 10 Mejores Estudiantes</h1>\n";

    archivo << "<table>\n";
    archivo << "<tr>\n";
    archivo << "<th>Posición</th>\n";
    archivo << "<th>Carnet</th>\n";
    archivo << "<th>Nombre Completo</th>\n";
    archivo << "<th>Carrera</th>\n";
    archivo << "<th>Semestre Actual</th>\n";
    archivo << "<th>Promedio</th>\n";
    archivo << "</tr>\n";

    int limite = min(10, (int)TopEstudiantes.size());

    for(int i = 0; i < limite; i++){

        archivo << "<tr>\n";
        archivo << "<td>" << i+1 << "</td>\n";
        archivo << "<td>" << TopEstudiantes[i].estudiante.carnet << "</td>\n";
        archivo << "<td>"
                << TopEstudiantes[i].estudiante.nombre << " "
                << TopEstudiantes[i].estudiante.apellido
                << "</td>\n";
        archivo << "<td>" << TopEstudiantes[i].estudiante.carrera << "</td>\n";
        archivo << "<td>" << TopEstudiantes[i].estudiante.semestre << "</td>\n";
        archivo << "<td>" << TopEstudiantes[i].promedio << "</td>\n";
        archivo << "</tr>\n";
    }

    archivo << "</table>\n";
    archivo << "</body>\n</html>";

    archivo.close();

    cout << "\nReporte Generado Correctamente.\n";
}

//----------------------------Reporte Cursos Reprobados------------------------------
void Sistema::ReporteCursosReprobados(){
    if(cursos.empty() || notas.empty()){
        cout << "\nError: Falta Cargar Datos.\n";
        return;
    }

    struct Resultado{
        Curso curso;
        int total;
        int aprobados;
        int reprobados;
        double porcentaje;
    };

    vector<Resultado> resultados;
    for(Curso c : cursos){
        int total = 0;
        int aprobados = 0;
        int reprobados = 0;

        for(Nota n : notas){
            if(n.codigo_curso == c.codigo){
                total++;

                if(n.nota >= 61)
                    aprobados++;
                else
                    reprobados++;
            }
        }

        if(total > 0){
            double porcentaje = (reprobados * 100.0) / total;
            resultados.push_back({c, total, aprobados, reprobados, porcentaje});
        }
    }

    sort(resultados.begin(), resultados.end(),
        [](Resultado a, Resultado b){
            return a.porcentaje > b.porcentaje;
        }
    );

    ofstream archivo("Reporte_Cursos_Mayor_Reprobacion.html");
    if(!archivo.is_open()){
        cout << "Error al crear el archivo HTML\n";
        return;
    }

    archivo << "<!DOCTYPE html>\n<html>\n<head>\n";
    archivo << "<meta charset='UTF-8'>\n";
    archivo << "<title>Cursos con Mayor Reprobación</title>\n";

    archivo << "<style>\n";
    archivo << "body { font-family: Arial; background:#f4f4f4; }\n";
    archivo << "table { border-collapse: collapse; width: 95%; margin: 20px auto; background:white; }\n";
    archivo << "th, td { border:1px solid #ddd; padding:8px; text-align:center; }\n";
    archivo << "th { background:#E53935; color:white; }\n";
    archivo << "h2 { text-align:center; }\n";
    archivo << "</style>\n";

    archivo << "</head>\n<body>\n";
    archivo << "<h2>Cursos con Mayor Índice de Reprobación</h2>\n";

    archivo << "<table>\n";
    archivo << "<tr>\n";
    archivo << "<th>Código</th>\n";
    archivo << "<th>Nombre</th>\n";
    archivo << "<th>Total Estudiantes</th>\n";
    archivo << "<th>Aprobados</th>\n";
    archivo << "<th>Reprobados</th>\n";
    archivo << "<th>% Reprobación</th>\n";
    archivo << "</tr>\n";

    for(Resultado r : resultados){

        archivo << "<tr>\n";
        archivo << "<td>" << r.curso.codigo << "</td>\n";
        archivo << "<td>" << r.curso.nombre << "</td>\n";
        archivo << "<td>" << r.total << "</td>\n";
        archivo << "<td>" << r.aprobados << "</td>\n";
        archivo << "<td>" << r.reprobados << "</td>\n";
        archivo << "<td>" << r.porcentaje << "%</td>\n";
        archivo << "</tr>\n";
    }

    archivo << "</table>\n";
    archivo << "</body>\n</html>";
    archivo.close();
    cout << "\nReporte Generado Correctamente.\n";
}

//----------------------------Reporte Análisis por Carrera------------------------------
Estudiante* Sistema::BuscarEstudiante(int carnet){
    for(auto &e : estudiantes){
        if(e.carnet == carnet){
            return &e;  
        }
    }
    return nullptr; 
}

void Sistema::ReporteAcademico(){
    if(estudiantes.empty() || notas.empty() || cursos.empty()){
        cout << "\nError: Faltan Cargar Datos.\n";
        return;
    }

    map<string, vector<int>> distribucion;          
    map<string, int> totalEstudiantesCarrera;       
    map<string, int> cursosPorCarrera;              
    map<string, double> sumaNotasCarrera;           
    map<string, int> cantidadNotasCarrera;          

    for(Estudiante e : estudiantes){
        totalEstudiantesCarrera[e.carrera]++;

        if(distribucion.find(e.carrera) == distribucion.end()){
            distribucion[e.carrera] = vector<int>(11, 0);
        }
    }

    for(Curso c : cursos){
        cursosPorCarrera[c.carrera]++;
    }

    for(Nota n : notas){

        Curso* curso = BuscarCurso(n.codigo_curso);
        if(curso == nullptr) continue;

        Estudiante* est = BuscarEstudiante(n.carnet);
        if(est == nullptr) continue;

        int semestre = curso->semestre;
        if(semestre >= 1 && semestre <= 10){
            distribucion[est->carrera][semestre]++;
        }

        sumaNotasCarrera[est->carrera] += n.nota;
        cantidadNotasCarrera[est->carrera]++;
    }

    ofstream archivo("Reporte_Distribucion_Completa.html");

    if(!archivo.is_open()){
        cout << "Error al crear HTML\n";
        return;
    }

    archivo << "<!DOCTYPE html>\n<html>\n<head>\n";
    archivo << "<meta charset='UTF-8'>\n";
    archivo << "<title>Distribución Completa</title>\n";

    archivo << "<style>\n";
    archivo << "body { font-family: Arial; background:#f4f4f4; }\n";
    archivo << "table { border-collapse: collapse; width: 98%; margin:20px auto; background:white; }\n";
    archivo << "th, td { border:1px solid #ddd; padding:5px; text-align:center; font-size:12px; }\n";
    archivo << "th { background:#673AB7; color:white; }\n";
    archivo << "h2 { text-align:center; }\n";
    archivo << "</style>\n";

    archivo << "</head>\n<body>\n";
    archivo << "<h2>Análisis por Carrera</h2>\n";

    archivo << "<table>\n";
    archivo << "<tr>";
    archivo << "<th>Carrera</th>";
    archivo << "<th>Total Estudiantes</th>";
    archivo << "<th>Promedio General</th>";
    archivo << "<th>Cursos Disponibles</th>";

    for(int i = 1; i <= 10; i++){
        archivo << "<th>" << i << "</th>";
    }

    archivo << "</tr>\n";

    for(auto& par : distribucion){

        string carrera = par.first;

        double promedioGeneral = 0.0;
        if(cantidadNotasCarrera[carrera] > 0){
            promedioGeneral = sumaNotasCarrera[carrera] /
                            cantidadNotasCarrera[carrera];
        }

        archivo << "<tr>";
        archivo << "<td>" << carrera << "</td>";
        archivo << "<td>" << totalEstudiantesCarrera[carrera] << "</td>";
        archivo << "<td>" << promedioGeneral << "</td>";
        archivo << "<td>" << cursosPorCarrera[carrera] << "</td>";

        for(int i = 1; i <= 10; i++){
            archivo << "<td>" << par.second[i] << "</td>";
        }
        archivo << "</tr>\n";
    }

    archivo << "</table>\n";
    archivo << "</body>\n</html>";
    archivo.close();
    cout << "\nReporte Generado Correctamente.\n";
}