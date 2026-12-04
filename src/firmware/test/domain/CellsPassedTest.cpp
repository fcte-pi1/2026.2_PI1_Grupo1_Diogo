#include <gtest/gtest.h>

#include <vector>

#include "domain/CellsPassed.hpp"

namespace micromouse::domain {
namespace {

// 01/12: na reta contínua o robô anda várias células num passo, mas a telemetria só mandava a
// `celula` de onde o passo começou. O protocolo pede uma `celula` ao entrar em cada célula: o
// backend conta a distância por elas, e o painel mostrava metade das células e da distância.

TEST(CellsPassed, UmaCelulaNaoTemIntermediarias) {
    EXPECT_TRUE(cellsPassedBetween({3, 0}, {2, 0}).empty());
}

TEST(CellsPassed, TresCelulasAoNorteDevolvemAsDuasDoMeio) {
    const std::vector<Position> cells = cellsPassedBetween({3, 0}, {0, 0});
    ASSERT_EQ(cells.size(), 2u);
    EXPECT_EQ(cells[0], (Position{2, 0}));
    EXPECT_EQ(cells[1], (Position{1, 0}));
}

TEST(CellsPassed, DuasCelulasALesteDevolvemADoMeio) {
    const std::vector<Position> cells = cellsPassedBetween({0, 0}, {0, 2});
    ASSERT_EQ(cells.size(), 1u);
    EXPECT_EQ(cells[0], (Position{0, 1}));
}

TEST(CellsPassed, DeReTambemContaNaOrdemDoCaminho) {
    const std::vector<Position> cells = cellsPassedBetween({0, 3}, {0, 0});
    ASSERT_EQ(cells.size(), 2u);
    EXPECT_EQ(cells[0], (Position{0, 2}));
    EXPECT_EQ(cells[1], (Position{0, 1}));
}

// Fora de uma linha reta (não deveria acontecer num passo) ou no mesmo lugar: nada a inventar.
TEST(CellsPassed, SemLinhaRetaNaoInventaCelulas) {
    EXPECT_TRUE(cellsPassedBetween({2, 1}, {0, 3}).empty());
    EXPECT_TRUE(cellsPassedBetween({1, 1}, {1, 1}).empty());
}

}  // namespace
}  // namespace micromouse::domain
