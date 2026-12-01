# Sessão de testes das curvas — 01/12

Robô na protoboard, labirinto 4×4, largada D4 → objetivo A1. Diário completo, com cada leitura: [`diario_01_12.md`](diario_01_12.md).
Logs brutos (não versionados): `resultados/log_robo.txt` e `resultados/logs/corridas/PROTO-4x4-01-12/` (t1 a t8).

## 1. Linha do tempo

| Hora | O que |
|:--|:--|
| 11:21 | Robô conectado pela ponte BLE. Calib de partida toda nos padrões (`resultados/calib_inicio_01_12.txt`). |
| 11:25 | `diag fim: OK` com o robô parado. Bateria 7,94 V pelo INA219 (sem multímetro para conferir; `bateria_minima` mantida em 5,5). |
| 11:27–12:35 | Teste de rodas 4 vezes. Roda esquerda dura: parte com 2,2 V (direita 0,6 V), 885–1172 pulsos/s a 3 V contra ~1980. Sem motor reserva. Com WD-40 no motor esquerdo, chegou a parte com 1,2 V e 7% de diferença a 6 V (12:35, OK). |
| 11:49–12:29 | Passo 2: seis medidas do robô medidas e gravadas (tabela 2). |
| 12:30–12:50 | Passo 3: retas D4→A4. 1ª tentativa: roda esquerda não girou no chão (7,5 V, 0 pulsos). Depois do WD-40 fazer efeito: 3 retas aprovadas. |
| 12:58–13:05 | Passo 4: curva à direita em A4 saindo de B4. Curvas 1 e 2 aprovadas no labirinto oficial. |
| 13:08–13:35 | Mudanças de labirinto (um de parede fina, outro de 168 mm). Curva em A4 travou 3 vezes, sempre depois de chegar torta (5–6°). |
| 13:41 | Teste do giro no lugar (`pivo d`, comando existente) a pedido do operador: encostou. Descartado. |
| 13:42–14:24 | Passo 5: 8 corridas completas com mudanças de `max_parede` e `folga_arco` (tabela 3). |
| 14:26 | Sessão encerrada. Calib final em `resultados/calib_final_01_12.txt`. |

## 2. Medidas antes e depois

| Chave | Antes (padrão) | Depois | Como saiu |
|:--|--:|--:|:--|
| `eixo_ate_frente` | 100 | **102** | trena |
| `largura_frente` | 112 | **100** | trena |
| `eixo_ate_tof_frente` | 88 | **100** | pelo ToF: 101 (parede a 150) e 99 (a 105), média |
| `largura_com_rodas` | 108 | **107** | trena |
| `tof_lado_ao_centro` | 55,5 | **46,5** | 84 − L₀ |
| `tof_lado_a_frente_do_eixo` | 59,15 | **60** | trena |
| `largura_corredor` | 168 | 168 | trena (oficial) |
| `folga_arco` | 18 | **30** | teste de pista (corridas t7 e t8) |
| `max_parede` | 35 | 35 | 60 e 40 testados e desfeitos |

**L₀ = 37,5 mm** (robô centrado à mão no corredor de 168 do labirinto oficial: E = 45, D = 30).
Conferência independente: face a face dos ToF laterais = 104 mm pelo paquímetro (52 ao centro); entre dois livros a 168 mm, L₀ = 30,5 (53,5 ao centro).
O arco à direita passou a começar com o frontal a 103 mm (eram 107 no começo do dia, com as medidas antigas).

## 3. Tabela das curvas (passo 5)

| Corrida | Mudança | A4 (dir.) | A2 (dir.) | B2 (dir.) | B3 (esq.) | Onde parou |
|:--|:--|:--|:--|:--|:--|:--|
| t1 | medidas novas | — | — | — | — | reinício por BROWNOUT na largada |
| t2 | idem | −90,2° ok | −89,8° ok | ok (arco + S) | travou 60,4° | C3 (l2,c1) |
| t3 | `max_parede` 60 | — | — | — | — | reinício por BROWNOUT na largada |
| t4 | idem | travou −43,1° | | | | A4 (largada encostada à direita, D=6: não conta) |
| t5 | idem | travou −36,0° | | | | A4 |
| t6 | `max_parede` 40 | travou −27,2° | | | | A4 |
| t7 | 35 + `folga_arco` 24 | travou −45,6° | | | | A4 |
| t8 | `folga_arco` 30 | −88,3° ok | −88,1° ok | ok (arco + S) | travou 59,2° | C3 (l2,c1) |

Detalhe das duas corridas que chegaram em B3 (passo 5, célula (l1,c1), rumo O):

| | tof antes (E/F/D) | início do arco | pose lateral da reta anterior | trava |
|:--|:--|:--|:--|:--|
| t2 | 259 / 188 / 22 | sem parede à frente, recuo fixo 104 mm | 20,9 mm à dir., rumo 10,4° | 60,4° (quina de dentro) |
| t8 | 247 / 183 / 23 | sem parede à frente, recuo fixo 104 mm | 16,2 mm à dir., rumo 3,6° | 59,2° (quina de dentro) |

A primeira célula onde a curva falha continua sendo **B3**, como em 30/11.

## 4. O que ficou provado e o que caiu

