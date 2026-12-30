void setup(){
  RCC->IOPENR |=(1U<<0);
  GPIOA->MODER &= ~((3U<<10)|(3U<<12));
  GPIOA->MODER |= ((1U<<10)|(1U<<12));
  GPIOA->ODR |= (1U<<6);
}
void loop(){
  GPIOA->ODR |= (1U<<5);
  delay(1000);
  GPIOA->ODR &=~(1U<<5);
  delay(1000);
  

}