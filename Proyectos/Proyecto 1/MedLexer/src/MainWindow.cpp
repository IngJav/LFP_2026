#include "MainWindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QHeaderView>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>
#include <QAbstractItemView>

#include "LexicalAnalyzer.h"
#include "ErrorManager.h"
#include "ReporteGenerado.h"
#include "ParserBasico.h"
#include "HospitalData.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      editorCodigo(nullptr),
      tablaTokens(nullptr),
      tablaErrores(nullptr),
      areaResumen(nullptr),
      btnCargar(nullptr),
      btnAnalizar(nullptr),
      btnAbrirTokens(nullptr),
      btnAbrirErrores(nullptr),
      btnAbrirPacientes(nullptr),
      btnAbrirMedicos(nullptr),
      btnAbrirAgenda(nullptr),
      btnAbrirEstadistico(nullptr),
      btnAbrirDot(nullptr) {

    configurarUI();

    connect(btnCargar, &QPushButton::clicked, this, &MainWindow::cargarArchivo);
    connect(btnAnalizar, &QPushButton::clicked, this, &MainWindow::analizarArchivo);

    connect(btnAbrirTokens, &QPushButton::clicked, this, &MainWindow::abrirReporteTokens);
    connect(btnAbrirErrores, &QPushButton::clicked, this, &MainWindow::abrirReporteErrores);
    connect(btnAbrirPacientes, &QPushButton::clicked, this, &MainWindow::abrirReportePacientes);
    connect(btnAbrirMedicos, &QPushButton::clicked, this, &MainWindow::abrirReporteMedicos);
    connect(btnAbrirAgenda, &QPushButton::clicked, this, &MainWindow::abrirReporteAgenda);
    connect(btnAbrirEstadistico, &QPushButton::clicked, this, &MainWindow::abrirReporteEstadistico);
    connect(btnAbrirDot, &QPushButton::clicked, this, &MainWindow::abrirDot);

    setWindowTitle("Proyecto 1 - Analizador MedLang");
    resize(1300, 800);
}

MainWindow::~MainWindow() {
}

void MainWindow::configurarUI() {
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    editorCodigo = new QTextEdit(this);
    editorCodigo->setPlaceholderText("Cargue un archivo .med o escriba aquí el contenido...");
    editorCodigo->setAcceptRichText(false);

    tablaTokens = new QTableWidget(this);
    tablaTokens->setColumnCount(5);
    tablaTokens->setHorizontalHeaderLabels({"#", "Lexema", "Tipo", "Línea", "Columna"});
    tablaTokens->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablaTokens->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tablaTokens->setSelectionBehavior(QAbstractItemView::SelectRows);

    tablaErrores = new QTableWidget(this);
    tablaErrores->setColumnCount(7);
    tablaErrores->setHorizontalHeaderLabels({"#", "Lexema", "Tipo", "Descripción", "Línea", "Columna", "Gravedad"});
    tablaErrores->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablaErrores->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tablaErrores->setSelectionBehavior(QAbstractItemView::SelectRows);

    areaResumen = new QTextEdit(this);
    areaResumen->setReadOnly(true);
    areaResumen->setPlaceholderText("Aquí aparecerá el resumen de HospitalData...");

    btnCargar = new QPushButton("Cargar archivo .med", this);
    btnAnalizar = new QPushButton("Analizar", this);

    btnAbrirTokens = new QPushButton("Reporte Tokens", this);
    btnAbrirErrores = new QPushButton("Reporte Errores", this);
    btnAbrirPacientes = new QPushButton("Reporte Pacientes", this);
    btnAbrirMedicos = new QPushButton("Reporte Médicos", this);
    btnAbrirAgenda = new QPushButton("Reporte Agenda", this);
    btnAbrirEstadistico = new QPushButton("Reporte Estadístico", this);
    btnAbrirDot = new QPushButton("Abrir hospital.dot", this);

    QLabel* lblCodigo = new QLabel("Código fuente MedLang", this);
    QLabel* lblTokens = new QLabel("Tokens", this);
    QLabel* lblErrores = new QLabel("Errores", this);
    QLabel* lblResumen = new QLabel("Resumen HospitalData", this);

    QHBoxLayout* layoutBotonesPrincipales = new QHBoxLayout();
    layoutBotonesPrincipales->addWidget(btnCargar);
    layoutBotonesPrincipales->addWidget(btnAnalizar);
    layoutBotonesPrincipales->addStretch();

    QHBoxLayout* layoutBotonesReportes = new QHBoxLayout();
    layoutBotonesReportes->addWidget(btnAbrirTokens);
    layoutBotonesReportes->addWidget(btnAbrirErrores);
    layoutBotonesReportes->addWidget(btnAbrirPacientes);
    layoutBotonesReportes->addWidget(btnAbrirMedicos);
    layoutBotonesReportes->addWidget(btnAbrirAgenda);
    layoutBotonesReportes->addWidget(btnAbrirEstadistico);
    layoutBotonesReportes->addWidget(btnAbrirDot);

    QVBoxLayout* layoutIzquierdo = new QVBoxLayout();
    layoutIzquierdo->addWidget(lblCodigo);
    layoutIzquierdo->addWidget(editorCodigo);

    QVBoxLayout* layoutDerecho = new QVBoxLayout();
    layoutDerecho->addWidget(lblTokens);
    layoutDerecho->addWidget(tablaTokens, 3);
    layoutDerecho->addWidget(lblErrores);
    layoutDerecho->addWidget(tablaErrores, 3);
    layoutDerecho->addWidget(lblResumen);
    layoutDerecho->addWidget(areaResumen, 2);

    QWidget* panelIzquierdo = new QWidget(this);
    panelIzquierdo->setLayout(layoutIzquierdo);

    QWidget* panelDerecho = new QWidget(this);
    panelDerecho->setLayout(layoutDerecho);

    QSplitter* splitter = new QSplitter(Qt::Horizontal, this);
    splitter->addWidget(panelIzquierdo);
    splitter->addWidget(panelDerecho);
    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 3);

    QVBoxLayout* layoutPrincipal = new QVBoxLayout();
    layoutPrincipal->addLayout(layoutBotonesPrincipales);
    layoutPrincipal->addLayout(layoutBotonesReportes);
    layoutPrincipal->addWidget(splitter);

    central->setLayout(layoutPrincipal);
}

