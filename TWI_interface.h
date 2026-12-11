/**
 *  TWI_interface.h
 * General rules:
 *  - TWI_Write / TWI_Read start the transfer and return at once (no waiting).
 *    The ISR runs the state machine and calls the registered callback when
 *    the transfer ends.
 *  - The callback runs inside the ISR: it must only raise a flag / save the result.
 *  - The driver does NOT enable global interrupts (GIE driver does).
 *  - Call all functions from main context only, never from the ISR.
 *
 * Known limitations:
 *  - If the bus is held low (stuck slave, floating lines without pull-ups),
 *    the hardware never finishes the START, the callback is never called and
 *    the driver stays BUSY. The driver has no timer: the APP must detect "no
 *    callback for N ticks" with the Timer tick and then call TWI_Reset().
 *  - A slave that holds SDA low in the middle of a byte needs clock pulses
 *    generated on SCL through GPIO. This is not done by this driver.
 */

#ifndef TWI_INTERFACE_H_
#define TWI_INTERFACE_H_

#include <stdint.h>

/* ---------------- Return codes of TWI_Write / TWI_Read ---------------- */
#define TWI_NOT_STARTED       0   /* request rejected, nothing was sent */
#define TWI_STARTED           1   /* transfer started, result comes through the callback */

/* ---------------- Return codes of TWI_SetCallback ---------------------- */
#define TWI_CALLBACK_NULL     0   /* NULL pointer: callback not changed */
#define TWI_CALLBACK_SET      1   /* callback registered                */

/* ---------------- Result codes passed to the callback ------------------ */
/* Note: these are result codes (0 = success, like usual in C), unlike the
 * start codes above where 1 means "started". Always compare by name. */
#define TWI_RESULT_OK         0   /* all bytes transferred successfully                              */
#define TWI_RESULT_ACK_NO     1   /* slave did NOT acknowledge its ADDRESS (absent / disconnected)   */
#define TWI_RESULT_ERROR      2   /* any other failure, including: slave NACKed a DATA byte,
                                      arbitration lost, bus error                                     */

/* Description: Initializes the TWI peripheral as master. Sets the SCL speed
 *              from TWI_config.h (prescaler fixed to 1), enables the TWI module
 *              and its interrupt. Global interrupts are enabled by the GIE
 *              driver, not here. For start-up only: it does not abort a
 *              transfer in progress (use TWI_Reset for that).
 * Parameters:  none
 * Return:      none
 */
void TWI_Init(void);

/*
 * Description: Starts writing bytes to a slave and returns immediately.
 *              Sequence: START, SLA+W, data bytes, STOP. The R/W bit is added
 *              by the driver. The data must stay valid until the callback runs.
 *              The final result is delivered to the callback.
 * Parameters:  slaveAddress - 7-bit address, NOT shifted (e.g. 0x40). Must be <= 0x7F.
 *              data         - bytes to send (may be NULL only when length is 0).
 *              length       - number of bytes (0 = only check that the device answers).
 * Return:      TWI_STARTED     - transfer started.
 *              TWI_NOT_STARTED - driver busy, previous STOP not finished yet,
 *                                address above 0x7F, or data is NULL while length > 0.
 * Note:        TWI_NOT_STARTED because of "busy / STOP not finished" is normal:
 *              the APP retries in the next cycle, without any waiting loop.
 */
uint8_t TWI_Write(uint8_t slaveAddress, const uint8_t *data, uint8_t length);

/*
 * Description: Starts reading bytes from a slave and returns immediately.
 *              Sequence: START, SLA+R, receive bytes (ACK on all but the last,
 *              NACK on the last), STOP. Bytes are stored in arrival order.
 *              The final result is delivered to the callback.
 * Parameters:  slaveAddress - 7-bit address, NOT shifted (e.g. 0x40). Must be <= 0x7F.
 *              data         - array that receives the bytes. Valid only if the
 *                             callback result is TWI_RESULT_OK, and must stay
 *                             valid until the callback runs.
 *              length       - number of bytes to read (1 to 255). 0 is rejected.
 * Return:      TWI_STARTED     - transfer started.
 *              TWI_NOT_STARTED - driver busy, previous STOP not finished yet,
 *                                address above 0x7F, data is NULL, or length is 0.
 * Note:        Do not call from inside the callback: raise a flag there and
 *              call from main/APP.
 */
uint8_t TWI_Read(uint8_t slaveAddress, uint8_t *data, uint8_t length);

/*
 * Description: Registers the function the ISR calls when a transfer ends.
 *              The callback runs inside the ISR, so it must be very short:
 *              raise a flag and save the result only.
 * Parameters:  callback - pointer to a function void f(uint8_t result), where
 *                         result is TWI_RESULT_OK, TWI_RESULT_ACK_NO or
 *                         TWI_RESULT_ERROR.
 * Return:      TWI_CALLBACK_SET  - callback registered.
 *              TWI_CALLBACK_NULL - callback is NULL, previous one unchanged.
 */
uint8_t TWI_SetCallback(void (*callback)(uint8_t result));

/*
 * Description: Aborts any transfer in progress and returns the driver to idle.
 *              Switches the TWI module off and on again (releases SDA/SCL) and
 *              frees the driver. The callback is NOT called for the aborted
 *              transfer. The registered callback and the speed are kept.
 *              Called by the APP after its own timeout expires.
 * Parameters:  none
 * Return:      none
 */
void TWI_Reset(void);

#endif /* TWI_INTERFACE_H_ */