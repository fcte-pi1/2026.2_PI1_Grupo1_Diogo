# Diário da sessão 01/12

- 11:21 Robô conectado pela ponte BLE (boot e6e743). calib-ver: tudo nos padrões de fábrica (cópia em resultados/calib_inicio_01_12.txt).
- 11:22 diag 1: falhou só no giroscópio (robô provavelmente na mão). ToF, IMU, INA219, encoders ok.
- 11:25 diag 2, robô parado no chão do labirinto: `diag fim: OK`. Bateria 7,94 V pelo INA219. Laterais no corredor: E=45 mm, D=42 mm.
- Bateria: sem multímetro, a leitura do INA219 não foi conferida. `bateria_minima` mantida em 5,5 V.
- rodas (suspenso): E parte com 2,2 V, D com 0,6 V. A 3 V: E=1028, D=1975 pulsos/s (E 48% mais lenta; em 30/11 era 1440 x 2060). A 6 V: E=3061, D=3654 (18%). Corrente E 0,06 A x D 0,03 A. Encoders no sentido certo. REPROVADO (>15%): roda esquerda com atrito mecânico, pior que em 30/11.
- 11:30 rodas de novo, depois de mexer na roda esquerda (robô reiniciou, boot bd8e66): E parte com 2,2 V; a 3 V E=885, D=1994 pulsos/s; a 6 V 2900 x 3673 (21%). Corrente E 0,07 A x D 0,03 A. Sem melhora (um pouco pior). Ajuste da roda não resolveu.
- Sem motor reserva e sem óleo: operador decidiu seguir com a roda esquerda dura. Se uma curva à direita falhar hoje, primeira suspeita é esta roda.
- Passo 2 iniciado.
- 11:49 Gravado (trena): eixo_ate_frente 100→102, largura_frente 112→100, largura_com_rodas 108→107, tof_lado_a_frente_do_eixo 59,15→60. Arco agora começa com o frontal a 103,2 mm (era 107,0). Obs.: o robô leva ~35-45 s para responder a um `calib` que muda geometria (recalcula 4 planos de curva); o t.py desiste em 8 s e diz "não respondeu", mas grava.
- 11:55 WD-40 no motor esquerdo, rodas de novo: E ainda parte com 2,2 V; a 3 V E=1172 (era 885), D=1975 (E 41% mais lenta); a 6 V 3154 x 3687 (14%, era 21%). Corrente E 0,05 A (era 0,07). Melhorou na velocidade alta, partida igual. Bateria 7,84 V.
- 12:04 eixo_ate_tof_frente pelo sensor: a ~150 mm F=150, parede→ponta 149 (paquímetro) → 149+102−150=101; a ~100 mm F=108, parede→ponta 105 → 99. Média 100. (Trena direta parede→eixo deu ~248 → 98, imprecisa.) Gravado 88→100. Arco agora começa com o frontal a 91,2 mm (era 103,2 / 107,0 no início).
- 12:10 Corredor oficial = 168 mm (labirinto de teste é mais fino). Robô centrado entre dois livros com vão de 168: E=33, D=28 → L₀=30,5 → tof_lado_ao_centro seria 53,5. NÃO gravado: conflita com o diag das 11:25 no labirinto de teste (E=45, D=42, soma 87 num corredor mais fino). Pendente: medir face a face dos ToF laterais com paquímetro e repetir o teste do corredor no labirinto oficial.
- 12:12 Mudança para o labirinto oficial.
- 12:20 Paquímetro: face a face dos ToF laterais = 104 mm → 52 mm ao centro (bate com os livros, 53,5).
- 12:28 Labirinto oficial, corredor 168, robô centrado e quadrado (folgas iguais): E=45-46, D=29-30, estável em 3 leituras. L₀ = 37,5. Assimetria de ~16 mm entre os lados (nos livros era 5): o ToF esquerdo lê a mais nas paredes do labirinto. Média usada, conforme roteiro.
- 12:29 Gravado tof_lado_ao_centro 55,5→46,5. Conferido no mesmo lugar: E=45, D=30.
- 12:30 Passo 3, reta 1 (andar 3 de D4): FALHOU após 8 mm. Encoder E=0, D=46; E recebeu 7,5 V (saturado) e não girou; robô girou 10° e abortou (rumo perdido). Operador confirmou: roda esquerda ficou parada.
- 12:33 Robô desconectou (religado, boot 38cf82).
- 12:35 rodas suspenso: E parte com 1,2 V (era 2,2); a 3 V E=1508 x D=1966; a 6 V 3448 x 3668 (7%). Resultado OK pela 1ª vez. O WD-40 continua soltando o motor.
- 12:40 (CORRIGIDO 12:55) Achei que o labirinto era diferente do roteiro, mas li errado uma foto tirada do outro lado da mesa. Pela foto de referência com as letras, o layout é o do roteiro: D4→A4→A2→B2→B3→C3→C2→C1→B1→A1.
- 12:41 reta 2: não andou. Primeira leitura do ToF frontal depois de parado veio 0 → firmware viu parede à frente e parou com 0 mm. Leitura seguinte normal (F=567). Achado: a 1ª leitura dos ToF depois de ociosos costuma vir errada (9999 ou 0).
- 12:42 reta 3 (D4→A4): ok. enc E=1499 D=1508, dif max 4,7, satur 0, eixo 6,4 mm à direita, rumo 2,6°, correcao 11,7 (TETO), parou 39 mm antes por parede à frente. Roda esquerda girou normal. Operador: não raspou, parou bem centrado em A4.
- 12:46 reta 4 (rep 2): ok. enc E=1478 D=1477, dif max 4,0, satur 0, eixo 10,8 mm à ESQUERDA, rumo -0,5°, correcao -2,7, lat no fim E=31 D=52 (centrado seria E≈45 D≈30), parou 48 mm antes. Operador: não raspou, um pouco à esquerda; largada provavelmente torta.
- 12:50 reta 5 (rep 3, largada com esquadro; tof antes E=50 D=23 ≈ 4 mm à direita): ok. enc E=1474 D=1484, dif max 5,0, satur 0, eixo 3,2 mm à direita, rumo 2,4°, correcao 11,2 (quase teto), lat fim E=41 D=37.
- 12:55 PASSO 3 APROVADO com ressalva (rumo 2,4-2,6° em 2 de 3; correção no teto em 2 de 3).
- 12:58 Passo 4, curva 1: B4 (tof E=44 D=30 F=203) → andar 1 (eixo 9,7 mm à esquerda, rumo 1,3°) → virar d. Antes do recuo E=37 F=0 D=405; início do arco com parede à frente (87 mm depois do recuo). Arco final −88,8°, ajuste fino −0,9 → total −89,7°. Não travou. enc E=662 D=286. tof depois: E=41 F=241 D=575. Voltou ao centro: ok. Operador: reto, sem encostar.
- 13:00 andar 2 (A4→A2, uma parede só à esquerda): eixo 1,1 mm à direita, rumo 0,9°, correcao 9,1, dif max 2,7, satur 0, lat E=43 D=217, parou 81 mm antes pela parede de A2. Curva 1 APROVADA.
- 13:03 Curva 2: B4 (E=46 D=27 F=203) → andar 1 (eixo 3,1 esq, rumo 2,2°) → virar d: recuo até 92 mm com parede à frente; arco −88,6° + ajuste −1,2 = −89,8°; não travou; tof depois E=46-47 F=231-237. Operador: reto, sem encostar. andar 2 até A2: eixo 0,4 mm, rumo −0,2°, correcao 8,4, lat fim E=52 D=206. Curva 2 APROVADA.
- 13:05 Pausa: robô desligado para mudar de labirinto. Falta a repetição 3 do passo 4.
- 13:08 Labirinto novo: parede mais fina, operador pediu tratar como o oficial (largura_corredor mantido em 168). Em B4 centrado: E=51 D=36 (soma 87, no oficial era 75 → corredor ~12 mm mais largo).
- 13:09 Curva 3: andar 1 chegou em A4 com eixo 10,2 mm à direita, rumo 5,1°, correcao no teto. virar d: recuo até 91 mm com parede à frente; TRAVOU a −47,6° (antes de 52° = parede da frente). V max 7,5 V (as curvas 1 e 2 usaram 5,8 V). Desfazer não voltou; robô torto em −43°, em Erro. Reiniciado. Operador: bateu na parede da frente.
- 13:14 Curva 3 repetida, mesmo labirinto: B4 E=50 D=37 F=213. andar 1 chegou com rumo 6,2° (!) e correcao no teto. Arco travou de novo a −52,8°, com a roda esquerda no mesmo ponto (183 mm; antes 185). V max 7,5 V. Torto em −55°, reiniciado.
- Leitura: nos 2 travamentos o robô chegou em A4 torto (5-6°); nas 2 curvas boas do oficial chegou com ~2°. Neste labirinto o corredor é ~12 mm mais largo (E+D=87 contra 75); com largura_corredor=168, centrado ele lê ~50 de uma parede só onde espera 37,5 → acha que está ~12 mm fora e vira para corrigir. Mesmo mecanismo da Suspeita 1, agora pela largura do labirinto.
- 13:16 Decisão do operador: manter largura_corredor=168 e procurar um labirinto com corredor de 168 para continuar. As 2 falhas da curva 3 não contam contra a calibração (labirinto fora da medida). Robô desligado para economizar bateria. Passo 4: 2 de 3 aprovadas no oficial; falta 1 repetição num labirinto de 168.
- 13:33 Labirinto com corredor de 168 (segundo o operador; E+D=79-81). B4 recentrado: E=52 D=29. andar 1: rumo 5,5°, correcao no teto. virar d: recuo até 98 mm (ajuste −7); TRAVOU a −37,0° (parede da frente). Operador: bateu na parede. Reiniciado.
- Comparando os `andar 1` B4→A4: nas 2 curvas boas, rumo na chegada 1,3° e 2,2°, correção 1,7 e 4,9; nas 3 travadas, 5,1°, 6,2° e 5,5°, correção no teto (11,7). Padrão: o arco trava quando a reta curta chega torta.
- 13:40 Operador observou que o raio do arco é grande (quase só a roda esquerda anda) e pediu para testar o giro no lugar. Usado o comando existente `pivo d`, sem mudança de código. Na corrida o navegador usa sempre o arco; o pivô não entra na corrida sem mudar o código.
- 13:41 andar 1 (rumo 1,7°, chegou reto) → pivo d: −88,3° em 0,7 s, não travou, enc E=199 D=−199. Depois: E=90 (parede norte), D=441 → eixo ~45 mm ao sul do centro de A4, como previsto pela geometria (canto da frente a ~114 mm do eixo). Operador: ENCOSTOU (antes do giro o frontal lia 0). Pivô descartado; operador pediu não implementar.
- 13:45 Proposta folga_arco 18→24 não aplicada. Operador pediu seguir a sequência: passo 4 fica com 2 aprovadas (oficial) e 3 travadas (chegada torta, 5-6°). Indo para o passo 5.
- 13:42 Corrida PROTO-4x4-01-12 t1: largada em D4 (E=45 F=551 D=36, bat 7,70 V). Andou e parou logo no início: a placa REINICIOU (reset=BROWNOUT, queda de tensão). Bateria em repouso depois: 7,72 V. Nenhuma linha nav: gravada.
- 13:50 Conexões conferidas pelo operador; diag OK (reset=LIGOU), bat 7,69 V.
- 13:51 Corrida t2: FALHA no passo 5, 8 células, 40 s, parou em (l2,c1) — saiu de B3 para C3 e travou.
  | Passo | Célula | Lado | tof antes (E/F/D) | arco final | travou | pose lateral da reta seguinte |
  | 1 | D4→A4 | reta | 42/0/407 | — | — | −1,7 mm, 1,3° |
  | 2 | A4 | direita | 43/0/404 | −88,2 (+−2,0) | não | 25,4 mm dir, 3,0° |
  | 3 | A2 | direita | 62/0/208 | −88,3 (+−1,5) | não | 20,3 mm dir, 1,6° |
  | 4 | B2 | direita (curva em S) | 56/0/215 → 355/0/211 | 68+11,5+3,4 | não | 20,9 mm dir, rumo 10,4° |
  | 5 | B3 | esquerda | 259/188/22 | 60,4 | SIM, 60,4° (quina de dentro), recuo fixo 104 mm, sem parede à frente | — |
  Mesmo padrão de 30/11: D=22 em B3 (não abaixo de 150 → arco, não curva em S), recuo fixo, travou depois de 52°. Correção no teto (11,7) em todas as retas a partir do passo 2; estimativa 20-27 mm à direita do centro o tempo todo.
