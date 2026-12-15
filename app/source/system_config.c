/*
 * Copyright (c) 2026 [Copyright Holder]
 * All rights reserved.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include "system_config.h"



const system_config_t default_system_config = {
    /* ADC configuration registers */
    .CTRL_SJ        = 190U,
    .CTRL_CLK_BUF   = 250U,
    .CTRL_CM        = 88U,
    .CTRL_P_TH      = 130U,
    .CTRL_NB_TH     = 110U,
    .CTRL_NA_TH     = 110U,

    .A_SEL_IN_P     = 0U,
    .A_SEL_IN_N     = 0U,
    .B_SEL_IN_P     = 0U,
    .B_SEL_IN_N     = 0U,

    .BIN_CB         = 1U,
    .BIN_FB         = 3U,
    .BIN_CA         = 1U,
    .BIN_FA         = 3U,

    .PDAB           = 0U,
    .RESET_AB       = 3U,
    .CAL_RSTB_AB    = 0U,
    .CAL_EN_AB      = 0U,

    .DELAY_AB       = 1U,
    .PD2_AB         = 0U,
    .CM_BIAS        = 130U,

    /* Readout clock registers */
    .RO_ENABLE      = 0U,
    .RO_DIV         = 0U,

    /* Transmit registers */
    .TX_DB          = 70U,
    .TX_DA          = 73U,
    .TX_LATCH       = 1U,      // Default at 1U and when updating TX_DA/TX_DB,write low, write TX_DA/DB, then write high

    /* DSG processor registers */
    .AVERAGES_LL    = 0xFF,
    .AVERAGES_LH    = 0xFF,
    .AVERAGES_HL    = 0x00,
    .AVERAGES_HH    = 0x00,

    .PULSE_START    = 1U,
    .PULSE_STOP     = 2U,
    .CAL_MODE       = 0U,

    /* Derived constants */
    .averages           = 0U,
    .acq_timeout_counts = 0U, 

    /* Receiver registers */
    .rx_atten.atten1_value = 8U,
    .rx_atten.atten2_value = 8U,
    .rx_atten.atten3_value = 8U, 

    /* DSG Readout acquisition mode & length*/
    .ACQ_LENGTH     = ACQ_LENGTH_DEFUALT,

    .ACQ_STATUS     = ACQ_STATUS_OFF
};

system_config_t system_config; 


uint16_t system_config_build_reg0(void);
uint16_t system_config_build_reg1(void); 
uint16_t system_config_build_reg2(void); 
uint16_t system_config_build_reg3(void);
uint16_t system_config_build_reg4(void); 
uint16_t system_config_build_reg5(void);
uint16_t system_config_build_reg6(void); 
uint16_t system_config_build_reg7(void);
uint16_t system_config_build_reg8(void); 
uint16_t system_config_build_reg9(void);
uint16_t system_config_build_reg10(void); 
uint16_t system_config_build_reg11(void);
uint16_t system_config_build_reg12(void); 
uint16_t system_config_build_reg13(void);
uint16_t system_config_build_reg14(void); 
uint16_t system_config_build_reg60(void);
uint16_t system_config_build_reg61(void); 
uint16_t system_config_build_reg62(void);
uint16_t system_config_build_reg63(void); 


command_status_t system_config_write_reg(
    dsg_register_t reg,
    uint16_t reg_value
)
{
    command_status_t status;

    status = dsg_write_register(
        (uint8_t)reg,
        reg_value
    );

    return status;
}

command_status_t system_config_read_reg(
    dsg_register_t reg,
    uint8_t *response
)
{
    uint8_t reg_value[DSG_USART_RESPONSE_SIZE];

    command_status_t status;

    /* Pull reg to read from command */
    status = dsg_read_register(
        (uint8_t)reg,
        reg_value
    );

    /* Return only reg value */
    response[0] = reg_value[1];
    response[1] = reg_value[2];

    return status;

}

