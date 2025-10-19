//-------------------------------------------------------------------------------------------------
// Questa QEMU FLI External Memory Interface
//
// https://github.com/htminuslab            
//
//-------------------------------------------------------------------------------------------------
// Version   Author          Date          Changes
// 0.1       Hans Tiggeler   12 Oct 2025 
//-------------------------------------------------------------------------------------------------
#include "memport_fli.h"
//#include <time.h>

uint8_t debug=0;													// Global debug
SOCKET sockfd=INVALID_SOCKET;										// Global
scan_context_t* scanner = NULL;

static void mem_proc(void *param);	

//-------------------------------------------------------------------------------------------------
// Release Malloc'd memory and comport
//-------------------------------------------------------------------------------------------------
void call_cleanup(void *param) {
    inst_rec *ip = (inst_rec *)param;
    
    mti_PrintMessage("[FLI] cleaning up...\n");
    
    // Remove socket callback if still registered
    if (sockfd != INVALID_SOCKET) {
        //mti_AddSocketInputReadyCB(sockfd, NULL, NULL);
        if (DEBUG_KILLQEMU) gdb_kill(sockfd);
        close_socket(sockfd);
    }
    
    if (scanner) {
        mti_Free(scanner);
    }
    
    WSACleanup();
    mti_Free(ip);
}

//-------------------------------------------------------------------------------------------------
// User issues a restart, reset the design
//-------------------------------------------------------------------------------------------------
void call_restart(void * param)
{
	mti_PrintMessage("[FLI] restart.....\n");// need to add restart GDB command here
	gdb_vrun(sockfd);												// Restart gdb
	call_cleanup(param);
}

//-------------------------------------------------------------------------------------------------
// Read VHDL Generic
//-------------------------------------------------------------------------------------------------
void read_generics(mtiInterfaceListT *generics, uint32_t *bpaddr, int *ssteps, uint8_t *debug) 
{
    mtiInterfaceListT *glp;
    
    *bpaddr = 0x80000000;   										// Set default values
    *ssteps = 512;
    *debug = 0;
    
    for (glp = generics; glp; glp = glp->nxt) {
        
        // Read BPADDR (unsigned 31 downto 0), VHDL natural type is only 30 bits?
        if (strcmp(glp->name, "bpaddr") == 0 || strcmp(glp->name, "BPADDR") == 0) {
            if (mti_GetTypeKind(glp->type) == MTI_TYPE_ARRAY) {
                mtiInt32T num_elems = mti_TickLength(glp->type);
                mtiTypeIdT elem_type = mti_GetArrayElementType(glp->type);
                
                if (mti_GetTypeKind(elem_type) == MTI_TYPE_ENUM && num_elems == 32) {
                    char *array_val = glp->u.generic_array_value;
                    *bpaddr = 0;
                    for (int i = 0; i < num_elems; i++) {
                        *bpaddr <<= 1;
                        if (array_val[i] == STD_LOGIC_1) {
                            *bpaddr |= 1;
                        }
                    }
                }
            }
        }        
        else if (strcmp(glp->name, "ssteps") == 0 || strcmp(glp->name, "SSTEPS") == 0) {
            if (mti_GetTypeKind(glp->type) == MTI_TYPE_SCALAR) {
                *ssteps = glp->u.generic_value;
            }
        }
        else if (strcmp(glp->name, "debug") == 0 || strcmp(glp->name, "DEBUG") == 0) {
            if (mti_GetTypeKind(glp->type) == MTI_TYPE_ARRAY) {
                mtiInt32T num_elems = mti_TickLength(glp->type);
                mtiTypeIdT elem_type = mti_GetArrayElementType(glp->type);
                
                if (mti_GetTypeKind(elem_type) == MTI_TYPE_ENUM && num_elems == 4) {
                    char *array_val = glp->u.generic_array_value;
                    *debug = 0;
                    for (int i = 0; i < num_elems; i++) {
                        *debug <<= 1;
                        if (array_val[i] == STD_LOGIC_1) {
                            *debug |= 1;
                        }
                    }
                }
            }
        }
    }
}

void drive_lv_uint(mtiSignalIdT bus, mtiDriverIdT * drivers, uint32_t newval, mtiDelayT delay)
{
	char 	* sigval;
	mtiInt32T arraylen;
	
	arraylen=mti_TickLength(mti_GetSignalType(bus));
	sigval = (char *)mti_GetArraySignalValue(bus, 0);
	
	if (arraylen>32) {
		mti_PrintFormatted("[FLI] *** ERROR: Vector length %d > 32bits\n",arraylen);
		mti_FatalError(); 											// Do not continue
	} else {
		for (int i=arraylen-1;i>=0;i--) { 
			sigval[i]= (newval&1) ? STD_LOGIC_1 : STD_LOGIC_0;
		 	mti_ScheduleDriver(drivers[i], (long)sigval[i], delay, MTI_INERTIAL );
			newval>>=1;
		}
	}	
}