- Operador: 1ª curva boa, 2ª um pouco torto, 3ª mais torto, erro cumulativo até B3.
- 13:54 MUDANÇA (Suspeita 2): max_parede 35→60. Critério de manter: correção sai do teto e chega em B3 mais centrado/menos torto. Desfazer (volta a 35) se serpentear, motor "cantar" ou satur subir. Teste: 3 corridas de D4.
- 13:56 Corrida t3 (max_parede 60): placa reiniciou na largada de novo (BROWNOUT). Bateria em repouso 7,60 V. Operador decidiu seguir com esta bateria.
- 14:08 Corrida t4: largada com o robô quase encostado na parede direita (tof E=62 D=6). Reta D4→A4 terminou 37,8 mm à direita, rumo 6,1°, correção no novo teto (20 mm). Curva em A4 travou a −43,1° (parede da frente). Não vale como teste justo do max_parede (largada fora do centro), mas mostra o mesmo padrão: chegou torto → arco trava. Sem brownout desta vez.
- 14:10 Corrida t5 (max_parede 60), largada centrada (E=45 D=36): reta D4→A4 chegou 1,3 mm, rumo 3,4°, correção 9,3. No recuo antes do arco, rumo −3,5° e correção 18,8. Arco em A4 travou a −36,0° (parede da frente). Na t2 (max_parede 35) a mesma curva passou. Operador: bateu na primeira parede; "tem que dar mais ré, está indo pouco para trás".
- 14:11 max_parede 60 desfeito (→35): piorou a curva de A4.
- 14:12 Operador pediu max_parede=40. Gravado.
- 14:14 Corrida t6 (max_parede 40), largada centrada (E=45 D=37): chegou em A4 com −3,5 mm e rumo 2,3° (boa chegada). No recuo, rumo −3,0° e correção 13,3 (teto do 40). Arco começou a 89 mm e travou a −27,2° (parede da frente). Reiniciado.
- 14:14 MUDANÇA: max_parede 40→35 (volta ao padrão) e folga_arco 18→24. Arco agora começa com o frontal a 97,2 mm (era 91,2). Desfazer folga (→18) se travar depois de ~52° (quina de dentro).
- 14:16 Corrida t7 (folga 24), largada centrada (E=45 D=38): chegada em A4 −2,3 mm, rumo 2,2°. Arco começou a 96 mm e travou a −45,6°. Mais ré não resolveu.
- Achado: em todos os arcos travados, no momento da trava a roda esquerda já andou 150-190 mm e a direita 60-75 mm, com só 27-46° girados. Num arco bom, a −43° a esquerda andou ~117 mm e a direita ~54. Ou seja: as rodas andam mais do que o robô gira — algo segura o giro (canto encostando, apoio da frente arrastando ou roda patinando).
- Operador: bateu no mesmo lugar; "está dando menos ré".
- 14:20 Teste do ToF frontal na parede deste labirinto: F=55, parede→ponta 58 (paquímetro) → eixo_ate_tof_frente seria 105 (gravado 100). Erro de 5 mm para o lado seguro: hipótese "frontal lê a mais nesta parede" DESCARTADA. Nada mudado.
- Operador: o que encosta é o canto frontal esquerdo do chassi.
- Encoder: o recuo antes do arco foi 51 mm em TODAS as curvas (as boas e as travadas) e 57 mm na t7. O operador vê menos ré → suspeita de pneu patinando (WD-40 no motor esquerdo pode ter chegado ao pneu esquerdo). Não verificado.
- 14:22 Operador pediu folga_arco=30 para o último teste. Gravado.
- 14:24 Corrida t8 (folga 30), largada centrada (E=44 D=34): recuo 63 mm (antes 51), arcos começando a 93-105 mm. A4, A2 e B2 (arco) OK, B2→B3 curva em S OK. Morreu em B3 igual à t2: chegou 16-23 mm fora do centro, D=23, recuo fixo 104 mm sem parede à frente, travou a 59,2° (quina de dentro). Operador: 1ª curva certa, 2ª entortou, 3ª entortou mais, última bateu na quina.
- 14:26 Sessão encerrada pelo operador. Calib final salva em resultados/calib_final_01_12.txt.
- SUSPEITA 1 CONFIRMADA (com ressalva): com 55,5 o robô esperava ler 28,5 mm de uma parede só; centrado lê 37,5 em média (45 à esquerda, 30 à direita). Com uma parede só à esquerda, mesmo com 46,5 ele ainda verá ~8 mm de erro por causa da assimetria.