command_status_t system_config_write_tx(
    dsg_register_t reg,
    uint8_t value
)
{
    command_status_t status;

    /* Set TX_LATCH low */
    system_config.TX_LATCH = 0U;

    status = system_config_write_reg(
        DSG_REG13,
        system_config_build_reg13()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /* Update TX_DA or TX_DB */
    switch (reg)
    {
        case DSG_REG11:
            system_config.TX_DB = value;

            status = system_config_write_reg(
                DSG_REG11,
                system_config_build_reg11()
            );
            break;

        case DSG_REG12:
            system_config.TX_DA = value;

            status = system_config_write_reg(
                DSG_REG12,
                system_config_build_reg12()
            );
            break;

        default:
            status = CMD_STATUS_INVALID_PARAMETER;
            break;
    }

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /* Set TX_LATCH high */
    system_config.TX_LATCH = 1U;

    status = system_config_write_reg(
        DSG_REG13,
        system_config_build_reg13()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    return CMD_STATUS_OK; 
}

command_status_t system_config_update_acq_mode(void)
{
    command_status_t status;

    status = system_config_write_reg(
        DSG_REG60,
        system_config_build_reg60()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    status = system_config_write_reg(
        DSG_REG61,
        system_config_build_reg61()
    );

    return status; 
}


void system_config_init(void)
{

    system_config = default_system_config;

}

command_status_t system_config_reset(void)
{
    // Set system config back to default values
    system_config = default_system_config;

    // Apply configuration
    return system_config_apply_all();

}

command_status_t system_config_apply_all(void)
{
    command_status_t status;

    /**
     * REG0
     */

    status = dsg_write_register(
        (uint8_t)DSG_REG0, 
        system_config_build_reg0()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG1
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG1, 
        system_config_build_reg1()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG2
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG2, 
        system_config_build_reg2()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG3
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG3, 
        system_config_build_reg3()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG4
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG4,
        system_config_build_reg4()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG5
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG5, 
        system_config_build_reg5()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG6
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG6,
        system_config_build_reg6()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG7
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG7, 
        system_config_build_reg7()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG8
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG8, 
        system_config_build_reg8()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG9
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG9, 
        system_config_build_reg9()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG10
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG10, 
        system_config_build_reg10()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * Latch 0
    */

    status = dsg_write_register(
        (uint8_t)DSG_REG13,
        (uint16_t)(0x0000)
    ); 

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG11
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG11, 
        system_config_build_reg11()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG12
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG12,
        system_config_build_reg12()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG13
     */
    // status = dsg_write_register(
    //     (uint8_t)DSG_REG13,
    //     system_config_build_reg13()
    // );

    // if (status != CMD_STATUS_OK)
    // {
    //     return status;
    // }


    status = dsg_write_register(
        (uint8_t)DSG_REG13,
        (uint16_t)(0x0001)
    ); 

    if (status != CMD_STATUS_OK)
    {
        return status;
    }
    //*****

    /**
     * REG14
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG14, 
        system_config_build_reg14()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG60
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG60, 
        system_config_build_reg60()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG61
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG61, 
        system_config_build_reg61()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG62
     */
    uint16_t reg62 = system_config_build_reg62();

    status = dsg_write_register(
        (uint8_t)DSG_REG62,
        system_config_build_reg62()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * REG63
     */
    status = dsg_write_register(
        (uint8_t)DSG_REG63,
        system_config_build_reg63()
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /* Update Acquistion Timout Parameters */
    system_config_update_averages(); 

    /**
     * Write to digital attenuators
     */
    system_config_write_attenuators(
        system_config.rx_atten
    );

    return CMD_STATUS_OK;
}

command_status_t system_config_reset_dsg(void)
{
    /* Apply reset to DSG USART */
    dsg_usart_reset(); 

    return CMD_STATUS_OK;
}

command_status_t system_config_set(
    uart_command_t *command
)
{
    if (command == NULL)
    {
        return CMD_STATUS_NULL_POINTER; 
    }

    command_status_t status; 

    uint8_t value = (uint8_t)(command->data & 0xFFU);

    switch((setting_id_t)command->parameter)
    {
        case SETTING_CTRL_SJ:
            // Update setting value
            system_config.CTRL_SJ = value;

            status = dsg_write_register(
                    (uint8_t)DSG_REG0,
                    system_config_build_reg0()
            );
            
            return status; 

        case SETTING_CTRL_CLK_BUF:

            system_config.CTRL_CLK_BUF = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG0,
                system_config_build_reg0()
            );

            return status; 

        case SETTING_CTRL_CM:
            system_config.CTRL_CM = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG1, 
                system_config_build_reg1()
            );
            
            return status; 

        case SETTING_CTRL_P_TH:
            /* Update Parameter */
            system_config.CTRL_P_TH = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG1, 
                system_config_build_reg1()
            );

            return status; 
        
        // REG2
        case SETTING_CTRL_NB_TH:
            /* Update Parameter*/
            system_config.CTRL_NB_TH = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG2, 
                system_config_build_reg2()
            );
            
            return status; 

        // REG2
        case SETTING_CTRL_NA_TH:
            system_config.CTRL_NA_TH = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG2, 
                system_config_build_reg2()
            );

            return status;

        /**
         * REG3
         */
        case SETTING_A_SEL_IN_P:

            // Update Value
            system_config.A_SEL_IN_P = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG3, 
                system_config_build_reg3()
            );

            return status;

        /* REG3 */
        case SETTING_A_SEL_IN_N:

            // Update Value
            system_config.A_SEL_IN_N = value;
                
            status = dsg_write_register(
                (uint8_t)DSG_REG3, 
                system_config_build_reg3()
            );

            return status;
        /**
         * REG4
         */
        case SETTING_B_SEL_IN_P:

            system_config.B_SEL_IN_P = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG4,
                system_config_build_reg4()
            );

            return status;

        case SETTING_B_SEL_IN_N:

            system_config.B_SEL_IN_N = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG4,
                system_config_build_reg4()
            );

            return status;

        /**
         * REG5
         */
        case SETTING_BIN_CB:

            system_config.BIN_CB = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG5,
                system_config_build_reg5()
            );
            return status;

        case SETTING_BIN_FB:

            system_config.BIN_FB = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG5,
                system_config_build_reg5()
            );
            return status;
        /**
         * REG6
         */
        case SETTING_BIN_CA:

            system_config.BIN_CA = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG6,
                system_config_build_reg6()
            );
            return status;

        case SETTING_BIN_FA:

            system_config.BIN_FA = value;   

            status = dsg_write_register(
                (uint8_t)DSG_REG6,
                system_config_build_reg6()
            );
            return status;

        /**
         * REG7 L
         */
        case SETTING_PDAB:

            system_config.PDAB = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG7,
                system_config_build_reg7()
            );

            return status;
        // REG7 H
        case SETTING_RESET_AB:
            system_config.RESET_AB = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG7,
                system_config_build_reg7()
            );
            return status;

        // REG8 L
        case SETTING_CAL_RSTB_AB:

            system_config.CAL_RSTB_AB = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG8,
                system_config_build_reg8()
            );
            return status;

        // REG8 H
        case SETTING_CAL_EN_AB:

            system_config.CAL_EN_AB = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG8,
                system_config_build_reg8()
            );

            return status;
        // REG9 L
        case SETTING_DELAY_AB:

            system_config.DELAY_AB = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG9,
                system_config_build_reg9()
            );
            return status;

        // REG9 H
        case SETTING_PD2_AB:

            system_config.PD2_AB = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG9,
                system_config_build_reg9()
            );

            return status;
        // REG10 L
        case SETTING_RO_ENABLE:   

            system_config.RO_ENABLE = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG10,
                system_config_build_reg10()
            );
            return status;

        // REG10 H
        case SETTING_RO_DIV:          
            system_config.RO_DIV = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG10,
                system_config_build_reg10()
            );
            return status;

        // REG11 L
        case SETTING_TX_DB:

            //system_config.TX_DB = value;

            // status = dsg_write_register(
            //     (uint8_t)DSG_REG11,
            //     system_config_build_reg11()
            // );

            /* 
            Update Function that also writes 
            latch low then high
            */
            status = system_config_write_tx(
                DSG_REG11,
                value
            );
            return status;

        // REG12 L
        case SETTING_TX_DA:

            // system_config.TX_DA = value;

            // status = dsg_write_register(
            //     (uint8_t)DSG_REG12,
            //     system_config_build_reg12()
            // );

            /* 
            Update Function that also writes 
            latch low then high
            */

            status = system_config_write_tx(
                DSG_REG12,
                value
            );

            return status; 

        // REG13 L
        case SETTING_TX_LATCH:

            system_config.TX_LATCH = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG13,
                system_config_build_reg13()
            );

            return status; 
        // REG14 L
        case SETTING_CM_BIAS:

            system_config.CM_BIAS = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG14,
                system_config_build_reg14()
            );

            return status; 

        // REG60 L
        case SETTING_AVERAGES_LL:

            system_config.AVERAGES_LL = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG60,
                system_config_build_reg60()
            );

            if (status != CMD_STATUS_OK)
            {
                return status;
            }

            system_config_update_averages(); 

            return status; 

        // REG60 H
        case SETTING_AVERAGES_LH:

            system_config.AVERAGES_LH = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG60,
                system_config_build_reg60()
            );

            if (status != CMD_STATUS_OK)
            {
                return status; 
            }

            system_config_update_averages(); 

            return status; 

        // REG61 L
        case SETTING_AVERAGES_HL:


            system_config.AVERAGES_HL = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG61,
                system_config_build_reg61()
            );

            if (status != CMD_STATUS_OK)
            {
                return status; 
            }

            system_config_update_averages(); 

            return status; 

        // REG61 H
        case SETTING_AVERAGES_HH:

            system_config.AVERAGES_HH = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG61,
                system_config_build_reg61()
            );

            if (status != CMD_STATUS_OK)
            {
                return status; 
            }

            system_config_update_averages();
            
            return status; 

        // REG62 L
        case SETTING_PULSE_START:

            system_config.PULSE_START = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG62,
                system_config_build_reg62()
            );
            return status; 

        // REG62 H
        case SETTING_PULSE_STOP:

            system_config.PULSE_STOP = value;

            status = dsg_write_register(
                (uint8_t)DSG_REG62,
                system_config_build_reg62()
            );
            return status; 

        // REG63 L
        case SETTING_CAL_MODE:

            system_config.CAL_MODE = value; 

            status = dsg_write_register(
                (uint8_t)DSG_REG63,
                system_config_build_reg63()
            );
            return status;

        /**
         * Digital Attenuators
         * No associated register value. Directly
         * Written to devices. No write error checking
         */
        case SETTING_ATTEN1:
            /**
             * Update and write attenuator values
             */
            system_config.rx_atten.atten1_value = value;
            system_config_write_attenuators(
                system_config.rx_atten
            );
            return CMD_STATUS_OK; 

        case SETTING_ATTEN2:
            /**
             * Update and write attenuator values
             */
            system_config.rx_atten.atten2_value = value;
            system_config_write_attenuators(
                system_config.rx_atten
            );
            return CMD_STATUS_OK;

        case SETTING_ATTEN3:
            /**
             * Update and write attenuator values
             */
            system_config.rx_atten.atten3_value = value;
            system_config_write_attenuators(
                system_config.rx_atten
            );

            return CMD_STATUS_OK; 

        default:
            return CMD_STATUS_INVALID_PARAMETER;
    }

}

