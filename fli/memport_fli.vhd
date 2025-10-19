---------------------------------------------------------------------------------------------------
-- Questa QEMU Memory Interface
--
--
-- https://github.com/htminuslab            
--  
---------------------------------------------------------------------------------------------------
-- Version   Author          Date          Changes
-- 0.1       Hans Tiggeler   11 Oct 2025 
---------------------------------------------------------------------------------------------------
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity memport_fli is
	generic(
		BPADDR : unsigned(31 downto 0):=X"80000030";				-- Breakpoint Address
		SSTEPS : integer := 511;									-- Number of Single Steps
		DEBUG  : std_logic_vector(3 downto 0):= "0101");			-- Show R/W messages on transcript, kill QEMU on close
	port( 
		CLK    : in  std_logic;  
		RESETN : in  std_logic;										-- Async active low reset	
		ABUS	 : out std_logic_vector(31 downto 0);		
		DBUSI  : in  std_logic_vector(31 downto 0);					-- Write data to QEMU (RISCV read cycle)			
		DBUSO  : out std_logic_vector(31 downto 0);					-- QEMU writes data (RISCV write cycle)
		WRN    : out std_logic;										-- Active low Write strobe
		RDN    : out std_logic;										-- Active low Read strobe
		BSELN  : out std_logic_vector(3 downto 0);					-- Byte Select active low
		CSIN   : in  std_logic);									-- Active low CS in signal
end entity memport_fli;


architecture rtl of memport_fli is

	attribute foreign : string;
	attribute foreign of rtl: architecture is "cif_init ./memport_fli.dll";

begin	
 	assert false report "*** memport_fli failure ***" severity failure;	-- never called
end rtl;
