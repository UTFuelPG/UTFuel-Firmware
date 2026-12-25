## Unreleased

- Endurecida a validação dos pacotes `IN` e `PING`, com rejeição de campos extras, números inválidos e overflow.
- Adicionados testes de validação do protocolo, configuração, estado do core e tolerância da detecção de marcha.
- Validada a configuração temporária do veículo durante a inicialização do core.
- Expostos estados do core e indicadores de validade para temperaturas CLT/IAT ainda sem calibração.
- Adicionada histerese à detecção de marcha e documentação de build/teste HOST.

v0.0.0 (03/09/2026)
- Projeto Criado

v0.1.0 (03/09/2026)
- adicionado a biblioteca ESP32
- adicionado o codigo de inicialização do firmware do protótipo 0.1.0
- adicionado classes do codigo firmware/main/main.c
 
v0.1.0.1 (04/09/2026)
- removido a arquitetura e codigos da arquitetura ESP32
- adicionado a arquiterura do STM32

v0.1.0.2 (04/09/2026)
- adicionado arquitetura inicial do Firmware da UTFuel
- Adicionado modo de execução de HOST
- Adicionado protocolo de Input Externo
- Adicionado suporte de sequencias de ID
- Conversão de TPS
- Conversão de MAP
- Conversão de Marcha
- Detecção de Marcha
- Indicador de troca de Marcha
- Comunicação PING PONG
- CMake host build
