#ifndef TASK_MODEL_H
#define TASK_MODEL_H

#include <string>
#include <vector>

// Representa una tarjeta o tarea dentro de una columna Kanban.
struct TaskItem {
    std::string name;         // Nombre de la tarea
    std::string priority;     // ALTA, MEDIA o BAJA
    std::string responsible;  // Persona responsable
    std::string dueDate;      // Fecha límite en formato AAAA-MM-DD
};

// Representa una columna del tablero Kanban.
struct BoardColumn {
    std::string name;              // Nombre de la columna
    std::vector<TaskItem> tasks;   // Tareas contenidas en la columna
};

// Representa el tablero completo definido por TABLERO.
struct Board {
    std::string name;                    // Nombre del tablero
    std::vector<BoardColumn> columns;    // Columnas del tablero

    int totalTasks() const {
        int total = 0;
        for (const auto& column : columns) {
            total += static_cast<int>(column.tasks.size());
        }
        return total;
    }
};

#endif