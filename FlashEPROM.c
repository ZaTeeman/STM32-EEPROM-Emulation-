/*
 *
 * @author      ZaTeeman (Даниил Козлов)
 * @version     1.0.0
 * @license     GNU General Public License
 * @github      https://github.com/ZaTeeman
 
 	ENG
 	* To use the library, you need:
	* 	1) Create a FLASH_EEPROM_h structure. This structure stores the virtual EEPROM settings.
	* 	Multiple structures can be created to emulate multiple EEPROM memory areas.
	* 	Example:
	* 		FLASH_EEPROM_h flash_h;
	*
	* 	(i) When creating multiple virtual EEPROM memory areas, ensure that they do not overlap in the flash memory.
	*
	* 	2) Create an int32_t or uint32_t array with the data to be stored in the flash memory.
	* 	Each array element can be considered an EEPROM memory register.
	* 	Example:
	* 		int32_t flash_data[5] = {0,};
	*
	* 	3) Call FlashEEPROM_init() and pass the virtual EEPROM memory settings:
	*	Example:
	* 		FlashEEPROM_init(&flash_h, FLASH_SECTOR_6, 2, (uint32_t *)flash_data, sizeof(flash_data), CRC_CONTROL_ACTIVE);
	*
	* 	(i) When defining the starting sector (e.g., FLASH_SECTOR_6) and the number of sectors (e.g., 2), it is important to ensure that the specified memory area
	* 	does not conflict with program memory and does not extend beyond the microcontroller's memory limits.
	*
	* 	4) To write data, it is recommended to use the write_to_FlashEEPROM_if_new_data() function.
	* 	This function saves data only if the data in the flash_data array differs from the last saved data. * This saves memory resources and improves programming ease.
	* 	Example:
	* 		write_to_FlashEEPROM_if_new_data(&flash_h);
	*
	* 	5) To write data to memory, you can also use the write_to_FlashEEPROM() function.
	* 	This function will forcefully write all data from the flash_data array to the EEPROM, without checking it against what has already been written.
	* 	Example:
	* 		write_to_FlashEEPROM(&flash_h)
	*
	* 	6) To read data from memory, use the read_data_from_FlashEEPROM() function.
	* 	This function will read data from memory and save it to the corresponding cells (registers) of the flash_data array.
	* 	Example:
	* 		read_data_from_FlashEEPROM(&flash_h);
	*
	* 	(i) The function returns
	* 	0 on successful reading,
	* 	1 if the data is corrupted but recovered successfully (reading previously written data) (only if checksum calculation is enabled)
	* 	2 if the given, confirmed data is not found (only if checksum calculation is enabled)
	*
	* 	7) Enjoy life =)
	*
	* (i) If the FLASH_EEPROM_h structure settings are changed (number of registers, starting sector, number of sectors, etc.)
	* all previously written data is considered incorrect. It should be updated upon first power-on.
	*
	* (i) By default, the flash memory in the stm32 microcontroller is filled with 0xFFFFFFFF. When reading the memory for the first time
	* (when no values ​​have yet been written), 0xFFFFFFFF will be read. This can be critical for some programs.
	*
	* (i) This library implements "safe" data overwriting: when the memory is full, the first page is cleared first,
	* data is saved to it, and then all subsequent pages are cleared. This prevents data loss in the event, for example,
	* of a power outage during a memory erase.
	* The "safe" overwriting mechanism only works if more than one flash memory sector is allocated for EEPROM emulation.
	*
	* (i) The FlashSectors.h file contains descriptions of the flash memory sectors of several microcontrollers. This description is necessary for
	* the correct operation of library functions. If you need to use a microcontroller that is not listed in FlashSectors.h,
	* describe its flash memory structure similarly to existing ones.
	*


	RUS
	* Для использования библиотеки необходимо:
	* 	1) Создайте структуру FLASH_EEPROM_h. Структура хранит настройки виртуальной EEPROM.
	* 	    Можно создать несколько структур для эмуляции нескольких областей EEPROM - памяти.
	* 	    Пример:
	* 	 		FLASH_EEPROM_h flash_h;
	*
	*     (i) При создании нескольких областей виртуальной EEPROM - памяти следует следить за тем, чтобы они не наложились во Flash памяти.
	*
	* 	2) Создайте массив типа int32_t или uint32_t с данными для сохранения во flash память.
	* 		Каждый элемент массива можно рассматривать как регистр EEPROM памяти.
	* 		Пример:
	* 			int32_t flash_data[5] = {0,};
	*
	* 	3) Вызовите FlashEEPROM_init() и передайте настройки виртуальной EEPROM - памяти:
	* 		Пример:
	* 			FlashEEPROM_init(&flash_h, FLASH_SECTOR_6, 2, (uint32_t *)flash_data, sizeof(flash_data), CRC_CONTROL_ACTIVE);
	*
	*     (i) При определении начального сектора (например FLASH_SECTOR_6) и количества секторов (например 2) важно следить чтобы указанная область
	*     памяти не конфликторала с памятью программы и не выходила за пределы памяти микроконтроллера
	*
	* 	4) Для записи данных рекомендуется использовать функцию write_to_FlashEEPROM_if_new_data()
	* 		Эта функция сохраняет данные, только при условии, что данные в массиве flash_data отличаются от последних сохранённых.
	* 		Тем самым экономится ресурс памяти, и повышается удобство программирования
	*		Пример:
	*			write_to_FlashEEPROM_if_new_data(&flash_h);
	*
	* 	5) Для записи данных в память так же можно использовать функцию write_to_FlashEEPROM()
	*		Эта функция принудительно запишет все данные из массива flash_data в EEPROM, не сверяя их с уже записанными
	*		Пример:
	*			write_to_FlashEEPROM(&flash_h)
	*
	* 	6) Для чтения данных из памяти используется функция  read_data_from_FlashEEPROM()
	* 		Эта функция прочитает данные из памяти и сохранит их в соответствующие ячейки (регистры) массива flash_data
	*		Пример:
	*			read_data_from_FlashEEPROM(&flash_h);
	*
	*		(i) Функция возвращает
	*		0 при успешном чтении,
	*		1 при повреждении данных, но успешном восстановлении (считывании предыдущих записанных данных) (только при активированном расчёте контрольной суммы)
	*		2 если данный, подтверждённые не найдены (только при активированном расчёте контрольной суммы)
	*
	* 	7) Наслаждайтесь жизнью =)
	*
	*	(i) в случае изменения настроек структуры FLASH_EEPROM_h (количество регистров, начального сектора, количества секторов и т.д.)
	*	все данные, записанные до этого считаются некорректно. Следует их обновить при первом включении.
	*
	*	(i) По умолчанию Flash-память в микроконтроллере stm32 заполнена 0xFFFFFFFF. При первом чтении памяти
	*	(когда ещё не записаны никакие значения) прочитается именно 0xFFFFFFFF. Это может быть критично для некоторых программ.
	*
	*	(i) Данная библиотека реализует "безопасную" перезапись данных: при заполнении всей памяти, сначала очищается первая страница,
	*	в неё сохраняются данные, а после этого очищаются все последующие страницы. Это позволяет не потерять данные в случае, например
	*	отключения питания в момент стирания памяти.
	*	Механизм "безопасной" перезаписи работает только при условии, что под эмуляцию EEPROM выделено более 1 сектора flash памяти.
	*
	*	(i) Файл FlashSectors.h содержит описание секторов flash-памяти нескольких микроконтроллеров. Это описание необходимо для
	*	корректной работы функций библиотеки. Если требуется использовать микроконтроллер, которого нет в файле FlashSectors.h,
	*	опишите структуру его flash-памяти по аналогии с уже имеющимися.
	*
	*/

