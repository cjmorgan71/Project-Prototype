void CAN_Init(void){
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN; //Enable GPIOB peripheral clock

	RCC->CCIPR &=~(3U<<24); //Select PCLK1 as the FDCAN kernel clock
	RCC->CCIPR |= (2U<<24);

	RCC->APB1ENR1 |= RCC_APB1ENR1_FDCANEN; //Enable FDCAN peripheral clock

	(void)RCC->APB1ENR1;
}
