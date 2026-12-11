/**
 * TWI_private.h
 *  Private definitions of the TWI driver (registers, bits, status codes).
 */

#ifndef TWI_PRIVATE_H_
#define TWI_PRIVATE_H_

#include <stdint.h>

/* ------------------------------ Registers ------------------------------ */
#define TWI_TWBR   (*(volatile uint8_t *)0x20)   /* bit rate register          */
#define TWI_TWSR   (*(volatile uint8_t *)0x21)   /* status + prescaler         */
#define TWI_TWDR   (*(volatile uint8_t *)0x23)   /* data register              */
#define TWI_TWCR   (*(volatile uint8_t *)0x56)   /* control register           */

/* ------------------------------ TWCR bits ------------------------------ */
#define TWI_TWCR_TWIE_BIT   0   /* interrupt enable                      */
#define TWI_TWCR_TWEN_BIT   2   /* TWI enable                            */
#define TWI_TWCR_TWSTO_BIT  4   /* send STOP (cleared by hardware)       */
#define TWI_TWCR_TWSTA_BIT  5   /* send START                            */
#define TWI_TWCR_TWEA_BIT   6   /* ACK enable                            */
#define TWI_TWCR_TWINT_BIT  7   /* interrupt flag (cleared by writing 1) */

#define TWI_MASK_TWIE   (1 << TWI_TWCR_TWIE_BIT)
#define TWI_MASK_TWEN   (1 << TWI_TWCR_TWEN_BIT)
#define TWI_MASK_TWSTO  (1 << TWI_TWCR_TWSTO_BIT)
#define TWI_MASK_TWSTA  (1 << TWI_TWCR_TWSTA_BIT)
#define TWI_MASK_TWEA   (1 << TWI_TWCR_TWEA_BIT)
#define TWI_MASK_TWINT  (1 << TWI_TWCR_TWINT_BIT)

/* ------------------- Ready-made TWCR commands -------------------------- */
/* Every step of the ISR writes TWINT=1 to continue. Keeping the combinations
 * here (one place) avoids forgetting a bit in one of the many writes. */
#define TWI_CMD_ENABLE    (TWI_MASK_TWEN | TWI_MASK_TWIE)                        /* module on, no action       */
#define TWI_CMD_START     (TWI_MASK_TWINT | TWI_MASK_TWSTA | TWI_CMD_ENABLE)     /* send START                 */
#define TWI_CMD_NEXT      (TWI_MASK_TWINT | TWI_CMD_ENABLE)                      /* continue, NACK next byte   */
#define TWI_CMD_NEXT_ACK  (TWI_CMD_NEXT | TWI_MASK_TWEA)                         /* continue, ACK next byte    */
#define TWI_CMD_STOP      (TWI_MASK_TWINT | TWI_MASK_TWSTO | TWI_CMD_ENABLE)     /* send STOP                  */
#define TWI_CMD_RELEASE   TWI_CMD_NEXT                                           /* release bus, no START/STOP */

/* ------------------------------ TWSR ----------------------------------- */
#define TWI_STATUS_MASK  0xF8   /* bits 7..3 = status, bits 1..0 = prescaler */

/* Prescaler is fixed to 1 (CPU 16 MHz, SCL 100 kHz): TWPS1:0 = 00 */
#define TWI_PRESCALER_BITS   0    /* value written to TWPS1:0            */
#define TWI_PRESCALER_DIV    1   /* division factor, used in TWBR maths */

/* ------------------------------ Address -------------------------------- */
#define TWI_MAX_ADDRESS  0x7F   /* highest valid 7-bit address */

/* ------------------------- Master status codes ------------------------- */
#define TWI_ST_START_SENT          0x08  /* START transmitted                       */
#define TWI_ST_REP_START_SENT      0x10  /* repeated START transmitted (kept for a possible
                                             Repeated-START read; handled like START) */
#define TWI_ST_SLAW_ACK            0x18  /* SLA+W sent, ACK received                */
#define TWI_ST_SLAW_NACK           0x20  /* SLA+W sent, NACK received (no device)   */
#define TWI_ST_DATA_SENT_ACK       0x28  /* data sent, ACK received                 */
#define TWI_ST_DATA_SENT_NACK      0x30  /* data sent, NACK received                */
#define TWI_ST_ARB_LOST            0x38  /* arbitration lost                        */
#define TWI_ST_SLAR_ACK            0x40  /* SLA+R sent, ACK received                */
#define TWI_ST_SLAR_NACK           0x48  /* SLA+R sent, NACK received (no device)   */
#define TWI_ST_DATA_RCVD_ACK       0x50  /* data received, ACK returned             */
#define TWI_ST_DATA_RCVD_NACK      0x58  /* data received, NACK returned (last byte)*/
#define TWI_ST_BUS_ERROR           0x00  /* illegal START/STOP on the bus           */

/* ------------------------- Internal driver state ----------------------- */
#define TWI_IDLE   0
#define TWI_BUSY   1

#endif /* TWI_PRIVATE_H_ */