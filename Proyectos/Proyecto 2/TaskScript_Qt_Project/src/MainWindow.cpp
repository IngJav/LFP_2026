#include "MainWindow.h"

#include "LexicalAnalyzer.h"
#include "SyntaxAnalyzer.h"
#include "ReportGenerator.h"

#include <QCoreApplication>
#include <QDesktopServices>
#include <QFile>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QProcess>
#include <QSplitter>
#include <QStringList>
#include <QTabWidget>
#include <QTextStream>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setupUi();
}

void MainWindow::setupUi() {
    setWindowTitle("Proyecto 2 - TaskScript Analyzer");
    resize(1200, 760);

    QWidget* central = new QWidget(this);
    QVBoxLayout* rootLayout = new QVBoxLayout(central);

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    loadButton = new QPushButton("Cargar .task", this);
    analyzeButton = new QPushButton("Analizar", this);
    reportsButton = new QPushButton("Abrir reportes", this);

    buttonLayout->addWidget(loadButton);
    buttonLayout->addWidget(analyzeButton);
    buttonLayout->addWidget(reportsButton);
    buttonLayout->addStretch();

    sourceEditor = new QTextEdit(this);
    sourceEditor->setPlaceholderText("Escribe o carga aquí el código TaskScript...");
    sourceEditor->setFontFamily("Consolas");

    tokenTable = new QTableWidget(this);
    tokenTable->setColumnCount(5);
    tokenTable->setHorizontalHeaderLabels({"No.", "Lexema", "Tipo", "Línea", "Columna"});
    tokenTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    errorTable = new QTableWidget(this);
    errorTable->setColumnCount(7);
    errorTable->setHorizontalHeaderLabels({"No.", "Lexema", "Tipo", "Descripción", "Línea", "Columna", "Gravedad"});
    errorTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QTabWidget* tabs = new QTabWidget(this);
    tabs->addTab(tokenTable, "Tokens");
    tabs->addTab(errorTable, "Errores");

    QSplitter* splitter = new QSplitter(Qt::Vertical, this);
    splitter->addWidget(sourceEditor);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);

    statusLabel = new QLabel("Listo.", this);

    rootLayout->addLayout(buttonLayout);
    rootLayout->addWidget(splitter);
    rootLayout->addWidget(statusLabel);

    setCentralWidget(central);

    connect(loadButton, &QPushButton::clicked, this, [this]() { loadFile(); });
    connect(analyzeButton, &QPushButton::clicked, this, [this]() { analyzeSource(); });
    connect(reportsButton, &QPushButton::clicked, this, [this]() { openReportsFolder(); });
    connect(exportCsvButton, )

    reportsDirectory = QCoreApplication::applicationDirPath() + "/reportes";
}

void MainWindow::loadFile() {
    QString path = QFileDialog::getOpenFileName(
        this,
        "Seleccionar archivo TaskScript",
        QString(),
        "Archivos TaskScript (*.task);;Todos los archivos (*.*)"
        );

    if (path.isEmpty()) {
        return;
    }

    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "No se pudo abrir el archivo.");
        return;
    }

    QTextStream in(&file);
    sourceEditor->setPlainText(in.readAll());

    currentFilePath = path;
    statusLabel->setText("Archivo cargado: " + path);
}

void MainWindow::analyzeSource() {
    std::string source = sourceEditor->toPlainText().toStdString();

    ErrorManager errorManager;

    // 1. Análisis léxico
    LexicalAnalyzer lexer(source, errorManager);
    std::vector<Token> tokens = lexer.analyzeAll();

    // 2. Análisis sintáctico
    SyntaxAnalyzer parser(tokens, errorManager);
    ParseResult result = parser.parse();

    // 3. Mostrar tokens y errores en la interfaz
    fillTokenTable(tokens);
    fillErrorTable(errorManager.getErrors());

    // 4. Generar reportes
    ReportGenerator generator(reportsDirectory.toStdString());

    // IMPORTANTE:
    // Ahora se generan SIEMPRE los reportes.
    // Si hay errores, los reportes se generan con la información parcial recuperada.
    generator.generateAll(
        result.board,
        tokens,
        errorManager.getErrors(),
        parser.graphvizDot()
        );

    // 5. Intentar generar imagen Graphviz
    bool imageGenerated = generateGraphvizImage();

    QString graphvizMessage;

    if (imageGenerated) {
        graphvizMessage = " También se generó arbol.png.";
    } else {
        graphvizMessage = " Se generó arbol.dot, pero no se pudo generar arbol.png. Verifica que Graphviz esté agregado al PATH.";
    }

    // 6. Mensaje según resultado
    if (!errorManager.hasErrors()) {
        statusLabel->setText(
            "Análisis correcto. Reportes generados en: " + reportsDirectory + "." + graphvizMessage
            );

        QMessageBox::information(
            this,
            "Análisis correcto",
            "No se encontraron errores. Se generaron los reportes HTML, arbol.dot y el reporte de tokens." + graphvizMessage
            );
    } else {
        statusLabel->setText(
            "Análisis finalizado con errores. Se generaron reportes parciales y diagnóstico en: " + reportsDirectory + "." + graphvizMessage
            );

        QMessageBox::warning(
            this,
            "Errores encontrados",
            "El archivo contiene errores. Se generaron los reportes con la información recuperada y el reporte 04_tokens_errores.html."
            );
    }
}

void MainWindow::openReportsFolder() {
    QDesktopServices::openUrl(QUrl::fromLocalFile(reportsDirectory));
}

bool MainWindow::generateGraphvizImage() {
    QString dotPath = reportsDirectory + "/arbol.dot";
    QString pngPath = reportsDirectory + "/arbol.png";

    QStringList arguments;
    arguments << "-Tpng" << dotPath << "-o" << pngPath;

    int exitCode = QProcess::execute("dot", arguments);

    return exitCode == 0;
}

void MainWindow::fillTokenTable(const std::vector<Token>& tokens) {
    tokenTable->setRowCount(static_cast<int>(tokens.size()));

    for (int i = 0; i < static_cast<int>(tokens.size()); ++i) {
        const Token& token = tokens[i];

        tokenTable->setItem(i, 0, new QTableWidgetItem(QString::number(token.number)));
        tokenTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(token.lexeme)));
        tokenTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(tokenTypeToString(token.type))));
        tokenTable->setItem(i, 3, new QTableWidgetItem(QString::number(token.line)));
        tokenTable->setItem(i, 4, new QTableWidgetItem(QString::number(token.column)));
    }
}

void MainWindow::fillErrorTable(const std::vector<AnalysisError>& errors) {
    errorTable->setRowCount(static_cast<int>(errors.size()));

    for (int i = 0; i < static_cast<int>(errors.size()); ++i) {
        const AnalysisError& error = errors[i];

        errorTable->setItem(i, 0, new QTableWidgetItem(QString::number(error.number)));
        errorTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(error.lexeme)));
        errorTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(error.type)));
        errorTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(error.description)));
        errorTable->setItem(i, 4, new QTableWidgetItem(QString::number(error.line)));
        errorTable->setItem(i, 5, new QTableWidgetItem(QString::number(error.column)));
        errorTable->setItem(i, 6, new QTableWidgetItem(QString::fromStdString(error.severity)));
    }
}