//-------------------------------------------------------------------------------------------------
// Questa QEMU Memory Interface
//
// Translated by Claude from testbench.vhd
//
// https://github.com/htminuslab            
//  
//-------------------------------------------------------------------------------------------------
// Version   Author          Date          Changes
// 0.1       Hans Tiggeler   11 Oct 2025 
//-------------------------------------------------------------------------------------------------
module testbench;

    logic        clk=0;          // Clock signal
    logic        resetn=0;       // Active-low reset signal
    logic [31:0] abus;           // Address bus
    logic [31:0] dbusi;          // Data bus input
    logic [31:0] dbuso;          // Data bus output
    logic        wrn;            // Write enable (active low)
    logic        rdn;            // Read enable (active low)
    logic [3:0]  bseln;          // Byte select signal (active low)
    logic        csin;           // Chip select input (active low)
    logic        test_ok;        // Test pass flag
    logic        test_fail;      // Test fail flag

    // Instantiate the FLI component (memport_fli)
    memport_fli FLI (
        .CLK(clk),
        .RESETN(resetn),
        .ABUS(abus),
        .DBUSI(dbusi),
        .DBUSO(dbuso),
        .WRN(wrn),
        .RDN(rdn),
        .BSELN(bseln),
        .CSIN(csin)
    );

    // Instantiate the DUT (memtest)
    memtest DUT (
        .CLK(clk),
        .RESETN(resetn),
        .ABUS(abus),
        .DBUSI(dbusi),
        .DBUSO(dbuso),
        .WRN(wrn),
        .RDN(rdn),
        .BSELN(bseln),
        .CSIN(csin),
        .TEST_OK(test_ok),
        .TEST_FAIL(test_fail)
    );

    // Clock generation (10ns period)
    always begin
        #10 clk = ~clk;
    end

    // Test process
    initial begin
        // Initialize signals
        // clk = 0;
        // resetn = 0;

        // Apply reset
        #100 resetn = 1;

        // Monitor for test results and print status
        wait(test_ok == 1);
        $display("*** Memory test passed ****");
        $stop;

        wait(test_fail == 1);
        $display("*** Memory test failed ****");
        $stop;
    end

endmodule

