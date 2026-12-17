#include "stm32g4xx.h"
#include "clock.h"

bool Clock_Init(void)
{
	RCC->CR &=~RCC_CR_HSEBYP; //Disable HSE bypass mode
	RCC->CR |= RCC_CR_HSEON; //Enable HSE oscillator

	uint32_t timeout = 10000000U;

	while(!(RCC->CR & RCC_CR_HSERDY)){
		if(--timeout == 0U){
			return false;
		}
	}
	RCC->PLLCFGR &=~RCC_PLLCFGR_PLLSRC_Msk;
	RCC->PLLCFGR |= (3U <<0); //Selects HSE oscillator as source

	RCC->PLLCFGR &=~RCC_PLLCFGR_PLLM_Msk;
	RCC->PLLCFGR |= (2U <<4); //Divide input clock by 3

	RCC->PLLCFGR &=~(0x7FU<<8); //Clear initial reset value
	RCC->PLLCFGR |= (36U <<8); //Multiply by 36

	RCC->PLLCFGR &=~RCC_PLLCFGR_PLLR_Msk; //Divide by 2

	RCC->APB1ENR1 |= (1U <<28); //Enable Power interface clock

	(void)RCC->APB1ENR1; //Reads the clock enable register

	PWR->CR1 = (PWR->CR1 &~PWR_CR1_VOS_Msk) | (1U <<PWR_CR1_VOS_Pos); //Sets Range 1 voltage scaling for 144MHz clock (default value)

	timeout = 10000000U;
	while(PWR->SR2 & PWR_SR2_VOSF){ //Wait for VOSF bit to clear
		if(--timeout ==0U){
			return false;
		}
	}

	PWR->CR5 |= (1U<<8); //Sets regulator to range 1 normal mode (default value)

	FLASH->ACR = (FLASH->ACR &~FLASH_ACR_LATENCY_Msk) | (4U << FLASH_ACR_LATENCY_Pos); //Clears latency field and configure four wait states
	if((FLASH->ACR & FLASH_ACR_LATENCY) != 4U){
		return false;
	}
	FLASH->ACR |= (7U<<8); //Enables Prefetch, Instruction cache, and data cache
	return true;
}
