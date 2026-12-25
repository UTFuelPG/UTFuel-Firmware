# Configuração do veículo

Os valores usados pelo firmware HOST ficam em `firmware/config/utfuel_config.c`.
Eles são temporários e não devem ser tratados como calibração de um veículo real.

Ao alterar a configuração:

- `tire_circumference_m` e `final_drive_ratio` devem ser finitos e maiores que zero;
- todas as relações de marcha devem ser finitas e maiores que zero;
- as relações devem estar em ordem decrescente, da primeira à sexta marcha;
- cada valor de `shift_rpm` deve ser maior que zero.

`utfuel_core_init()` valida a configuração e retorna falha se qualquer regra
for violada. A calibração de troca e as relações atuais ainda precisam ser
substituídas e validadas para cada veículo alvo.
