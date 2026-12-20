#include "definitions.h"
#include "component/sercom.h"

void I2C_Init(){
    //Connect APBC to SERCOM2
    MCLK_REGS -> MCLK_APBCMASK |= MCLK_APBCMASK_SERCOM2_Msk;

    //Configure CTRLA
    //LOWTOUTEN: SCL Low Time-Out Disabled [0x0], enable-protected, not synchronized
    //SCLSM: SCL Clock Stretch Mode, stretch clock according to the figure in the datasheet [0x0], enable-protected, not synchronized
    //SPEED: Standard speed mode [0x0], enable protected, not synchronized
    //SEXTTOEN: Client SCL Low Extend Timeout Disabled [0x0], Enable protected, not synchronized
    //MEXTTOEN: HOST SCL LOw Extend Timeout Disabled [0x0], Enable protected, not synchronized
    //SDAHOLD: SDA Hold Time Disabled [0x0], Enable protected, not synchronized
    //PINOUT: Pin Usage, 4-wire operation disabled [0x0], Enable protected, not synchronized
    //RUNSTANDBY: GCLK_SERCOMx_CORE disabled in sleep mode [0x0], Enable protected, not synchronized
    //MODE: Operating Mode set for I2C host operation [0x5]
    //Enable: I2C enable.  Keep at 0x0 until setup is complete, Not enable protected, synchronized
    //SWRST: Software reset [0x0], not enable protected, synchronized
    SERCOM2_REGS -> I2CM.SERCOM_CTRLA = SERCOM_I2CM_CTRLA_MODE_I2C_MASTER;        //temporary placeholder to resolve compiler errors

    //Configure CTRLB - Currently all 0's, no need to write to the register
    //FIFOCLR: Allows the clearing of TX/RX FIFO's.  Keep at 0x0 for now
    //ACKACT: Acknowledge Action.  Send ACK [0x0], enable protected, not synchronized
    //CMD: **Note, writing these bits triggers a host operation.   writing 0x20 to this register triggers either a write or a read based 
    //      on the direction setting.  In host wire mode, a command only results in a repeater start or stop condition.
    //QCEN: Quick Command Disabled [0x0], enable protecte, not synchronized
    //SMEN: Smart mode disabled [0x0], enable protected, not synchronized

    //Configure CTRLC - Currently all 0's, no current need to write to the register
    //TXRHOLD: Interrupt and DMA triggers can be generated as long as the FIFO is not full [0x0] 
    //RXRHOLD: Interrupt and DMA triggers can be generated when a DATA is present in the FIFO [0x0]
    //FIFOEN: FIFO is disabled [0x0]
    //DATA32B: Data transactions to/from DATA are 8-bit in size [0x0] (for now)

    //ToDo: Set the BAUD rage (cross reference this with the display section to determine an acceptable baud rate)
    SERCOM2_REGS -> I2CM.SERCOM_BAUD = 0x0;

    //ToDo: Configure interrupt enables.  May not be needed depending on how the display works

    //ToDo: Configure the ADDRESS register
    //LEN: Configure the transaction length.  Requires research into how the display works
    //TENBITEN: Configure 10 bit addressing mode. Requires research into how the display works
    //HS: High-speed transfer disabled
    //LENEN: Transfer lenght enable.  
    //ADDR: Confure address based on the address of the external display

    //ToDo: Enable the I2C Peripheral

    //Basic I2C Initialization
    SERCOM2_REGS -> I2CM.SERCOM_CTRLA |= SERCOM_I2CM_CTRLA_ENABLE_Msk;
}