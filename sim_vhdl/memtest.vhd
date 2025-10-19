---------------------------------------------------------------------------------------------------
-- Questa QEMU Memory Interface
--
-- Simple memory port test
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

entity memtest is
   port( 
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
end entity memtest;

architecture rtl of memtest is

    constant BYTE_WRITE_ADDR     : unsigned(31 downto 0) := x"80001000";
    constant HALFWORD_WRITE_ADDR : unsigned(31 downto 0) := x"80001004";
    constant WORD_WRITE_ADDR     : unsigned(31 downto 0) := x"80001008";
    constant RESULT_ADDR         : unsigned(31 downto 0) := x"80001800";
    constant BYTE_READ_ADDR      : unsigned(31 downto 0) := x"80002000";
    constant HALFWORD_READ_ADDR  : unsigned(31 downto 0) := x"80002004";
    constant WORD_READ_ADDR      : unsigned(31 downto 0) := x"80002008";
    
    signal byte_reg      : std_logic_vector(31 downto 0);
    signal halfword_reg  : std_logic_vector(31 downto 0);
    signal word_reg      : std_logic_vector(31 downto 0);
       
    signal addr_u : unsigned(31 downto 0);
    signal cs : std_logic;
    
    
begin

    addr_u <= unsigned(ABUS);
    
    cs <= '0' when (addr_u = BYTE_WRITE_ADDR or 
                         addr_u = HALFWORD_WRITE_ADDR or 
                         addr_u = WORD_WRITE_ADDR or
                         addr_u = RESULT_ADDR or
                         addr_u = BYTE_READ_ADDR or 
                         addr_u = HALFWORD_READ_ADDR or 
                         addr_u = WORD_READ_ADDR) else '1';

	CSIN <= cs;
		
	DBUSI <= byte_reg     when addr_u = BYTE_READ_ADDR else
			 halfword_reg when addr_u = HALFWORD_READ_ADDR else
			 word_reg     when addr_u = WORD_READ_ADDR else (others=>'-');
	
    process(CLK, RESETN)
    begin
        if RESETN = '0' then
            byte_reg      <= (others => '0');
            halfword_reg  <= (others => '0');
            word_reg      <= (others => '0');
            TEST_OK       <= '0';
            TEST_FAIL     <= '0';        
        elsif rising_edge(CLK) then
            if cs = '0' AND WRN = '0' then
				if addr_u = BYTE_WRITE_ADDR and BSELN = "1110" then
					byte_reg(7 downto 0) <= DBUSO(7 downto 0);
				elsif addr_u = HALFWORD_WRITE_ADDR and BSELN = "1100" then
					halfword_reg(15 downto 0) <= DBUSO(15 downto 0);
				elsif addr_u = WORD_WRITE_ADDR and BSELN = "0000" then
					word_reg <= DBUSO;
				elsif addr_u = RESULT_ADDR then  -- Test result write
					if DBUSO(0) = '1' then
						TEST_OK   <= '1';
						TEST_FAIL <= '0';
					else
						TEST_OK   <= '0';
						TEST_FAIL <= '1';
					end if;
				end if;
           end if;
        end if;
    end process;

end rtl;
