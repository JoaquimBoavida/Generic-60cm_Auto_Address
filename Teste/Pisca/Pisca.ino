/*******************************************************************************
 *  DIAGNOSTICO MINIMO do controlador do digito de 60 cm.
 *  Nao usa o cristal (relogio interno HSI da variante Generic), nem PWM, nem
 *  watchdog, nem RS485: so' pinos, para ver se o STM32 corre o programa.
 *
 *  A cada 0.5 s alterna (1 Hz):
 *    PB13 LED1          -> o LED pisca (se nao piscar, medir o PB13: 0 V / 3.3 V)
 *    PB7  SELOUT        -> Q1 a conduzir / cortado (SEL_OUT 0 V / aberto)
 *    PA8  /OE           -> o digito todo ("8.") aceso / apagado, sem PWM
 *  Antes, envia 64 bits a 1 para os SCT2024 (PB3 CLK, PB4 LE, PB5 SDI).
 *
 *  Arduino IDE: Generic STM32F1 series / Generic F103C8Tx /
 *               U(S)ART "Enabled (no generic 'Serial')" / -Os
 ******************************************************************************/

#define BIT_CLK  (1u << 3)
#define BIT_LE   (1u << 4)
#define BIT_SDI  (1u << 5)

static inline void espera(void)
{
  for (uint8_t i = 0; i < 16; i++) __NOP();
}

void setup(void)
{
  pinMode(PA8, OUTPUT);  digitalWrite(PA8, HIGH);   /* /OE: apagado */
  pinMode(PB13, OUTPUT);
  pinMode(PB7, OUTPUT);
  pinMode(PB1, OUTPUT);  digitalWrite(PB1, LOW);    /* SP3485 a receber */

  __HAL_RCC_AFIO_CLK_ENABLE();
  __HAL_AFIO_REMAP_SWJ_NOJTAG();                    /* PB3/PB4 livres, SWD fica */
  pinMode(PB3, OUTPUT); pinMode(PB4, OUTPUT); pinMode(PB5, OUTPUT);

  GPIOB->BSRR = BIT_SDI;                            /* 64 bits a 1 */
  for (uint8_t i = 0; i < 64; i++) {
    espera(); GPIOB->BSRR = BIT_CLK; espera(); GPIOB->BSRR = BIT_CLK << 16;
  }
  GPIOB->BSRR = BIT_LE; espera(); GPIOB->BSRR = BIT_LE << 16;
}

void loop(void)
{
  static bool on = false;
  on = !on;
  digitalWrite(PB13, on ? HIGH : LOW);
  digitalWrite(PB7,  on ? HIGH : LOW);
  digitalWrite(PA8,  on ? LOW : HIGH);
  delay(500);
}