command_status_t system_config_get(
    uart_command_t *command,
    uint8_t *response
)
{
    uint8_t  read_response[3U];
    uint8_t  read_register;
    uint16_t mask;
    uint8_t  shift;
    command_status_t status;
    
    if ((command == NULL) || (response == NULL))
    {
        return CMD_STATUS_NULL_POINTER; 
    }

    /**
     * Convert setting ID to the physical DSG register
     */
   switch ((setting_id_t)command->parameter)
    {
        case SETTING_CTRL_SJ:
            read_register = (uint8_t)DSG_REG0;
            mask = DSG_REG0_CTRL_SJ_MASK; 
            shift = DSG_REG0_CTRL_SJ_SHIFT; 
            break; 

        case SETTING_CTRL_CLK_BUF:
            read_register = (uint8_t)DSG_REG0;
            mask = DSG_REG0_CTRL_CLK_BUF_MASK;
            shift = DSG_REG0_CTRL_CLK_BUF_SHIFT; 
            break; 

        case SETTING_CTRL_CM:
            read_register = (uint8_t)DSG_REG1; 
            mask = DSG_REG1_CTRL_CM_MASK;
            shift = DSG_REG1_CTRL_CM_SHIFT; 
            break; 

        case SETTING_CTRL_P_TH:
            read_register =(uint8_t)DSG_REG1;
            mask = DSG_REG1_CTRL_P_TH_MASK;
            shift = DSG_REG1_CTRL_P_TH_SHIFT; 
            break;

        case SETTING_CTRL_NB_TH:
            read_register = (uint8_t)DSG_REG2;
            mask = DSG_REG2_CTRL_NB_TH_MASK;
            shift = DSG_REG2_CTRL_NB_TH_SHIFT; 
            break;

        case SETTING_CTRL_NA_TH:
            read_register = (uint8_t)DSG_REG2;
            mask = DSG_REG2_CTRL_NA_TH_MASK;
            shift = DSG_REG2_CTRL_NA_TH_SHIFT; 
            break; 

        case SETTING_A_SEL_IN_P:
            read_register = (uint8_t)DSG_REG3;
            mask = DSG_REG3_A_SEL_IN_P_MASK;
            shift = DSG_REG3_A_SEL_IN_P_SHIFT;
            break; 

        case SETTING_A_SEL_IN_N:
            read_register = (uint8_t)DSG_REG3;
            mask = DSG_REG3_A_SEL_IN_N_MASK;
            shift = DSG_REG3_A_SEL_IN_N_SHIFT;
            break; 

        case SETTING_B_SEL_IN_P:
            read_register = (uint8_t)DSG_REG4;
            mask = DSG_REG4_B_SEL_IN_P_MASK;
            shift = DSG_REG4_B_SEL_IN_P_SHIFT;
            break;

        case SETTING_B_SEL_IN_N:
            read_register = (uint8_t)DSG_REG4;
            mask = DSG_REG4_B_SEL_IN_N_MASK;
            shift = DSG_REG4_B_SEL_IN_N_SHIFT; 
            break;

        // REG5
        case SETTING_BIN_CB:
            read_register = (uint8_t)DSG_REG5;
            mask = DSG_REG5_BIN_CB_MASK;
            shift = DSG_REG5_BIN_CB_SHIFT;
            break; 

        case SETTING_BIN_FB:
            read_register = (uint8_t)DSG_REG5;
            mask = DSG_REG5_BIN_FB_MASK;
            shift = DSG_REG5_BIN_FB_SHIFT;
            break;

        // REG6
        case SETTING_BIN_CA:
            read_register = (uint8_t)DSG_REG6;
            mask = DSG_REG6_BIN_CA_MASK;
            shift = DSG_REG6_BIN_CA_SHIFT;
            break;

        case SETTING_BIN_FA:
            read_register = (uint8_t)DSG_REG6;
            mask = DSG_REG6_BIN_FA_MASK;
            shift = DSG_REG6_BIN_FA_SHIFT;
            break;

        // REG7
        case SETTING_PDAB:
            read_register = (uint8_t)DSG_REG7;
            mask = DSG_REG7_PDAB_MASK;
            shift = DSG_REG7_PDAB_SHIFT;
            break; 

        case SETTING_RESET_AB:
            read_register = (uint8_t)DSG_REG7;
            mask = DSG_REG7_RESET_AB_MASK;
            shift = DSG_REG7_RESET_AB_SHIFT;
            break;

        // REG8
        case SETTING_CAL_RSTB_AB:
            read_register = (uint8_t)DSG_REG8;
            mask = DSG_REG8_CAL_RSTB_AB_MASK;
            shift = DSG_REG8_CAL_RSTB_AB_SHIFT;
            break;

        case SETTING_CAL_EN_AB:
            read_register = (uint8_t)DSG_REG8;
            mask = DSG_REG8_CAL_EN_AB_MASK;
            shift = DSG_REG8_CAL_EN_AB_SHIFT;
            break; 

        // REG9
        case SETTING_DELAY_AB:
            read_register = (uint8_t)DSG_REG9;
            mask = DSG_REG9_DELAY_AB_MASK;
            shift = DSG_REG9_DELAY_AB_SHIFT;
            break;

        case SETTING_PD2_AB:
            read_register = (uint8_t)DSG_REG9;
            mask = DSG_REG9_PD2_AB_MASK;
            shift = DSG_REG9_PD2_AB_SHIFT;
            break;

        // REG10
        case SETTING_RO_ENABLE:
            read_register = (uint8_t)DSG_REG10;
            mask = DSG_REG10_RO_ENABLE_MASK;
            shift = DSG_REG10_RO_ENABLE_SHIFT;
            break; 

        case SETTING_RO_DIV:
            read_register = (uint8_t)DSG_REG10;
            mask = DSG_REG10_RO_DIV_MASK;
            shift = DSG_REG10_RO_DIV_SHIFT;
            break;

        // REG11
        case SETTING_TX_DB:
            read_register = (uint8_t)DSG_REG11;
            mask = DSG_REG11_TX_DB_MASK;
            shift = DSG_REG11_TX_DB_SHIFT;
            break; 
        /**
         * DSG Register 12
         */
        case SETTING_TX_DA:
            read_register = (uint8_t)DSG_REG12; 
            mask = DSG_REG12_TX_DA_MASK;
            shift = DSG_REG12_TX_DA_SHIFT;
            break; 

        /**
         * DSG register 13
         */
        case SETTING_TX_LATCH:
            read_register = (uint8_t)DSG_REG13;
            mask = DSG_REG13_TX_LATCH_MASK;
            shift = DSG_REG13_TX_LATCH_SHIFT;
            break; 

        /**
         * Both fields share DSG register 14
         */
        case SETTING_CM_BIAS:
            read_register = (uint8_t)DSG_REG14;
            mask = DSG_REG14_CM_BIAS_MASK;
            shift = DSG_REG14_CM_BIAS_SHIFT;
            break; 
        /**
         * DSG Register 60
         */
        case SETTING_AVERAGES_LL:
            read_register = (uint8_t)DSG_REG60;
            mask = DSG_REG60_AVERAGES_LL_MASK;
            shift = DSG_REG60_AVERAGES_LL_SHIFT;
            break; 

        case SETTING_AVERAGES_LH:
            read_register = (uint8_t)DSG_REG60;
            mask = DSG_REG60_AVERAGES_LH_MASK;
            shift = DSG_REG60_AVERAGES_LH_SHIFT;
            break;
        /**
         * DSG Register 61
         */
        case SETTING_AVERAGES_HL:
            read_register = (uint8_t)DSG_REG61;
            mask = DSG_REG61_AVERAGES_HL_MASK;
            shift = DSG_REG61_AVERAGES_HL_SHIFT;
            break;

        case SETTING_AVERAGES_HH:
            read_register = (uint8_t)DSG_REG61;
            mask = DSG_REG61_AVERAGES_HH_MASK;
            shift = DSG_REG61_AVERAGES_HH_SHIFT;
            break; 
        /**
         * DSG Register 62
         */
        case SETTING_PULSE_START:
            read_register = (uint8_t)DSG_REG62;
            mask = DSG_REG62_PULSE_START_MASK;
            shift = DSG_REG62_PULSE_START_SHIFT;
            break; 

        case SETTING_PULSE_STOP:
            read_register = (uint8_t)DSG_REG62;
            mask = DSG_REG62_PULSE_STOP_MASK;
            shift = DSG_REG62_PULSE_STOP_SHIFT;
            break; 
        /**
         * DSG register 63
         */
        case SETTING_CAL_MODE:
            read_register = (uint8_t)DSG_REG63;
            mask = DSG_REG63_CAL_MODE_MASK;
            shift = DSG_REG63_CAL_MODE_SHIFT;
            break; 
        
        /**
         * Additional mapped settings here. 
         */

        default:
            return CMD_STATUS_INVALID_PARAMETER;
    }

    status = dsg_read_register(
        read_register,
        read_response
    );

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    uint16_t register_value =
            ((uint16_t)read_response[1] << 8U) |
            (uint16_t)read_response[2];

    // Return solicited parameter setting
    response[0] = (uint8_t)((register_value & mask) >> shift);


    return CMD_STATUS_OK; 
}

