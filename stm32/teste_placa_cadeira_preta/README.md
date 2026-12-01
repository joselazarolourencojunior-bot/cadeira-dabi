# Firmware de pré-teste de placa — Cadeira Odontológica Preta (STM32F103C8T6)

Programa **independente** do firmware da cadeira, para o fabricante testar as placas.
Não contém nada da lógica do produto (VZ, PT, botões, cuba). O `main.c` da cadeira não foi alterado.

Arquivo para enviar ao fabricante: **`teste_placa.hex`** (só ele).

## O que o teste faz
1. Na primeira vez que liga, ativa a **proteção contra leitura (RDP nível 1)** e reinicia sozinho.
2. Watch_Dog (PC13) alterna a cada 100 ms o tempo todo, igual ao firmware original.
3. Ao ligar: pisca rápido o Watch_Dog.
4. Aciona as saídas, uma de cada vez, 1 s cada:
   PB0 sobe assento → PB11 desce assento → PB3 sobe encosto → PB1 desce encosto → PB4 refletor → PA12 cuba.
5. Terminou: pisca rápido o Watch_Dog (placa OK) e repete a sequência.

## Como gravar (STM32CubeProgrammer + ST-LINK)
1. Conecte o ST-LINK (SWD) e clique em **Connect**.
2. Se a placa já estiver protegida (já foi testada antes): aba **OB** → Read Out Protection → **Level 0 (AA)** → **Apply** (isso apaga o chip).
3. **Erasing & Programming** → selecione `teste_placa.hex` → **Start Programming**.
4. Desconecte e religue a placa.

Placas que voltam do fabricante já vêm travadas pelo teste: antes de gravar o firmware final,
faça o passo 2 (Level 0 → apaga o chip).

## Compilar
`make` (precisa de `arm-none-eabi-gcc`). Gera `teste_placa.hex` e `teste_placa.bin`.
