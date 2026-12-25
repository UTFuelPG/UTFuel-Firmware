# UTFuel-Firmware

> Plataforma acadêmica de gerenciamento eletrônico automotivo desenvolvida por estudantes da UTFPR – Câmpus Ponta Grossa.

![Status](https://img.shields.io/badge/status-em%20desenvolvimento-yellow)
![Versão](https://img.shields.io/badge/version-0.1.0-blue)
![UTFPR](https://img.shields.io/badge/UTFPR-Ponta%20Grossa-purple)
![UTFUEL](https://img.shields.io/badge/UT-FUEL-red)

---

## Sobre o projeto

O **UTFuel** é um projeto multidisciplinar voltado ao desenvolvimento de uma plataforma própria de eletrônica e sistemas embarcados para aplicações automotivas.

O projeto busca integrar estudantes principalmente das áreas de:

- Engenharia Elétrica;
- Engenharia Mecânica;
- Ciência da Computação;
- Análise e Desenvolvimento de Sistemas;
- áreas relacionadas a sistemas embarcados, controle e desenvolvimento tecnológico.

O desenvolvimento será realizado de forma gradual, iniciando por estudos, levantamento de requisitos, prototipagem, aquisição de dados, comunicação entre sistemas e testes em bancada.

No longo prazo, o objetivo é desenvolver uma plataforma capaz de realizar funções de gerenciamento eletrônico automotivo, aquisição de dados, diagnóstico, telemetria e outras aplicações experimentais.

---

## Objetivo

Desenvolver uma plataforma acadêmica de sistemas embarcados automotivos composta por hardware, firmware e software próprios, permitindo:

- formação prática dos estudantes;
- desenvolvimento tecnológico;
- experimentação;
- pesquisa aplicada;
- atividades de extensão;
- integração com projetos veiculares da universidade;
- compartilhamento de conhecimento com a comunidade.

---

## Situação atual

**Fase:** Estruturação inicial / Proof of Concept

Atualmente o projeto encontra-se nas etapas de:

- formação da equipe;
- levantamento de requisitos;
- organização da documentação;
- definição da arquitetura;
- desenvolvimento das primeiras ferramentas;
- planejamento da bancada de testes;
- estruturação para homologação como projeto de extensão.

> A UTFuel ainda não deve ser considerada uma ECU pronta para utilização em veículos.

---

## Desenvolvimento incremental

O projeto será desenvolvido em etapas.

### Fase 0 — Estruturação

- organização da equipe;
- levantamento de requisitos;
- documentação;
- definição dos padrões de desenvolvimento;
- escolha inicial das tecnologias.

### Fase 1 — Prova de conceito

- leitura de sensores;
- comunicação CAN;
- comunicação com computador;
- simulador de sinais;
- datalog;
- primeiros protótipos eletrônicos.

### Fase 2 — Bancada

- hardware próprio;
- firmware embarcado;
- simulador de motor;
- UTFuel TestBench;
- testes automatizados;
- diagnóstico e validação.

### Fase 3 — Controle experimental

- controle de atuadores;
- sincronismo;
- estratégias de gerenciamento;
- testes com cargas reais;
- validação em ambiente controlado.

### Fase 4 — Integração veicular

- testes em paralelo com sistemas existentes;
- integração CAN;
- aquisição de dados;
- validação progressiva em veículo.

---

## Firmware nesta branch

O firmware atualmente tem um alvo HOST em C11 para exercitar a lógica e o
protocolo no computador. O fluxo recebe um pacote `IN`, converte TPS e MAP,
estima a marcha a partir de RPM e velocidade, calcula o aviso de troca e
responde com `OUT`. O protocolo também suporta `PING`/`PONG`.

CLT e IAT ainda não têm curvas de calibração. Os campos de temperatura são
marcados como inválidos; os valores de resistência recebidos ainda não são
convertidos em temperatura. A configuração de pneu, transmissão e RPM de troca
é temporária e deve ser validada para cada veículo.

O estado do core pode ser consultado pela API C. `READY` indica inicialização
concluída, `RUNNING` uma amostra processada, `WARNING` o limite de troca
atingido e `FAULT` falha de configuração ou inicialização da HAL. Esse estado
ainda não faz parte do pacote `OUT`.

A arquitetura futura prevê dois firmwares na mesma PCB da ECU: o STM32 como
controlador principal e um ESP32 dedicado à GUI touch. Alterar parâmetros com
o motor funcionando é desejável, mas opcional; os limites e parâmetros aceitos
terão de ser validados pelo STM32. O enlace interno e seu protocolo ainda não
foram definidos. O plano também prevê uma GUI modular com widgets organizáveis
na própria tela e um PIN opcional para autorizar a injeção a cada ciclo de
ignição. Esses recursos ainda não estão implementados. Consulte
[a arquitetura planejada de dois microcontroladores](docs/architecture/ecu-dual-mcu.md).

## Compilar e testar no HOST

Requisitos: CMake 3.20 ou superior e um compilador C11.

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

O alvo `utfuel_host` lê mensagens pela entrada padrão e escreve respostas na
saída padrão. Os testes unitários e de protocolo não precisam de ECU física.

## Documentação

- [Padrões para alterações e agentes](AGENTS.md)
- [Protocolo HOST UTFuel v0.1](docs/protocols/utfuel-protocol-v0.1.md)
- [Modos de execução](docs/architecture/execution-modes.md)
- [Arquitetura planejada de dois microcontroladores](docs/architecture/ecu-dual-mcu.md)
- [Configuração temporária de veículo](config/engines/default.md)
