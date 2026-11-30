#include <gtest/gtest.h>

#include "domain/FrontStopGuard.hpp"

namespace micromouse::domain {
namespace {

// 30/11, 1ª e 2ª corridas na protoboard: a parada pela frente só olhava os últimos 90 mm do trecho
// planejado, e o robô bateu de frente antes de a janela abrir. Agora ela vale na reta inteira; fora
// da última célula, uma leitura perto isolada (o VL53L1X às vezes devolve 0 ou 22-23 mm de lixo)
// não para o robô sozinha.

TEST(FrontStopGuard, NaUltimaCelulaUmaLeituraPertoJaPara) {
    FrontStopGuard guard;
    EXPECT_TRUE(guard.update(FrontReading::Close, true));
}

TEST(FrontStopGuard, ForaDaUltimaCelulaUmaLeituraPertoIsoladaNaoPara) {
    FrontStopGuard guard;
    EXPECT_FALSE(guard.update(FrontReading::Close, false));
    EXPECT_FALSE(guard.update(FrontReading::Far, false));
    EXPECT_FALSE(guard.update(FrontReading::Close, false));
}

TEST(FrontStopGuard, ForaDaUltimaCelulaDuasLeiturasPertoSeguidasParam) {
    FrontStopGuard guard;
    EXPECT_FALSE(guard.update(FrontReading::Close, false));
    EXPECT_TRUE(guard.update(FrontReading::Close, false));
}

// Sem medida nova, sem alvo confiável ou com o sensor em falha, não há o que confirmar nem desmentir:
// a contagem fica como está (uma falha no meio não apaga a primeira leitura perto).
TEST(FrontStopGuard, LeituraSemInformacaoNaoZeraNemConta) {
    FrontStopGuard guard;
    EXPECT_FALSE(guard.update(FrontReading::Close, false));
    EXPECT_FALSE(guard.update(FrontReading::NoInformation, false));
    EXPECT_TRUE(guard.update(FrontReading::Close, false));
}

TEST(FrontStopGuard, UmaLeituraPertoForaDaUltimaCelulaContaQuandoEntraNela) {
    FrontStopGuard guard;
    EXPECT_FALSE(guard.update(FrontReading::Close, false));
    EXPECT_TRUE(guard.update(FrontReading::Close, true));
}

}  // namespace
}  // namespace micromouse::domain
