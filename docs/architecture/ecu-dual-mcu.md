# Arquitetura planejada da ECU com dois microcontroladores

**Status:** direção arquitetural planejada; ainda não implementada nem validada em hardware.

**Topologia pretendida:** STM32 e ESP32 na mesma PCB personalizada.

**Ajuste de parâmetros em operação:** desejável, mas opcional; não é requisito para a primeira versão da ECU.

## Responsabilidades

### STM32 — firmware principal da ECU

- Adquirir e processar os sinais dos sensores e do motor.
- Executar a lógica principal de gerenciamento e controle.
- Comandar os drivers de saída da ECU, incluindo as funções de injeção previstas.
- Ser a fonte autoritativa dos estados, medições e configurações aceitas pela ECU.

### ESP32 — firmware da interface gráfica

- Controlar a tela touch e renderizar a GUI da ECU.
- Apresentar dados e estados enviados pelo STM32.
- Coletar interações do usuário e encaminhar solicitações ao STM32.
- Mostrar confirmação ou rejeição das solicitações de acordo com a resposta do STM32.

O ESP32 da GUI não deve comandar diretamente os drivers de injeção nem substituir a lógica de controle do STM32. O STM32 valida comandos e configurações recebidos antes de aplicá-los.

## Fluxo planejado

```text
Sensores e entradas do motor
            |
            v
   STM32 — ECU principal <────── comandos/configuração ──────┐
            |                                                  |
            ├── saídas de controle da ECU                     |
            |                                                  |
            └──── medições/estado ────> ESP32 — GUI touch ─────┘
```

O canal de comunicação interno entre os microcontroladores ainda não foi definido. UART, CAN ou SPI são possibilidades a avaliar, não decisões tomadas. Como os dois chips devem ficar na mesma PCB, a escolha deve considerar volume de telemetria, simplicidade, imunidade a ruído e complexidade do hardware. Também estão em aberto o formato/versionamento do protocolo, a frequência de atualização, o tratamento de dados antigos, a confirmação de comandos e o comportamento durante reinicialização ou perda de comunicação.

Se a edição de parâmetros com o motor funcionando for implementada, o STM32 deve continuar como autoridade: validar o parâmetro e seu valor, aplicar limites e condições de operação, e confirmar ao ESP32 o valor efetivamente aceito. A lista de parâmetros ajustáveis, os que exigem motor parado e a forma de persistir as alterações ainda precisam ser definidos. A GUI não deve depender desse recurso para a operação básica da ECU.

## Relação com o simulador de bancada

O ESP32-S3 descrito no [documento de tradução de sinais](../hardware-interface/signal-translation.md) exerce o papel de simulador externo: recebe comandos do TestBench e gera sinais físicos para as entradas da ECU. O ESP32 descrito aqui exerce o papel de interface gráfica instalada na ECU. São responsabilidades distintas; o hardware final ainda precisa definir se serão placas separadas e como cada uma será conectada.

```text
TestBench ──> ESP32-S3 simulador externo ── sinais físicos ──> STM32 ECU
                                                                  │
                                                     enlace interno TBD
                                                                  │
                                                                  v
                                                        ESP32 da GUI
                                                                  │
                                                            tela touch
```

## Implementação atual

O alvo HOST atual não implementa a comunicação entre dois microcontroladores, a GUI, a tela touch nem saídas físicas da ECU. Esta arquitetura deve orientar o desenho futuro sem ser confundida com funcionalidade existente.
