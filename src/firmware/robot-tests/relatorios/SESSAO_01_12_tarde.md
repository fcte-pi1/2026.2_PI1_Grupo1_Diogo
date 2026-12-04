# Sessão de 01/12, fim da tarde — curva B3→C3, pivô e correção de ângulo

Continuação dos testes das curvas de 01/12, numa segunda máquina. O que veio antes:
- Manhã: [`SESSAO_01_12.md`](SESSAO_01_12.md).
- Início da tarde, na máquina anterior: [`CONTEXTO_TARDE_01_12.md`](CONTEXTO_TARDE_01_12.md).
- Cada leitura com o horário: [`diario_01_12.md`](diario_01_12.md), seção "Retomada à tarde — 2ª máquina".

## 1. Resumo em cinco linhas

1. **As três curvas à direita (A4, A2, B2) estão boas:** arco de −88,0° a −88,6° pelo giroscópio, nenhuma travou.
2. **O robô passa de B3.** A curva B3→C3 é uma *curva em S* (dois pivôs com uma diagonal no meio), porque os dois lados de B3 estão abertos.
3. **No 1º pivô da curva em S, a frente-esquerda do robô bate no poste de dentro da curva** (visto pelo operador e confirmado no log). O robô sai de B3 colado na parede oeste (D = 0–19 mm).
4. **As três corridas morrem em C3** (curva C3→C2 à esquerda). O arco começa por recuo fixo, porque não há parede à frente, e trava a 61–63° na quina de dentro.
5. **Ligar a correção de ângulo (`ajuste_fino`) fecha os ângulos em 90°, mas não muda o resultado.** O que derruba a corrida é a **posição lateral**, não o ângulo.

## 2. Estado do robô

- **Firmware:** `7db1600-dirty`, gravado na máquina anterior, com `trimMaxDeg = 0` forçado em `loadCalibration()`. **Esta alteração não foi commitada** e não existe no repositório. Ver o contexto da tarde, seção 3.3.
- **Calibração:** igual à calibração final da manhã. Está em `resultados/calib_inicio_tarde2_01_12.txt` (`tof_lado_ao_centro` 46,5, `eixo_ate_tof_frente` 100, `folga_arco` 30, `ajuste_fino_max` 0).
- **Nenhuma chave do `calib` ficou alterada no fim.** Na t3, `ajuste_fino_max=15` valeu só até o reboot seguinte; o firmware voltou a forçar 0, conferido com `calib-ver`.
- **Bateria:** ~7,4 V sob carga na última corrida (7,58 V às 16:24). Ela foi para carregar.

## 3. Linha do tempo

| Hora | O que foi feito |
|:--|:--|
| ~17:55 | Python 3.12, `bleak` e `websockets` instalados nesta máquina. A ponte BLE conectou de primeira, sem o problema de cache GATT da máquina anterior. |
| 18:00 | `calib-ver`, salvo como ponto de partida. |
| 18:02 | **t1:** ajuste fino desligado, largada E=48 D=42. FALHA em C3. |
| 18:07 | **t2:** igual à t1, para medir a curva B3→C3 (o operador suspeitava do pivô), largada E=49 D=43. FALHA em C3. |
| ~18:12 | `calib ajuste_fino_max=15`: correção ligada no arco **e** no pivô. Ligar só no pivô exige código, e esta máquina não tem o ESP-IDF. |
| 18:17 | **t3:** ajuste fino ligado, largada E=52 D=36. FALHA em C3. |
| ~18:19 | Reboot: `ajuste_fino_max` voltou a 0. Robô desligado para carregar. |

> **Atenção aos nomes dos logs:** os arquivos `PROTO-4x4-01-12-tarde_t1/t2/t3.log` deste pacote são as corridas desta
> máquina. A "t1" citada no `CONTEXTO_TARDE_01_12.md` (a que passou de B3 e errou o mapa em C3) é **outra corrida**, e o
> log dela ficou na máquina anterior.

> **Como ler o log:** a linha `nav: passo N` é escrita **depois** do movimento daquele passo. As manobras que aparecem
> entre `nav: passo 4` e `nav: passo 5` pertencem ao passo 5 (B3→C3). Uma primeira leitura desta sessão errou isso e
> atribuiu a falha a B3; o diário já tem a correção.