#include "FlashEPROM.h"
#include "FlashSectors.h"
#include <string.h>


/////// FUNCTIONS FOR SEARCHING START AND END ADDRESSES OF MEMORY ///////
uint32_t _flash_sector_start_addr(uint32_t sector_num)
{
    // sector_info должен быть определен в FlashSectors.h
    if (sizeof(sector_info) > 0 && sector_num < sizeof(sector_info)/sizeof(FlashSectorInfo))
    {
        return sector_info[sector_num].start_addr;
    }
    return 0;
}

uint32_t _flash_sector_end_addr(uint32_t sector_num)
{
    if (sizeof(sector_info) > 0 && sector_num < sizeof(sector_info)/sizeof(FlashSectorInfo))
    {
        return sector_info[sector_num].end_addr;
    }
    return 0;
}

uint32_t _calc_CRC(uint32_t res_addr, uint32_t data_size_byte)
{
	uint32_t result_crc = 0;

	uint32_t start_data_adr = res_addr - data_size_byte - _DATAWIDTH; // сдвигаемся на начало последних данных

	for(uint16_t i = 0; i < data_size_byte/_DATAWIDTH; i++)
	{
		result_crc += *(uint32_t*)start_data_adr; // читаем
		start_data_adr = start_data_adr + _DATAWIDTH;
	}
	result_crc = (result_crc - 1) & 0xFFFFFFFE; // последний бит всегда должен быть 0, для корректного поиска конца ячейки данных
	return result_crc;
}


