#pragma once

#include "controller/PivotMove.hpp"
#include "controller/StraightMove.hpp"
#include "domain/RobotParameters.hpp"

namespace micromouse::controller::robot {

// Parâmetros dos movimentos do robô (controle em volts no motor, 09/11).
//
// Por que volts: até 09/11 cada roda recebia uma fração fixa do PWM (0,70 na reta, 0,75 -> 0,65 na
// curva). Em fast decay a tensão média no motor é ~(2 x fração - 1) x bateria: ~3,2 V na reta e
// ~2,4 V no fim da curva, num N20 de 6 V. Medido em 07/11 com a roda suspensa: a 71% de PWM a roda
// girava a 38-41% da velocidade de 100%, como prevê o fast decay (41%), e a ~51% não saía do lugar.
// Agora o controle pede tensão, e domain::commandForVolts a converte pela bateria lida no INA219.

// Teto da tensão no motor. A nominal do N20 é 6 V, mas em 09/11, no chão, a roda esquerda não saiu do
// lugar com 6 V (nem em slow nem em fast decay) e só andou com a bateria inteira (~7,8 V, PWM 100% no
// firmware de teste do hardware); suspensas, as duas rodas giram iguais (1% de diferença). O lado
// esquerdo tem mais atrito com o peso do robô. O controle só chega perto do teto quando a roda não
// acompanha a trajetória (partida, roda mais dura), e as manobras duram menos de 1,5 s.
inline constexpr double kMotorMaxVolts = 7.5;
// Bateria usada se a leitura do INA219 não for plausível.
inline constexpr double kNominalBatteryVolts = 8.0;

// mm por pulso do encoder (roda x pi / 285; 30,2 mm no carrinho da protoboard = 0,3329).
inline constexpr double kMmPerPulse =
    domain::robot::kWheelDiameterMm * 3.14159265358979323846 / domain::robot::kCountsPerRevolution;

// Controle de cada roda (WheelLoop). Valores iniciais, ajustados na simulação do host com motores
// de 6 V e zona morta diferente em cada roda (test/simulation/MotorPlant.hpp); conferir na pista:
// - feedforward: em 07/11, a 100% (~8 V) a roda suspensa fez ~3000 pulsos/s = ~1120 mm/s, ou
//   ~0,0071 V por mm/s sem carga; 0,0075 para o chão. Empurrão do atrito estático de 2,5 V para sair
//   do lugar (1,0 V não tirava a roda esquerda do lugar no chão em 09/11);
// - P de 0,25 V por mm, I de 3,0 V por mm·s (no máximo 3 V) e D de 0,004 V por mm/s no erro de
//   velocidade. Com I menor (1,0), a roda "dura" da simulação (2,5 V para sair do lugar) parava a
//   3 mm do alvo; com 0,30/4,0 e 0,30/5,0 também passa, mas o robô real tem atraso e ruído: começar
//   pelo mais moderado.
// 20/11, RETUNE: com a constante de tempo da roda real (~0,2-0,3 s, medida pelo ciclo do E15: a velocidade ia de 0 a 270 mm/s
// a cada ~0,4 s com a referência em 120), I = 3,0 e D = 0,004 oscilavam. O simulador de 09/11 usava uma roda de 0,03 s. Varredura
// no simulador (constante de tempo de 0,03 a 0,3 s, atrito de 0,2 a 1,2 V, retas de 180 e 540 mm): com I = 3,0 e D = 0,004 o pior
// caso oscilava 505 mm/s e parava 16,6 mm fora; com I = 0,1 e D = 0,02, 7 mm/s e ~6 mm. PROPOSTA A CONFIRMAR no robô.
inline constexpr WheelLoopGains kWheelLoop{0.0075, 2.5, 0.25, 0.1, 0.02, kMotorMaxVolts, 3.0};

// Reta de uma célula: 200 mm/s de cruzeiro e 600 mm/s² (o perfil leva ~1,23 s por célula). Em 09/11,
// com 250 mm/s e 1200 mm/s², até a roda boa ficava atrás da trajetória com 6 V no chão. A sincronia
// divide meia diferença entre as rodas para cada lado; a reta termina com as duas rodas a menos de
// 1,5 mm do alvo e abaixo de 15 mm/s, ou 0,3 s depois do fim do perfil. Nesse caso, uma roda a mais
// de 10 mm do alvo é falha ("nao chegou ao fim da celula").
//
// 19/11, VELOCIDADE DE CORRIDA -25% (pedido): 150 mm/s e 450 mm/s² (eram 200 e 600; o perfil de uma
// célula passa de 1,23 s para ~1,53 s). Decisão sua, com a conta de controller/RaceTimeModel.hpp: no
// pior caso do 12x4 (192 passos, metade curvas) o modelo dá ~10,5 min contra ~8,6 min em 16/11, então o limite de
// tempo de 10 min (kRaceTimeLimitS) é quem para uma corrida que se arrasta.
//
// 19/11 (à tarde), FREIO SUAVE (pedido): o robô balançava para a frente e para trás ao parar. A frenagem
// é a aceleração do perfil, então ela cai mais que a velocidade: 120 mm/s (80%) e 225 mm/s² (50%).
// O perfil de uma célula (180 mm) passa de ~1,53 s para ~2,03 s. PROPOSTA A CONFIRMAR no robô.
inline constexpr StraightMoveConfig kStraightMove{
    {120.0, 225.0}, kWheelLoop, 0.5, 1.5, 15.0, 0.3, 10.0};

// Curva no lugar: 300 °/s de cruzeiro e 1500 °/s² (~0,5 s numa curva de 90°; nas rodas, ~230 mm/s).
// Termina 13,5° antes do alvo (medido em 16/11: com 2° freava aos 88,4° e parava em ~99°; com
// 10,5° parou em 93,8° à direita e 90,3° à esquerda, na escala antiga do giroscópio; 13,5 já conta
// a correção kGyroScaleCorrection). Se o perfil acabar sem o giroscópio chegar, continua a 60 °/s
// por até 45° a mais.
//
// 19/11, -25%: 225 °/s e 1125 °/s². A inércia cai junto com a velocidade (16/11: ~17° a 300 °/s): o
// freio vai de 13,5 para 10,1 (13,5 x 0,75). PROPOSTA A CONFIRMAR no robô (`calib freio_pivo`).
//
// 19/11 (à tarde), FREIO SUAVE: 180 °/s (80%) e 562,5 °/s² (50%); o freio cai junto com a velocidade:
// 8,1 (10,1 x 0,8). PROPOSTA A CONFIRMAR (`calib freio_pivo`).
// Em execução o freio vem sempre do `calib freio_pivo` (padrão 4,0 desde 23/11); o 8,1 fica como o perfil das simulações.
inline constexpr PivotMoveConfig kPivotMove{
    {180.0, 562.5}, kWheelLoop, domain::robot::kWheelTrackMm, 0.5, 8.1, 60.0, 45.0};

// Curva de 90° em ARCO (09/11). Girando no lugar, o robô (rodas na traseira, frente longa) batia
// no canto A4 da pista em 7 de 7 corridas: travava a 68-75° ou saía colado na parede. Agora:
//   1. recua kArcSetbackMm até a borda de entrada da célula (o lado por onde chegou, sempre aberto);
//   2. faz um quarto de círculo de raio kArcSetbackMm em volta do canto entre a entrada e a saída
//      (as duas rodas para a frente: a de dentro em 90 - 44 = 46 mm, a de fora em 134 mm);
//   3. recua de novo kArcSetbackMm, até o centro da mesma célula, já virado.
// Para o Navigator nada muda: depois da curva o robô está na mesma célula, na nova direção. A frente
// longa vai sempre para o lado aberto, e o canto mais próximo fica a ~40 mm da lateral de dentro.
// 120 °/s e 600 °/s²: a roda de fora chega a ~280 mm/s.
inline constexpr double kArcSetbackMm = domain::robot::kCellSizeMm / 2.0;
// Recuo antes do arco: 75 mm, um pouco menos que meia célula. Com 90, o centro do arco caía na
// própria quina da parede de dentro (B3/B4 em A4) e, com as rodas patinando no arco, o robô
// terminava a curva com a roda traseira de dentro colada à quina e enganchava nela ao seguir
// (corridas 14 e 15 de 09/11, "rumo perdido"). Com 75, o arco fica ~15 mm longe da quina e o robô
// termina a curva ~15 mm para o lado de fora.
inline constexpr double kArcStartSetbackMm = 75.0;
// Com parede à frente, o início do arco é posicionado pelo ToF FRONTAL, e não pelo recuo fixo: o
// robô recua (ou avança) até o frontal ler isto e só então faz o arco. Na V3b de 09/11 (frente
// encostada na borda de A4 + recuo de 90 mm, ~90 mm de frontal no início) a curva saiu perfeita;
// começando com ~140-165 mm (corridas 15 e 16) o robô terminava a curva deslocado para dentro e a
// roda traseira de dentro enganchava na quina; com ~150 mm (V3, centralizado) o arco batia a 55°.
//
// 10/11: de 90 para 105 mm. No arco, a quina da frente do lado de FORA passa a ~165 mm do centro do
// arco (raio 90 + meia largura 50, e ~85-90 mm do eixo à frente) e a parede da frente fica a
// ~175-180 mm dele quando o frontal lê 90: sobra ~1 cm. Em A2 (corridas C3i e C3q de 09/11, e a
// foto enviada em 10/11) essa quina prendeu na parede A1/A2-B1/B2 a 52-56 graus, com o arco começando
// exatamente em 90 mm. Do outro lado, a quina de dentro só enganchou com o arco começando em
// ~150 mm (V3, C3o, C3p). 105 mm dobra a folga para a parede da frente e ainda fica ~45 mm antes do
// ponto em que a quina de dentro pegou. VALOR A CONFIRMAR NA PISTA com `virar d` em A2 e em A4,
// variando 95 / 105 / 115 (as dimensões do chassi usadas na conta são as de projeto).
//
// O valor sai da geometria do corpo (domain::robot::kBody, A MEDIR) e da folga desejada: com as
// estimativas atuais dá 104,8 mm. Quando as medidas de verdade entrarem em kBody, este valor se
// ajusta sozinho; para afastar ou aproximar o arco da parede, mexa só na folga.
// 18/11: de 27 para 20 mm, EXPERIMENTO. Com 27 mm o robô saía do arco ~12-17 mm mais longe da parede
// da frente que o centro (C9 em B2, 3 de 3 curvas). Com 20 mm o arco começa a ~98 mm. A folga da
// quina fica menor: se a quina da frente prender na parede (arco travado por volta de 52-56 graus),
// volte para 27.
// 04/12: 18 mm, o padrão do `calib folga_arco` em uso desde 23/11.
inline constexpr double kArcFrontClearanceMm = 18.0;
inline constexpr double kArcStartFrontMm =
    domain::arcStartFrontMm(domain::robot::kBody, kArcSetbackMm, kArcFrontClearanceMm);
// Até onde a leitura do frontal vale como "parede à frente" para posicionar o arco: só a parede
// DESTA célula. Com o robô no centro, ela lê 38-87 mm (09/11); a parede do fim da célula SEGUINTE
// lê 208-250 mm (A3 e B4 em 09/11). Com o limite antigo de 250, uma curva numa célula de frente
// aberta e parede na célula seguinte (C3 virado para D3, na pista de 09/11) virava um "avanco antes
// da curva" de ~120 mm para dentro da célula seguinte, e o arco começava no lugar errado.
// 02/12 (labirinto oficial, C3 virado para D3): de 150 para 125. O ToF frontal deste robô fica 100 mm à
// frente do eixo; 20 mm além do centro, a parede do fim da célula SEGUINTE leu 149 mm, passou por parede
// desta célula, o robô avançou 45 mm antes do arco e entrou no beco ao lado (D2) em vez de C2. A parede
// desta célula lê até ~108 mm (depois do recuo); a da seguinte, 170 mm com o eixo no centro.
inline constexpr double kArcFrontWallMaxMm = 125.0;
// Depois do recuo (ou avanço), o frontal é lido de novo com o robô parado, e a posição é corrigida
// uma vez se o erro passar de 5 mm (no máximo 40 mm). A primeira leitura é feita a 27-39 mm da
// parede (A2 em 09/11), perto do alcance mínimo do sensor, e o recuo é medido só pelos encoders;
// a folga do arco é de 1 a 3 cm. A segunda leitura, a ~10 cm, confere a posição antes do arco. Em
// 09/11 (C3j, firmware anterior) o arco começou a ~37 mm da parede e travou a 3 graus.
inline constexpr double kArcStartToleranceMm = 5.0;
inline constexpr double kArcStartMaxCorrectionMm = 40.0;
// Na parada, com a parede a 36-42 mm, o frontal leu 0, 22 e 23 mm em 4 de 6 curvas (16/11, C4/C5):
// abaixo do alcance mínimo do VL53L1X. Uma leitura abaixo de 35 mm vale como 35 (o recuo fica no
// máximo 70 mm), e a segunda leitura, a ~10 cm, acerta o resto.
inline constexpr double kArcStartFrontMinReliableMm = 35.0;
// Frontal "muito perto" (ReadingKind::TooClose, Vl53l1xSensorAdapter::kFrontTooCloseMm): recua só
// até a leitura garantida e mede de novo. Pior caso (parede encostada): depois do recuo o frontal lê
// alvo - 40 = 65 mm e o ajuste é de 40 mm, o máximo (kArcStartMaxCorrectionMm).
inline constexpr double kArcStartFrontTooCloseMm = 40.0;
inline constexpr domain::ArcStartConfig kArcStart{kArcStartFrontMm,         kArcFrontWallMaxMm,
                                                  kArcStartSetbackMm,       kArcStartToleranceMm,
                                                  kArcStartMaxCorrectionMm, kArcStartFrontMinReliableMm,
                                                  kArcStartFrontTooCloseMm};

// Parada pela parede da frente (09/11). As rodas ficam na traseira e a frente é longa: com o eixo no
// centro de uma célula com parede à frente, a frente encosta ou empurra a parede (o robô bateu em A2
// e chegava a A4 empurrando a borda). Na reta, depois de meia célula, se o ToF frontal mede menos
// que isto, o robô para ali. A curva em arco seguinte recua a meia célula INTEIRA a partir desse
// ponto: com a frente perto da parede, o eixo fica atrás do centro e o arco tem espaço no canto
// (V3b de 09/11: frente encostada na borda de A4, arco de 91,5° sem bater; centralizado, batia a
// ~55°). O deslocamento lateral que sobra depois da curva é corrigido pelo RF-44 nas retas.
// 35 mm: com 20 mm, entre uma medida e outra do sensor a frente já encostava (em A2 a leitura
// saltou para 3 mm e o robô foi torcido contra a parede).
inline constexpr double kFrontStopMm = 35.0;

// Rumo perdido numa reta: o giroscópio é integrado durante a reta, e um giro maior que isto é
// falha ("rumo perdido"). Em 09/11, com a roda esquerda travada ou o robô torcido numa parede, ele
// virava 40-180 graus sem perceber, confundia a parede lateral com a da frente e chegou a declarar
// sucesso no lugar errado.
// 16/11: de 30 para 10 graus. As retas boas giraram no máximo 2,1 graus (e 6,9 numa volta ao centro
// com a roda saturada, C8 t2); a do D1, passo 11, girou 27,0 raspando a quina da parede, passou do
// limite antigo e só a ré seguinte (30,2) falhou, já com o robô na diagonal. Parar aqui leva ao Erro.
inline constexpr double kMaxHeadingErrorDeg = 10.0;
// Rumo segurado pelo giroscópio na reta (`calib ganho_rumo`, 16/11): a correção, em mm de diferença
// entre as rodas, nunca passa disto (1 grau de rumo equivale a ~1,5 mm de diferença entre as rodas).
inline constexpr double kHeadingHoldMaxMm = 6.0;

// Desvio do giroscópio em repouso (12/11). O MPU-6050 sai de fábrica com até ±20 graus/s de desvio
// de zero, e ele muda com a temperatura: em 11/11 leu de -0,1 a +5,0 graus/s parado, e 5 graus/s
// numa reta de 1,4 s já são 7 graus de rumo falso. O desvio é medido com o robô PARADO (na largada
// e antes de cada manobra avulsa) e descontado. A medida só vale se o robô estava mesmo parado: as
// leituras não podem variar mais que kGyroRestMaxSpreadDps nem a média passar de
// kGyroRestMaxBiasDps. *** Limites iniciais, NÃO calibrados na pista. ***
inline constexpr double kGyroRestMaxSpreadDps = 3.0;
inline constexpr double kGyroRestMaxBiasDps = 25.0;
// Curva travada: depois de 0,3 s, menos de 3 graus em 0,4 s é o robô preso (a curva em arco gira a
// 120 graus/s, e mesmo "continuando devagar" gira a 40 graus/s, 16 graus em 0,4 s). A curva para na
// hora, em vez de patinar até o tempo limite, e o arco tem uma segunda tentativa (kArcRetries).
inline constexpr domain::TurnStallConfig kTurnStall{0.3, 0.4, 3.0};
// Tempo limite de cada tipo de movimento. O arco em área aberta já levou 2,7 e 3,0 s (V1-2 e V1-1 de
// 09/11), colado nos 3 s que valiam para tudo; com a detecção de curva travada, o limite maior não
// custa tempo quando o robô prende.
inline constexpr double kStraightTimeoutS = 3.0;
inline constexpr double kPivotTimeoutS = 3.0;
inline constexpr double kArcTimeoutS = 4.5;
// Segunda tentativa do arco: se ele travar, o robô volta de ré pelo mesmo arco até o giroscópio
// voltar a ~0 (tensões fixas, a roda de fora mais forte), reposiciona pelo frontal
// kArcRetryExtraFrontMm mais longe da parede e tenta de novo. *** NÃO TESTADO NA PISTA ***.
inline constexpr int kArcRetries = 1;
inline constexpr double kArcRetryExtraFrontMm = 12.0;
// 20/11: de 5,0/3,0 V e 1,5 s para 3,5/2,0 V e 1,2 s, e para na hora se o ângulo se afastar do zero em mais de
// kArcUndoWrongWayDeg (corrida SERPENTINA-2: a ré a 5 V sacudiu o robô calçado nas paredes por 410 mm).
// 20/11: de 3,5/2,0 V para 2,8/1,6 V: o operador viu a ré do desfazer, quando o arco não completa, alta e rápida.
inline constexpr double kArcUndoOuterVolts = 2.8;
inline constexpr double kArcUndoInnerVolts = 1.6;
inline constexpr double kArcUndoDoneDeg = 4.0;
inline constexpr double kArcUndoTimeoutS = 2.4;  // mais lenta: mais tempo para voltar (SERPENTINA-19: voltou a -7,7 graus em 1,6 s)
inline constexpr double kArcUndoWrongWayDeg = 8.0;
// Giroscópio sem resposta: tantas leituras seguidas perdidas (2 ms cada) encerram o movimento com
// falha. Antes, a leitura perdida valia 0 grau/s e a curva seguia girando sem ver.
inline constexpr int kMaxGyroMisses = 15;
// Limite de tempo de segurança da corrida (19/11): 10 min, a meta do projeto. Passado o limite a
// corrida para e termina em Erro com o motivo. O guard de passos (linhas x colunas x 4) sozinho pode
// passar dele no 12x4 (controller/RaceTimeModel.hpp).
inline constexpr double kRaceTimeLimitS = 600.0;

// Termo da parede (RF-44) suavizado antes de entrar na reta (20/11): constante de tempo de 0,3 s e no máximo 20 mm/s de
// variação. Sem isto, cada leitura ruidosa do ToF era um degrau de posição nas rodas e o robô andava em arrancos.
inline constexpr double kWallOffsetTauS = 0.3;
inline constexpr double kWallOffsetMaxRateMmPerS = 20.0;
// Correção da escala do giroscópio (multiplica o giro Z, já sem o desvio). Medida em 16/11 no chão:
// 4 arcos seguidos somaram 360,9° no giroscópio e o robô girou ~390° de verdade (passou "1 hora"
// num relógio). O chip responde WHO_AM_I=0x72 (o MPU-6050 original responde 0x68): provável clone,
// com sensibilidade diferente da do manual. Refinar repetindo os 4 arcos.
// 04/12: 1,0, o padrão do `calib escala_giro`. No robô da protoboard, conferido em 30/11: -360,3° numa volta de 360°.
inline constexpr double kGyroScaleCorrection = 1.0;
// Arco: termina 7,5° antes do alvo. Medido em 16/11 no chão (B5d/B5e, 3 vezes de cada lado): com 2°
// ele freava aos ~88,2° e parava em 94,7° (direita) e 95,2° (esquerda), ~6,5-7° de inércia na
// escala antiga do giroscópio (~7,3° com a correção de escala acima).
// 18/11, EXPERIMENTO: de 120 para 90 °/s (e de 600 para 450 °/s²), para o arco patinar menos e
// parar mais perto do alvo. A inércia cai junto com a velocidade, então o freio cai também: 5,6
// (7,5 x 90/120) ficou curto, o D1 de 18/11 mediu ~4,2 graus de inércia (parou em 84,4, final 88,6),
// então 4,2. No C9 (B2, 18/11) a roda de fora andou 508 pulsos dos 597 esperados e o robô
// saiu ~2 cm deslocado. Se o freio ficar errado, ajuste sem regravar: `calib "freio_arco=..."`.
// Bitola usada no PLANO do arco (16/11): a medida (roda de fora - roda de dentro) / ângulo do giro
// em 45 arcos deu 74,2 +- 2,3 mm (log_robo.txt), não os 88 mm de projeto. Com 88, o robô gira 1,19x
// mais rápido do que o perfil prevê e o caminho fecha com raio ~80,7 mm em vez de 90 mm: o arco
// termina ~9 mm para dentro da curva e ~9 mm curto (D1, passo 11: raspou a quina da parede). Vale
// com a escala do giro de 1,08; se ela mudar (`calib escala_giro`), a bitola efetiva muda junto.
inline constexpr double kArcEffectiveTrackMm = 74.2;
// 19/11, -25%: 67,5 °/s e 337,5 °/s² (eram 90 e 450) e freio de 3,2 (4,2 x 0,75, a inércia cai junto).
// PROPOSTA A CONFIRMAR: nunca medido; `calib freio_arco` ajusta sem regravar, e `autoajuste_freio=1`
// aprende na pista.
//
// 19/11 (à tarde), FREIO SUAVE: 54 °/s (80%) e 168,75 °/s² (50%); freio de 2,6 (3,2 x 0,8).
// PROPOSTA A CONFIRMAR (`calib freio_arco`, `autoajuste_freio=1`).
inline constexpr PivotMoveConfig kArcTurn{{54.0, 168.75}, kWheelLoop, kArcEffectiveTrackMm,
                                          0.5, 2.6, 40.0, 30.0, kArcSetbackMm};


// Curva fechada com UMA roda (19/11): a roda de dentro fica parada (raio 0) e a de fora anda um arco
// de raio = bitola efetiva. Mesmo perfil do arco (90 graus/s). O freio inicial (4,2) é o do arco:
// PROPOSTA A CONFIRMAR, nenhum log tem curva de uma roda só. A curva só cabe se o eixo começar o giro
// antes do centro da célula (domain::oneWheelStartBand) e termina deslocado do eixo do corredor.
inline constexpr PivotMoveConfig kOneWheelTurn{
    {54.0, 168.75}, kWheelLoop, kArcEffectiveTrackMm, 0.5, 2.6, 40.0, 30.0,
    kArcEffectiveTrackMm / 2.0};

}  // namespace micromouse::controller::robot
