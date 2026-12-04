#pragma once

#include <cstdlib>
#include <vector>

#include "domain/Maze.hpp"

namespace micromouse::domain {

// Células atravessadas num passo, sem a de partida e sem a de chegada, na ordem do caminho (01/12).
// Na reta contínua (20/11) um passo anda várias células, mas a telemetria só mandava a `celula` de
// onde o passo começou. O protocolo pede uma `celula` ao entrar em cada célula: é por elas que o
// backend conta a distância e o painel marca as visitadas. As paredes das células do meio já estão
// no mapa (o Navigator as lê ao passar). Só vale para um passo em linha reta; fora disso, nada.
[[nodiscard]] inline std::vector<Position> cellsPassedBetween(Position from, Position to) {
    std::vector<Position> cells;
    const int rows = to.row - from.row;
    const int columns = to.column - from.column;
    if ((rows != 0) == (columns != 0)) {
        return cells;  // mesmo lugar, ou fora de uma linha reta
    }
    const int steps = std::abs(rows) + std::abs(columns);
    const int rowStep = rows == 0 ? 0 : rows / std::abs(rows);
    const int columnStep = columns == 0 ? 0 : columns / std::abs(columns);
    for (int i = 1; i < steps; ++i) {
        cells.push_back({from.row + rowStep * i, from.column + columnStep * i});
    }
    return cells;
}

}  // namespace micromouse::domain
