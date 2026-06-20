#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QTextEdit>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>

#include <vector>

#include "HospitalData.h"
#include "Token.h"
#include "ErrorManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    QString rutaArchivoActual;

    QTextEdit* editorCodigo;
    QTableWidget* tablaTokens;
    QTableWidget* tablaErrores;
    QTextEdit* areaResumen;

    QPushButton* btnCargar;
    QPushButton* btnAnalizar;
    QPushButton* btnAbrirTokens;
    QPushButton* btnAbrirErrores;
    QPushButton* btnAbrirPacientes;
    QPushButton* btnAbrirMedicos;
    QPushButton* btnAbrirAgenda;
    QPushButton* btnAbrirEstadistico;
    QPushButton* btnAbrirDot;

    // Resultados actuales del análisis
    std::vector<Token> tokensActuales;
    std::vector<LexicalError> erroresActuales;
    HospitalData hospitalActual;

    void configurarUI();
    void limpiarTablas();
    void mostrarTokens();
    void mostrarErrores();
    void mostrarResumenHospital(const HospitalData& hospital);

private slots:
    void cargarArchivo();
    void analizarArchivo();
    void abrirReporteTokens();
    void abrirReporteErrores();
    void abrirReportePacientes();
    void abrirReporteMedicos();
    void abrirReporteAgenda();
    void abrirReporteEstadistico();
    void abrirDot();

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();
};

#endif