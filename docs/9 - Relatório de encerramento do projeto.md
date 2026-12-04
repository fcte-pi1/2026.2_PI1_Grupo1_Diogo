# Relatório de encerramento do projeto

**Projeto:** Rato Borrachudo · **Disciplina:** Projeto Integrador 1 (UnB/FCTE), 2026/2 · **Grupo:** 1 · **Orientador:** Prof. Diogo Caetano Garcia

## Sumário

- [Equipe](#equipe)
- [Resumo executivo](#resumo-executivo)
   - [Como o Rato Borrachudo foi construído](#como-o-rato-borrachudo-foi-construído)
   - [Tecnologias](#tecnologias)
- [Discussão de resultados](#discussão-de-resultados)
   - [Planejado x realizado](#planejado-x-realizado)
   - [Resultados técnicos e evidências](#resultados-técnicos-e-evidências)
   - [Resultados da apresentação final](#resultados-da-apresentação-final)
   - [Por que a navegação falhou](#por-que-a-navegação-falhou)
   - [Prazos](#prazos)
   - [Consolidação financeira](#consolidação-financeira)
   - [Escopo](#escopo)
   - [Gestão e equipe](#gestão-e-equipe)
   - [Lições aprendidas](#lições-aprendidas)
   - [Recomendações para projetos futuros](#recomendações-para-projetos-futuros)
   - [Questões em aberto](#questões-em-aberto)
   - [Registros](#registros)
- [Conclusões](#conclusões)

## Equipe

Integrantes do Grupo 1, com a área de atuação definida no [Termo de Abertura do Projeto](<1 - TAP.md>). Orientador: Prof. Diogo Caetano Garcia.

| Nome completo | Matrícula | Área |
|---|---|---|
| Gustavo Oki de Freitas Rodrigues Leite | 231034716 | Gerente Geral |
| Samuel Nogueira Caetano | 231027186 | Gerente de Software |
| Matias Cantuária Marin | 251026210 | Gerente de Eletrônica (Hardware) |
| Gabriel Côrtes de Sousa | 251009158 | Gerente de Estruturas |
| Mateus Fernandes Dantas | 251026248 | Gerente de Energia |
| Alice Rodrigues Mariano | 242004475 | Software |
| Davi Carneiro de Moura | 241012187 | Estruturas |
| Eduardo Oliveira Valadares | 231026311 | Estruturas |
| Gabriel de Araújo Cotrim | 242004662 | Hardware |
| Gabriel Escramin Lourenço | 251039569 | Energia |
| João Paulo da Silva Pereira | 241025784 | Estruturas |
| Kaleb de Souza Macedo | 231026975 | Energia |
| Kelyton de Lucas Moraes Santos | 241012033 | Hardware |
| Lucas Alves Oliveira dos Santos | 231027159 | Software |
| Natan José França | 241011537 | Software |
| Rafael Costa Carvalho | 251015262 | Estruturas |
| Renan Batista Gonçalves Pariz | 222006392 | Hardware |
| Ricardo Eduardo da Silva Leal | 242015405 | Hardware |
| Thiago Viriato Accioly | 231029340 | Energia |

## Resumo executivo

O Rato Borrachudo é um *micromouse* autônomo desenvolvido por uma equipe de 19 estudantes, organizada nas quatro frentes de engenharia da disciplina (Estruturas, Energia, Hardware e Software). O [Termo de Abertura do Projeto](<1 - TAP.md>) definiu três objetivos: (1) um robô capaz de resolver, sem intervenção humana, os labirintos 4×4, 8×4 e 12×4 do desafio, dentro do limite de 16,5 cm × 16,5 cm e de 10 minutos por tentativa; (2) a integração das quatro frentes em um único produto; e (3) um sistema web de telemetria em tempo real, com persistência dos resultados em banco de dados. O projeto foi executado entre 02/09/2026 e 02/12/2026.

Os [requisitos](<2 - Requisitos.md>) foram consolidados em 157 itens (99 funcionais e 58 não funcionais), priorizados pelo método MoSCoW e rastreados por *issue* até casos de teste. A frente de Software respondeu por 100 deles (63,7%).

### Como o Rato Borrachudo foi construído

O trabalho foi dividido em quatro frentes, cada uma com um gerente, sob uma gerência geral:

- **Estruturas:** chassi, fixação dos motores, rodas, suporte da bateria e dos sensores, e a pista de testes 4×4.
- **Energia:** bateria, carregamento, armazenamento seguro e planejamento financeiro do grupo.
- **Eletrônica:** microcontrolador, sensores, ponte H, regulação de tensão, chave DIP e buzzer, com os ensaios de bancada.
- **Software:** *firmware* de navegação e de diagnóstico, ponte Bluetooth e sistema web (*backend*, banco de dados e painel).

O projeto seguiu os blocos da disciplina: projeto conceitual de cada frente ([4.1](<4.1 - Projeto conceitual de estruturas.md>), [4.2](<4.2 - Projeto conceitual de energia.md>), [4.3](<4.3 - Projeto conceitual de hardware.md>) e [4.4](<4.4 - Projeto conceitual de software.md>)), construção, testes de cada frente (7.1 a 7.4), integração no robô montado e apresentação. O *firmware* foi escrito em arquitetura hexagonal, com o núcleo de navegação independente do hardware, o que permitiu desenvolver e testar mapeamento, odometria e telemetria no computador antes de o robô ficar pronto. Todo o trabalho ficou no GitHub, com *issues*, revisão por *pull request*, integração contínua e a documentação na pasta `docs/`. Na fase de integração, cada corrida no robô passou a gerar log de diagnóstico, métricas e configuração em uso, guardados em `src/firmware/robot-tests/`.

![Diagrama de blocos do hardware: bateria, chave geral, INA219, MP1584, ESP32-S3, três sensores ToF, sensor inercial, ponte H DRV8833 e os dois motores N20 com encoder](figs/projeto_conceitual_hardware/diagrama_blocos.jpeg)

*Figura 1 – Diagrama de blocos do hardware. Fonte: `docs/figs/projeto_conceitual_hardware/diagrama_blocos.jpeg`.*

![Rato Borrachudo montado na versão final, com o chassi v3, a eletrônica em duas protoboards e a ESP32-S3 no quadro superior](../mec/fotos/montado_v3.jpg)

*Figura 2 – Robô montado na versão final (chassi v3 e eletrônica em protoboard). Fonte: `mec/fotos/montado_v3.jpg`.*

### Tecnologias

| Frente | Principais tecnologias |
|---|---|
| Estruturas | Chassi em PETG impresso em 3D (três versões; a final com 120 × 100 × 60 mm e quadro superior para a segunda protoboard), modelado em CAD; rodas StickyMAX S20 de 32 mm e roda boba W420; abraçadeiras impressas para os motores; bateria presa com velcro; pista 4×4 em MDF com laterais de isopor |
| Energia | Bateria LiPo 2S de 7,4 V e 1500 mAh, carregador balanceador B3, monitoramento por CellMeter |
| Eletrônica | ESP32-S3-DevKitC-1 (N16R8), três sensores ToF VL53L1X (I²C), unidade inercial compatível com o MPU-6050, medidor INA219, dois motores N20 com *encoder*, ponte H DRV8833, conversor MP1584, chave DIP de 3 vias e buzzer, montados em protoboard |
| *Firmware* | C++17 sobre ESP-IDF 5.3 e FreeRTOS, em arquitetura hexagonal; Flood Fill; controle de reta por *encoder*, giroscópio e paredes; três manobras de 90° (arco, giro no lugar e curva em S); 51 parâmetros de calibração por comando remoto; *firmware* de diagnóstico; GoogleTest no computador |
| Sistema web | Ponte BLE → WebSocket em Python (`bleak` e `websockets`); *backend* em Node.js 22 com TypeScript, Fastify e PostgreSQL 16; painel em React 19, Vite, Zustand e uPlot; testes com Vitest, Testcontainers e Playwright; Docker Compose e GitHub Actions |

**Resultados obtidos.** Na apresentação final de 02/12/2026, o robô fez três tentativas em cada uma das três pistas oficiais, nove no total, e não concluiu nenhum percurso. No 12×4, a primeira pista da apresentação, chegou apenas ao início do trajeto; no 8×4, chegou até a metade da pista; no 4×4, chegou perto do final nas três tentativas. O melhor resultado do projeto ocorreu em 21/11, quando o robô completou a serpentina 4×4 quatro vezes seguidas, em cerca de 52 segundos, mas esse desempenho não sobreviveu à remontagem do hardware na semana seguinte. A telemetria das tentativas chegou ao painel e ao banco sem perda de eventos. O custo realizado foi de R$ 1.400,76, cerca de 14% acima do planejado.

Em síntese, o objetivo de telemetria e persistência foi atingido, a integração das frentes foi alcançada no produto, mas os testes formais de integração não puderam ser realizados na data prevista, e o objetivo principal, resolver os labirintos, não foi atingido. A causa da falha de navegação foi identificada e medida: o robô acumula erro lateral nas curvas e, na apresentação, correu com uma folga de arco 12 mm menor que a validada na véspera.

## Discussão de resultados

Esta seção compara o que foi planejado com o que foi efetivamente entregue e registra as lições aprendidas para que os erros e problemas encontrados não se repitam em projetos futuros.

### Planejado x realizado

| **Item** | **Planejado** | **Realizado** |
|:------:|-----------------|---------------|
| Objetivos | Resolver os labirintos 4×4, 8×4 e 12×4 sem intervenção, idealmente na primeira tentativa; integrar as quatro frentes em um produto; e exibir e armazenar a telemetria em tempo real. | **Navegação: não atingido.** O robô fez três tentativas em cada pista oficial e não concluiu nenhuma: chegou ao início do 12×4, à metade do 8×4 e perto do final do 4×4. **Integração: atingido no produto**, mas sem os testes formais de integração, que não puderam ser feitos porque a ESP32 tinha queimado. **Telemetria: atingido**, com as tentativas transmitidas e gravadas sem perda de eventos. |
| Prazos | De 02/09 a 02/12/2026, com construção e testes das frentes até 26/10 e integração de 27/10 a 23/11. | Iniciação, planejamento e testes das frentes cumpriram as datas. A integração atrasou: a eletrônica foi remontada entre 23 e 28/11, e as sessões de pista decisivas ficaram para 30/11 e 01/12. A apresentação ocorreu na data prevista. |
| Orçamento | R$ 1.231,04 (Hardware R$ 799,04, Estruturas R$ 277,00, Energia R$ 155,00; Software sem custo). | R$ 1.400,76, estouro de R$ 169,72 (≈ 13,8%), todo na Eletrônica, por reposição de duas placas de microcontrolador, do INA219 e de uma ESP de reserva. |
| Escopo | Chassi com tampa da bateria; eletrônica soldada em placa perfurada com LEDs e botão externo; 7 sensores ToF no TAP; 100 requisitos de *software* em quatro subsistemas. | Tampa substituída por velcro; eletrônica em protoboard, sem LEDs e com botão BOOT; 3 sensores ToF; *software* quase todo entregue, exceto a anulação pelo operador (RF96), e o código final ficou fora do ramo principal. |
| Gestão e equipe | Dividir o trabalho entre as quatro frentes, com gerentes por área, e coordenar pelo GitHub Projects. | Requisitos, EAP, cronograma e *issues* organizaram o trabalho, mas o quadro não foi atualizado durante a execução. Na [avaliação de desempenho da equipe](<8 - Avaliação de desempenho.md>), 12 integrantes ficaram com **+++++**, incluindo os cinco gerentes, 4 com **+++** e 3 com **+**. |

**Marcos da disciplina**

| **Marco** | **Entrega** | **Data prevista** | **Realizado** |
|:------:|-------------|:-----------------:|---------------|
| AP2 | Termo de Abertura do Projeto | 09/09/2026 | Concluído no prazo |
| AP3 | Requisitos | 14/09/2026 | Concluído no prazo |
| AP4 | Estrutura Analítica do Projeto | 16/09/2026 | Concluído no prazo |
| AP5 | Projetos conceituais das quatro frentes | 28/09/2026 | Concluído no prazo |
| AP6 | Cronograma e orçamento | 30/09/2026 | Concluído no prazo |
| AP12 | Testes de estrutura, energia, hardware e software (7.1 a 7.4) | 26/10/2026 | Documentos entregues; os ensaios de motores e do conversor foram feitos no próprio dia 26/10 |
| AP18 | Testes de integração (7.5) | 23/11/2026 | Não realizado: no dia dos testes de integração, a falha de solda tinha queimado a ESP32 e o robô não conseguia andar nem ser apresentado; por isso o documento [7.5](<7.5 - Testes de integração.md>) segue com o modelo em branco |
| APT | Apresentação do produto | 02/12/2026 | Apresentado na data; nenhum dos três labirintos concluído |
| AP20 | Avaliação de desempenho e relatório de encerramento | 04/12/2026 | Avaliação fechada em 03/12; relatório concluído e aprovado pelos gerentes em 04/12 |

O detalhamento de cada item está nas seções a seguir. O planejamento de referência está no [TAP](<1 - TAP.md>), no [cronograma](<5 - Cronograma.md>) e no [orçamento](<6 - Orçamento.md>).

### Resultados técnicos e evidências

| Frente ou subsistema | Resultado registrado | Contexto |
|---|---|---|
| Estrutura | Chassi final com 120 × 100 × 60 mm, dentro do limite de 16,5 cm; estabilidade, fixações, folga das rodas e passagem de fios aprovadas; centro de gravidade da v3 dentro do triângulo de apoio. | Testes 1.1 a 1.9, com a tampa da bateria reprovada (1.6). A pista 4×4 ficou com paredes de 6 mm, metade dos 12 mm oficiais. |
| Energia | Bateria reconhecida e carregada de 8,03 V para 8,40 V, com células balanceadas em cerca de 4,15 V e 4,09 V. | Testes 2.1 a 2.3, em 22/10. |
| Eletrônica | Dezesseis ensaios de bancada concluídos até 26/10; erro dos sensores ToF entre 0,1 e 2,0 mm; *encoders* com 285 pulsos por volta, medidos na placa em 04/11 (o valor de 360 do relatório de hardware não se confirmou); saída do MP1584 em 4,92 V sob carga. | Ensaios com rodas suspensas. Na integração, a montagem soldada falhou e a eletrônica foi remontada em protoboard. |
| *Firmware* | 104 de 104 testes de lógica, com 93,0% de cobertura, e 26 de 26 no contrato com o *backend*; laço de controle médio de 3,2 ms e pior caso de 7,0 ms; zero erros de barramento I²C nas corridas de 02/12. | Suítes de outubro e relatórios de saúde das corridas. Nenhuma das 76 corridas instrumentadas parou por erro de *software*, de rota, de sensor ou de comunicação. |
| *Backend* e banco | 377 testes unitários (91,7% de cobertura), 44 de integração com PostgreSQL real e 46 de sistema. | Suítes de outubro. A anulação pelo operador (RF96) não foi entregue. |
| Painel | 276 testes unitários e de componentes (88,3% de cobertura) e 56 testes E2E em cada navegador (Chromium e Firefox). | Algumas metas de desempenho só foram medidas com o *backend* simulado. |
| Telemetria com o robô real | As tentativas oficiais chegaram ao painel e ao banco sem perda de eventos; a tentativa t11 gerou 639 mensagens do protocolo. | Nos testes de bancada de outubro, 4% a 6% das notificações BLE se perderam, nunca as de célula. |

![Painel ao vivo exibindo uma corrida da ESP32-S3 em bancada: labirinto 4×4, status Concluída, cronômetro, velocidade média, células, tensão, corrente e potência](figs/testes_software/painel_ao_vivo_esp32s3.png)

*Figura 3 – Painel web ao vivo recebendo a telemetria do robô pela ponte BLE. Fonte: `docs/figs/testes_software/painel_ao_vivo_esp32s3.png`.*

Os resultados detalhados estão nos relatórios de [Estruturas](<7.1 - Testes de estrutura.md>), [Energia](<7.2 - Testes de energia.md>), [Hardware](<7.3 - Testes de hardware.md>), [Software](<7.4 - Testes de software.md>) e [Integração](<7.5 - Testes de integração.md>), e o relato completo da frente de *software* está no [9.4 - Relatório de encerramento de software](<9.4 - Relatório de encerramento de software.md>).

### Resultados da apresentação final

| Pista (ordem do dia) | Tentativas | Resultado | Até onde chegou |
|---|:---:|---|---|
| 12×4 | 3 | Não concluiu | Apenas o início do trajeto |
| 8×4 | 3 | Não concluiu | Metade da pista |
| 4×4 | 3 | Não concluiu | Perto do final do trajeto, nas três tentativas |

O desempenho piorou com o tamanho do labirinto, o que é coerente com o acúmulo de erro lateral descrito abaixo: quanto mais curvas o percurso exige, maior a chance de o robô chegar a uma delas fora do centro. O 8×4 e o 12×4 foram enfrentados pela primeira vez na apresentação, porque a equipe só construiu pistas 4×4. O 12×4 tinha sido exercitado apenas em simulador, para validar o painel.

![Labirinto de testes 4×4 construído pela equipe](../mec/fotos/labirinto.jpeg)

*Figura 4 – Primeira pista de testes 4×4 da equipe, com paredes de 6 mm em vez dos 12 mm oficiais. Fonte: `mec/fotos/labirinto.jpeg`.*

![Segunda pista de testes 4×4, montada conforme o labirinto do slide dos professores](figs/pista_4x4_modelo_professores.jpeg)

*Figura 5 – Segunda pista de testes 4×4 da equipe, montada com base no labirinto apresentado no slide dos professores. Fonte: `docs/figs/pista_4x4_modelo_professores.jpeg`.*

### Por que a navegação falhou

Os registros instrumentados da apresentação (série `OFICIAL-02-12`, tentativas t8 a t17, com log de diagnóstico, telemetria e métricas) mostram como cada corrida terminou:

| Desfecho registrado | Corridas | Observação |
|---|:---:|---|
| Arco travado na primeira curva | t8, t13, t15, t16, t17 | Primeira curva aprovada três vezes na véspera; travou com a folga reduzida. |
| Arco travado em curva sem parede frontal | t10, t11 | As três curvas com parede frontal fecharam a 88,9°. |
| Ré com desvio de cerca de 10° após partida espelhada | t9, t12 | O robô leu a borda do lado oposto, concluiu que o destino era um beco sem saída e tentou sair do labirinto 8 e 11 vezes. |
| Corrida de calibração | t14 | Fora da contagem oficial. |

Todas essas corridas aparecem nos registros com o labirinto configurado como 4×4, e o `corridas.csv` traz, logo antes delas, uma corrida configurada como 12×4 (t6) e uma como 8×4 (t7). Por isso não é possível associar cada registro a uma das três pistas da apresentação, e a análise abaixo vale para o comportamento do robô nas curvas, independentemente da pista. O diário de 02/12 ajuda a explicar a causa 2: ele registra que as medidas validadas em 01/12 se perderam numa regravação do *firmware* e que uma nova regravação, com apagamento total da memória às 15h45, apagou outra vez a calibração, pouco antes das corridas t8 a t17.

A falha não foi de lógica nem de cálculo do giro, e sim de posição. A sequência de curva do *firmware* corrige o ângulo pelo giroscópio, mas não tem nenhum passo que use as paredes para recentralizar o robô no corredor depois da manobra. O levantamento de Software identificou, com medições, quatro causas:

1. **Erro lateral acumulado.** Cada arco fecha 90°, mas deixa o robô alguns milímetros fora do centro. Em 01/12, o desvio passou de 7 mm na partida para 13 mm após a 1ª curva e 25 mm após a 2ª. Acima de cerca de 25 mm, o arco não tem folga para contornar a quina interna e trava. A centralização pelas paredes durante a reta atingiu seu teto de correção em praticamente todas as retas das sessões finais.
2. **Configuração diferente da validada.** Em 02/12, o robô correu com folga de arco de 20 mm e distância do sensor lateral ao centro de 50,0 mm, em vez dos 30 mm e 46,5 mm validados em 01/12. Com isso, cada arco começou a 91 mm da parede, e não a 103,2 mm, ou seja, 12 mm mais perto da quina.
3. **Arco sem parede frontal.** Quando não há parede à frente, o *firmware* recua um valor fixo, sem referência. Foi o que travou t10 e t11, a 32,0° e 35,6°.
4. **Ré sem correção de rumo.** Em t9 e t12, o desvio cresceu até 12,5° e 16,6° nas manobras de ré. Acima de 8°, o *firmware* desliga a estimativa lateral por segurança.

Três hipóteses alternativas foram descartadas por medição: não é erro de ângulo (com a correção de ângulo ativada, as curvas fecharam em 90° e o robô parou no mesmo ponto), não se resolve aumentando o teto da centralização lateral (a primeira curva passou a travar) e não se resolve trocando o arco pelo giro no lugar (o canto do chassi, a cerca de 114 mm do eixo, encosta na parede, pois o meio corredor tem 84 mm). Fatores de hardware agravaram o quadro: o motor esquerdo, roda externa em toda curva à direita, partia com 2,2 V contra 0,6 V do direito e é o primeiro a atingir o teto de 7,5 V; os sensores laterais têm assimetria de cerca de 15 mm; e a corrente de travamento dos motores excede o limite contínuo do driver, condição não exercitada em bancada.

Na raiz de tudo esteve a qualidade dos dados sobre o próprio robô. O *firmware* operou de 30/11 até a manhã de 01/12 com as medidas físicas do robô anterior (sensor lateral a 55,5 mm do centro, quando o real era 46,5 mm). Corrigir seis medidas, sem alterar código, reduziu o desvio ao fim da reta de 25–38 mm para 1,1 e 0,4 mm. O mesmo tipo de erro já tinha derrubado 25 corridas em 20/11.

### Prazos

| Fase ou entrega | Planejado | Realizado |
|---|---|---|
| F1 Iniciação | 02/09 a 09/09 | Concluída no prazo, com o TAP em 09/09. |
| F2 Planejamento | 10/09 a 30/09 | Concluída no prazo: requisitos em 14/09, projetos conceituais em 28/09, cronograma e orçamento em 30/09. |
| E3 Construção e testes das frentes | 01/10 a 26/10 | Concluída no prazo. Primeira impressão do chassi em 08/10, dois dias antes do previsto; testes de energia em 22/10; testes de estrutura e os dezesseis ensaios de hardware até 26/10, com os de motores e conversor feitos no dia em que chegou o driver retido pela paralisação dos Correios. |
| E4 Integração | 27/10 a 23/11 | Atrasada. Chassi integrado à eletrônica em 26/10; montagem soldada com falhas de contato em novembro; 25 corridas perdidas em 20/11 e quatro serpentinas completas em 21/11; queima do microcontrolador e remontagem em protoboard entre 23 e 28/11; chassi v3 impresso em 25/11; sessões decisivas em 30/11 e 01/12, a última encerrada às 18h19 da véspera da apresentação. Os testes de integração não foram realizados: na data prevista, a falha de solda tinha queimado a ESP32 e o robô não conseguia andar. |
| F4 Encerramento | 24/11 a 04/12 | Apresentação em 02/12, na data prevista; avaliação de desempenho fechada em 03/12; este relatório em 04/12. |

O [cronograma](<5 - Cronograma.md>) exportado em 30/09 mostra F3 e F4 com 0% de execução porque o quadro do GitHub Projects não foi atualizado durante a execução. As datas acima vêm dos levantamentos das frentes e dos registros de teste.

O atraso da integração teve três origens: a dependência de componentes enviados pelos Correios, as falhas da montagem soldada, que consumiram novembro e a semana reservada à integração, e a necessidade de uma terceira versão do chassi para a segunda protoboard. O diagnóstico de 01/12 localizou a causa da falha de navegação, mas não houve tempo de implementar a correção antes da apresentação.

### Consolidação financeira

O planejamento financeiro foi consolidado pelo gerente de Energia, Mateus Fernandes. O [documento de orçamento](<6 - Orçamento.md>) registra um previsto de R$ 1.116,36; a diferença para o valor abaixo vem sobretudo do excedente de R$ 100,00 destinado ao Hardware, que ainda não foi registrado nesse documento.

| Frente | Previsto | Realizado |
|---|---:|---:|
| Hardware | R$ 799,04 (R$ 699,04 + R$ 100,00 de excedente) | Compras do plano original, mais R$ 192,72 em gastos adicionais |
| Estruturas | R$ 277,00 | Compras do plano original |
| Energia | R$ 155,00 | Compras do plano original |
| Software | R$ 0,00 | R$ 0,00 (apenas ferramentas gratuitas) |
| Compras do plano original | — | R$ 1.208,04 (não discriminado por frente) |
| **Total** | **R$ 1.231,04** | **R$ 1.400,76** |
| Valor aproximado por integrante (19) | R$ 64,79 | R$ 73,72 |

| Gasto adicional | Responsável pela compra | Valor |
|---|---|---:|
| ESP32-S3 de reserva, a quinta unidade usada no projeto | Kaleb Macedo (comprada dele por Samuel Caetano) | R$ 70,00 |
| Recompras após a falha da montagem soldada, incluindo as placas de microcontrolador e o INA219 substituídos | Gabriel Cotrim | R$ 122,72 |
| **Total adicional** | | **R$ 192,72** |

Das compras previstas sobraram R$ 23,00 (R$ 1.231,04 menos R$ 1.208,04), de modo que o estouro líquido foi de R$ 169,72, cerca de 13,8% acima do planejado. Todo o gasto adicional se concentrou na Eletrônica, que também ultrapassou o teto de R$ 700,00 do documento de orçamento. Ele decorreu da perda de duas placas de microcontrolador, uma pela falha do INA219 e outra por defeito interno confirmado pelos técnicos do laboratório, e da recompra do INA219. A divisão do valor realizado por frente não foi levantada e deve ser registrada no documento de orçamento.

### Escopo

As mudanças de escopo foram, em geral, reduções ou substituições justificadas por custo e disponibilidade, por resultados de teste ou pela recuperação do robô após a falha da montagem soldada:

| Frente | Planejado | Realizado | Motivo |
|---|---|---|---|
| Estruturas | Chassi com tampa da bateria; pista em MDF/balsa com paredes de 12 mm | Tampa excluída e bateria fixada com velcro; v3 com quadro superior para a segunda protoboard; motores com abraçadeiras impressas; pista em MDF e isopor com paredes de 6 mm | Tampa reprovada no teste 1.6; eletrônica precisou de mais espaço; enforca-gatos não seguraram os motores; material disponível |
| Energia | LiPo 2S de 700 a 1100 mAh | LiPo 2S de 1500 mAh | A bateria de 1100 mAh não foi encontrada; a de 1500 mAh era mais barata |
| Eletrônica | ESP32 de 30 pinos, 7 sensores ToF, MPU-6050; montagem soldada, dois LEDs e botão externo | ESP32-S3, 3 sensores ToF, unidade inercial compatível; protoboard, só buzzer e botão BOOT; mapa de pinos refeito; capacitor de *bulk* substituído por partida suave no *firmware* | Custo; falhas de solda na integração; recuperação rápida após a queima do microcontrolador |
| Software | 100 requisitos em quatro subsistemas | Quase todo o escopo entregue; RF96 fora por orientação do professor; parciais RF68, RF69, RF70 e RF97; código final 66 *commits* à frente do ramo principal | Prazo; prioridade dada à integração |

A retirada dos LEDs deixou de atender o RNF-11 (visibilidade dos sinalizadores a 2 m) e fez o RF-32 e o RF-55 passarem a depender só do buzzer. A percepção limitada a três sensores e um giroscópio, sem sensores diagonais, explica por que o robô não percebe o próprio deslocamento lateral durante a curva.

### Gestão e equipe

O trabalho foi dividido entre as quatro frentes, cada uma com um gerente, sob a coordenação do gerente geral, e organizado por requisitos, EAP, cronograma e *issues* no GitHub. A [avaliação de desempenho da equipe](<8 - Avaliação de desempenho.md>) foi feita de forma cruzada e anônima, com 18 respostas dos 19 integrantes:

| Avaliação | Integrantes |
|---|:---:|
| **+++++** Atende às expectativas | 12, incluindo os cinco gerentes |
| **+++** Requer pequenas melhorias | 4 |
| **+** Requer grandes melhorias | 3 |

Os comentários dos colegas apontam, de forma recorrente, a baixa participação como o principal ponto a melhorar nos integrantes com **+** e **+++**. Nenhum comentário relata conflito causado ou mal conduzido.

### Lições aprendidas

| Situação encontrada | Aprendizado |
|---|---|
| O robô completou o percurso em 21/11, mas a remontagem do hardware caiu na semana reservada à integração e deixou poucos dias de calibração antes da apresentação. | A integração precisa começar cedo e ter folga; uma perda de uma semana no fim do projeto não tem como ser absorvida. |
| O *firmware* operou com as medidas físicas do robô anterior, e corrigir seis medidas reduziu o desvio de 25–38 mm para cerca de 1 mm. O mesmo erro já tinha derrubado 25 corridas em 20/11. | Medidas do próprio robô são entrada do *software* e precisam de responsável, versão e revalidação a cada mudança de montagem. |
| Na apresentação, o robô correu com uma configuração diferente da validada na véspera, e a primeira curva, aprovada três vezes na véspera, travou em cinco das corridas registradas. | Configuração validada precisa ser congelada e conferida antes de cada demonstração. |
| Duas tentativas começaram com a configuração de partida espelhada, embora o dado que revelava o erro estivesse na primeira linha do log. | Informação de diagnóstico só previne erro quando há um procedimento que obrigue a conferi-la antes da largada. |
| Os dezesseis ensaios de bancada aprovaram todos os módulos, mas a montagem soldada falhou na integração por solda fria e pinos soltos. | O meio de montagem precisa ser ensaiado, e não apenas os componentes; a protoboard é uma opção legítima para prazos curtos. |
| O INA219, em série no barramento principal, leu valores errados em 21/11 e depois conduziu a tensão da bateria para a lógica, inutilizando o microcontrolador. | Instrumento que lê errado é suspeito de defeito; um medidor em série precisa de proteção para não propagar a própria falha. |
| A curva funcionava com parede à frente e travava sem ela; a ré, sem correção de rumo, acumulou até 16,6° de desvio. | Cada manobra precisa de referência externa e de recentralização pelas paredes, e deve ser validada isoladamente antes do percurso completo. |
| Até 21/11 a calibração era feita por tentativa e erro; em 01/12, um roteiro em etapas localizou a causa da falha em um único dia. | Alterar um parâmetro por vez, com repetições e critério de aprovação definido antes, rende mais que ajustes simultâneos. |
| A arquitetura hexagonal permitiu desenvolver e testar a navegação sem a placa, e nenhuma corrida parou por erro de *software*. | Manter a lógica independente do hardware sustenta o trabalho enquanto o hardware não está disponível. |
| O chassi precisou de três versões, com furos, folgas e suportes pequenos demais e uma fixação de motores que não segurou. | Medir os componentes reais antes do CAD, prever folga de impressão e imprimir peças de teste antes do chassi inteiro. |
| A pista de testes ficou com paredes de 6 mm, e só foram construídas pistas 4×4; o 12×4 e o 8×4 foram enfrentados pela primeira vez na apresentação, e foram neles os piores resultados. | Pistas com dimensões diferentes das oficiais tornam os testes otimistas e deixam labirintos sem verificação. |
| O quadro do GitHub Projects não foi atualizado e o código final ficou fora do ramo principal. | O registro feito no mesmo dia faz parte da entrega; o que não é registrado não existe para a avaliação. |

### Recomendações para projetos futuros

**Integração e cronograma**

1. **Montar o robô completo cedo e marcar a janela de integração no meio do projeto.** Reservar pelo menos quatro semanas de testes em pista com o robô integrado.
2. **Evitar dependência de entregas sem prazo garantido e manter reservas.** Comprar os componentes críticos em lojas nacionais com pronta entrega, ou com folga de prazo, e manter unidades de reserva, inclusive de motor.
3. **Prever uma reserva no orçamento.** Incluir de 10% a 15% de contingência para reposições, e manter uma planilha única de gastos, com a soma conferida e o valor realizado por frente, preenchida à medida que as compras acontecem.

**Dados, configuração e controle de movimento**

4. **Tratar as medidas físicas do robô como artefato versionado, com responsável**, revalidado a cada alteração de montagem, de preferência pelo próprio sensor.
5. **Usar uma lista de verificação antes de cada largada**, comparando o relatório de abertura da corrida com a última configuração aprovada e conferindo a configuração de partida pelas leituras dos sensores.
6. **Validar o controle de movimento antes da navegação completa.** Testar em separado reta, curva de 90° e ré, com recentralização pelas paredes após cada manobra.
7. **Alterar um parâmetro por vez, com repetições e critério de aprovação definido antes do teste e verificável pelo registro.**
8. **Instrumentar antes de depurar e manter o núcleo da lógica independente do hardware.**

**Hardware e estrutura**

9. **Conferir a continuidade de cada conexão antes da primeira energização** e considerar a protoboard para prazos curtos.
10. **Proteger o sistema contra a falha do medidor em série**, com proteção entre o ramo de potência e o regulado.
11. **Exercitar em bancada a condição mais severa da operação**, como os motores com o eixo travado, e verificar o posicionamento mecânico dos sensores na condição de uso.
12. **Construir todas as pistas do desafio, com as dimensões oficiais.**
13. **Na estrutura, medir antes de desenhar e testar em partes**, definindo desde o início a fixação dos motores, o espaço real da eletrônica e o caminho dos fios.

**Registro e documentação**

14. **Registrar cada teste no mesmo dia, por quem o executou.**
15. **Integrar o código ao ramo principal com frequência e nunca demonstrar a partir de versão não versionada.**
16. **Manter o quadro do GitHub Projects e a documentação de cada frente coerentes com o produto.**

### Questões em aberto

| Ponto | Situação no encerramento | Encaminhamento |
|---|---|---|
| Configuração validada de 01/12 | A folga do arco e a distância do sensor lateral ao centro não voltaram aos valores aprovados (30 mm e 46,5 mm). | Restaurar os dois valores, o que não exige regravação do *firmware*. |
| Recentralização após as curvas | É a correção da causa raiz; está especificada no repositório, mas não foi implementada. Também faltam referência no arco sem parede frontal e correção de rumo na ré. | Implementar e validar cada manobra isoladamente. |
| Percurso completo e labirintos maiores | O robô não completou nenhum percurso, e o 8×4 e o 12×4 só foram percorridos na própria apresentação, sem testes prévios, porque a equipe construiu apenas pistas 4×4. | Construir as pistas maiores e repetir o percurso após as correções. |
| Defeitos conhecidos no *firmware* | A correção de ângulo após o arco ignora o rumo de entrada; a largura do corredor está fixa no código; o limite de bateria fraca está em 5,5 V, inadequado para uma bateria 2S. | Corrigir e cobrir com testes. |
| Código não integrado | O ramo do *firmware* está 66 *commits* à frente do principal, a última sessão usou uma alteração local não versionada e 29 testes de *host* já falhavam, sem revisão. | Integrar o ramo, decidir a alteração local e revisar os testes. |
| Sistema web | RF96 (anulação pelo operador) não entregue, com reflexo no RNF54 e no RNF55; velocidade média não transmitida pelo *firmware*; perda de 4% a 6% das notificações BLE em bancada; metas do painel (RNF37, 38, 41, 43, 46 e 48) não medidas com o robô real ou não atendidas. | Priorizar o RF96 e as medições com o robô real. |
| Capacitor de *bulk* | O ensaio 3.7 o considerou obrigatório, mas ele não foi instalado: a partida suave no *firmware* atenuou a queda de tensão no arranque. Os levantamentos registram reinícios por queda de tensão na largada (19/11, 21/11 e 2 de 8 corridas de 01/12). | Registrar a decisão no documento de testes de hardware. |
| Componentes mecânicos e sensores | Motor esquerdo com resistência mecânica, lubrificado por falta de reserva; assimetria de cerca de 15 mm entre os sensores laterais. | Trocar o motor e investigar a assimetria. |
| Requisitos afetados | O RNF-11 deixou de ser atendido; o RF-32 e o RF-55 dependem só do buzzer; o RF03 é atendido pelo velcro, e não pela tampa. | Atualizar os requisitos e a matriz de rastreabilidade. |
| Documentação | O [relatório de testes de integração](<7.5 - Testes de integração.md>) está em branco, porque os testes não puderam ser feitos com a ESP32 queimada; convém registrar nele esse motivo; a aprovação do orientador está em branco nos testes de estrutura e de hardware; os relatórios de [hardware](<7.3 - Testes de hardware.md>) e de [software](<7.4 - Testes de software.md>) estão desatualizados; o projeto conceitual de hardware não tem o novo mapa de pinos; o [orçamento](<6 - Orçamento.md>) não registra o excedente do Hardware nem os valores realizados; o relatório de hardware cita 360 pulsos por volta, e o valor medido na placa é 285. | Atualizar os documentos antes da entrega final. |

### Registros

Os dados que sustentam este relatório estão no repositório, e os da apresentação foram entregues à parte pela frente de *software*:

| Registro | Onde está | Conteúdo |
|---|---|---|
| Corridas da apresentação (t8 a t17) | Pacote de logs entregue pela frente de *software* (ainda fora da `main`) | Log de diagnóstico do robô, mensagens de telemetria enviadas ao painel e métricas de cada tentativa |
| Métricas de todas as corridas instrumentadas | `src/firmware/robot-tests/resultados/corridas.csv` | Uma linha por corrida, de novembro a 02/12, com resultado, labirinto, passos, células, tempo, curvas e configuração em uso |
| Diário da apresentação | `src/firmware/robot-tests/relatorios/diario_02_12.md` | Calibração, testes de reta e curva e corridas t1 a t3 no labirinto oficial antes da apresentação |
| Sessões de pista e diagnóstico | `src/firmware/robot-tests/relatorios/` (por exemplo, `SESSAO_21_11.md`, `SESSAO_01_12.md`, `CALIBRACAO.md`) | As quatro serpentinas de 21/11, o roteiro em etapas de 01/12 e a passagem de calibração |
| Calibrações | `src/firmware/robot-tests/resultados/calib_*.txt` | Configurações gravadas no robô em 01/12 e 02/12 |
| Telas do painel | `docs/figs/testes_software/` | Corrida ao vivo, falha, histórico e detalhe |
| Fotos e desenhos da estrutura | `mec/fotos/` e `mec/Desenhos/` | Chassi v1, v2 e v3, rodas, robô montado, labirinto e montagem em CAD |
| Evidências dos ensaios de hardware e energia | `docs/figs/testes_hardware/` e `docs/figs/testes_energia/` | Fotos de bancada e logs de cada ensaio |

## Conclusões

O projeto Rato Borrachudo cumpriu as fases de iniciação e planejamento e a etapa de testes das frentes nos prazos previstos e entregou um robô montado com as quatro frentes integradas, que navega de forma autônoma, mapeia o labirinto e transmite telemetria, além de um sistema web que funcionou com o robô real durante a apresentação. O objetivo principal, porém, não foi atingido: em três tentativas em cada uma das três pistas oficiais, o robô não concluiu nenhum percurso; o melhor desempenho foi no 4×4, em que chegou perto do final nas três tentativas. A capacidade de completar um percurso chegou a ser demonstrada em 21/11, mas não sobreviveu à remontagem do hardware.

A causa da falha está identificada e medida: o robô acumula erro lateral nas curvas, sem recentralização pelas paredes, e, na apresentação, correu com uma configuração 12 mm menos folgada que a validada na véspera. A integração foi o ponto crítico do cronograma: a montagem soldada falhou em novembro, custou duas placas de microcontrolador e obrigou a remontar a eletrônica na semana reservada à integração; com a ESP32 queimada, o robô não pôde ser apresentado no dia dos testes de integração. O orçamento fechou em R$ 1.400,76, cerca de 14% acima do planejado, por conta dessas reposições. Na avaliação de desempenho, 12 dos 19 integrantes foram avaliados como atendendo às expectativas.

As principais lições são de processo: integrar o robô cedo, tratar as medidas físicas e a configuração validada como artefatos versionados e conferidos antes de cada demonstração, ensaiar o meio de montagem e a condição real de operação tanto quanto os componentes, construir pistas com as dimensões oficiais e registrar cada teste no mesmo dia em que é feito. O projeto termina com a causa da falha mapeada, uma plataforma de *software* que operou sem falhas sob medição e o conjunto de registros necessário para que a continuidade do trabalho não recomece do zero.
