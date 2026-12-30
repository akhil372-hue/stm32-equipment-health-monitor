void setup() {
  RCC->IOPENR |= (1U << 0);
  GPIOA->MODER &= ~(3U << 10);
  GPIOA->MODER |= (1U << 10);
}

void loop() {
  GPIOA->ODR = (1U << 5);
  delay(1000);
  GPIOA->ODR = 0;
  delay(1000);
}
