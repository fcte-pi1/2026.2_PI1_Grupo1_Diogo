# Contexto para retomar — tarde de 01/12 (testes das curvas)

Documento de passagem: o que está sendo feito agora, onde parou e como continuar em outra máquina.
Roteiro geral do dia: `CLAUDE.md` na raiz do repositório. Manhã: [`SESSAO_01_12.md`](SESSAO_01_12.md).
Diário com cada leitura e horário: [`diario_01_12.md`](diario_01_12.md) (seção "Retomada à tarde").

---

## 1. O problema que estamos tentando resolver

O micromouse faz o labirinto 4×4 de D4 até A1. Caminho certo:
**D4 → A4 → A2 → B2 → B3 → C3 → C2 → C1 → B1 → A1**.

- As três curvas à direita (A4, A2, B2) funcionam.
- Até hoje de manhã a corrida **sempre morria em B3**, na primeira curva à esquerda.
- Isso **não é defeito da curva de B3**. O robô chega em B3 deslocado 16–23 mm para a direita e
  encostado na parede. Por isso o firmware acha que a célula está fechada, escolhe o **arco com recuo
  fixo** (sem referência de parede) e bate na quina de dentro, a ~60°.
- Se ele chegar **centrado** em B3, o sensor direito lê ~400 mm, o firmware escolhe a **curva em S**
  (a mesma que já funciona em B2) e passa.

**Alvo do dia: fazer o robô chegar centrado em B3**, não "consertar a curva de B3".

## 2. O que a manhã deixou pronto

- Seis medidas do robô refeitas e gravadas na memória dele: `tof_lado_ao_centro` 55,5 → 46,5 e
  `eixo_ate_tof_frente` 88 → 100, entre outras. Também `folga_arco` 18 → 30. A lista completa está em
  `resultados/calib_final_01_12.txt`.
- `L₀` = 37,5 mm (leitura lateral média com o robô centrado à mão num corredor de 168 mm).
- Oito corridas: as três curvas à direita passam e a corrida morre em B3.
- Problemas de hardware em aberto:
  - roda esquerda dura (motor/eixo; o pneu foi descartado);
  - reinícios por queda de tensão na largada;
  - a primeira leitura dos ToF depois de o robô ficar parado costuma vir errada.

## 3. O que foi feito à tarde

### 3.1 Conferências (16:24–16:31)
- A calibração gravada no robô confere com a calibração final da manhã.
- `diag`: todos os sensores OK, bateria 7,58 V.
- Teste de rodas, suspenso: a esquerda continua dura. Parte com 1,6–1,8 V (a direita com 0,6–0,8 V),
  fica ~30% mais lenta a 3 V e 7–12% a 6 V. Seguimos assim, porque não há motor reserva.

### 3.2 A correção de ângulo depois da curva (a mudança principal)

**Observação do operador:** a curva sai certa pelo giroscópio, mas logo depois o robô faz uma correção
de ângulo que passa dos 90° e o deixa torto.

**O que o firmware faz:** depois de cada arco, a função `trimArc` faz um "ajuste fino"
(`src/adapters/Drv8833MotionAdapter.cpp`, ~linha 1596). Ela compara **só o ângulo do arco** com 90° e
gira no lugar o que faltar, se o erro estiver entre `ajuste_fino_min` (0,4°) e `ajuste_fino_max` (15°).

**O erro:** o ajuste **ignora o rumo com que o robô entrou na curva**. As retas chegam com 2–3° de rumo.
Se o robô entra girado 2° e o arco faz 88°, em relação às paredes ele já está a 90°. O ajuste gira mais
2° e o deixa torto. O firmware até guarda esse rumo de entrada (`headingResidualDeg_`); o ajuste só não
o usa.

Outras fontes de giro em volta da curva, que **não** foram mexidas:
- `ganho_rumo`: correção de rumo pelo giroscópio na reta seguinte;
- a centralização pelas paredes durante as retas (`centralizar`, `ganho_parede`, `max_parede`).

