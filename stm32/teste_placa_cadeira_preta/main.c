/*
 * Firmware de PRE-TESTE de placa - Cadeira Odontologica Preta STM32F103C8T6
 *
 * Programa independente do firmware da cadeira (nao contem a logica do produto).
 *  - Na 1a vez que roda, ativa a protecao contra leitura (RDP nivel 1) e reinicia.
 *  - Watch_Dog (PC13) alterna a cada 100 ms o tempo todo, igual ao firmware original.
 *  - Ao ligar: pisca rapido o Watch_Dog.
 *  - Aciona as saidas, uma de cada vez, 1 s cada:
 *      PB0 sobe assento, PB11 desce assento, PB3 sobe encosto,
 *      PB1 desce encosto, PB4 refletor, PA12 cuba.
 *  - Terminou a sequencia: pisca rapido o Watch_Dog (placa OK) e repete.
 */
#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))

#define RCC_APB2ENR   REG32(0x40021018UL)
#define AFIO_MAPR     REG32(0x40010004UL)

#define GPIOA_BASE    0x40010800UL
#define GPIOB_BASE    0x40010C00UL
#define GPIOC_BASE    0x40011000UL
#define GPIO_CRL(b)   REG32((b) + 0x00UL)
#define GPIO_CRH(b)   REG32((b) + 0x04UL)
#define GPIO_ODR(b)   REG32((b) + 0x0CUL)
#define GPIO_BSRR(b)  REG32((b) + 0x10UL)
#define GPIO_BRR(b)   REG32((b) + 0x14UL)

#define FLASH_KEYR    REG32(0x40022004UL)
#define FLASH_OPTKEYR REG32(0x40022008UL)
#define FLASH_SR      REG32(0x4002200CUL)
#define FLASH_CR      REG32(0x40022010UL)
#define FLASH_OBR     REG32(0x4002201CUL)
#define OB_RDP        (*(volatile uint16_t *)0x1FFFF800UL)

#define SYST_CSR      REG32(0xE000E010UL)
#define SYST_RVR      REG32(0xE000E014UL)
#define SYST_CVR      REG32(0xE000E018UL)
#define SCB_AIRCR     REG32(0xE000ED0CUL)

#define FLASH_KEY1    0x45670123UL
#define FLASH_KEY2    0xCDEF89ABUL
#define FLASH_SR_BSY  (1UL << 0)
#define FLASH_CR_OPTER (1UL << 5)
#define FLASH_CR_STRT (1UL << 6)
#define FLASH_CR_LOCK (1UL << 7)
#define FLASH_OBR_RDPRT (1UL << 1)
#define RDP_LEVEL0_KEY 0xA5U

#define HSI_HZ        8000000UL
#define WD_PERIOD_MS  100UL
#define SAIDA_ON_MS   1000UL
#define PISCA_MS      50UL
#define PISCA_VEZES   6U

#define WD_PIN        (1UL << 13)
#define PB_SAIDAS     ((1UL << 0) | (1UL << 1) | (1UL << 3) | (1UL << 4) | (1UL << 11))
#define PA_CUBA       (1UL << 12)

typedef struct
{
  uint32_t port;
  uint32_t pin;
} Saida_t;

static const Saida_t saidas[] = {
  { GPIOB_BASE, 1UL << 0  }, /* PB0  sobe assento  */
  { GPIOB_BASE, 1UL << 11 }, /* PB11 desce assento */
  { GPIOB_BASE, 1UL << 3  }, /* PB3  sobe encosto  */
  { GPIOB_BASE, 1UL << 1  }, /* PB1  desce encosto */
  { GPIOB_BASE, 1UL << 4  }, /* PB4  refletor      */
  { GPIOA_BASE, PA_CUBA   }, /* PA12 cuba          */
};

static volatile uint32_t ms_ticks;
static volatile uint32_t wd_auto = 1U;

void SysTick_Handler(void)
{
  ms_ticks++;
  if (wd_auto && (ms_ticks % WD_PERIOD_MS) == 0U)
  {
    GPIO_ODR(GPIOC_BASE) ^= WD_PIN;
  }
}

static void delay_ms(uint32_t ms)
{
  uint32_t start = ms_ticks;
  while ((uint32_t)(ms_ticks - start) < ms) { }
}

static void trava_leitura(void)
{
  if ((FLASH_OBR & FLASH_OBR_RDPRT) != 0U)
    return;
  if ((OB_RDP & 0xFFU) != RDP_LEVEL0_KEY)
    return; /* ja gravado, entra em vigor no proximo reset/religar */

  FLASH_KEYR = FLASH_KEY1;
  FLASH_KEYR = FLASH_KEY2;
  FLASH_OPTKEYR = FLASH_KEY1;
  FLASH_OPTKEYR = FLASH_KEY2;
  while (FLASH_SR & FLASH_SR_BSY) { }

  /* Apagar os option bytes deixa RDP = 0xFF (nivel 1) e o restante no padrao de fabrica */
  FLASH_CR |= FLASH_CR_OPTER;
  FLASH_CR |= FLASH_CR_STRT;
  while (FLASH_SR & FLASH_SR_BSY) { }
  FLASH_CR &= ~FLASH_CR_OPTER;
  FLASH_CR |= FLASH_CR_LOCK;

  SCB_AIRCR = 0x05FA0004UL;
  while (1) { }
}

static void pisca_wd(void)
{
  wd_auto = 0U;
  for (uint32_t i = 0; i < PISCA_VEZES * 2U; i++)
  {
    GPIO_ODR(GPIOC_BASE) ^= WD_PIN;
    delay_ms(PISCA_MS);
  }
  wd_auto = 1U;
}

int main(void)
{
  trava_leitura();

  RCC_APB2ENR |= (1UL << 0) | (1UL << 2) | (1UL << 3) | (1UL << 4); /* AFIO, GPIOA, GPIOB, GPIOC */

  /* PB3/PB4 sao JTAG apos o reset: desliga JTAG e mantem SWD (gravacao pelo ST-LINK) */
  AFIO_MAPR = (AFIO_MAPR & ~(7UL << 24)) | (2UL << 24);

  GPIO_BRR(GPIOB_BASE) = PB_SAIDAS;
  GPIO_CRL(GPIOB_BASE) = (GPIO_CRL(GPIOB_BASE) & ~0x000FF0FFUL) | 0x00022022UL; /* PB0,1,3,4 saida push-pull 2 MHz */
  GPIO_CRH(GPIOB_BASE) = (GPIO_CRH(GPIOB_BASE) & ~(0xFUL << 12)) | (0x2UL << 12); /* PB11 */

  GPIO_BRR(GPIOA_BASE) = PA_CUBA;
  GPIO_CRH(GPIOA_BASE) = (GPIO_CRH(GPIOA_BASE) & ~(0xFUL << 16)) | (0x2UL << 16); /* PA12 */

  GPIO_BRR(GPIOC_BASE) = WD_PIN;
  GPIO_CRH(GPIOC_BASE) = (GPIO_CRH(GPIOC_BASE) & ~(0xFUL << 20)) | (0x2UL << 20); /* PC13 */

  SYST_RVR = (HSI_HZ / 1000UL) - 1UL;
  SYST_CVR = 0U;
  SYST_CSR = 7U;

  pisca_wd();

  while (1)
  {
    for (uint32_t i = 0; i < sizeof(saidas) / sizeof(saidas[0]); i++)
    {
      GPIO_BSRR(saidas[i].port) = saidas[i].pin;
      delay_ms(SAIDA_ON_MS);
      GPIO_BRR(saidas[i].port) = saidas[i].pin;
    }
    pisca_wd();
  }
}