//////////////////////// MEMORY CLEANING /////////////////////////////
void _erase_flash(uint32_t START_SECTOR, uint32_t SECTORS_AMOUNT)
{
	static FLASH_EraseInitTypeDef EraseInitStruct;     // структура для очистки флеша

	EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS; // постраничная очистка, FLASH_TYPEERASE_MASSERASE - очистка всего флеша
	EraseInitStruct.Sector = START_SECTOR;
	EraseInitStruct.NbSectors = SECTORS_AMOUNT;
	EraseInitStruct.Banks = FLASH_BANK_1; // FLASH_BANK_2 - банк №2, FLASH_BANK_BOTH - оба банка
	uint32_t page_error = 0; // переменная, в которую запишется адрес страницы при неудачном стирании

	HAL_FLASH_Unlock(); // разблокировать флеш

	HAL_FLASHEx_Erase(&EraseInitStruct, &page_error);

	HAL_FLASH_Lock();
}

//////////////////////// INITIALIZING SECTOR ADDRESSES /////////////////////////////
/*
 *  h - указатель на структуру типа FLASH_EEPROM_h, хранит настройки виртуальной EEPROM
 *  start_flash_sector - сектор Flash памяти микроконтроллера, с которого начнётся запись виртуальной EEPROM.  Определение берётся из файла stm32f4xx_hal_flash_ex.h
 *  sectors_amount - количество секторов Flash памяти микроконтроллера, включая start_flash_sector, которые будут заняты виртуальной EEPROM
 *  flash_data - указатель на массив типа uint32_t, является представлением регистров виртуальной EEPROM
 *  data_size_byte - размер массива flash_data (в байтах)
 *  CRC_control - Флаг контроля CRC. Возможные значения:    CRC_CONTROL_ACTIVE    ;    CRC_CONTROL_DEACTIVE
 *
 * Возвращаемые значения:
 * 0 - Данные успешно прочитаны
 * 1 - Данные испорчены. Прочитаны более старые данных.		(только при активированном расчёте контрольной суммы)
 * 2 - Ошибка. данные не найдены.	(только при активированном расчёте контрольной суммы)
 *
 */
void FlashEEPROM_init(FLASH_EEPROM_h* h,uint32_t start_flash_sector ,uint32_t sectors_amount ,uint32_t *flash_data ,uint32_t data_size_byte, uint32_t CRC_control)
{
	h->START_SECTOR = start_flash_sector;
	h->SECTORS_AMOUNT = sectors_amount;
	h->data = flash_data;
	h->data_regs_size = data_size_byte;
	h->CRC_control_flag = CRC_control;
	// Определяем адреса начала и конца области памяти, выделенной под EEPROM
	h->_start_addr = _flash_sector_start_addr(h->START_SECTOR);
	h->_end_addr = _flash_sector_end_addr(h->START_SECTOR + h->SECTORS_AMOUNT - 1);

	h->_res_addr = 0;

	// в случае, если выделено более 1 сектора, задаём адрес начала 2го сектора (для организации "безопасное" хранение данных)
	if (h->SECTORS_AMOUNT > 1)
		{
		h->_start_addr_2nd_page = _flash_sector_start_addr(h->START_SECTOR+1);
		}
	else
		{
		h->_start_addr_2nd_page = 0;
		}
}

//////////////////////// SEARCH FREE CELLS/////////////////////////////
uint32_t _flash_search_adress(FLASH_EEPROM_h* h)
{
	uint32_t current_address = h->_end_addr-3;
	while(0xFFFFFFFF == *(uint32_t*)current_address)
	{
		current_address -= 4;
		if (current_address < h->_start_addr)
			{
			return h->_start_addr ;
			}
	}

	return current_address  + _DATAWIDTH ;
}

