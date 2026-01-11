
#ifndef FLASHEPROM_H_
#define FLASHEPROM_H_

#include "main.h"


typedef struct
{
	uint32_t START_SECTOR;
	uint32_t SECTORS_AMOUNT;

	uint32_t *data; 			// pointer to an array allocated for EEPROM cells // указатель на массив, выделенный под ячейки EEPROM
	uint32_t data_regs_size; 	// size of data array (in bytes) // размер массива данных (в байтах)
	uint8_t CRC_control_flag; 	// Flag for the necessity of calculating and checking CRC // Флаг необходимости вычисления и проверки CRC

	uint32_t _start_addr;		// the address from which writing to flash will begin // адрес, с которого будет начинаться запись во флеш
	uint32_t _start_addr_2nd_page; // the address of the beginning of the second page (provided that more than 1 page of memory is used) - implements "reliable" data storage  // адрес начала второй страницы (при условии использования более 1 страницы памяти) - реализует "надёжное" хранение данных
	uint32_t _end_addr; 		// address of the end of the memory area allocated for EEPROM. // адрес конца области памяти, выделенной под EEPROM.
	uint32_t _res_addr; 		// current address of the end of the last data block. // текущий адрес конца последнего блока данных.
}FLASH_EEPROM_h;


//////////// Private parameters (do not change)
#define _DATAWIDTH 4                          // длина слова данных 32 бита - 4 байта
#define _WIDTHWRITE FLASH_TYPEPROGRAM_WORD    // длина слова 32бита при записи во Flash

#define CRC_CONTROL_ACTIVE 1	// checksum calculation is enabled // рассчёт контрольной суммы задействован (включён)
#define CRC_CONTROL_DEACTIVE 0 	// checksum calculation is disabled // рассчёт контрольной суммы не задействован (отключён)



void FlashEEPROM_init(FLASH_EEPROM_h* h,uint32_t start_flash_sector ,uint32_t sectors_amount ,uint32_t *flash_data ,uint32_t data_size_byte, uint32_t CRC_control_flag);
uint32_t read_data_from_FlashEEPROM(FLASH_EEPROM_h *h);
void write_to_FlashEEPROM(FLASH_EEPROM_h *h);
void write_to_FlashEEPROM_if_new_data(FLASH_EEPROM_h* h);
	
	
#endif /* FLASHPROM_H_ */