/* Convert DSG 8-bit register values to 32-bit Averages word */
uint32_t system_config_get_averages(void)
{
    return ((uint32_t)system_config.AVERAGES_HH << 24U) |
           ((uint32_t)system_config.AVERAGES_HL << 16U) |
           ((uint32_t)system_config.AVERAGES_LH <<  8U) |
           ((uint32_t)system_config.AVERAGES_LL <<  0U);
}

void system_config_update_averages(void)
{
    uint64_t counts;

    /* Build 32-bit averages */
    system_config.averages = 
        ((uint32_t)system_config.AVERAGES_HH << 24U) |
        ((uint32_t)system_config.AVERAGES_HL << 16U) |
        ((uint32_t)system_config.AVERAGES_LH <<  8U) |
        ((uint32_t)system_config.AVERAGES_LL <<  0U);

    /* Calculate acquisition timeout */
    counts = (uint64_t)system_config.averages *
        DSG_ACQ_COUNTS_PER_AVG *
        DSG_ACQ_TIMEOUT_PERIODS;

    /* Apply timing margin */
    // counts += (counts * DSG_TIMEOUT_MARGIN_PERCENT) / 100U;

    system_config.acq_timeout_counts = 
        (counts > UINT32_MAX) ? UINT32_MAX : (uint32_t)counts; 

}