//////////////////////// WRITING DATA /////////////////////////////
void write_to_FlashEEPROM(FLASH_EEPROM_h* h)
{

	// ищем адрес последних данных (если первый вызов функции и адрес ещё не искался)
	if (!h->_res_addr)
		{
		h->_res_addr = _flash_search_adress(h); // ищем свободные ячейки начиная с последнего известного адреса
		}


	uint32_t *first_page_0data_addr = (uint32_t *)(h->_start_addr + h->data_regs_size); // ищем адрес терминирующего слова 1й записи данных на 1й страници
	uint32_t first_page_0data = *first_page_0data_addr;

	uint8_t errase_2nd_page_flag = 0;// флаг необходимости стирания 2й и последующих ячеек данных
	if(h->_start_addr_2nd_page)// если под EEPROM выделено более 1 сектора Flash
	{
		// если данные уверенно записываются на 2ю страницу и на 1й странице нсть данные
		if(h->_res_addr > h->_start_addr_2nd_page + (h->data_regs_size + _DATAWIDTH) * 2 && first_page_0data != 0xFFFFFFFF)
		{// стираем первую страницу
			_erase_flash(h->START_SECTOR, 1);
		}
		// В случае, если адрес записи новых данных выходит за границы выделенной памяти - стираем память ставим указатель на её начало.
		if (h->_res_addr + (uint32_t)((h->data_regs_size + _DATAWIDTH ) * 2) >= h->_end_addr)
		{
			errase_2nd_page_flag = 1;
			h->_res_addr = h->_start_addr;
		}
	}
	else// если под EEPROM выделен 1 сектор Flash
	{
		// В случае, если адрес записи новых данных выходит за границы выделенной памяти - стираем память ставим указатель на её начало.
		if (h->_res_addr + (uint32_t)(h->data_regs_size + _DATAWIDTH ) >= h->_end_addr)
		{
			_erase_flash(h->START_SECTOR, h->SECTORS_AMOUNT);
			h->_res_addr = h->_start_addr;
		}

	}

	// начинаем запись
		HAL_FLASH_Unlock(); // разблокировать флеш

		for(uint16_t i = 0; i < h->data_regs_size/_DATAWIDTH; i++)
		{
			FLASH_WaitForLastOperation(10);
		
			HAL_FLASH_Program(_WIDTHWRITE, (uint32_t)h->_res_addr, (uint64_t)h->data[i]);
			h->_res_addr += _DATAWIDTH;
		}

		FLASH_WaitForLastOperation(10);

		//Определяем терменирующее слово, чтобы функция _flash_search_adress корректно работала
		uint32_t termination_word = 0;
		// если необходим рассчёт CRC
		if(h->CRC_control_flag)
		{
			termination_word = _calc_CRC(h->_res_addr+ _DATAWIDTH, h->data_regs_size);
		}

		// добавляем в конец терминирующее слово
		HAL_FLASH_Program(_WIDTHWRITE, (uint32_t)h->_res_addr, termination_word);
		FLASH_WaitForLastOperation(10);

		h->_res_addr += _DATAWIDTH;

		HAL_FLASH_Lock(); // заблокировать флеш

		// проверяем нужно ли очистить последние страници посли записи
		if (errase_2nd_page_flag)
		{	// очищаем все страници начиная со 2й и далее
			_erase_flash(h->START_SECTOR+1, h->SECTORS_AMOUNT-1);
		}

}

//////////////////////// READING DATA /////////////////////////////
uint32_t read_data_from_FlashEEPROM(FLASH_EEPROM_h* h)
{
	// ищем адрес последних данных (если первый вызов функции и адрес ещё не искался)
	if (!h->_res_addr)
		{
		h->_res_addr = _flash_search_adress(h); // ищем свободные ячейки начиная с последнего известного адреса
		}
	uint32_t temp_res_addr = h->_res_addr;


	// если необходим рассчёт CRC
	if(h->CRC_control_flag)
	{
		uint32_t termination_word = 0;//Определяем терменирующее слово

		termination_word = _calc_CRC(h->_res_addr, h->data_regs_size);

		// проверяем, соответствует ли вычисленная CRC данным, хранящимся в памяти.
		while (termination_word != *(uint32_t*)(h->_res_addr - _DATAWIDTH) )
		{
			// пока терминирующее слово, не соответствует вычесленному CRC
			// пытаемся восствновить данные, производим поиск вылидных данных.
			h->_res_addr-=4;
			termination_word = _calc_CRC(h->_res_addr, h->data_regs_size);

			// если указатель дошёл до конца возможной области памяти и не нашёл данные
			if(h->_res_addr < h->_start_addr + h->data_regs_size + _DATAWIDTH)
			{
				for(uint16_t i = 0; i < h->data_regs_size/_DATAWIDTH; i++)
				{
					h->data[i] = 0xFFFFFFFF; // эмулируем пустую Flash-память в выходном массиве
				}
				h->_res_addr = temp_res_addr; // возвращаем изначально найденый адрес.
				return 2; // ошибка! данные не найдены.
			}
		}

	}

	uint32_t start_data_adr = h->_res_addr - h->data_regs_size - _DATAWIDTH; // сдвигаемся на начало последних данных

	// считаваем данные из flash в массив регистров
	for(uint16_t i = 0; i < h->data_regs_size/_DATAWIDTH; i++)
	{
		h->data[i] = *(uint32_t*)start_data_adr; // читаем
		start_data_adr = start_data_adr + _DATAWIDTH;
	}

	if(h->CRC_control_flag && h->_res_addr != temp_res_addr)
	{
		h->_res_addr = temp_res_addr; // для случаев, когда конечный адрес мог поменяться, возвращаем изначально найденый адрес.
		return 1; // Данные испорчены! Найдены более старые данных.
	}

	return 0; // everything ok!
}

void write_to_FlashEEPROM_if_new_data(FLASH_EEPROM_h* h)
{
	// сравниваем массив data и данные во флеше
	if(memcmp(h->data, (uint32_t*)(h->_res_addr - h->data_regs_size - _DATAWIDTH), h->data_regs_size))
	{
		// данные отличаются! записываем новые данные во флеш!
		 write_to_FlashEEPROM(h);
	}
}


