# Backend

Servidor de telemetria do Rato Borrachudo, em **Node.js 22 + TypeScript (Fastify 5)** com **PostgreSQL 16**.

O backend faz quatro coisas:
- recebe as mensagens do robô (vindas pela ponte BLE) num WebSocket;
- valida as mensagens, grava cada corrida e calcula as métricas;
- distribui as atualizações aos painéis em tempo real;
- serve a API do histórico, do leaderboard e da exportação.

## Como rodar

Tudo sobe com Docker a partir da raiz do repositório:

```bash
cp .env.example .env
docker compose up -d --build
docker compose exec backend npm run seed            # dispositivo do robô, operador e apresentação de teste
docker compose exec backend npm run seed:historico  # opcional: 200 corridas para a tela de histórico
```

| Endpoint | Para que serve |
|:--|:--|
| `ws://localhost:8080/ws/telemetria` | Entrada do robô (ou da ponte, ou do simulador): `hello` com token, depois as mensagens da corrida, com `ack` cumulativo |
| `ws://localhost:8080/ws/painel` | Saída para os painéis: snapshot ao se inscrever e atualizações depois |
| `GET /api/corridas`, `/api/corridas/:id`, `/linha-do-tempo`, `/exportacao` | Histórico com filtros e paginação, detalhe, replay e exportação em JSON/CSV |
| `GET /api/leaderboard` | Ranking por labirinto, só com corridas concluídas e não anuladas |
| `GET /health` | Estado do banco, contadores de mensagens e atraso do event loop |

Comandos do dia a dia, variáveis de ambiente e migrações estão no [`DESENVOLVIMENTO.md`](../../DESENVOLVIMENTO.md). Para produção (o backend serve também o painel compilado), use o `compose.prod.yaml` da raiz.

## Estrutura

```
src/
├── dominio/      regras puras: validação da telemetria, sequência, derivação das métricas e do trajeto
├── aplicacao/    serviços: ingestão, corrida, distribuição, consulta e linha do tempo
├── adaptadores/  bordas: http (API), ws-telemetria (robô) e ws-painel (painéis)
├── infra/        PostgreSQL, barramento de eventos, gravação em lote, logs, contadores e latência
└── config/       variáveis de ambiente
migracoes/        esquema do banco (SQL)
protocolo/v1/     contrato robô → backend, API HTTP e protocolo dos painéis (JSON Schema)
simulador/        robô simulado, com cenários de falha (quedas, perda de sinal, reinício)
medicoes/         medições de latência, carga e recuperação (CT-BE-32, 33 e 34)
scripts/          seeds
testes/           unitários, integração (Testcontainers), e2e e contrato com o firmware
```

As regras de dependência entre as camadas são conferidas pelo `npm run depcruise`.

## Testes

```bash
npm test                 # unitários
npm run test:cobertura   # unitários com cobertura (piso de 80% no domínio)
npm run test:integracao  # PostgreSQL real via Testcontainers (precisa do Docker)
npm run test:e2e         # ponta a ponta com o simulador
npm run typecheck && npm run lint
```

## Documentação

- Protocolos: [robô → backend](protocolo/v1/README.md) · [API HTTP](protocolo/v1/API.md) · [painéis](protocolo/v1/PAINEL.md)
- Projeto: [histórias de usuário](../../docs/software/backend/1_historias_de_usuario.md) · [diagramas de atividades](../../docs/software/backend/2_diagrama_de_atividades.md) · [arquitetura e banco](../../docs/software/backend/3_arquitetura.md) · [casos de teste](../../docs/software/backend/4_casos_de_teste.md) · [medições de desempenho](../../docs/software/backend/5_medicoes_desempenho.md)
- [Simulador](simulador/README.md) · [Medições](medicoes/README.md)