### 3.3 Mudança de código (feita a pedido do operador, contra a regra "sem código hoje")

O `calib` só chega pelo Bluetooth, que estava fora do ar. Regravar o firmware não muda a calibração,
porque o robô guarda a struct inteira na memória (NVS) e ela substitui os padrões do código. Por isso
o ajuste fino foi **forçado a zero no código**.

Em `src/main.cpp`, no fim de `loadCalibration()`:

```cpp
    // TESTE 01/12 (temporário): ajuste fino depois do arco DESLIGADO à força, por cima do que está gravado.
    // ...
    calibration.trimMaxDeg = 0.0;
    ESP_LOGW("calib", "TESTE 01/12: ajuste_fino_max forcado a 0 pelo firmware (ajuste fino desligado)");
```

> ⚠️ **Esta mudança NÃO está commitada.** Ela só existe na máquina onde foi feita. Para continuar em
> outra máquina com o mesmo firmware, aplique as linhas acima à mão ou peça o commit/patch.
> **Para desfazer:** apague as linhas marcadas `TESTE 01/12` e regrave. Enquanto elas existirem,
> `calib ajuste_fino_max=...` pelo Bluetooth **não tem efeito**, porque o código sobrescreve a cada boot.

**Build e gravação usados:**
- ESP-IDF **5.3.6** de `C:\Espressif` (a manhã usou 5.3.3). Configuração da protoboard:
  `esp32/build/proto.defaults` (`CONFIG_RATO_PROTOBOARD=y`, `CONFIG_RATO_LOG_RETA=y`).
- Pasta de build: `esp32/build/proto-0112` (com o `sdkconfig` copiado de `build/proto`).
- Gravado pela USB (COM7 nesta máquina), **com a bateria fora**. A gravação não apaga a calibração.
- Boot conferido: `firmware: versao 7db1600-dirty`, a linha `TESTE 01/12` aparece, as medidas da manhã
  foram mantidas e `ajuste_fino_max = 0`.

### 3.4 Resultados com o ajuste fino desligado

- **Corrida pelo botão** (sem Bluetooth, sem log): o operador achou que o robô fez melhor.
- **Corrida `PROTO-4x4-01-12-tarde` t1** (log em
  `resultados/logs/corridas/PROTO-4x4-01-12-tarde/PROTO-4x4-01-12-tarde_t1.log`):
  - FALHA, mas com **13 passos e 17 células: a melhor do dia**.
  - Nenhuma linha `ajuste fino` no log, o que confirma o desligamento. Os arcos à direita fecharam
    −88,2° a −88,5° pelo giroscópio, a curva à esquerda fechou +88,9°, e **nenhuma travou**.
  - **Passou de B3 pela primeira vez:** em B2 os dois lados estavam abertos (E=410, D=218), o firmware
    escolheu a curva em S, e o robô foi de B3 para C3.
  - **Em C3 errou o mapa:** chegou encostado à direita (D=2–10 mm) e girado 7,3°. O ToF esquerdo leu
    84 mm (provavelmente o poste do canto, visto de viés) e o firmware marcou parede a leste, que **não
    existe** (confirmado pelo operador). Seguiu reto para D3 (beco), perdeu o mapa, deu a volta e, na
    2ª passagem por B3, a diagonal da curva em S desviou 18° → Erro.
  - Em quase todas as retas: pose lateral 14–33 mm **à direita** do centro, correção no teto
    (11,7 mm = `max_parede` 35) e rumos de até 7°.

**Conclusão até aqui:** sem o ajuste fino, as curvas ficaram melhores. O que segura a corrida continua
sendo **a chegada deslocada para a direita**, que a centralização pelas paredes não consegue corrigir.

## 4. Onde parou (17:45)

