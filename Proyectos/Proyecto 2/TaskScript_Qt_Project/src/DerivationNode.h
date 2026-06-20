#ifndef DERIVATION_NODE_H
#define DERIVATION_NODE_H

#include <memory>
#include <string>
#include <vector>

struct DerivationNode {
    int id;                                      // Identificador único para Graphviz
    std::string label;                          // Texto mostrado en el nodo
    bool terminal;                              // true = token terminal, false = producción
    std::vector<std::shared_ptr<DerivationNode>> children; // Hijos del nodo

    DerivationNode(int id, const std::string& label, bool terminal)
        : id(id), label(label), terminal(terminal) {}
};

#endif
