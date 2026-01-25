#include "SysClock.h"
#include <debug.h>

volatile uint32_t counter = 0;
// Пример функции, вызываемой в прерывании SysTick каждую миллисекунду.
void myCallback(void) {
  counter++;
}

//==============================================================================
int main(void) {

  SystemCoreClockUpdate();

  // Этот макрос вызывает функцию глобального объекта Sysclock.Delay_ms(4000);
  delay(4000); // Задержка, чтобы отдуплился терминал в VSCode

  USART_Printf_Init(115200);
  printf("SystemClk: %lu\r\n", SystemCoreClock);      // Убедится, что частота процессора 48мГц
  printf("   ChipID: %08lx\r\n", DBGMCU_GetCHIPID()); // Просто выводим ID чипа

  Sysclock.begin(myCallback); // Это если нужно подключить собственный обработчик
  Sysclock.reset();           // Сброс счетчиков - необязательно, но если хочется

  counter = 0; // Обнуляем отладочный счетчик, который инкрементируется в собственном обработчике

  uint32_t lastPrintCounter = 0;
  uint32_t lastPrintMillis = 0;
  uint32_t lastPrintMicros = 0;
  // Проверяем работу функций и временные интервалы
  while (1) { // main loop
    // Быстро считываем все данные, а потом уже вычисляем и печатаем, иначе они разъедутся.
    uint32_t crntMillis = millis();
    uint32_t crntMicros = micros();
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
