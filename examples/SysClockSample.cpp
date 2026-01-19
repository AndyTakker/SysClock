#include "SysClock.h"

volatile uint32_t counter = 0;
// Пример функции, вызываемой в прерывании SysTick каждую миллисекунду.
void myCallback(void) {
  counter++;
}

//==============================================================================
int main(void) {
  SystemCoreClockUpdate();

  SysClock sc;          // Создаем объект класса SysClock
  sc.begin(myCallback); // Настраиваем его (если вызов функции не нужен, то просто sc.begin())
  sc.delay(4000);       // Задержка, чтобы отдуплился терминал в VSCode

  USART_Printf_Init(115200);
  printf("SystemClk: %lu\r\n", SystemCoreClock);      // Убедится, что частота процессора 48мГц
  printf("   ChipID: %08lx\r\n", DBGMCU_GetCHIPID()); // Просто выводим ID чипа

  sc.reset();
  counter = 0;

  uint32_t lastPrintCounter = 0;
  uint32_t lastPrintMillis = 0;
  uint32_t lastPrintMicros = 0;
  while (1) { // main loop
    uint32_t crntMillis = sc.millis();
    uint32_t crntMicros = sc.micros();
    uint32_t crntCounter = counter;

    if (crntMillis - lastPrintMillis >= 1000) { // Не забываем про знак равенства
      uint32_t millisPassed = crntMillis - lastPrintMillis;
      uint32_t microsPassed = crntMicros - lastPrintMicros;
      uint32_t counterPassed = crntCounter - lastPrintCounter;

      // Все вычисления важно делать до printf или других медленных процедур, т.к.
      // прерывания работают и счетчики могут измениться за время печати.
      printf("Counter %ld (%ld), Millis: %ld (%ld), Micros: %ld(%ld)\r\n",
             crntCounter, counterPassed,
             crntMillis, millisPassed,
             crntMicros, microsPassed);

      lastPrintMillis = crntMillis;
      lastPrintCounter = crntCounter;
      lastPrintMicros = crntMicros;
    }
  }
}