/**
 * System Config Write Attenuators 
 */

void system_config_write_attenuators(
        digital_attenuators_t rx_atten)
{

    system_config_write_atten1(rx_atten.atten1_value);
    system_config_write_atten2(rx_atten.atten2_value);
    system_config_write_atten3(rx_atten.atten3_value); 

}


void system_config_write_atten1(
    uint8_t atten_value
)
{
    system_config.rx_atten.atten1_value = atten_value;

    attenuator_write_reg(
        system_config.rx_atten
    ); 
}

 void system_config_write_atten2(
    uint8_t atten_value
)
{
    system_config.rx_atten.atten2_value = atten_value;

    attenuator_write_reg(
        system_config.rx_atten
    );
}

void system_config_write_atten3(
    uint8_t atten_value
)
{
    system_config.rx_atten.atten3_value = atten_value;

    attenuator_write_reg(
        system_config.rx_atten
    );
}

/**
 * Build Reg Helper functions
 */
uint16_t system_config_build_reg0(void)
{
    return  (
        (uint16_t)(system_config.CTRL_CLK_BUF << DSG_REG0_CTRL_CLK_BUF_SHIFT) |
        (uint16_t)(system_config.CTRL_SJ << DSG_REG0_CTRL_SJ_SHIFT)
    );
};

