#pragma once

namespace micromouse::domain {

// O que uma consulta ao ToF frontal disse para a parada pela frente.
enum class FrontReading {
    Close,          // abaixo do limiar da parada, ou "muito perto" (< 40 mm): parede encostada
    Far,            // medida válida acima do limiar, ou sem alvo: nada encostado
    NoInformation,  // sem medida nova, medida incerta ou sensor em falha
};

// Parada pela parede da frente na reta (30/11). Antes ela só olhava os últimos 90 mm do trecho
// planejado: quando o plano passava da parede real (o robô sai do arco mais à frente do que o
// Navigator supõe), a frente encostava antes de a janela abrir e o robô empurrava a parede com as
// rodas patinando (1ª e 2ª corridas na protoboard). Agora vale na reta inteira. Na última célula do
// trecho uma leitura perto basta, como antes; fora dela são precisas duas seguidas, porque o VL53L1X
// às vezes devolve 0 ou 22-23 mm de lixo e uma parada falsa no meio do corredor deixa o robô fora
// do centro da célula.
class FrontStopGuard {
public:
    static constexpr int kCloseReadingsOutsideLastCell = 2;

    // Devolve true se a reta deve parar agora.
    [[nodiscard]] bool update(FrontReading reading, bool inLastCell) noexcept {
        switch (reading) {
            case FrontReading::Far:
                closeStreak_ = 0;
                return false;
            case FrontReading::NoInformation:
                return false;
            case FrontReading::Close:
                ++closeStreak_;
                return inLastCell || closeStreak_ >= kCloseReadingsOutsideLastCell;
        }
        return false;
    }

private:
    int closeStreak_{0};
};

}  // namespace micromouse::domain
