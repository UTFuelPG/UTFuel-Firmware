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

## Interface touch

A direção proposta para a GUI é modular e personalizável sem computador ou celular. O usuário poderá organizar widgets de telemetria na própria tela da ECU. Uma grade com encaixe (snap-to-grid) é uma primeira opção prática: permite arrastar e dimensionar widgets respeitando as dimensões da tela e mantém alertas prioritários numa área fixa. A viabilidade final depende do display, resolução, controlador touch e memória escolhidos.

O ESP32 pode persistir o layout localmente. Dados de veículo e avisos de controle continuam vindo do STM32; a GUI não deve recalcular estados oficiais da ECU.

## PIN opcional para liberar a injeção

O comportamento desejado é:

1. Com a ignição desligada, a autorização fica bloqueada.
2. Ao ligar a parte elétrica, a ECU solicita o PIN na tela.
3. O STM32 valida o PIN e, se correto, libera a injeção.
4. A liberação permanece durante o uso e é removida quando o veículo é desligado.
5. Na próxima ativação, um novo PIN é necessário se a opção estiver habilitada.

O PIN é uma opção configurável, mas o STM32 deve ser a autoridade da validação e da permissão de injeção. O ESP32 apresenta o teclado e encaminha a tentativa; reinicialização ou perda do ESP32 não pode criar uma autorização. O STM32 precisa de um sinal elétrico confiável de ignição para detectar o ciclo de desligamento. A implementação também deve evitar cortar a injeção devido a uma falha da GUI enquanto o motor estiver funcionando.

O significado de “bloquear a partida” depende das saídas controladas pela ECU: bloquear a injeção impede o motor de funcionar, mas não necessariamente impede o motor de girar no arranque. A ligação ao relé de partida, se desejada, é uma decisão separada de hardware e segurança.

A proteção real contra roubo ainda depende de um projeto de segurança além da tela PIN: armazenamento protegido, limite de tentativas, recuperação autorizada, proteção de firmware e definição de ameaças. O PIN ainda não está implementado e não deve ser considerado um imobilizador validado.

## Implementação atual

O alvo HOST atual não implementa a comunicação entre dois microcontroladores, a GUI, a tela touch, o PIN nem saídas físicas da ECU. Esta arquitetura deve orientar o desenho futuro sem ser confundida com funcionalidade existente.