void MainWindow::limpiarTablas() {
    tablaTokens->setRowCount(0);
    tablaErrores->setRowCount(0);
    areaResumen->clear();

    tokensActuales.clear();
    erroresActuales.clear();
    hospitalActual.limpiar();
}

void MainWindow::cargarArchivo() {
    QString ruta = QFileDialog::getOpenFileName(
        this,
        "Seleccionar archivo .med",
        "",
        "Archivos MedLang (*.med);;Todos los archivos (*)"
    );

    if (ruta.isEmpty()) {
        return;
    }

    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "No se pudo abrir el archivo seleccionado.");
        return;
    }

    QTextStream in(&archivo);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    in.setEncoding(QStringConverter::Utf8);
#endif
    QString contenido = in.readAll();
    archivo.close();

    editorCodigo->setPlainText(contenido);
    rutaArchivoActual = ruta;
}

void MainWindow::analizarArchivo() {
    QString contenidoQt = editorCodigo->toPlainText();

    if (contenidoQt.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Advertencia", "No hay contenido para analizar.");
        return;
    }

    limpiarTablas();

    std::string contenido = contenidoQt.toStdString();

    ErrorManager errorManager;
    LexicalAnalyzer lexer(contenido, &errorManager);

    while (true) {
        Token t = lexer.nextToken();
        if (t.tipo == TokenType::FIN_ARCHIVO) {
            break;
        }
    }

    tokensActuales = lexer.obtenerTokens();

    ParserBasico parser(tokensActuales, &errorManager);
    hospitalActual = parser.parsear();

    erroresActuales = errorManager.obtenerErrores();

    ReportGenerator reportes;
    reportes.generarReporteTokens(tokensActuales);
    reportes.generarReporteErrores(erroresActuales);
    reportes.generarReportePacientes(hospitalActual);
    reportes.generarReporteMedicos(hospitalActual);
    reportes.generarReporteAgenda(hospitalActual);
    reportes.generarReporteEstadistico(hospitalActual);
    reportes.generarDotHospital(hospitalActual);

    mostrarTokens();
    mostrarErrores();
    mostrarResumenHospital(hospitalActual);

    QMessageBox::information(
        this,
        "Análisis completado",
        "El análisis terminó correctamente.\n\n"
        "Se actualizaron tokens, errores, resumen y reportes."
    );
}

void MainWindow::mostrarTokens() {
    tablaTokens->setRowCount(0);

    for (size_t i = 0; i < tokensActuales.size(); i++) {
        const Token& t = tokensActuales[i];

        int fila = tablaTokens->rowCount();
        tablaTokens->insertRow(fila);

        tablaTokens->setItem(fila, 0, new QTableWidgetItem(QString::number(static_cast<int>(i + 1))));
        tablaTokens->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(t.lexema)));
        tablaTokens->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(tokenTypeToString(t.tipo))));
        tablaTokens->setItem(fila, 3, new QTableWidgetItem(QString::number(t.linea)));
        tablaTokens->setItem(fila, 4, new QTableWidgetItem(QString::number(t.columna)));
    }
}