uint16_t system_config_build_reg1(void)
{
    return (
        (uint16_t)(system_config.CTRL_P_TH << DSG_REG1_CTRL_P_TH_SHIFT) |
        (uint16_t)(system_config.CTRL_CM << DSG_REG1_CTRL_CM_SHIFT)
    );
}; 

uint16_t system_config_build_reg2(void)
{
    return (
        (uint16_t)(system_config.CTRL_NA_TH << DSG_REG2_CTRL_NA_TH_SHIFT) |
        (uint16_t)(system_config.CTRL_NB_TH << DSG_REG2_CTRL_NB_TH_SHIFT)
    );
};

uint16_t system_config_build_reg3(void)
{
    return (
        (uint16_t)(system_config.A_SEL_IN_N << DSG_REG3_A_SEL_IN_N_SHIFT) |
        (uint16_t)(system_config.A_SEL_IN_P << DSG_REG3_A_SEL_IN_P_SHIFT)
    );
};

uint16_t system_config_build_reg4(void)
{
    return (
        (uint16_t)(system_config.B_SEL_IN_N << DSG_REG4_B_SEL_IN_N_SHIFT) |
        (uint16_t)(system_config.B_SEL_IN_P << DSG_REG4_B_SEL_IN_P_SHIFT)
    );
}; 

