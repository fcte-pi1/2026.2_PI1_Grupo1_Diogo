# Software

Código-fonte do software do Rato Borrachudo: o firmware do robô, a ponte Bluetooth, o backend de telemetria e o painel web.

```
ESP32-S3 (firmware) --BLE/NUS--> Ponte (notebook) --WebSocket--> Backend (Fastify + PostgreSQL) --> Painel (React)
```

O robô manda mensagens JSON do **protocolo v1**: `hello`, `inicio_corrida`, `estado`, `posicao`, `energia`, `celula` e `fim_corrida`. O contrato está em [`backend/protocolo/v1/README.md`](backend/protocolo/v1/README.md). Um teste de contrato no CI confere que o firmware e o backend falam o mesmo formato.

## Estrutura

| Pasta | Conteúdo | Tecnologia | Testes |
|:--|:--|:--|:--|
| [`firmware/`](firmware/README.md) | Sensores, motores, mapeamento e Flood Fill, máquina de estados da corrida, telemetria BLE, roteiros de teste de pista | C++17, ESP-IDF 5.3, ESP32-S3 | `ctest --preset debug` |
| [`firmware/bridge/`](firmware/bridge/README.md) | Ponte BLE → WebSocket, com fila e reenvio quando o backend cai | Python 3, bleak, websockets | `pytest` |
| [`backend/`](backend/README.md) | Recebe e valida a telemetria, grava as corridas, calcula as métricas e distribui aos painéis; API de histórico, leaderboard e exportação; simulador do robô | Node.js 22, TypeScript, Fastify, PostgreSQL 16 | `npm test` |
| [`frontend/`](frontend/README.md) | Painel da corrida ao vivo, histórico com filtro, detalhe e exportação em CSV/JSON | React 19, TypeScript, Vite | `npm test` |

## Subindo o sistema web (sem o robô)

```bash
cp .env.example .env                       # na raiz, só na primeira vez
docker compose up -d --build
docker compose exec backend npm run seed
docker compose exec backend npm run simulador -- --labirinto 4x4
```

Abra `http://localhost:5173` e acompanhe a corrida simulada. Detalhes, variáveis de ambiente e comandos do dia a dia estão no [`DESENVOLVIMENTO.md`](../DESENVOLVIMENTO.md).

## Com o robô de verdade

1. Suba o sistema web como acima.
2. Ligue o robô na bateria e o Bluetooth do notebook.
3. Rode a ponte mandando a telemetria ao backend:
   ```bash
   cd src/firmware/robot-tests
   source .venv/bin/activate              # veja o README da ponte para criar o .venv
   python ponte.py --ws ws://localhost:8080/ws/telemetria
   ```
4. Largue a corrida pelo botão do robô ou por `python t.py corrida <nome> "<descrição>"`, em outra janela.

O `t.py` também manda comandos de teste ao robô (`tof`, `diag`, `calib`, `andar`, `virar`...), guarda o log de cada corrida em `robot-tests/resultados/` e mede as métricas.

## Testes e CI

| Parte | Comando | Pasta | Workflow |
|:--|:--|:--|:--|
| Firmware (núcleo no PC) | `cmake --preset debug && cmake --build --preset debug && ctest --preset debug` | `src/firmware` | `firmware.yml` |
| Ponte | `pytest` | `src/firmware/bridge` | `ponte.yml` |
| Backend (unitários) | `npm test` | `src/backend` | `software.yml` |
| Backend (integração, PostgreSQL real) | `npm run test:integracao` | `src/backend` | `software.yml` |
| Painel | `npm test` / `npm run test:e2e` | `src/frontend` | `software.yml` |

Os resultados e as coberturas estão em [7.4 - Testes de software](../docs/7.4%20-%20Testes%20de%20software.md); as medições de desempenho do backend, em [`backend/medicoes/`](backend/medicoes/README.md).

## Organização

Código-fonte fica só em `src/`. Eletrônica fica em [`hw/`](../hw/README.md), estrutura em [`mec/`](../mec/README.md) e a documentação em [`docs/`](../docs/README.md).
