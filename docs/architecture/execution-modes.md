UTFuel Execution Modes

1. HOST
   Executa no computador.
   Utilizado para testar lógica.
   O core expõe BOOT, READY, RUNNING, WARNING e FAULT por
   `utfuel_core_get_state()`. WARNING indica que o limite de troca
   configurado foi atingido.
   CLT e IAT ainda não possuem curvas de calibração; seus valores são
   marcados como inválidos na estrutura de dados.

2. STM32 BENCH
   Executa no STM32.
   Recebe sinais do simulador.

3. VEHICLE
   Futuramente executa na ECU instalada
   no veículo.

## Arquitetura alvo da ECU

A direção planejada é uma ECU com dois microcontroladores e dois firmwares:
STM32 para aquisição, processamento e controle principal; ESP32 para GUI e
tela touch. O ESP32 envia solicitações de interface ao STM32, que valida e
mantém autoridade sobre a lógica e as saídas de controle. O enlace interno e
seu protocolo ainda estão TBD. Veja `ecu-dual-mcu.md`.
