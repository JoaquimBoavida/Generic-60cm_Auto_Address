# Generic 60 cm Auto Address — notas do projeto

Dígitos de 60 cm para preços de combustível (não é o painel de acidentes da Indaqua).

## Onde se trabalha
- Pasta de trabalho do utilizador (Windows, Nextcloud): `C:\Users\Joaquim Boavida\Nextcloud\Multidigital\Trabalho_JB\Bombas\Firmware_STM32\60CM` = `Multidigital/Trabalho_JB/Bombas/Firmware_STM32/60CM` em cloud.multidigital.com.
- O git (GitHub) continua a ser a origem; depois de cada alteração (código ou `firmware/`), fazer commit e `sh tools/nextcloud_sync.sh` para actualizar essa pasta.

## Hardware
- Controlador (PCB próprio, pads castelados): STM32F103C8 + SP3485 + EL357NB (SEL_IN) + transístor (SEL_OUT) + AP63203 (24 V → 3,3 V).
- PA9/PA10 USART1 RS485, PB1 DE+/RE (pull-down 10k, sempre LOW: só recebe), PB3 CLK, PB4 LE, PB5 SDI, PA8 /OE (TIM1_CH1, PWM2), PB6 SELIN (LOW = anterior activo), PB7 SELOUT (HIGH = activo), PB9 MODE1, PB8 MODE2, PB13 LED.
- Cadeia SDI → cima U1 → cima U2 → baixo U1 → baixo U2 (64 bits, o primeiro bit enviado acaba no OUT15 do último). Placa de baixo rodada 180°: A→d, B→e, F→c. B = cima à direita e ordem dos bits confirmados na placa (2026-11-28: os dígitos 0..9 estão certos).
- SCT2024 com VDD 3,3 V vindo do controlador. Cadeias de 7 LEDs brancos nos 24 V têm pouca folga (~2,3 V).
- O PROG (VCC, GND, SWDIO, SWCLK) não tem NRST: depois de gravar o STM32 fica parado até desligar/ligar (ou "Run after programming"). Testado na placa em 2026-11-28: o firmware corre.
- PB3/PB4 são do JTAG: `__HAL_AFIO_REMAP_SWJ_NOJTAG()` no arranque.

## Firmware
- Endereçamento comandado pelo master: `r` (todos activam o SEL_OUT) e depois `a n`; só aceita o que tem o SEL_IN inactivo, lido no `#` da trama (no fim do `a` o anterior já largou o SEL_OUT).
- Endereço e brilho na EEPROM emulada, gravados só com o barramento parado 300 ms (a escrita pára o CPU).
- Core STM32 3.x: classe `Uart` (não `HardwareSerial(rx, tx)`).
- PWM do brilho no /OE confirmado na placa (2026-11-28: 200 brilhante, 25 fraco, não está invertido).
- `HardwareTimer::setCaptureCompare` usa `TICK_COMPARE_FORMAT` (não `TICK_FORMAT`, que é do `setOverflow`).
- Binários em `firmware/` (core 3.0.0, pnum=GENERIC_F103C8TX, xserial=none, opt=osstd; o SystemClock_Config é do sketch: cristal 8 MHz → 72 MHz, sem cristal HSI 64 MHz). Compilado na nuvem com arduino-cli: o ctags do Debian gera mal os protótipos do `.ino`, por isso compilou-se uma cópia com o código num `main.cpp` (no Arduino IDE compila directamente).
- `Teste/Digito_Teste/` é uma cópia do sketch (com `digito.h`) que arranca sempre no teste dos dígitos, alternando brilho 200 e 25. Ao mudar o firmware normal, actualizar também a cópia e o binário em `Teste/firmware/`.
- O master ainda não está feito.