## 4. Resultados por corrida

| | t1 (sem ajuste) | t2 (sem ajuste) | t3 (com ajuste) |
|:--|:--|:--|:--|
| Arcos à direita A4 / A2 / B2 | −88,6 / −88,4 / −88,0 | ≈ −88,3 | −88,4−1,5 / −88,3−2,1 / −88,2−1,7 → ≈ −90 |
| Reta A4→A2: eixo, rumo | 28,0 mm dir., 5,6° | — | 29,9 mm dir., 4,6° |
| Curva em S em B3: 1º pivô (alvo 70°) | 67,3° | 69,0° | 68,5° |
| Giro durante a diagonal de 82 mm | 0,6° | 0,7° | **8,5°** (raspou) |
| 2º pivô (alvo) | 16,0° (18) | 12,1° (14) | 8,0° (11) + ajuste 2,4° |
| **Total relativo ao corredor** | **≈ 88,0°** | **≈ 88,1°** | **≈ 89,7°** |
| ToF direito ao sair de B3 | 19 mm | 10 mm | **0–3 mm** |
| Reta B3→C3: eixo, rumo, giro | — , 1,0° | 12,2 mm dir., **9,2°**, 5,7° | 14,3 mm dir., **9,4°**, 4,9° |
| Chegada em C3 (antes do arco) | 7,5 mm dir. | 25,8 mm dir. | 32,1 mm dir. |
| Arco C3→C2 (esquerda, recuo fixo 104 mm) | travou a 61,0° | travou a 61,2° | travou a 62,7° |
| Resultado | FALHA, 6 passos, 8 células | igual | igual |

O "total relativo ao corredor" soma o rumo de entrada em B3 (`headingResidualDeg_`, de 2 a 6° para a esquerda), que o
firmware desconta no 2º pivô ([Drv8833MotionAdapter.cpp:807-808](../../src/adapters/Drv8833MotionAdapter.cpp)). O
alvo do 2º pivô aparece arredondado no log, então os totais valem com ±0,5°.

## 5. O que ficou provado

1. **O pivô para sempre 1–3° antes do alvo.** O freio corta o motor 4° antes (`freio_pivo = 4,0`) e o robô só desliza
   mais 1,5–2,5°: no log, `parou=66,0–66,1` e `final=67,3–69,0`. O 2º pivô sofre o mesmo, então a curva em S fecha
   ~88° sem o ajuste fino. O erro é constante e para o mesmo lado.
2. **O toque é no 1º pivô, com a frente-esquerda** (operador: "frente-esquerda, durante o pivô"). No log da t3, o ToF
   esquerdo lê `E=0 (perto)` logo depois do 1º pivô e a diagonal gira 8,5° sozinha. É o mesmo canto que encostava nos
   arcos travados de manhã.
3. **B3 não tem parede dos lados.** O robô entra nela sem estimativa lateral (`pose lateral: (sem estimativa)`),
   trazendo o desvio das retas anteriores. O plano da curva em S tem folga de **8,4 mm** e supõe erro de chegada de até
   **10 mm** (`giro_s_incerteza`). O robô chega com 15–30 mm de desvio.
4. **A correção pelas paredes fica no teto em todas as retas** (`correcao 11,7 mm`; o termo `termo 50ms` vale 116 ×
   0,1 mm o trecho inteiro). Na reta A4→A2, com uma parede só à esquerda, o ToF esquerdo lê 62–65 mm. Centrado, este
   labirinto lê ~45–48. O robô anda uns 15–20 mm à direita e não consegue voltar.
5. **A correção de ângulo funciona** (t3: os arcos e o S fecham ≈ 90°), **mas não resolve.** A posição na chegada a C3
   ficou igual ou pior (32 mm), e o arco travou no mesmo ângulo.

## 6. O que ficou descartado

- **"O pivô é o problema por não fazer 90°":** descartado como causa principal. O pivô erra ~2°, mas na t2 o robô girou
  mais 5,7° **na reta** B3→C3 do que na curva. E com o ajuste ligado (≈ 90° exatos) a falha em C3 foi idêntica.
