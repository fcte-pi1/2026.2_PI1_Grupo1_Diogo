# Painel (frontend)

Painel web do Rato Borrachudo, em **React 19 + TypeScript + Vite**. Ele se conecta ao backend por WebSocket e HTTP e não fala direto com o robô.

## Telas

| Tela | O que mostra |
|:--|:--|
| **Ao vivo** | A corrida em andamento: labirinto com as paredes descobertas, trajeto e posição, tipo de labirinto, velocidade média, cronômetro, status do desafio, energia (tensão, corrente, potência, carga e ΔV), gráfico de consumo e alertas de perda de sinal e de falha |
| **Histórico** | Corridas gravadas, com data, labirinto, tempo e resultado; filtro por labirinto e paginação |
| **Detalhe** | Uma corrida passada, na mesma visualização da tela ao vivo, com exportação em CSV e JSON |

O indicador de conexão fica no topo (conectado, reconectando ou desconectado). Quando a conexão cai, o painel reconecta sozinho.

## Como rodar

O jeito normal é pelo Docker, a partir da raiz do repositório (`docker compose up -d`): o painel fica em `http://localhost:5173`, com HMR, e o Vite faz proxy de `/api`, `/ws` e `/health` para o backend. Veja o [`DESENVOLVIMENTO.md`](../../DESENVOLVIMENTO.md).

Fora do Docker (com o backend rodando em `localhost:8080`):

```bash
cd src/frontend
npm ci
npm run dev
```

## Estrutura

```
src/
├── paginas/      ao-vivo, historico e detalhe
├── componentes/  execução (mapa, painel, avisos), consumo, conexão, histórico, exportação
├── estado/       store da corrida e da energia
├── adaptadores/  cliente WebSocket do painel e cliente da API HTTP
├── dominio/      regras puras: labirinto, conexão e reconexão
├── formatacao/   formatação das métricas e exportação
├── protocolo/    tipos do contrato com o backend
└── view-model/   cronômetro e dados derivados para as telas
```

## Testes

```bash
npm test                 # unitários e de componentes (Vitest)
npm run test:cobertura   # cobertura (piso de 70% em dominio/ e formatacao/)
npm run test:e2e         # navegador real (Playwright, Chromium e Firefox) contra um backend simulado
npm run lint             # ESLint e regras de dependência
```

## Documentação

[Histórias de usuário](../../docs/software/frontend/1_historias_de_usuario.md) · [diagramas de atividades](../../docs/software/frontend/2_diagrama_de_atividades.md) · [arquitetura](../../docs/software/frontend/3_arquitetura.md) · [casos de teste](../../docs/software/frontend/4_casos_de_teste.md) · [protótipo de alta fidelidade](prototipo-alta-fidelidade.md) · [protocolo dos painéis](../backend/protocolo/v1/PAINEL.md)
