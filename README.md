# Generic 60 cm Auto Address

Controlador STM32F103C8 para dígitos de 7 segmentos de 60 cm (preços de combustível).
Cada dígito tem uma placa de cima com o controlador e uma placa de baixo rodada 180°,
com 4 × SCT2024 (18 mA por saída) e LEDs brancos a 24 V. Os dígitos ligam-se em
serpentina (cabos 1:1 `OUTPUT` → `INPUT`) com RS485 e auto-endereçamento pelo
`SEL_IN`/`SEL_OUT`.

- `Digito_STM32/` — sketch Arduino (core STM32). A lógica sem Arduino está em `digito.h`.
- `PROTOCOLO.md` — tramas RS485 e sequência de endereçamento para o master.
- `tools/test_digito.cpp` — testes de `digito.h` no PC:
  `g++ -std=c++11 -Wall -o test_digito tools/test_digito.cpp && ./test_digito`
- `tools/digito_pc.py` — envia comandos por um adaptador USB-RS485 (sem master).

## Versão de teste — `Teste/`
`Teste/firmware/Digito_Teste_F103C8.hex`: igual à versão normal, mas arranca sempre no teste dos
dígitos sem jumpers (0..9 com o ponto, 1 s cada, com brilho 200 e depois 25, sempre a alternar). No ciclo a 200 o "8." fica 60 s a 255 (sem PWM), para medir o consumo e a temperatura dos drivers.
Com MODE1 + MODE2 faz o teste das 64 saídas. Não responde ao RS485. Código em `Teste/Digito_Teste/`.

## Diagnóstico mínimo — `Teste/firmware/Pisca_F103C8.hex`
Sem cristal (HSI), sem PWM, sem watchdog: a 1 Hz pisca o LED1 (PB13), liga/desliga o Q1 (PB7) e
acende/apaga o dígito todo pelo /OE (PA8), depois de enviar 64 bits a 1. Código em `Teste/Pisca/`.

## Gravar (PC de campo)
`firmware/Digito_STM32_F103C8.hex` (ou o `.bin` no endereço `0x08000000`) com um ST-Link no
conector PROG (VCC, GND, SWDIO, SWCLK) e o STM32CubeProgrammer: Connect → Open file → Download.
O endereço e o brilho gravados ficam na última página da flash e só se apagam com "Full chip erase".
**Depois de gravar, o STM32 fica parado pelo ST-Link** (o PROG não tem NRST): marcar "Run after
programming" no STM32CubeProgrammer, ou desligar o ST-Link e desligar/ligar a alimentação.

## Compilação
Arduino IDE, core "STM32 MCU based boards" (STMicroelectronics):
Generic STM32F1 → Generic F103C8Tx, U(S)ART "Enabled (no generic 'Serial')", Optimize -Os.
Compilado com o core 3.0.0: ~20 KB (30 % da flash).

## Jumpers (lidos no arranque)
- MODE1: teste 0..9 com o ponto, 1 s cada.
- MODE1 + MODE2: acende as 64 saídas uma de cada vez (confirma o mapa dos segmentos).