- Robô com o firmware de teste (ajuste fino desligado) e a calibração da manhã.
- **O Bluetooth não firma:** a ponte encontra o robô, conecta e cai com
  `Characteristic 6E400003-... was not found`. Começou depois da regravação e deve ser o cache GATT do
  Windows (a versão do IDF mudou). Funcionou uma vez, às 17:29. Para tentar resolver: remover o
  "RatoBorrachudo" dos dispositivos Bluetooth do Windows, desligar e ligar o Bluetooth e reiniciar o
  robô. Em **outra máquina** esse cache não existe, e deve conectar direto.
- **Pendente do operador:** medir com trena a largura livre do corredor em D4. Neste labirinto a soma
  E+D com o robô centrado dá 86–89 mm, contra 75 no labirinto da manhã. O corredor parece ~10–14 mm mais
  largo que os 168 mm gravados em `largura_corredor`, o que engana a centralização com uma parede só.

## 5. Próximos passos, na ordem

1. **Repetir mais 2 corridas sem mudar nada**, para ver se passar de B3 se repete:
   ```
   python t.py corrida PROTO-4x4-01-12-tarde "ajuste fino desligado (firmware), labirinto da tarde"
   ```
   Antes de largar: `python t.py cmd "tof"` duas vezes, porque a 1ª leitura costuma vir errada.
   Depois de cada falha: `python t.py reiniciar` (ou desligar e ligar o robô) e esperar ~45 s.
2. **Medir o corredor com trena.** Se não for 168, gravar `python t.py calib "largura_corredor=<medido>"`
   e conferir com `calib-ver`.
3. Se continuar chegando deslocado para a direita, atacar a chegada, **uma chave por vez, 3 repetições,
   com o critério de desfazer dito antes**:
   - `max_parede` 35 → 60. De manhã piorou A4, mas na época o ajuste fino estava ligado e `folga_arco`
     era outra. Desfazer se serpentear ou se A4 voltar a travar.
4. Passo 6 do roteiro (nunca feito): pôr o robô à mão no centro de C3 virado ao sul e rodar
   `python t.py cmd "virar e"`, para isolar a curva C3 → C2.
5. **Depois da apresentação (código):** corrigir de verdade o `trimArc` para descontar o rumo de entrada
   (`headingResidualDeg_`) em vez de forçar o ajuste a zero. Implementar a rotina de alinhar pela parede
   depois da curva ("Tarefa 2"). Trocar o motor esquerdo.

## 6. Arquivos e comandos úteis

| O quê | Onde |
|:--|:--|
| Roteiro do dia e regras | `CLAUDE.md` (raiz) |
| Relatório da manhã | `src/firmware/robot-tests/relatorios/SESSAO_01_12.md` |
| Diário (manhã + tarde) | `src/firmware/robot-tests/relatorios/diario_01_12.md` |
| Calibração final da manhã | `src/firmware/robot-tests/resultados/calib_final_01_12.txt` |
| Log da corrida da tarde | `src/firmware/robot-tests/resultados/logs/corridas/PROTO-4x4-01-12-tarde/` |
| Mudança de código | `src/firmware/src/main.cpp`, fim de `loadCalibration()` |
| Ajuste fino | `src/firmware/src/adapters/Drv8833MotionAdapter.cpp`, `trimArc` |

Em `src/firmware/robot-tests/`:
- `python ponte.py` — a ponte Bluetooth; fica aberta o tempo todo.
- `python t.py calib-ver` — mostra a calibração em uso.
- `python t.py cmd "diag" 15` — diagnóstico.
- `python t.py cmd "bip 2000 2000"` — apito de 2 s.
- `python t.py corrida <rótulo> "<descrição>"` — corrida completa.

Regras que valem: gravar firmware só com **bateria fora e USB ligado**; não encostar no botão BOOT
durante os testes; uma chave do `calib` por vez.

> Nota adicionada na 2ª máquina: o log `PROTO-4x4-01-12-tarde_t1.log` citado em 3.4 ficou na máquina anterior. Os
> arquivos `_t1`, `_t2` e `_t3` que estão neste repositório são as corridas da 2ª máquina, descritas em
> [`SESSAO_01_12_tarde.md`](SESSAO_01_12_tarde.md).
