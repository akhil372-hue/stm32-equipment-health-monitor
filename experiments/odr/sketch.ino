void setup() {
  RCC->IOPENR |= (1U << 0);

  // Configure PA5 and PA6 as outputs
  GPIOA->MODER &= ~((3U << 10) | (3U << 12));
  GPIOA->MODER |=  ((1U << 10) | (1U << 12));

  // Set PA6 HIGH
  GPIOA->ODR |= (1U << 6);
}

void loop() {
  // Set PA5 HIGH without changing PA6
  GPIOA->ODR |= (1U << 5);
  delay(1000);

  // Set PA5 LOW without changing PA6
  GPIOA->ODR &= ~(1U << 5);
  delay(1000);
}