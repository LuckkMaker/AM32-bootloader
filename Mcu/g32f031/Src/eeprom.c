#include "eeprom.h"

#include <string.h>

#define page_size 0x200

bool save_flash_nolib(const uint8_t* data, uint32_t length, uint32_t add)
{
  if (data == NULL || length == 0) {
    return false;
  }

  if ((add & 0x3U) != 0 || (length & 0x3U) != 0) {
    return false;
  }

  DDL_FLASH_RKEY_Unlock();
  DDL_FLASH_MKEY_Unlock();

  if ((add % page_size) == 0U) {
    (void)DDL_FLASH_EraseSector(add);
  }

  (void)DDL_FLASH_Write(add, length, (uint8_t *)data);

  DDL_FLASH_MKEY_Lock();
  DDL_FLASH_RKEY_Lock();

  return memcmp(data, (const void *)add, length) == 0;
}

void read_flash_bin(uint8_t* data, uint32_t add, int out_buff_len)
{
  memcpy(data, (const void *)add, out_buff_len);
}
