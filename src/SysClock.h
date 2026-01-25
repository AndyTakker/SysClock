//==============================================================================
// Библиотека функций для работы со временем.
// !!! Нельзя использовать одновременно с другими функциями работы со временем !!!
// Например Delay_Init(), Delay_Ms() из debug.h , будет конфликт за ресурсы SysTick.
//
// Аналоги функций из Arduino:
// - millis(), micros() - неблокирующий запрос системного времени.
// - delay(), delayMicroseconds() - блокирующая задержка с приостановкой программы.
// Использование:
// 1) #include "SysClock.h"  - будет создан глобальный объект Sysсlock и его методы
//    сразу доступны.
// 2) Автоматически определяются ардуино подобные функции millis(), micros(),
//    delay(), delayMicroseconds(), но при этом доступ к методам Sysclock сохраняется
// 3) Если Arduino-style не нужен, можно определить макрос NO_SYSCLOCK_ARDUINO_STYLE
// 4) Глобальный объект Sysclock не будет создаваться, если определен один из макросов
//    NO_GLOBAL_INSTANCES или NO_GLOBAL_SYSCLOCK.
//    В этом случае необходимо создать экземпляр SysClock и вызвать Sysclock.begin()
//-----------------------------------------------------------------------------
#ifndef SYSCLOCK_H
#define SYSCLOCK_H
#include "ch32v00x.h"

// Макросы для работы с временем в стиле ардуино-подобных функций
#ifndef NO_SYSCLOCK_ARDUINO_STYLE
#define millis() Sysclock.Millis()
#define micros() Sysclock.Micros()
#define delay(ms) Sysclock.Delay_ms(ms)
#define delayMicroseconds(us) Sysclock.Delay_us(us)
#endif

// Глобальный обработчик (обязательно extern "C")
extern "C" void SysTick_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
extern "C" void TIM2_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));

class SysClock {
  public:
  using Callback = void (*)();

  SysClock();

  // Запрет копирования (singleton-style)
  SysClock(const SysClock &) = delete;
  SysClock &operator=(const SysClock &) = delete;

  void begin(Callback callback = nullptr);
  void end();
  void Delay_ms(uint32_t count);
  void Delay_us(uint32_t count);
  static uint32_t Micros();
  static uint32_t Millis();
  void reset();

  private:
  static volatile uint32_t overflow_count_; // Счетчик переполнений для micros()
  static volatile uint32_t millis_;         // Счетчик миллисекунд
  static Callback user_callback_;           // Пользовательский callback
  static void interruptHandler();           // Статический обработчик прерывания

  // Дружественная функция — настоящий обработчик прерывания, системный
  friend void ::SysTick_Handler(void);
  friend void ::TIM2_IRQHandler(void);
};

#if !defined(NO_GLOBAL_INSTANCES) && !defined(NO_GLOBAL_SYSCLOCK)
extern SysClock Sysclock;
#endif

#endif