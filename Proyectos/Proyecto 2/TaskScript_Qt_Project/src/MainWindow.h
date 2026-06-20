#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include "Token.h"
#include "ErrorManager.h"

#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QTableWidget>
#include <QTextEdit>

#include <vector>

class MainWindow : public QMainWindow {
private:
    QTextEdit* sourceEditor;
    QTableWidget* tokenTable;
    QTableWidget* errorTable;
    QLabel* statusLabel;
    QPushButton* loadButton;
    QPushButton* analyzeButton;
    QPushButton* reportsButton;
    QPushButton* exportCsvButton;

    QString currentFilePath;
    QString reportsDirectory;
    std::vector<Token> lastTokens;

    void setupUi();
    void loadFile();
    void analyzeSource();
    void openReportsFolder();
    void exportTokenCsv();

    // Genera arbol.png usando Graphviz.
    bool generateGraphvizImage();

    void fillTokenTable(const std::vector<Token>& tokens);
    void fillErrorTable(const std::vector<AnalysisError>& errors);

public:
    explicit MainWindow(QWidget* parent = nullptr);
};

#endif