uint16_t system_config_build_reg5(void)
{
    return (
        (uint16_t)(system_config.BIN_FB << DSG_REG5_BIN_FB_SHIFT) |
        (uint16_t)(system_config.BIN_CB << DSG_REG5_BIN_CB_SHIFT)
    );
};

uint16_t system_config_build_reg6(void)
{
    return (
        (uint16_t)(system_config.BIN_FA << DSG_REG6_BIN_FA_SHIFT) |
        (uint16_t)(system_config.BIN_CA << DSG_REG6_BIN_CA_SHIFT)
    );    
}; 

uint16_t system_config_build_reg7(void)
{
    return (
        (uint16_t)(system_config.RESET_AB << DSG_REG7_RESET_AB_SHIFT) |
        (uint16_t)(system_config.PDAB << DSG_REG7_PDAB_SHIFT)
    );
};

uint16_t system_config_build_reg8(void)
{
    return (
        (uint16_t)(system_config.CAL_EN_AB << DSG_REG8_CAL_EN_AB_SHIFT) |
        (uint16_t)(system_config.CAL_RSTB_AB << DSG_REG8_CAL_RSTB_AB_SHIFT)
    );
}; 

uint16_t system_config_build_reg9(void)
{
    return (
        (uint16_t)(system_config.PD2_AB << DSG_REG9_PD2_AB_SHIFT) |
        (uint16_t)(system_config.DELAY_AB << DSG_REG9_DELAY_AB_SHIFT)
    );
};