- **Suspeita 1 (medidas laterais) — CONFIRMADA.** Com 55,5, o robô centrado esperava ler 28,5 mm de uma parede só e lia 37,5 em média. Com 46,5, a reta A4→A2 (uma parede só) terminou a 1,1 e 0,4 mm do centro (passo 4, curvas 1 e 2). Ressalva: centrado, o ToF esquerdo lê ~15 mm a mais que o direito nas paredes do labirinto (nos livros a diferença era 5). Com só a parede esquerda à vista, sobra ~8 mm de erro.
- **Suspeita 2 (correção no teto) — CONFIRMADA como sintoma, mas subir o teto não ajudou.** Na t2 e na t8 a correção ficou em 11,7 mm em quase todas as retas, com a estimativa a 10–25 mm do centro. `max_parede` 60 (t5) e 40 (t6) não melhoraram a chegada e a curva de A4 passou a travar; voltou para 35.
- **Suspeita 3 (B3 classificada errado) — CONFIRMADA de novo.** Nas duas corridas que chegaram lá, o ToF direito leu 22–23 mm (perto da parede), menor que 150, então o firmware escolheu o arco com recuo fixo, sem referência, e bateu na quina de dentro (~60°). O robô nunca chegou centrado em B3.
- **O erro se acumula curva a curva** (observação do operador em t2 e t8, confirmada pelos logs): cada arco fecha 90° pelo giroscópio, mas o robô sai torto e fora do centro e a reta seguinte não consegue corrigir. Na t8: 7 mm fora depois da largada, 13 mm depois de A4, 25 mm depois de A2, 16–23 mm em B3.
- **A curva em A4 depende de onde o arco começa.** Com o arco começando a 87–96 mm do frontal ela travou na parede da frente (t5, t6, t7: o canto frontal esquerdo do chassi encostava, visto pelo operador). Com `folga_arco` 30 (início a 93–105 mm, recuo de 63 mm) as três curvas à direita passaram (t8). Com 18 ela também passou na t2, então a margem é pequena.
- **CAIU: "o ToF frontal lê a mais nas paredes deste labirinto".** Medido na parede: F = 55 com a frente a 58 mm, ou seja, o sensor lê 3 mm a menos (lado seguro).
- **CAIU: giro no lugar como alternativa.** `pivo d` girou 88,3° mas o canto encostou na parede (o canto fica a ~114 mm do eixo; o meio corredor tem 84).
- **Achado de hardware: roda esquerda dura.** Ver item 5. Com WD-40 melhorou (12:35), mas a roda travou no chão uma vez (12:30) e as curvas travadas mostram a roda esquerda andando mais do que o robô gira (150–260 mm a 27–46°, contra ~120 mm a 45° num arco bom). Patinação do pneu esquerdo (WD-40 escorrido?) é suspeita **não verificada**.
- **Achado de alimentação: BROWNOUT na largada** em 2 de 8 corridas (t1 e t3), com a bateria a 7,6–7,7 V em repouso. Os `andar` avulsos nunca derrubaram a placa.
- **Achado de sensor: a primeira leitura dos ToF depois de o robô ficar parado costuma vir errada** (0 ou 9999). Numa reta avulsa isso fez o robô parar com 0 mm ("parede à frente"). Ler `tof` uma vez antes de largar evita.

Lembrete: a corrida 2 de 30/11 está marcada como `PASSOU` no `corridas.csv` e no `RESULTADOS.md`, mas foi sucesso falso (o robô ficou empurrando a parede em A2 com as rodas patinando).

## 5. Onde o robô para hoje

Ele faz as três curvas à direita (A4, A2, B2) e morre na primeira à esquerda, em **B3**, porque chega lá 16–23 mm fora do centro e encostado à direita, o que faz o firmware escolher o arco com recuo fixo e bater na quina de dentro.

## 6. Linhas `/mesmo-assim`

Nenhum `/mesmo-assim` foi usado. Decisões do operador registradas (diário):
- Seguir sem motor reserva com a roda esquerda dura (WD-40 aplicado no motor esquerdo).
- Manter `largura_corredor` = 168 e trocar de labirinto em vez de gravar a largura do labirinto de parede fina.
- Testar o giro no lugar (`pivo d`); depois, não implementar o pivô.
- Encerrar o passo 4 com 2 de 3 curvas aprovadas e seguir para o passo 5.
- Seguir com a bateria a 7,6 V depois do segundo BROWNOUT.
- `max_parede` = 40 (pedido do operador) e `folga_arco` = 30 para o último teste.

## 7. O que fazer a seguir (do mais barato ao mais caro)

1. **Antes da apresentação:** bateria carregada, limpar os dois pneus com álcool e repetir o teste de rodas suspenso (`python t.py cmd "rodas" 20`). Ler `tof` uma vez antes de largar. Conferir `calib-ver` contra `resultados/calib_final_01_12.txt`.
2. **Repetir 3 corridas com a calib final** (`folga_arco` 30) para confirmar que A4–A2–B2 passam de forma repetível; só a t8 foi feita com ela.
3. **Isolar B3 à mão (passo 6 do roteiro, não feito hoje):** do centro e deslocado 15 mm para cada lado. Se passar do centro, o problema é só a chegada; se falhar do centro, ajustar `recuo_sem_parede` de 10 em 10 mm.
4. **Compensar a assimetria dos ToF laterais** (esquerdo lê ~15 mm a mais centrado): investigar montagem/ângulo do sensor esquerdo ou um offset por lado no firmware.
5. **Firmware (depois da apresentação):** rotina de alinhar e centralizar pela parede depois da curva (a "Tarefa 2" nunca implementada); é ela que impede o erro de se acumular. Junto, revisar o motor esquerdo (troca) e a alimentação da protoboard (capacitor no barramento para o BROWNOUT).