uint32_t read_lv_uint(mtiSignalIdT signal) {
    char* sigval;
    mtiInt32T arraylen;
    uint32_t result = 0;
    
    arraylen = mti_TickLength(mti_GetSignalType(signal));
    
    if (arraylen > 32) {
		mti_PrintFormatted("[FLI] *** ERROR: Vector length %d > 32bits\n",arraylen);
        return 0;  
    }
    
    sigval = (char*)mti_GetArraySignalValue(signal, 0);
    
    for (int i = 0; i < arraylen; i++) {
        result <<= 1;
        if (sigval[i] == STD_LOGIC_1 || sigval[i] == STD_LOGIC_H) {
            result |= 1;
        }
    }
    
    return result;
}


void cif_init(mtiRegionIdT region, char *param, mtiInterfaceListT *generics, mtiInterfaceListT *ports)
{
    inst_rec     *ip;												// Declare ports			
    mtiProcessIdT proc1;          									// current process id
	mtiDriverIdT driver_dbuso,driver_abus,driver_bseln;
		
	char month_str[4];
    int day, year;
    sscanf(__DATE__, "%3s %d %d", month_str, &day, &year);			// Compile date as version number
	mti_PrintFormatted("Starting QEMU FLI Memory Interface version: %d %s %d\n",day,month_str,year);	

    ip = (inst_rec *)mti_Malloc(sizeof(inst_rec));	   				// allocate memory for ports
	
    ip->clk        = mti_FindPort(ports, "clk");
    ip->resetn     = mti_FindPort(ports, "resetn");
	
	ip->abus       = mti_FindPort(ports, "abus");
	driver_abus    = mti_CreateDriver(ip->abus);		
	ip->abus_elems = mti_GetDriverSubelements(driver_abus, 0);
	
	ip->dbusi      = mti_FindPort(ports, "dbusi");					// DUT writes data to QEMU (RISCV read cycle)
    
	ip->dbuso 	   = mti_FindPort(ports, "dbuso");					// QEMU drives dbuso (RISCV write cycle)
	driver_dbuso   = mti_CreateDriver(ip->dbuso);						
	ip->dbuso_elems= mti_GetDriverSubelements(driver_dbuso, 0);	
	
	ip->wrn        = mti_CreateDriver(mti_FindPort(ports, "wrn"));	// Add driver for write strobe  
	ip->rdn        = mti_CreateDriver(mti_FindPort(ports, "rdn"));	// Add driver for read strobe   	
           
	ip->bseln 	   = mti_FindPort(ports, "bseln");					// QEMU drives dbuso (RISCV write cycle)
	driver_bseln   = mti_CreateDriver(ip->bseln);						
	ip->bseln_elems= mti_GetDriverSubelements(driver_bseln, 0);	
		   
	ip->csin       = mti_FindPort(ports, "csin");					// DUT selected, modifies data
				
    proc1 = mti_CreateProcess("mem_proc", mem_proc, ip);
    mti_Sensitize(proc1, ip->clk, MTI_EVENT);	 					// Add sensitivity signals
    mti_Sensitize(proc1, ip->resetn, MTI_EVENT);
	
	mti_SetDriverOwner(driver_dbuso,proc1);
	mti_SetDriverOwner(driver_abus,proc1);
	mti_SetDriverOwner(ip->wrn,proc1);
	mti_SetDriverOwner(ip->rdn,proc1);
	mti_SetDriverOwner(driver_bseln,proc1);
	
		
	mti_AddQuitCB(call_cleanup,ip);
	mti_AddRestartCB(call_restart,ip);

	//---------------------------------------------------------------------------------------------
    // Initialise Winsock
	//---------------------------------------------------------------------------------------------
    if (gdb_winsock_init() != 0) {
        mti_PrintMessage("[FLI] *** Error Failed to Initialise Winsock\n");
		call_cleanup(param);
        mti_FatalError(); 
    }
    
    //---------------------------------------------------------------------------------------------
    // Open socket to QEMU
    //---------------------------------------------------------------------------------------------    
    sockfd = open_socket("127.0.0.1", 1234);
    if (sockfd == INVALID_SOCKET) {
        mti_PrintMessage("[FLI] *** Error Failed to open socket to QEMU\n");
        WSACleanup();//gdb_winsock_cleanup();
		call_cleanup(param);
        mti_FatalError(); 
    }
	mti_PrintMessage("[FLI] Connecting to QEMU at 127.0.0.1:1234...\n");	
	
	// Initialise GDB connection
	if (send(sockfd, "+", 1, 0)==SOCKET_ERROR) {
        mti_PrintMessage("[FLI] *** ERROR Failed to send Initialise command to QEMU\n");
        WSACleanup();
		call_cleanup(param);
        mti_FatalError(); 		
	}	
	
	//---------------------------------------------------------------------------------------------
	// Read VHDL generics
	//---------------------------------------------------------------------------------------------
	uint32_t bpaddr;
	int ssteps;
	
	read_generics(generics, &bpaddr, &ssteps, &debug);
	mti_PrintFormatted("[FLI] Use Breakpoint Address 0x%08x, execute %d single steps, debug=0x%x\n", bpaddr, ssteps, debug);
	
	//---------------------------------------------------------------------------------------------
    // Initialise scanner with breakpoint at the routine of interest. 
    //---------------------------------------------------------------------------------------------      
    scanner = (scan_context_t*)mti_Malloc(sizeof(scan_context_t));
    if (!scanner) {
        mti_PrintMessage("[FLI] *** Error: Failed to allocate scanner\n");
        mti_FatalError();
    }
    
    scanner->sockfd = sockfd;
    scanner->bpaddr = bpaddr;
    scanner->steps_taken = 0;
    scanner->ssteps = ssteps;
    
    // Set breakpoint once, extend later with multiple breakpoints via command(?)
    if (gdb_set_breakpoint(scanner->sockfd, scanner->bpaddr, 4) != 0) {
        mti_PrintMessage("[FLI] *** Error: Failed to set breakpoint\n");
        mti_FatalError();
    }
    
    // Start monitoring for breakpoint
    if (gdb_start_monitoring(scanner->sockfd) != 0) {
        mti_PrintMessage("[FLI] *** Error: Failed to start monitoring\n");
        mti_FatalError();
    }
    
    if (DEBUG_VERBOSE) mti_PrintMessage("[FLI] Waiting for breakpoint...\n");
}
	