void MainWindow::mostrarErrores() {
    tablaErrores->setRowCount(0);

    for (size_t i = 0; i < erroresActuales.size(); i++) {
        const LexicalError& e = erroresActuales[i];

        int fila = tablaErrores->rowCount();
        tablaErrores->insertRow(fila);

        tablaErrores->setItem(fila, 0, new QTableWidgetItem(QString::number(e.numero)));
        tablaErrores->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(e.lexema)));
        tablaErrores->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(e.tipo)));
        tablaErrores->setItem(fila, 3, new QTableWidgetItem(QString::fromStdString(e.descripcion)));
        tablaErrores->setItem(fila, 4, new QTableWidgetItem(QString::number(e.linea)));
        tablaErrores->setItem(fila, 5, new QTableWidgetItem(QString::number(e.columna)));
        tablaErrores->setItem(fila, 6, new QTableWidgetItem(QString::fromStdString(e.gravedad)));
    }
}

void MainWindow::mostrarResumenHospital(const HospitalData& hospital) {
    QString resumen;

    resumen += "===== RESUMEN DEL HOSPITAL =====\n";
    resumen += "Nombre del hospital: " + QString::fromStdString(hospital.getNombreHospital()) + "\n";
    resumen += "Pacientes: " + QString::number(static_cast<int>(hospital.getPacientes().size())) + "\n";
    resumen += "Medicos: " + QString::number(static_cast<int>(hospital.getMedicos().size())) + "\n";
    resumen += "Citas: " + QString::number(static_cast<int>(hospital.getCitas().size())) + "\n";
    resumen += "Diagnosticos: " + QString::number(static_cast<int>(hospital.getDiagnosticos().size())) + "\n\n";

    resumen += "PACIENTES:\n";
    for (const auto& p : hospital.getPacientes()) {
        resumen += " - " + QString::fromStdString(p.toString()) + "\n";
    }

    resumen += "\nMEDICOS:\n";
    for (const auto& m : hospital.getMedicos()) {
        resumen += " - " + QString::fromStdString(m.toString()) + "\n";
    }

    resumen += "\nCITAS:\n";
    for (const auto& c : hospital.getCitas()) {
        resumen += " - " + QString::fromStdString(c.toString()) + "\n";
    }

    resumen += "\nDIAGNOSTICOS:\n";
    for (const auto& d : hospital.getDiagnosticos()) {
        resumen += " - " + QString::fromStdString(d.toString()) + "\n";
    }

    areaResumen->setPlainText(resumen);
}

void MainWindow::abrirReporteTokens() {
    QFileInfo info("reporte_tokens.html");
    if (!info.exists()) {
        QMessageBox::warning(this, "Archivo no encontrado", "Primero ejecuta un análisis.");
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
}

void MainWindow::abrirReporteErrores() {
    QFileInfo info("reporte_errores.html");
    if (!info.exists()) {
        QMessageBox::warning(this, "Archivo no encontrado", "Primero ejecuta un análisis.");
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
}

void MainWindow::abrirReportePacientes() {
    QFileInfo info("reporte_pacientes.html");
    if (!info.exists()) {
        QMessageBox::warning(this, "Archivo no encontrado", "Primero ejecuta un análisis.");
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
}

void MainWindow::abrirReporteMedicos() {
    QFileInfo info("reporte_medicos.html");
    if (!info.exists()) {
        QMessageBox::warning(this, "Archivo no encontrado", "Primero ejecuta un análisis.");
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
}

void MainWindow::abrirReporteAgenda() {
    QFileInfo info("reporte_agenda.html");
    if (!info.exists()) {
        QMessageBox::warning(this, "Archivo no encontrado", "Primero ejecuta un análisis.");
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
}

void MainWindow::abrirReporteEstadistico() {
    QFileInfo info("reporte_estadistico.html");
    if (!info.exists()) {
        QMessageBox::warning(this, "Archivo no encontrado", "Primero ejecuta un análisis.");
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
}

void MainWindow::abrirDot() {
    QFileInfo info("hospital.dot");
    if (!info.exists()) {
        QMessageBox::warning(this, "Archivo no encontrado", "Primero ejecuta un análisis.");
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
}