#pragma once 

#include "riscvdecode.h"

// Stop signal definitions
#define GDB_SIGNAL_TRAP   5   // Breakpoint/single-step
#define GDB_SIGNAL_INT    2   // Interrupt (Ctrl-C)
#define GDB_SIGNAL_SEGV   11  // Segmentation fault
#define GDB_SIGNAL_ILL    4   // Illegal instruction

// Scanner state machine states
typedef enum {
    SCAN_STATE_IDLE,       											// Waiting for breakpoint to be hit
    SCAN_STATE_STEPPING,   											// Single stepping and detecting memory ops
    SCAN_STATE_ERROR,      											// Error occurred
	SCAN_READ_WRITE,												// Assert read/write strobe
	//SCAN_WAIT_READY													// Wait for active low ready
} scan_state_t;

// Simplified scanner context (no monitor structure needed)
typedef struct {
    SOCKET sockfd;
    uint32_t bpaddr;
    int steps_taken;
    int ssteps;
} scan_context_t;

// ============================================
// Monitoring functions
// ============================================

// Start continue and register FLI callback for breakpoint notification
// Returns: 0 on success, -1 on error
int gdb_start_monitoring(SOCKET sockfd);

// Check if breakpoint was hit (non-blocking)
// Returns: 1 if hit, 0 if not hit
int gdb_check_breakpoint_hit(void);

// Get the signal that caused the stop
// Returns: signal number
int gdb_get_stop_signal(void);

// Check if stopped due to breakpoint
int gdb_is_breakpoint(int signal);

// ============================================
// Single-step and memory detection
// ============================================

// Single-step and detect memory operations (loads/stores)
// mem_access: pointer to structure to fill with memory access info
// Returns: 1 if memory operation detected, 0 if not, -1 on error
int gdb_step_detect_memory_op(SOCKET sockfd, riscv_mem_access_t* mem_access);

// ============================================
// Basic GDB commands (all blocking)
// ============================================

// Read all registers
int gdb_read_registers(SOCKET sockfd, uint32_t* regs);

// Write a single register
int gdb_write_register(SOCKET sockfd, int reg_num, uint32_t value);

// Set a breakpoint
int gdb_set_breakpoint(SOCKET sockfd, uint32_t addr, int kind);

// Single step (execute one instruction) - BLOCKING
int gdb_step(SOCKET sockfd);

// Read memory
int gdb_read_memory(SOCKET sockfd, uint32_t addr, int length, uint8_t* data);

// Write memory
int gdb_write_memory(SOCKET sockfd, uint32_t addr, int length, const uint8_t* data);

// Kill/terminate the target
int gdb_kill(SOCKET sockfd);

// Send a GDB command and wait for response (BLOCKING)
int gdb_send_command(SOCKET sockfd, const char* cmd, char* response, int response_size);

// ============================================
// Helper functions
// ============================================

// Initialize Winsock
int gdb_winsock_init(void);

// Calculate GDB protocol checksum
uint8_t gdb_calc_checksum(const char* data);

// restart command
int gdb_vrun(SOCKET sockfd);

// Convert 2 hex characters to a byte
uint8_t hex_to_byte(const char* hex);

// Convert byte to 2 hex characters
void byte_to_hex(uint8_t byte, char* hex);


