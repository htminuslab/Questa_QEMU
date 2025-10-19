//-------------------------------------------------------------------------------------------------
// Questa QEMU External Memory Interface
//
//
// https://github.com/htminuslab            
//
//-------------------------------------------------------------------------------------------------
// Questa QEMU FLI External Memory Interface
//
// https://github.com/htminuslab            
//
//-------------------------------------------------------------------------------------------------
// Version   Author          Date          Changes
// 0.1       Hans Tiggeler   12 Oct 2025 
//-------------------------------------------------------------------------------------------------
#pragma once 

#include <stdio.h>  
#include <ctype.h>   
#include <math.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <stdbool.h>

#include "mti.h"			  										// MTI Headers & Prototypes	
#include "socket.h"					
#include "gdbcoms.h"

//-------------------------------------------------------------------------------------------------
// Debug options, set in VHDL generic
//-------------------------------------------------------------------------------------------------
#define	 DEBUG_RW		(debug&1)									// Show Read/Write messages
#define  DEBUG_2		(debug&2)									//
#define  DEBUG_KILLQEMU (debug&4)									// Send QEMU kill command on close
#define  DEBUG_VERBOSE 	(debug&8)									// Verbose debug messages
			
typedef enum {														// std_logic enumerated type
	STD_LOGIC_U,					
	STD_LOGIC_X,					
	STD_LOGIC_0,					
	STD_LOGIC_1,					
	STD_LOGIC_Z,					
	STD_LOGIC_W,					
	STD_LOGIC_L,					
	STD_LOGIC_H,					
	STD_LOGIC_D					
} StdLogicType;					
					
typedef struct {			  										// Status_Register Entity ports 
     mtiSignalIdT clk;                                   			// DUT drives the clock
     mtiSignalIdT resetn;  											// DUT drives the active low async reset
	 
	 mtiSignalIdT abus;
	 mtiDriverIdT * abus_elems;  
	 
	 mtiSignalIdT dbusi;											// Memory data back to QEMU 
	
 	 mtiSignalIdT dbuso;  											// QEMU writes to memory
     mtiDriverIdT * dbuso_elems;  

	 mtiDriverIdT wrn; 	 
	 mtiDriverIdT rdn; 	
	 
	 mtiSignalIdT bseln;  											// QEMU writes byte select
     mtiDriverIdT * bseln_elems; 

	 mtiSignalIdT csin;												// DUT Chip Select
} inst_rec;	


#define	MAX_WORD 256

//---------------------------------------------------------------------------
// Prototypes
//---------------------------------------------------------------------------
const char* get_reg_name(int reg_num);