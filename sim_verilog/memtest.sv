//-------------------------------------------------------------------------------------------------
// Questa QEMU Memory Interface
//
// Translated by Claude from memtest.vhd
//
// https://github.com/htminuslab            
//  
//-------------------------------------------------------------------------------------------------
// Version   Author          Date          Changes
// 0.1       Hans Tiggeler   11 Oct 2025 
//-------------------------------------------------------------------------------------------------
module memtest (
    input  logic        CLK,
    input  logic        RESETN,
    input  logic [31:0] ABUS,
    output logic [31:0] DBUSI,
    input  logic [31:0] DBUSO,
    input  logic        WRN,
    input  logic        RDN,
    input  logic [3:0]  BSELN,
    output logic        CSIN,
    output logic        TEST_OK,
    output logic        TEST_FAIL
);

    localparam logic [31:0] BYTE_WRITE_ADDR     = 32'h80001000;
    localparam logic [31:0] HALFWORD_WRITE_ADDR = 32'h80001004;
    localparam logic [31:0] WORD_WRITE_ADDR     = 32'h80001008;
    localparam logic [31:0] RESULT_ADDR         = 32'h80001800;
    localparam logic [31:0] BYTE_READ_ADDR      = 32'h80002000;
    localparam logic [31:0] HALFWORD_READ_ADDR  = 32'h80002004;
    localparam logic [31:0] WORD_READ_ADDR      = 32'h80002008;
    
    logic [31:0] byte_reg;
    logic [31:0] halfword_reg;
    logic [31:0] word_reg;
    logic        cs;
    
    // Chip select logic
    assign cs = (ABUS == BYTE_WRITE_ADDR || 
                 ABUS == HALFWORD_WRITE_ADDR || 
                 ABUS == WORD_WRITE_ADDR ||
                 ABUS == RESULT_ADDR ||
                 ABUS == BYTE_READ_ADDR || 
                 ABUS == HALFWORD_READ_ADDR || 
                 ABUS == WORD_READ_ADDR) ? 1'b0 : 1'b1;
    
    assign CSIN = cs;
    
    // Read data output
    assign DBUSI = (ABUS == BYTE_READ_ADDR)     ? byte_reg :
                   (ABUS == HALFWORD_READ_ADDR) ? halfword_reg :
                   (ABUS == WORD_READ_ADDR)     ? word_reg : 32'bx;
    
    // Sequential logic
    always_ff @(posedge CLK or negedge RESETN) begin
        if (!RESETN) begin
            byte_reg     <= 32'h0;
            halfword_reg <= 32'h0;
            word_reg     <= 32'h0;
            TEST_OK      <= 1'b0;
            TEST_FAIL    <= 1'b0;
        end else begin
            if (cs == 1'b0 && WRN == 1'b0) begin
                if (ABUS == BYTE_WRITE_ADDR && BSELN == 4'b1110) begin
                    byte_reg[7:0] <= DBUSO[7:0];
                end else if (ABUS == HALFWORD_WRITE_ADDR && BSELN == 4'b1100) begin
                    halfword_reg[15:0] <= DBUSO[15:0];
                end else if (ABUS == WORD_WRITE_ADDR && BSELN == 4'b0000) begin
                    word_reg <= DBUSO;
                end else if (ABUS == RESULT_ADDR) begin
                    if (DBUSO[0] == 1'b1) begin
                        TEST_OK   <= 1'b1;
                        TEST_FAIL <= 1'b0;
                    end else begin
                        TEST_OK   <= 1'b0;
                        TEST_FAIL <= 1'b1;
                    end
                end
            end
        end
    end

endmodule