- **"A correção de ângulo (ajuste fino) piora as curvas":** nesta sessão ela não piorou nem melhorou o resultado.
  Segue válido o defeito de código apontado no contexto da tarde: no **arco**, `trimArc` ignora o rumo de entrada. Na
  **curva em S** ele está certo, porque `openCellTurn` soma `residualBefore` a `lastTurnDeg_` antes de chamar
  `trimArc` ([Drv8833MotionAdapter.cpp:819-821](../../src/adapters/Drv8833MotionAdapter.cpp)).

## 7. Pontos do código para quem analisar

- **`openCellTurn`**, a curva em S ([Drv8833MotionAdapter.cpp:708](../../src/adapters/Drv8833MotionAdapter.cpp)): a
  posição do eixo antes do pivô sai de `kHalfCorridorMm − eixo_ate_tof_frente − frontal`, com
  `kCorridorWidthMm = 168` **fixo no código** ([RobotParameters.hpp:41](../../include/domain/RobotParameters.hpp)), não
  com `largura_corredor` do `calib`. Neste labirinto, E+D com o robô centrado dá 85–90 mm. Com `tof_lado_ao_centro`
  46,5, isso indica um corredor de ~180–183 mm; **a largura não foi medida com trena.**
- **`trimArc`** ([Drv8833MotionAdapter.cpp:1596](../../src/adapters/Drv8833MotionAdapter.cpp)): é a mesma função
  para o arco (linhas 1686 e 1837) e para o S (linha 821). Ligar só para o pivô exige um parâmetro ou uma flag.
- **Pivô e freio:** `pivotConfig()` usa `freio_pivo` como tolerância; daí vem a parada 4° antes.

## 8. Próximos passos, do mais barato ao mais caro

1. **`giro_s_incerteza` 10 → 20**, pelo `calib`. Ataca o toque no pivô: o planejador passa a deixar mais distância das
   quinas. Primeiro, com o robô parado, conferir a linha `plano da curva em celula aberta ... folga ... (ok)`. Se
   aparecer `NENHUM MOVIMENTO CABE`, desfazer, porque o robô voltaria ao arco em B3. Depois, três corridas.
   **Desfazer** se ainda encostar, se passar a encostar do outro lado ou se C3 piorar.
2. **`freio_pivo` 4,0 → 2,5**, pelo `calib`. Ataca os ~2° que faltam em cada pivô. **Desfazer** se o pivô passar do
   alvo ou oscilar.
3. **`max_parede` 35 → 60**, pelo `calib`. Ataca a chegada deslocada (correção no teto). De manhã piorou a curva de A4,
   mas com outra configuração (ajuste fino ligado, `folga_arco` diferente). **Desfazer** se serpentear ou se A4 travar.
4. **Medir com trena a largura livre do corredor.** Se não for 168, gravar `largura_corredor` e avaliar se
   `kCorridorWidthMm` deve vir do `calib` (código).
5. **Código, depois da apresentação:** `trimArc` descontando o rumo de entrada no arco; opção de ajuste fino só no
   pivô; rotina de alinhar e centralizar pela parede depois da curva ("Tarefa 2"); motor esquerdo (continua duro);
   commitar ou desfazer a alteração `TESTE 01/12` do `main.cpp`.

Uma chave por vez, três corridas por valor, com o critério de desfazer dito antes.

## 9. Conteúdo do pacote

| Arquivo | O que é |
|:--|:--|
| `LEIA-ME.md` | este relatório |
| `relatorios/SESSAO_01_12.md` | relatório da manhã |
| `relatorios/CONTEXTO_TARDE_01_12.md` | passagem do início da tarde (máquina anterior) |
| `relatorios/diario_01_12.md` | diário com cada leitura e horário (manhã + tarde) |
| `resultados/logs/corridas/PROTO-4x4-01-12-tarde/*_t1..t3.log` | log completo de cada corrida desta sessão |
| `resultados/corridas.csv` | métricas de todas as corridas (as três últimas linhas são estas) |
| `resultados/RESULTADOS.md` | resumo acumulado gerado pela suíte |
| `resultados/calib_*.txt` | calibração no início da manhã, no fim da manhã e no início desta sessão |
| `resultados/log_robo.txt`, `ponte.out`, `telemetria.jsonl` | log bruto do robô, da ponte BLE e telemetria desta máquina |
| `CLAUDE.md` | roteiro do dia (regras e chaves do `calib`) |
