//==============================================================================
// Библиотека функций для работы со временем.
// Аналоги функций из Arduino:
// - millis(), micros() - неблокирующий запрос системного времени.
// - delay(), delay_us() - блокирующая задержка с приостановкой программы.
//-----------------------------------------------------------------------------
#ifndef SYSCLOCK_H
#define SYSCLOCK_H
#include "ch32v00x.h"
#include "debug.h"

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
  void delay(uint32_t count);
  void delay_us(uint32_t count);
  static uint32_t micros();
  static uint32_t millis();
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

#endif