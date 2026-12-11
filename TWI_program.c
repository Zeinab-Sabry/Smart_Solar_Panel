/**
 * TWI_program.c
 * Implementation of the interrupt-driven TWI master driver.
 */

#include <stdint.h>
#include <stddef.h>
#include <avr/interrupt.h>      /* only for the ISR() macro and TWI_vect (compiler feature) */

#include "TWI_interface.h"
#include "TWI_private.h"
#include "TWI_config.h"

/* ------------------- Compile-time speed calculation -------------------- */
#if (TWI_SCL_FREQ_HZ == 0)
    #error "TWI_SCL_FREQ_HZ must not be 0"
#endif

/* TWBR = ((CPU_F / SCL) - 16) / (2 * Prescaler)  ; must be 10..255 */
#if ((TWI_CPU_FREQ_HZ / TWI_SCL_FREQ_HZ) < (16 + 2 * 10 * TWI_PRESCALER_DIV))
    #error "TWI speed too high for this CPU frequency (TWBR would be below 10). Lower SCL or raise CPU_F."
#endif

#define TWI_TWBR_VALUE   (((TWI_CPU_FREQ_HZ / TWI_SCL_FREQ_HZ) - 16) / (2 * TWI_PRESCALER_DIV))

#if (TWI_TWBR_VALUE > 255)
    #error "TWI speed too low: TWBR would be above 255. Raise SCL (prescaler is fixed to 1)."
#endif

/* ------------------------ Internal driver state ------------------------ */
/* Everything shared between main and the ISR is volatile. All are 8-bit
 * (reads/writes are atomic) except the buffer pointer, which main writes
 * only while the driver is idle (the ISR does not run then). */
static volatile uint8_t   TWI_state     = TWI_IDLE;  /* IDLE / BUSY                  */
static volatile uint8_t   TWI_addressRW = 0;        /* SLA+R/W byte (address<<1|RW) */
static uint8_t * volatile TWI_buffer    = NULL;      /* data to send / receive into  */
static volatile uint8_t   TWI_length    = 0;        /* total bytes of this transfer */
static volatile uint8_t   TWI_index     = 0;        /* bytes done so far            */
static void (* volatile TWI_callback)(uint8_t result) = NULL;

/* ---------------------------- Private helpers -------------------------- */

/**
 * Description: Common start of a transfer (used by TWI_Write and TWI_Read).
 * Parameters:  -addressRW  Address byte including the R/W bit.
 *              -buffer     Data pointer.
 *              -length     Number of bytes.
 * return:  TWI_STARTED or TWI_NOT_STARTED.
 * @note    The check of TWSTO is a single non-blocking test: if the last STOP
 *          has not finished yet the request is rejected, not waited for.
 */
static uint8_t TWI_Begin(uint8_t addressRW, uint8_t *buffer, uint8_t length)
{
    if ((TWI_state == TWI_BUSY) || ((TWI_TWCR & TWI_MASK_TWSTO) != 0))
    {
        return TWI_NOT_STARTED;
    }

    TWI_state     = TWI_BUSY;
    TWI_addressRW = addressRW;
    TWI_buffer    = buffer;
    TWI_length    = length;
    TWI_index     = 0;

    TWI_TWCR = TWI_CMD_START;

    return TWI_STARTED;
}

/**
 * Description: Ends the current transfer. Called only from the ISR.
 * Parameters: -result    TWI_RESULT_OK / TWI_RESULT_ACK_NO / TWI_RESULT_ERROR.
 *             -sendStop  1 = send STOP, 0 = just release the bus (arbitration lost).
 * return: none
 */
static void TWI_Finish(uint8_t result, uint8_t sendStop)
{
    if (sendStop != 0)
    {
        TWI_TWCR = TWI_CMD_STOP;
    }
    else
    {
        TWI_TWCR = TWI_CMD_RELEASE;
    }

    /* Release the driver BEFORE the callback, as in the ADC driver. */
    TWI_state = TWI_IDLE;

    if (TWI_callback != NULL)
    {
        TWI_callback(result);
    }
}

/* ------------------------------ Public API ----------------------------- */

void TWI_Init(void)
{
    TWI_TWBR = (uint8_t)TWI_TWBR_VALUE;
    TWI_TWSR = (uint8_t)TWI_PRESCALER_BITS;     /* status bits are read-only, prescaler set */
    TWI_TWCR = TWI_CMD_ENABLE;                  /* enable module + interrupt */

    TWI_state = TWI_IDLE;
}

