#include "definitions.h"
#include "component/sercom.h"

void I2C_Init(){
    //ToDo: Connect APBC to SERCOM2
    MCLK_REGS -> MCLK_APBCMASK |= MCLK_APBCMASK_SERCOM2_Msk;

    //Basic I2C Initialization
}