static void mem_proc(void *param) {
    inst_rec *ip = (inst_rec *)param;
    static scan_state_t state = SCAN_STATE_IDLE;
    static riscv_mem_access_t mem_access;
	static riscv_inst_t decoded;
    int result;
	uint32_t dbusi;
    
    if (mti_GetSignalValue(ip->resetn) == STD_LOGIC_0) {			// Async reset
        mti_ScheduleDriver(ip->wrn, STD_LOGIC_1, 0, MTI_INERTIAL);
        mti_ScheduleDriver(ip->rdn, STD_LOGIC_1, 0, MTI_INERTIAL);
        drive_lv_uint(ip->abus, ip->abus_elems, 0, 0);
        drive_lv_uint(ip->dbuso, ip->dbuso_elems, -1, 0);
        drive_lv_uint(ip->bseln, ip->bseln_elems, 0xF, 0);
        state = SCAN_STATE_IDLE;
        return;
    }
    
    if (mti_GetSignalValue(ip->clk) != STD_LOGIC_1) {				// Only process on rising edge
        return; 
    }
    
    switch (state) {
        case SCAN_STATE_IDLE:
            // Check if breakpoint was hit (callback sets this flag)
            if (gdb_check_breakpoint_hit()) {
				
				// 5  Breakpoint/single-step
				// 2  Interrupt (Ctrl-C)
				// 11 Segmentation fault
				// 4  Illegal instruction
                result = gdb_get_stop_signal();
                if (DEBUG_VERBOSE) mti_PrintFormatted("[FLI] Breakpoint hit! Signal: %d\n", result);
                
                if (gdb_is_breakpoint(result)) {
                    scanner->steps_taken = 0;
                    if (DEBUG_VERBOSE) mti_PrintMessage("[FLI] Starting single-step analysis\n");
					state = SCAN_STATE_STEPPING;
                } else {
                    mti_PrintFormatted("[FLI] *** Unexpected stop signal: %d\n", result);
                    state = SCAN_STATE_ERROR;
                }
            }
            break;
            
        case SCAN_STATE_STEPPING:
		
			mti_ScheduleDriver(ip->wrn, STD_LOGIC_1, 0, MTI_INERTIAL);
			mti_ScheduleDriver(ip->rdn, STD_LOGIC_1, 0, MTI_INERTIAL);
			drive_lv_uint(ip->abus, ip->abus_elems, 0, 0);
			drive_lv_uint(ip->dbuso, ip->dbuso_elems, -1, 0);
			drive_lv_uint(ip->bseln, ip->bseln_elems, 0xF, 0);	
				
            // Single step to detect memory operations load/store
            result = gdb_step_detect_memory_op(scanner->sockfd, &mem_access);
            
            if (result < 0) {
                mti_PrintMessage("[FLI] *** Error during single step\n");
                state = SCAN_STATE_ERROR;
                break;
            }
            
            scanner->steps_taken++;
            
            // Process detected memory operations
            if (result > 0) {
				drive_lv_uint(ip->abus, ip->abus_elems, mem_access.address, 0);				
				drive_lv_uint(ip->dbuso, ip->dbuso_elems, mem_access.value, 0);	// Always drive dbuso				
				switch (mem_access.size) {							// BSELN is active low
					case 1: drive_lv_uint(ip->bseln, ip->bseln_elems, 0xE, 0); break;
					case 2: drive_lv_uint(ip->bseln, ip->bseln_elems, 0xC, 0); break;
					case 4: drive_lv_uint(ip->bseln, ip->bseln_elems, 0, 0);   break;
					default:drive_lv_uint(ip->bseln, ip->bseln_elems, 0xF, 0); 
				}
								
                if (DEBUG_VERBOSE && mem_access.is_store) {
                    mti_PrintFormatted("[FLI] *** Write: pc=0x%08x addr=0x%08x, data=0x%08x, size=%d bytes\n",mem_access.pc,mem_access.address, mem_access.value, mem_access.size);
                }
                if (mem_access.is_load) {                    
                    riscv_decode_instruction(mem_access.instruction, &decoded);
                    if (DEBUG_VERBOSE) mti_PrintFormatted("FLI] *** Read: pc=0x%08x addr=0x%08x, data=0x%08x, size=%d bytes, rd=%d\n",mem_access.pc,mem_access.address, mem_access.value, mem_access.size, decoded.rd);
                }
				state = SCAN_READ_WRITE;
            } else {            
				// Check if we've reached max steps
				if (scanner->ssteps > 0 && scanner->steps_taken >= scanner->ssteps) {
					if (DEBUG_VERBOSE) mti_PrintFormatted("[FLI] Completed %d steps, restarting monitoring\n",scanner->steps_taken);										
					if (gdb_start_monitoring(scanner->sockfd)==0) {// Restart monitoring (breakpoint still set)						
						if (DEBUG_VERBOSE) mti_PrintMessage("[FLI] Waiting for next breakpoint...\n");
						state = SCAN_STATE_IDLE;
					} else {
						if (DEBUG_VERBOSE) mti_PrintMessage("[FLI] Error restarting monitoring\n");
						state = SCAN_STATE_ERROR;
					}
				}
			}
            break;
            			
		case SCAN_READ_WRITE:	
			if (mti_GetSignalValue(ip->csin) == STD_LOGIC_0) {		// CSin asserted?
				dbusi=read_lv_uint(ip->dbusi);
				if (mem_access.is_store) {
					mti_ScheduleDriver(ip->wrn, STD_LOGIC_0, 0, MTI_INERTIAL); // Active low write strobe
					if (DEBUG_RW) mti_PrintFormatted("[FLI] Writing addr=0x%08x, data=0x%08x, size=%d bytes\n",mem_access.address, mem_access.value, mem_access.size);             				
				} else {	
					mti_ScheduleDriver(ip->rdn, STD_LOGIC_0, 0, MTI_INERTIAL); // Active low read strobe
					if (DEBUG_RW) mti_PrintFormatted("[FLI] Reading addr=0x%08x, data=0x%08x, size=%d bytes\n",mem_access.address, mem_access.value, mem_access.size);
					if (DEBUG_VERBOSE) mti_PrintFormatted("[FLI] Updating register %d with 0x%08x\n",decoded.rd,dbusi);		
					if (gdb_write_register(sockfd, decoded.rd, dbusi)==-1) {
						mti_PrintFormatted("[FLI] *** Failed to write 0x%08x to register %d\n",dbusi,decoded.rd);		
					}  			
				}
			}
			state = SCAN_STATE_STEPPING;
            break;
			
		case SCAN_STATE_ERROR:            							// Stay in error state
			break;	
	
    }
}

