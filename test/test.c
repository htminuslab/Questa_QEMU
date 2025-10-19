/*****************************************************************************
 * RISC-V Peripheral Memory Test Program
 * 
 * Tests byte, halfword, and word memory operations with separate write/read
 * addresses. The peripheral copies written values to read addresses.
 *****************************************************************************/

#include <stdint.h>

// Write addresses (peripheral input)
#define BYTE_WRITE_ADDR       0x80001000
#define HALFWORD_WRITE_ADDR   0x80001004
#define WORD_WRITE_ADDR       0x80001008

// Read addresses (peripheral output)
#define BYTE_READ_ADDR        0x80002000
#define HALFWORD_READ_ADDR    0x80002004
#define WORD_READ_ADDR        0x80002008

// Result address
#define RESULT_ADDR           0x80001800

// Test values
#define TEST_BYTE       0xA5
#define TEST_HALFWORD   0x1234
#define TEST_WORD       0xDEADBEEF

int main(void) {
    // Write pointers
    volatile uint8_t  *byte_write_ptr = (volatile uint8_t *)BYTE_WRITE_ADDR;
    volatile uint16_t *half_write_ptr = (volatile uint16_t *)HALFWORD_WRITE_ADDR;
    volatile uint32_t *word_write_ptr = (volatile uint32_t *)WORD_WRITE_ADDR;
    
    // Read pointers
    volatile uint8_t  *byte_read_ptr = (volatile uint8_t *)BYTE_READ_ADDR;
    volatile uint16_t *half_read_ptr = (volatile uint16_t *)HALFWORD_READ_ADDR;
    volatile uint32_t *word_read_ptr = (volatile uint32_t *)WORD_READ_ADDR;
    
    // Result pointer
    volatile uint32_t *result_ptr = (volatile uint32_t *)RESULT_ADDR;
    
    volatile uint8_t  byte_read;
    volatile uint16_t half_read;
    volatile uint32_t word_read;
    int all_pass = 1;
    
    // Write test values to write addresses
    *byte_write_ptr = TEST_BYTE;
    *half_write_ptr = TEST_HALFWORD;
    *word_write_ptr = TEST_WORD;
    
    // // Small delay to allow peripheral to copy (optional)
    // for (int i = 0; i < 10; i++) {
        // asm volatile ("nop");
    // }
    
    // Read back values from read addresses
    byte_read = *byte_read_ptr;
    half_read = *half_read_ptr;
    word_read = *word_read_ptr;
    
    // Check results
    if (byte_read != TEST_BYTE) {
        all_pass = 0;
    }
    
    if (half_read != TEST_HALFWORD) {
        all_pass = 0;
    }
    
    if (word_read != TEST_WORD) {
        all_pass = 0;
    }
    
    // Write result
    if (all_pass) {
        *result_ptr = 1;  // Success - peripheral copied all values correctly
    } else {
        *result_ptr = 0;  // Failure - one or more values didn't match
    }
    
	asm volatile ("wfi");
    // Loop forever
    // while(1) {
        // asm volatile ("nop");
    // }
    
    return 0;
}