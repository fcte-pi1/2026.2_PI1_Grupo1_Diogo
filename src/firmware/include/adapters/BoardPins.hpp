#pragma once

#include "driver/gpio.h"
#include "sdkconfig.h"

namespace micromouse::adapters::pins {

#if CONFIG_IDF_TARGET_ESP32

// Mapa de BANCADA para o ESP32 clássico (DevKit ESP-WROOM-32), só para testar a
// telemetria enquanto a placa oficial não chega. Não corresponde ao esquemático.
// Evita os GPIO 6-11 (flash SPI) e os 34-39 (só entrada, sem pull-up interno).

// Barramento I²C (pinos padrão do ESP32)
constexpr gpio_num_t kI2cSda = GPIO_NUM_21;
constexpr gpio_num_t kI2cScl = GPIO_NUM_22;

// XSHUT dos VL53L1X
constexpr gpio_num_t kTofFrontXshut = GPIO_NUM_25;
constexpr gpio_num_t kTofLeftXshut = GPIO_NUM_26;
constexpr gpio_num_t kTofRightXshut = GPIO_NUM_27;

// DRV8833 (motor 1 = roda direita, motor 2 = roda esquerda)
constexpr gpio_num_t kMotorLeftIn1 = GPIO_NUM_32;
constexpr gpio_num_t kMotorLeftIn2 = GPIO_NUM_33;
constexpr gpio_num_t kMotorRightIn1 = GPIO_NUM_13;
constexpr gpio_num_t kMotorRightIn2 = GPIO_NUM_14;

// Encoders em quadratura
constexpr gpio_num_t kEncLeftA = GPIO_NUM_16;
constexpr gpio_num_t kEncLeftB = GPIO_NUM_17;
constexpr gpio_num_t kEncRightA = GPIO_NUM_18;
constexpr gpio_num_t kEncRightB = GPIO_NUM_19;

// Interface local
constexpr gpio_num_t kLedReady = GPIO_NUM_2;   // LED azul da DevKit
constexpr gpio_num_t kLedError = GPIO_NUM_4;
constexpr gpio_num_t kBuzzer = GPIO_NUM_12;    // strapping: não ligar carga com pull-up
constexpr bool kBuzzerActiveHigh = true;       // BC547 NPN: nível alto liga (#392)
constexpr gpio_num_t kButton = GPIO_NUM_0;     // botão BOOT da DevKit (pull-up na placa)

// DIP switch (todas abertas = pull-up interno em nível alto)
constexpr gpio_num_t kDip1 = GPIO_NUM_5;
constexpr gpio_num_t kDip2 = GPIO_NUM_15;
constexpr gpio_num_t kDip3 = GPIO_NUM_23;

// Interrupção da MPU-6050 (não usada; o firmware faz polling)
constexpr gpio_num_t kImuInt = GPIO_NUM_39;

#elif CONFIG_RATO_PROTOBOARD

// Mapa da montagem em PROTOBOARD (25/11, ESP32-S3-N16R8). Na protoboard, a barra J1 (3V3, 3V3, RST,
// 4, 5...) fica com um furo livre por pino; a barra J3 (GND, TX, RX, 1, 2...) fica sem furo livre e só
// é alcançada por jumpers retos postos ANTES da ESP, por baixo dela, até as fileiras livres acima dela
// (lado do USB; o lado da antena fica livre de fios). Só as vias 1 e 2 do DIP vão para a J3 (GPIO 21 e
// 47, os mais perto dessas fileiras). Nenhum pino de strapping (0, 3, 45, 46) leva fio, fora o botão
// BOOT da própria placa. Proibidos: 35-37 (PSRAM octal), 19-20 (USB), 43-44 (log), 48 (LED RGB).
// Sem LEDs. Guia de montagem: docs da equipe (pinagem da protoboard, 25/11).

// Barramento I²C (compartilhado: ToF + MPU-6050 + INA219)
constexpr gpio_num_t kI2cSda = GPIO_NUM_8;
constexpr gpio_num_t kI2cScl = GPIO_NUM_9;

// XSHUT dos ToF (1 GPIO por sensor, para reendereçamento sequencial)
constexpr gpio_num_t kTofFrontXshut = GPIO_NUM_10;
constexpr gpio_num_t kTofLeftXshut = GPIO_NUM_11;
constexpr gpio_num_t kTofRightXshut = GPIO_NUM_18;

// DRV8833 (o STBY/SLP fica fixo no 3V3). Motor esquerdo com IN1/IN2 em 5/4, e não 4/5: no carrinho de
// 30/11 o comando de frente girava a roda esquerda para trás (fios do motor invertidos na montagem).
constexpr gpio_num_t kMotorLeftIn1 = GPIO_NUM_5;
constexpr gpio_num_t kMotorLeftIn2 = GPIO_NUM_4;
constexpr gpio_num_t kMotorRightIn1 = GPIO_NUM_6;
constexpr gpio_num_t kMotorRightIn2 = GPIO_NUM_7;

// Encoders em quadratura. O direito fica em 15/16, e não em 3/46: são pinos de strapping, e um
// encoder segurando o 46 em nível alto pode impedir a gravação. O direito tem A/B em 16/15, e não 15/16:
// em 30/11 a roda direita girava para a frente e o encoder contava negativo (fios A e B invertidos).
constexpr gpio_num_t kEncLeftA = GPIO_NUM_13;
constexpr gpio_num_t kEncLeftB = GPIO_NUM_14;
constexpr gpio_num_t kEncRightA = GPIO_NUM_16;
constexpr gpio_num_t kEncRightB = GPIO_NUM_15;

// Interface local
constexpr gpio_num_t kLedReady = GPIO_NUM_NC;  // sem LED
constexpr gpio_num_t kLedError = GPIO_NUM_NC;  // sem LED
constexpr gpio_num_t kBuzzer = GPIO_NUM_12;
constexpr bool kBuzzerActiveHigh = true;       // BC547 NPN, como no robô: nível alto liga
constexpr gpio_num_t kButton = GPIO_NUM_0;     // botão BOOT da DevKit (não segurar ao ligar)

// DIP switch de 3 vias: vias 1 e 2 = tipo de labirinto; via 3 = canto de partida. As vias 1 e 2 estão
// na barra J3, por jumper sob a ESP; o 3 e o 46 (strapping) ficam sem fio.
constexpr gpio_num_t kDip1 = GPIO_NUM_21;
constexpr gpio_num_t kDip2 = GPIO_NUM_47;
constexpr gpio_num_t kDip3 = GPIO_NUM_17;

// Interrupção da MPU-6050: não ligada
constexpr gpio_num_t kImuInt = GPIO_NUM_NC;

#else

// Mapa de pinos do "Rato Borrachudo" (ESP32-S3-N16R8). Ponto único de verdade.

// Barramento I²C (compartilhado: ToF + MPU-6050 + INA219)
constexpr gpio_num_t kI2cSda = GPIO_NUM_2;  // SDA (pino 40)
constexpr gpio_num_t kI2cScl = GPIO_NUM_1;  // SCL (pino 41)

// XSHUT dos VL53L1X (1 GPIO por sensor, para reendereçamento sequencial)
constexpr gpio_num_t kTofFrontXshut = GPIO_NUM_18;  // X_FRENTE (pino 11)
constexpr gpio_num_t kTofLeftXshut = GPIO_NUM_17;   // X_ESQ    (pino 10)
constexpr gpio_num_t kTofRightXshut = GPIO_NUM_3;   // X_DIR    (pino 13, strapping JTAG)

#if CONFIG_RATO_FIOS_MOTORES_TROCADOS
// ROBÔ MONTADO NA BANCADA: os fios dos MOTORES foram soldados trocados em relação ao esquemático
// 4.3, e a equipe decidiu não ressoldar. A roda ESQUERDA está nos pinos do motor 1 (16/15) e a
// DIREITA nos do motor 2 (6/5). Os ENCODERS não foram trocados: seguem o esquemático (ENC2 41/40 =
// esquerdo, ENC1 38/39 = direito), medido em 07/11 girando uma roda por vez. O #436 tinha trocado
// os encoders junto com os motores, e o controle de reta corrigia ao contrário. O firmware de teste
// do hardware tem o mesmo erro (no `roda_esq`, quem conta é o "Enc Dir"). O IN1/IN2 da roda
// direita fica trocado para "positivo = para a frente" sem inverter no código. Desligue a opção na
// PCB.
constexpr gpio_num_t kMotorLeftIn1 = GPIO_NUM_16;  // M1_IN1 (pino 9)
constexpr gpio_num_t kMotorLeftIn2 = GPIO_NUM_15;  // M1_IN2 (pino 8)
constexpr gpio_num_t kMotorRightIn1 = GPIO_NUM_5;  // M2_IN2 (pino 5)
constexpr gpio_num_t kMotorRightIn2 = GPIO_NUM_6;  // M2_IN1 (pino 6)

// A e B do direito trocados para ele contar positivo para a frente (07/11: 0 -> 462 à mão).
constexpr gpio_num_t kEncLeftA = GPIO_NUM_41;   // ENC2_A (pino 38)
constexpr gpio_num_t kEncLeftB = GPIO_NUM_40;   // ENC2_B (pino 37)
constexpr gpio_num_t kEncRightA = GPIO_NUM_39;  // ENC1_B (pino 36)
constexpr gpio_num_t kEncRightB = GPIO_NUM_38;  // ENC1_A (pino 35)
#else
// DRV8833 - convenção do esquemático 4.3: motor 1 = roda direita, motor 2 = roda esquerda
constexpr gpio_num_t kMotorLeftIn1 = GPIO_NUM_6;    // M2_IN1 (pino 6)
constexpr gpio_num_t kMotorLeftIn2 = GPIO_NUM_5;    // M2_IN2 (pino 5)
constexpr gpio_num_t kMotorRightIn1 = GPIO_NUM_16;  // M1_IN1 (pino 9)
constexpr gpio_num_t kMotorRightIn2 = GPIO_NUM_15;  // M1_IN2 (pino 8)

// Encoders em quadratura (ENC1 = direito, ENC2 = esquerdo)
constexpr gpio_num_t kEncLeftA = GPIO_NUM_41;   // ENC2_A (pino 38)
constexpr gpio_num_t kEncLeftB = GPIO_NUM_40;   // ENC2_B (pino 37)
constexpr gpio_num_t kEncRightA = GPIO_NUM_38;  // ENC1_A (pino 35)
constexpr gpio_num_t kEncRightB = GPIO_NUM_39;  // ENC1_B (pino 36)
#endif

// Interface local
constexpr gpio_num_t kLedReady = GPIO_NUM_9;   // LED_STATUS (pino 15)
constexpr gpio_num_t kLedError = GPIO_NUM_10;  // LED_DEBUG  (pino 16)
constexpr gpio_num_t kBuzzer = GPIO_NUM_11;    // BUZZER     (pino 17)
// BC547 NPN em corte-baixo (low-side), como no esquemático: nível alto liga o transistor. O
// buzzer é passivo e toca por PWM (#392). Com um PNP seria o contrário: troque para false.
constexpr bool kBuzzerActiveHigh = true;
constexpr gpio_num_t kButton = GPIO_NUM_13;    // START_BUTTON (movido do GPIO 4 para o 13 na ressolda)

// DIP switch de 3 vias: vias 1 e 2 = tipo de labirinto; via 3 = canto de partida
constexpr gpio_num_t kDip1 = GPIO_NUM_7;   // DIP_SW1 (pino 7)
constexpr gpio_num_t kDip2 = GPIO_NUM_8;   // DIP_SW2 (pino 12)
constexpr gpio_num_t kDip3 = GPIO_NUM_46;  // DIP_SW3 (pino 14, canto de partida)

// Interrupção da MPU-6050 (disponível na placa; o firmware usa polling por ora)
constexpr gpio_num_t kImuInt = GPIO_NUM_42;  // INT_MPU (pino 39)

#endif

// Sentido das rodas: cada roda deve ver "positivo = para a frente". Se o teste no chassi (itens 3.9
// e 3.10 do roteiro) mostrar o contrário, troque UMA constante: o comando `inverter` do firmware
// de diagnóstico acha a combinação certa sem recompilar.
#if CONFIG_RATO_PROTOBOARD
// A CONFIRMAR na protoboard, com as rodas no ar: cada motor e cada encoder deve ver "positivo =
// para a frente". Se o esquerdo vier ao contrário, mude aqui; o direito, troque IN1/IN2 ou A/B acima.
constexpr bool kInvertLeftMotor = false;
constexpr bool kInvertLeftEncoder = false;
#elif CONFIG_RATO_FIOS_MOTORES_TROCADOS
// Robô montado na bancada, conferido em 07/11 com uma roda por vez:
// - motores: o esquerdo vai para a frente com IN1 (pino 16) e o direito com o pino 5, que já está
//   como IN1 da roda direita acima. Nenhum dos dois precisa ser invertido no código;
// - encoders: o PCNT conta positivo quando A e B ficam iguais após a borda de A. O esquerdo
//   (A = 41, B = 40) conta positivo para a frente sem inverter; o direito precisou de A e B
//   trocados acima. É o contrário do que o bloco do esquemático supõe (esquerdo invertido): na PCB,
//   refaça o A11 do roteiro antes de confiar nas constantes do #else.
constexpr bool kInvertLeftMotor = false;    // acionamento do motor esquerdo (DRV8833)
constexpr bool kInvertLeftEncoder = false;  // contagem do encoder esquerdo
#else
// Esquemático (decisão do hardware, #394): os N20 são montados espelhados e o chicote é igual nos
// dois lados, então a roda esquerda gira ao contrário para ir para a frente.
constexpr bool kInvertLeftMotor = true;    // acionamento do motor esquerdo (DRV8833)
constexpr bool kInvertLeftEncoder = true;  // contagem do encoder esquerdo
#endif

// Mapa de pinos dos motores ativo, para o log do boot mostrar qual build está gravado na placa.
#if CONFIG_IDF_TARGET_ESP32
constexpr const char* kMotorWiringName = "bancada (ESP32 classico)";
#elif CONFIG_RATO_PROTOBOARD
constexpr const char* kMotorWiringName = "protoboard (25/11)";
#elif CONFIG_RATO_FIOS_MOTORES_TROCADOS
constexpr const char* kMotorWiringName = "fios trocados (robo montado na bancada)";
#else
constexpr const char* kMotorWiringName = "esquematico 4.3";
#endif

}  // namespace micromouse::adapters::pins
