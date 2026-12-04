# Firmware - Rato Borrachudo (PI1 Grupo 1)

Firmware do micromouse em **C++17**, organizado em **arquitetura limpa**: o núcleo (domínio, casos de uso, portas) é lógica pura testada no PC, e os *adapters* de hardware (ESP32-S3) ficam na borda, implementando as portas.

## Dois alvos de build

| Alvo                | O que compila                    | Precisa de placa? | Comando                                        |
| :------------------ | :------------------------------- | :---------------: | :--------------------------------------------- |
| **Host**            | núcleo (A–K) + testes            |        não        | `cmake --preset debug && ctest --preset debug` |
| **Placa (ESP-IDF)** | núcleo + adapters (L–P) + `main` |        sim        | `idf.py -C esp32 build`                        |

O build de host **não** compila os adapters (eles dependem de `driver/*.h` do ESP-IDF); por isso os testes rodam em qualquer PC. O build da placa compila **tudo**.

## Início rápido

Testes no PC (rede de segurança - rode sempre):

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

Em 04/12/2026 são 447 testes, todos passando. Os padrões do `calib` são as medidas gravadas no robô na apresentação de 02/12 ([`robot-tests/resultados/calib_02_12_medidas.txt`](robot-tests/resultados/calib_02_12_medidas.txt)).

Firmware na placa (com o ESP-IDF v5.3 instalado e ativado):

```bash
. ~/esp/esp-idf/export.sh
idf.py -C esp32 reconfigure        # baixa deps (esp-nimble-cpp)
idf.py -C esp32 set-target esp32s3 # 1ª vez
idf.py -C esp32 build
idf.py -C esp32 -p /dev/ttyACM0 flash monitor
```

Sem o ESP-IDF instalado, o build também roda pela imagem oficial:

```bash
docker run --rm -v "$PWD":/project -w /project espressif/idf:v5.3.3 idf.py -C esp32 build
```

> [!WARNING]
> Grave o firmware só com a bateria desligada e o USB ligado. Os motores só andam com a bateria.

### Opções de build (`idf.py -C esp32 menuconfig`, menu "Rato Borrachudo")

| Opção | Para que serve |
|:--|:--|
| `RATO_PROTOBOARD` | Mapa de pinos da montagem em protoboard (a usada nos testes de pista) |
| `RATO_BANCADA` | Bancada sem motores, com o movimento simulado |
| `RATO_FIOS_MOTORES_TROCADOS` | Robô montado com os fios dos motores trocados em relação ao esquemático |
| `RATO_LOG_RETA` | Manda pelo BLE o log de diagnóstico das retas e curvas, e aceita comandos de teste |
| `RATO_CENTRALIZAR_PAREDES`, `RATO_SLOW_DECAY` | Centralização pelas paredes laterais e modo de decaimento do driver |

A calibração do robô (medidas do corpo, ganhos, limites) fica na memória da placa (NVS) e muda pelo comando `calib`, sem regravar o firmware.

## Ponte e testes de pista

- [`bridge/`](bridge/README.md): ponte BLE → WebSocket, em Python. Roda no notebook e repassa a telemetria ao backend.
- [`robot-tests/`](robot-tests/): roteiro dos testes no robô real. `python ponte.py` mantém a conexão Bluetooth, e `--ws ws://localhost:8080/ws/telemetria` espelha a corrida no painel. `python t.py` manda os comandos (`corrida`, `reiniciar`, `calib`, `tof`, `diag`...) e guarda os logs e as métricas de cada corrida em `robot-tests/resultados/`.
- [`LOGS_E_MEDIDAS.md`](LOGS_E_MEDIDAS.md): como ler o log `reta:`, `curva:` e `nav:`. [`MEDICOES.md`](MEDICOES.md): as medidas feitas no robô.

## Estrutura (arquitetura limpa, de dentro para fora)

```
include/ · src/          núcleo + adapters (headers / implementação)
├── domain/              Entities - Maze, FloodFill, Odometry, DipDecoder, Pid, Maneuver
├── controller/          MotionController (PID de tração)
├── use_cases/           Navigator, SessionManager (FSM)
├── ports/               fronteiras - Sensor/Motion/Signal/Telemetry
├── protocol/            ProtocolV1 (apresentador - domínio → JSON)
├── telemetry/           TelemetryEmitter, TelemetryBuffer
└── adapters/            hardware (ESP-IDF) - I2C, motores, encoders, ToF, IMU, INA219, BLE
src/main.cpp         composition root (ESP-IDF); src/main.cpp é stub do host
test/                    testes do núcleo + doubles (simulation/, spy/)
esp32/                   subprojeto ESP-IDF (CMakeLists, sdkconfig, partitions)
bridge/                  ponte BLE→WebSocket (roda no PC)
```

Detalhes de build, presets, cobertura e fluxo TDD em [`GUIA_DESENVOLVIMENTO.md`](GUIA_DESENVOLVIMENTO.md).

> **Não acrescente arquivos de _hardware_ (esquemáticos, PCB) nesta pasta** - eles vão na pasta `hw/` do repositório do projeto.
