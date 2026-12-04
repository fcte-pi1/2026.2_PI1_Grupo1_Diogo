# Rato Borrachudo — Micromouse do Grupo 1 (PI1 2026.2)

Projeto Integrador de Engenharia 1 (UnB / FCTE, 2026.2, turma do Prof. Diogo Caetano Garcia): um robô autônomo do tipo **Micromouse**, com no máximo **16,5 × 16,5 cm**, que explora e resolve labirintos desconhecidos de **4×4**, **8×4** e **12×4** células de 18 cm. O robô manda **telemetria em tempo real** a um painel web, que guarda o histórico das corridas.

---

## Arquitetura resumida

- **Estruturas (`mec/`):** chassi impresso em 3D (versão 3), suportes e abraçadeiras dos motores N20 e a montagem completa em CAD.
- **Energia e eletrônica (`hw/`):** bateria LiPo 2S (7,4 V), ESP32-S3-N16R8, driver de motor DRV8833, motores N20 com encoder, 3 sensores de distância ToF VL53L1X, IMU MPU-6050, monitor de energia INA219, buzzer e DIP switch.
- **Firmware (`src/firmware/`):** C++17 sobre ESP-IDF 5.3, em arquitetura limpa, com o núcleo testado no PC. Inclui mapeamento e **Flood Fill**, controle das retas e curvas pelos encoders e pelo giroscópio, e telemetria por **Bluetooth Low Energy** (Nordic UART Service).
- **Ponte (`src/firmware/bridge/`):** programa em Python que roda no notebook, recebe a telemetria pelo BLE e a repassa ao backend por WebSocket.
- **Sistema web (`src/backend/`, `src/frontend/`):**
  - backend em Node.js 22 + TypeScript (Fastify), com PostgreSQL 16;
  - painel em React 19 + Vite, com a corrida ao vivo, o histórico e o detalhe de cada corrida;
  - tudo sobe com Docker Compose.

```
Robô (ESP32-S3) --BLE/NUS--> Ponte (notebook, Python) --WebSocket--> Backend (Fastify + PostgreSQL) --WebSocket/HTTP--> Painel (React)
```

---

## Estrutura do repositório

| Pasta | Conteúdo | Documentação |
|:--|:--|:--|
| `docs/` | Documentação do projeto: TAP, requisitos, EAP, projetos conceituais, testes, cronograma, orçamento e encerramento | [`docs/README.md`](docs/README.md) |
| `docs/software/` | Histórias de usuário, diagramas, arquitetura, casos de teste e medições do backend e do painel | [`backend`](docs/software/backend/README.md) · [`frontend`](docs/software/frontend/3_arquitetura.md) |
| `mec/` | Modelos CAD, desenhos, arquivos de impressão 3D e fotos da estrutura | [`mec/README.md`](mec/README.md) |
| `hw/` | Esquemático, diagrama de blocos, pinagem da protoboard, lista de componentes e testes de bancada | [`hw/README.md`](hw/README.md) |
| `src/firmware/` | Firmware do robô, testes do núcleo no PC, ponte BLE e roteiros dos testes de pista | [`src/firmware/README.md`](src/firmware/README.md) |
| `src/backend/` | Recepção da telemetria, persistência, métricas, API HTTP, WebSocket dos painéis e simulador do robô | [`src/backend/README.md`](src/backend/README.md) |
| `src/frontend/` | Painel web: corrida ao vivo, histórico, detalhe e exportação | [`src/frontend/README.md`](src/frontend/README.md) |

O código-fonte fica só em `src/`. Um resumo de toda a parte de software está em [`src/README.md`](src/README.md).

---

## Guia rápido

### 1. Banco, backend e painel (Docker)

```bash
cp .env.example .env                       # só na primeira vez
docker compose up -d --build
docker compose exec backend npm run seed   # dispositivo do robô e operador de teste (só na primeira vez)
```

Abra o painel em `http://localhost:5173`. O backend fica em `http://localhost:8080`, com o estado em `/health`.

### 2. Ver o painel funcionando sem o robô

```bash
docker compose exec backend npm run simulador -- --labirinto 4x4   # robô simulado, mesmo protocolo do firmware
```

As opções (labirinto, semente, falhas e quedas de conexão) estão no [README do simulador](src/backend/simulador/README.md).

### 3. Robô de verdade: ponte Bluetooth

Com o robô ligado na bateria e o Bluetooth do notebook ligado:

```bash
cd src/firmware/robot-tests
python3 -m venv .venv && source .venv/bin/activate
pip install -r ../bridge/requirements.txt  # só na primeira vez
python ponte.py --ws ws://localhost:8080/ws/telemetria
```

Em outra janela, na mesma pasta e com o `.venv` ativado, `python t.py` lista os testes e os comandos do robô, como `python t.py corrida <nome> "<descrição>"` e `python t.py reiniciar`.

### 4. Firmware

```bash
cd src/firmware
cmake --preset debug && cmake --build --preset debug && ctest --preset debug   # testes do núcleo no PC

. ~/esp/esp-idf/export.sh                  # ESP-IDF 5.3
idf.py -C esp32 build
idf.py -C esp32 -p <porta> flash monitor   # grave com a bateria desligada
```

---

## Documentação essencial

- **Escopo e gestão:** [`1 - TAP`](docs/1%20-%20TAP.md) · [`2 - Requisitos`](docs/2%20-%20Requisitos.md) · [`3 - EAP`](docs/3%20-%20EAP.md) · [`5 - Cronograma`](docs/5%20-%20Cronograma.md) · [`6 - Orçamento`](docs/6%20-%20Orçamento.md)
- **Projeto conceitual:** [`4.1 - Estruturas`](docs/4.1%20-%20Projeto%20conceitual%20de%20estruturas.md) · [`4.2 - Energia`](docs/4.2%20-%20Projeto%20conceitual%20de%20energia.md) · [`4.3 - Hardware`](docs/4.3%20-%20Projeto%20conceitual%20de%20hardware.md) · [`4.4 - Software`](docs/4.4%20-%20Projeto%20conceitual%20de%20software.md)
- **Testes:** [`7.1 - Estrutura`](docs/7.1%20-%20Testes%20de%20estrutura.md) · [`7.2 - Energia`](docs/7.2%20-%20Testes%20de%20energia.md) · [`7.3 - Hardware`](docs/7.3%20-%20Testes%20de%20hardware.md) · [`7.4 - Software`](docs/7.4%20-%20Testes%20de%20software.md) · [`7.5 - Integração`](docs/7.5%20-%20Testes%20de%20integração.md) · [`8 - Avaliação de desempenho`](docs/8%20-%20Avaliação%20de%20desempenho.md)
- **Encerramento:** [`9 - Relatório de encerramento`](docs/9%20-%20Relatório%20de%20encerramento%20do%20projeto.md) · [`9.4 - Encerramento de software`](docs/9.4%20-%20Relatório%20de%20encerramento%20de%20software.md)
- **Software, por dentro:**
  - [protocolo robô → backend](src/backend/protocolo/v1/README.md);
  - [API HTTP](src/backend/protocolo/v1/API.md);
  - [protocolo dos painéis](src/backend/protocolo/v1/PAINEL.md);
  - [ambiente de desenvolvimento](DESENVOLVIMENTO.md);
  - [guia do firmware](src/firmware/GUIA_DESENVOLVIMENTO.md).

> [!IMPORTANT]
> Não versionar arquivos maiores que **5 MB** (vídeos ficam fora do repositório e entram por link) e nunca subir `.env`, tokens ou pastas de build (`build/`, `dist/`, `node_modules/`).