## Retomada à tarde — 2ª máquina

> A primeira parte da tarde (ajuste fino forçado a 0 no firmware, corrida `-tarde t1` passando de B3) ficou na máquina anterior e não está neste repositório. Ver `CONTEXTO_TARDE_01_12.md`. **Atenção:** o log `PROTO-4x4-01-12-tarde_t1.log` desta máquina é a corrida abaixo, não a t1 da máquina anterior.

- Python 3.12 + bleak/websockets instalados nesta máquina. Ponte conectou de primeira (sem o erro de cache GATT).
- `calib-ver` igual à calib final da manhã, mais `ajuste_fino_max = 0` (firmware de teste no robô). Salvo em `resultados/calib_inicio_tarde2_01_12.txt`.
- Largada D4: tof E=48 D=42 F=546 (1ª leitura E=0, de novo). Soma E+D=90 → corredor ≈ 90 + 2×46,5 = 183 mm (gravado 168).
- Corrida (log `-tarde_t1` desta máquina): FALHA, 6 passos, 8 células. Arcos à direita −88,6 / −88,4 / −88,0, nenhum travado, sem ajuste fino. Pose lateral 15–28 mm à direita em todas as retas, correção no teto (11,7). Arcos à direita em A4, A2 e B2 OK. **B3→C3 feita como curva em S (pivô +67,3°, diagonal, pivô +16,0°)**: passou de B3, mas saiu com D=19 (encostando na parede oeste). **Morreu em C3** (C3→C2, esquerda): arco sem parede à frente, recuo fixo 104 mm, travou a 61,0°, desfazer NÃO voltou. (Correção: a linha `nav: passo N` sai depois do movimento; a 1ª leitura deste log atribuiu errado a falha a B3.)
- Corrida (log `-tarde_t2`), a pedido do operador (suspeita: o pivô da curva B3→C3). FALHA, 6 passos. B3→C3 em curva em S: recuo 20 mm (frontal muito perto), avanço 27, **1º pivô alvo 70 → final +69,0°**, diagonal 82 mm, **2º pivô alvo 14 → final +12,1°**, total ≈ 88° pelo giroscópio. Depois do 1º pivô tof E=64 D=35; depois do 2º E=422 F=262 **D=10**. Reta até C3: eixo 12,2 mm à direita, **rumo 9,2°**, correção no teto. Em C3: eixo 25,8 mm à direita, D=13, arco esquerda sem parede à frente, recuo fixo 104 → **travou a 61,2°** → Erro.
- Bateria no fim: ~7,4 V sob carga (bat= das últimas retas). Pausa para carregar. Nenhuma chave do `calib` mudada nesta parte (calib igual a `resultados/calib_inicio_tarde2_01_12.txt`). Pendentes: pergunta física sobre o pivô em B3 (encostou?) e a largura real do corredor (largura fixa de 168 mm no código usada para posicionar a curva em S).
- `calib ajuste_fino_max=15` (a pedido do operador: correção de ângulo ligada; separar só no pivô exige código e esta máquina não tem ESP-IDF, então ficou ligada no arco e no pivô).
- Corrida (log `-tarde_t3`), ajuste fino LIGADO, largada E=52 D=35. FALHA, 6 passos, morreu em C3 igual. Arcos à direita com ajuste: −88,4−1,5 / −88,3−2,1 / −88,2−1,7 → ≈ −90° nos três. Retas depois: A4→A2 eixo 29,9 mm à direita rumo 4,6° (t1: 28,0 / 5,6°); A2→B2 21,5 / 2,8° (t1: 22,8 / 5,1°). Curva em S em B3: pivô +68,5°, **depois do pivô E=0 (perto)**, diagonal girou 8,5° com dif max 10 mm (sinal de toque na parede), 2º pivô +8,0°, ajuste fino +2,4°. Saiu com **D=0–3 mm** (pior que t1 19 / t2 10). Reta até C3: 14,3 mm à direita, rumo 9,4°. C3: 32,1 mm à direita, arco sem parede à frente travou a **62,7°** (t1 61,0 / t2 61,2).
- Conclusão: com a correção, os ângulos pelo giroscópio fecham em 90°, mas a posição piora ou fica igual e a falha em C3 é a mesma. A correção de ângulo não é a causa nem a solução; o que derruba é o deslocamento lateral (correção pelas paredes no teto: termo 11,6 mm o trecho todo).
- Reiniciado: `ajuste_fino_max` voltou a 0 (forçado pelo firmware de teste no boot). Conferido com `calib-ver`.
- Operador: na curva em S de B3 o robô **encostou com a frente-esquerda** (o mesmo canto que encostava nos arcos travados de manhã). Bate com o log da t3: E=0 logo depois do 1º pivô e 8,5° girados sozinho na diagonal. O plano da curva em S tem folga de 8,4 mm e supõe erro de chegada até 10 mm (`giro_s_incerteza`); o robô chega 15–30 mm fora do centro.
- Pausa: robô desligado para carregar. Ponte fechada. Calib no robô = início da tarde (ajuste_fino_max 0 pelo firmware).
- Operador: o toque da frente-esquerda em B3 foi **durante o pivô** (robô girando parado), não na diagonal.
- Análise do pivô (pedido do operador: "o pivô faz 90°?"). Não: cada pivô para 1–3° antes do alvo (freio_pivo 4,0; parou=66, final=67–69). Curva em S total relativo ao corredor ≈ 88,0° (t1), 88,1° (t2), 89,7° (t3, com ajuste). O "torto" de 9° em C3 vem principalmente da reta B3→C3 (t2: +5,7° girados na reta). Relatório completo em `SESSAO_01_12_tarde.md`.