uint8_t TWI_Write(uint8_t slaveAddress, const uint8_t *data, uint8_t length)
{
    if ((slaveAddress > TWI_MAX_ADDRESS) || ((data == NULL) && (length > 0)))
    {
        return TWI_NOT_STARTED;
    }

    /* (uint8_t *) cast: the driver only reads this buffer in write mode */
    return TWI_Begin((uint8_t)(slaveAddress << 1), (uint8_t *)data, length);
}

uint8_t TWI_Read(uint8_t slaveAddress, uint8_t *data, uint8_t length)
{
    if ((slaveAddress > TWI_MAX_ADDRESS) || (data == NULL) || (length == 0))
    {
        return TWI_NOT_STARTED;
    }

    return TWI_Begin((uint8_t)((slaveAddress << 1) | 1), data, length);
}

uint8_t TWI_SetCallback(void (*callback)(uint8_t result))
{
    if (callback == NULL)
    {
        return TWI_CALLBACK_NULL;
    }

    TWI_callback = callback;
    return TWI_CALLBACK_SET;
}

void TWI_Reset(void)
{
    TWI_TWCR  = 0;                 /* module off + interrupt off: no ISR can run now,
                                       SDA/SCL released, hardware state cleared        */
    TWI_state = TWI_IDLE;           /* driver free (callback is NOT called)             */
    TWI_TWCR  = TWI_CMD_RELEASE;    /* module on again, TWINT cleared, no START/STOP    */
    /* TWBR and TWSR (speed) are kept by the hardware. */
}

/* ------------------------------- The ISR ------------------------------- */
/**
 * TWI interrupt: a small state machine. Fires after every finished step of
 * the I2C transaction. It only reads the status code, loads the next byte or
 * command, and at the end calls the callback (which must only raise a flag).
 */
ISR(TWI_vect)
{
    uint8_t status = (uint8_t)(TWI_TWSR & TWI_STATUS_MASK);

    switch (status)
    {
        /* ---------------- address phase ---------------- */
        case TWI_ST_START_SENT:
        case TWI_ST_REP_START_SENT:
            TWI_TWDR = TWI_addressRW;                               /* SLA+R/W */
            TWI_TWCR = TWI_CMD_NEXT;
            break;

        case TWI_ST_SLAW_NACK:
        case TWI_ST_SLAR_NACK:
            TWI_Finish(TWI_RESULT_ACK_NO, 1);                      /* device absent */
            break;

        /* ---------------- master transmitter ---------------- */
        case TWI_ST_SLAW_ACK:
            if (TWI_length == 0)
            {
                TWI_Finish(TWI_RESULT_OK, 1);                      /* presence test */
            }
            else
            {
                TWI_TWDR  = TWI_buffer[0];
                TWI_index = 1;
                TWI_TWCR  = TWI_CMD_NEXT;
            }
            break;

        case TWI_ST_DATA_SENT_ACK:
            if (TWI_index < TWI_length)
            {
                TWI_TWDR = TWI_buffer[TWI_index];
                TWI_index++;
                TWI_TWCR = TWI_CMD_NEXT;
            }
            else
            {
                TWI_Finish(TWI_RESULT_OK, 1);
            }
            break;

        case TWI_ST_DATA_SENT_NACK:
            TWI_Finish(TWI_RESULT_ERROR, 1);   /* device exists but refused a data byte */
            break;

        /* ---------------- master receiver ---------------- */
        case TWI_ST_SLAR_ACK:
            if (TWI_length > 1)
            {
                TWI_TWCR = TWI_CMD_NEXT_ACK;    /* more than one byte: ACK the first */
            }
            else
            {
                TWI_TWCR = TWI_CMD_NEXT;        /* single byte: NACK it */
            }
            break;

        case TWI_ST_DATA_RCVD_ACK:
            TWI_buffer[TWI_index] = TWI_TWDR;
            TWI_index++;
            if (TWI_index < (uint8_t)(TWI_length - 1))
            {
                TWI_TWCR = TWI_CMD_NEXT_ACK;    /* next byte is not the last: ACK */
            }
            else
            {
                TWI_TWCR = TWI_CMD_NEXT;        /* next byte is the last: NACK */
            }
            break;

        case TWI_ST_DATA_RCVD_NACK:
            TWI_buffer[TWI_index] = TWI_TWDR;
            TWI_index++;
            TWI_Finish(TWI_RESULT_OK, 1);
            break;

        /* ---------------- errors ---------------- */
        case TWI_ST_ARB_LOST:
            TWI_Finish(TWI_RESULT_ERROR, 0);   /* bus is released by hardware */
            break;

        case TWI_ST_BUS_ERROR:
        default:
            TWI_Finish(TWI_RESULT_ERROR, 1);   /* STOP also clears a bus error */
            break;
    }
}