uint16_t system_config_build_reg10(void)
{
    return (
        (uint16_t)(system_config.RO_DIV << DSG_REG10_RO_DIV_SHIFT) |
        (uint16_t)(system_config.RO_ENABLE << DSG_REG10_RO_ENABLE_SHIFT)
    );
}; 

uint16_t system_config_build_reg11(void)
{
    return (
        (uint16_t)(0x00U << 8U) |
        (uint16_t)(system_config.TX_DB << DSG_REG11_TX_DB_SHIFT)
    );
};

uint16_t system_config_build_reg12(void)
{
    return (
        (uint16_t)(0x00U << 8U) |
        (uint16_t)(system_config.TX_DA << DSG_REG12_TX_DA_SHIFT)
    );
}; 

uint16_t system_config_build_reg13(void)
{
    return (
        (uint16_t)(0x00U << 8U) |
        (uint16_t)(system_config.TX_LATCH << DSG_REG13_TX_LATCH_SHIFT)
    );
};

uint16_t system_config_build_reg14(void)
{
    return (
        (uint16_t)(0x00U << 8U) |
        (uint16_t)(system_config.CM_BIAS << DSG_REG14_CM_BIAS_SHIFT)
    );
}; 

uint16_t system_config_build_reg60(void)
{
    return (uint16_t)(
        ((uint16_t)system_config.AVERAGES_LH << DSG_REG60_AVERAGES_LH_SHIFT) |
        ((uint16_t)system_config.AVERAGES_LL << DSG_REG60_AVERAGES_LL_SHIFT)
    );
};

uint16_t system_config_build_reg61(void)
{
    return (uint16_t)(
        ((uint16_t)system_config.AVERAGES_HH << DSG_REG61_AVERAGES_HH_SHIFT) |
        ((uint16_t)system_config.AVERAGES_HL << DSG_REG61_AVERAGES_HL_SHIFT)
    );
}; 

uint16_t system_config_build_reg62(void)
{
    return (
        (uint16_t)(system_config.PULSE_STOP << DSG_REG62_PULSE_STOP_SHIFT) |
        (uint16_t)(system_config.PULSE_START << DSG_REG62_PULSE_START_SHIFT)
    );
};

uint16_t system_config_build_reg63(void)
{
        return (
            (uint16_t)(0x00U << 8U) |
            (uint16_t)(system_config.CAL_MODE << DSG_REG63_CAL_MODE_SHIFT)
        );
}; 


