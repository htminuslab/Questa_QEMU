-------------------------------------------------------------------------------
--  TestBench Top Level
-------------------------------------------------------------------------------
LIBRARY ieee;
USE ieee.std_logic_1164.ALL;

library std;
use std.env.all;

ENTITY testbench IS
END testbench;

ARCHITECTURE struct OF testbench IS

	COMPONENT memport_fli
	PORT( 
		CLK    : in  std_logic;  
		RESETN : in  std_logic;										-- Async active low reset	
		ABUS	 : out std_logic_vector(31 downto 0);		
		DBUSI  : in  std_logic_vector(31 downto 0);					
		DBUSO  : out std_logic_vector(31 downto 0);					
		WRN    : out std_logic;										-- Active low Write strobe
		RDN    : out std_logic;										-- Active low Read strobe
		BSELN  : out std_logic_vector(3 downto 0);					-- Byte Select active low
		CSIN   : in  std_logic);									-- Active low CS in signal			  
	END COMPONENT;
      
	COMPONENT memtest 
    PORT( 
		CLK      : in  std_logic;  
		RESETN   : in  std_logic;
		ABUS     : in  std_logic_vector(31 downto 0);
		DBUSI    : out std_logic_vector(31 downto 0);
		DBUSO    : in  std_logic_vector(31 downto 0);
		WRN      : in  std_logic;
		RDN      : in  std_logic;
		BSELN    : in  std_logic_vector(3 downto 0);
		CSIN     : out std_logic;
		TEST_OK  : out std_logic;
		TEST_FAIL: out std_logic);
	END COMPONENT;
   
   
   
   
   signal clk      : std_logic :='0';
   signal resetn   : std_logic;
   signal abus     : std_logic_vector(31 downto 0);	
   signal dbusi    : std_logic_vector(31 downto 0);		
   signal dbuso    : std_logic_vector(31 downto 0);	
   signal wrn      : std_logic;
   signal rdn      : std_logic;
   signal bseln    : std_logic_vector(3 downto 0);		
   signal csin     : std_logic;
   signal test_ok  : std_logic;
   signal test_fail: std_logic;
   
BEGIN

	clk <= not clk after 10 ns;
	
	process(CLK, RESETN)
    begin
		if RESETN = '0' then     
        elsif rising_edge(CLK) then
			if test_ok='1' then
				report "*** Memory test passed ****";
				STOP(0);                        
			end if;
			if test_fail='1' then
				report "*** Memory test passed ****";
				STOP(0);  
			end if;			
        end if;
    end process;
	
	process
	begin
		resetn <= '0';
		wait for 100 ns;
		resetn <= '1';		
		wait;		
	end process;
	
    -- Instance port mappings.
    FLI : memport_fli
      PORT MAP (
         CLK        => clk,
         RESETN     => resetn,
		 ABUS       => abus,
		 DBUSI      => dbusi,
		 DBUSO      => dbuso,
		 WRN        => wrn,
		 RDN        => rdn,
		 BSELN      => bseln,
		 CSIN       => csin
      );


	DUT : memtest 
      PORT MAP (
		CLK         => clk,
		RESETN      => resetn,
		ABUS        => abus,
		DBUSI       => dbusi,
		DBUSO       => dbuso,
		WRN         => wrn,
		RDN         => rdn,
		BSELN       => bseln,
		CSIN        => csin,
		TEST_OK     => test_ok,
		TEST_FAIL   => test_fail
	);

END struct;
