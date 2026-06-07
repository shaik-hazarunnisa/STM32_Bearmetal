/*
 * SD_card.h
 *
 *  Created on: May 28, 2026
 *      Author: Admin
 */

#ifndef SD_CARD_H_
#define SD_CARD_H_

void SD_SendClock(void);



uint8_t SD_SendCommand(uint8_t cmd,
                       uint32_t arg,
                       uint8_t crc);

uint8_t SD_Init(void);

uint8_t SD_WriteSingleBlock(uint32_t block,
                            uint8_t *data);

uint8_t SD_ReadSingleBlock(uint32_t block,
                           uint8_t *data);


#endif /* SD_CARD_H_ */
