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

#include "dsg_driver.h"



/** ----------------------------
 *  Applies reset to DSG reset
 */
void dsg_usart_reset(void)
{
    /**
     * Bring FSMRES low to reset usart
     */
    FSMRES_PORT->DCLR = HET2_FSMRES_PIN_MASK;
    delay_ms(DSG_USART_DELAY_MS);
    FSMRES_PORT->DSET = HET2_FSMRES_PIN_MASK; 
}

void dsg_pulse_rclk(void)
{
    
    RCLK_PORT->DSET = HET1_RCLK_PIN_MASK;
    RCLK_PORT->DSET = HET1_RCLK_PIN_MASK;
    RCLK_PORT->DSET = HET1_RCLK_PIN_MASK;
    /* Enable Delay */
    // delay_us(DSG_READOUT_DELAY_US);
    RCLK_PORT->DCLR = HET1_RCLK_PIN_MASK;
    RCLK_PORT->DCLR = HET1_RCLK_PIN_MASK;
    RCLK_PORT->DCLR = HET1_RCLK_PIN_MASK;
    /* Enable Delay */  
    // delay_us(DSG_READOUT_DELAY_US);

}

void dsg_clk_cycle(void)
{
    /**
     * Cycle clock. Write high and then low. 
     */
    //delay_ms(DSG_USART_DELAY_MS);
    delay_us(DSG_USART_DELAY_US); 

    UCK_PORT->DSET  = HET2_UCK_PIN_MASK; 

    // delay_ms(DSG_USART_DELAY_MS);
    delay_us(DSG_USART_DELAY_US); 

    UCK_PORT->DCLR = HET2_UCK_PIN_MASK;


}

void dsg_clk_high(void)
{
    UCK_PORT->DSET = HET2_UCK_PIN_MASK; 
}

void dsg_clk_low(void)
{
    UCK_PORT->DCLR = HET2_UCK_PIN_MASK; 
}

command_status_t dsg_write_register(
    uint8_t register_address,
    uint16_t register_data
)
{
    uint8_t command_frame[4U];
    uint8_t response[3U];
    command_status_t status; 

    dsg_build_usart_command(
        (uint8_t)DSG_FUNC_WRITE_REGISTER,
        (uint8_t)register_address,
        (uint16_t)register_data,
        command_frame
    );

    status = dsg_usart_write_command(
        command_frame,
        response
    ); 

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    /**
     * Error check that response is same as written
     */
    if ((response[0] != command_frame[1]) ||
        (response[1] != command_frame[2]) ||
        (response[2] != command_frame[3]))
        {
            return CMD_STATUS_DSG_BAD_WRITE;
        }

    return CMD_STATUS_OK;
}

command_status_t dsg_read_register(
    uint8_t register_address,
    uint8_t *response
)
{
    uint8_t command_frame[4U];
    command_status_t status; 

    dsg_build_usart_command(
        (uint8_t)DSG_FUNC_READ_REGISTER,
        (uint8_t)register_address,
        0U,
        command_frame
    );

    status = dsg_usart_write_command(
        command_frame,
        response
    ); 

    if (status != CMD_STATUS_OK)
    {
        return status;
    }

    return CMD_STATUS_OK;
}

void dsg_build_usart_command(
    uint8_t function_request, 
    uint8_t register_address,
    uint16_t register_data,
    uint8_t *command_frame)
{
    if (command_frame == NULL)
    {
        return;
    }

    command_frame[0] =
        (uint8_t)(function_request);

    command_frame[1] =
        (uint8_t)(register_address);

    command_frame[2] =
        (uint8_t)((register_data >> 8U) & 0xFFU);

    command_frame[3] =
        (uint8_t)(register_data & 0xFFU);

};

command_status_t dsg_usart_write_command(uint8_t *command_frame, uint8_t *response)
{
    // 
    int32_t byte; 
    int32_t bit; 
    uint8_t clk_count; 
    uint8_t rx_bit; 
    uint32_t start_count = 0; 

    /**
     * Set UMX low to begin transaction
     */
    UMX_PORT->DCLR = HET2_UMX_PIN_MASK; 
    UCK_PORT->DCLR = HET2_UCK_PIN_MASK; 
    /**
     * Idle clock cycles before transaction begin
     */
    dsg_clk_cycle();
    dsg_clk_cycle(); 

    /**
     * Send start bit initiating begining of packet transfer
     */
    dsg_clk_low();

    delay_ms(DSG_USART_DELAY_MS); 

    UMX_PORT->DSET = HET2_UMX_PIN_MASK; 
    delay_ms(DSG_USART_DELAY_MS);
    dsg_clk_high();
    delay_ms(DSG_USART_DELAY_MS);

    /**
     * For each byte in command frame starting at MSB
     */
    for (byte = 0 ; byte < DSG_COMMAND_FRAME_SIZE; byte++)
    {
        for (bit = 7; bit >= 0; bit--)
        {
            /**
             *  Shift out byte starting at most significant bit
             *  If bit is not '1', set UCK to HIGH, else set UCK to LOW
             */
            // Drop clock low
            dsg_clk_low();
            delay_ms(DSG_USART_DELAY_MS);

            if ((command_frame[byte] & (uint8_t)(1U << bit)) != 0U)
            {
                UMX_PORT->DSET = HET2_UMX_PIN_MASK; 
            }
            else
            {
                UMX_PORT->DCLR = HET2_UMX_PIN_MASK; 
            }

            delay_ms(DSG_USART_DELAY_MS);
            dsg_clk_high();
            delay_ms(DSG_USART_DELAY_MS);

        }
    }

    /**
     * Set UMX_PIN low and cycle clock 
     */
    UMX_PORT->DCLR = HET2_UMX_PIN_MASK; 
    dsg_clk_cycle();

    /**
     * Begin transfer from SoC
     * Wait for USX to go HIGH
     */
    rx_bit = 0; 
    
    start_count = get_ticks();

    while(rx_bit == 0U)
    {
        //dsg_clk_cycle(); 
        dsg_clk_high();
        delay_ms(DSG_USART_DELAY_MS);
        rx_bit = (uint8_t)((USX_PORT->DIN & HET2_USX_PIN_MASK) >> HET2_USX_PIN);
        delay_ms(DSG_USART_DELAY_MS);
        dsg_clk_low(); 
        delay_ms(DSG_USART_DELAY_MS);

        /* DSG USART timeout if response*/
         if (get_ticks() - start_count >= DSG_USART_TIMEOUT_COUNTS)
         {
            return CMD_STATUS_DSG_USART_TIMEOUT;
         }

    }

    /**
     * Begin reading in response packet (2 bytes)
     */
     for (byte = 0U; byte < DSG_RESPONSE_FRAME_SIZE; byte++)
    {

       response[byte] = 0U;

       for (bit = 7; bit >= 0; bit--)
       {
           dsg_clk_high();
           delay_ms(DSG_USART_DELAY_MS);
           response[byte] |= (uint8_t)(((USX_PORT->DIN & HET2_USX_PIN_MASK) >> HET2_USX_PIN) << bit);
           delay_ms(DSG_USART_DELAY_MS);
           dsg_clk_low();
           delay_ms(DSG_USART_DELAY_MS);

       }
    }

    /**
     * Cycle Clock
     */
    for (clk_count = 0; clk_count < 50; clk_count++)
    {
        dsg_clk_cycle(); 
    }

    return CMD_STATUS_OK; 
} 

void dsg_mode_restart()
{
    /* Set RSTART Low */
    RSTART_PORT->DCLR = HET1_RSTART_PIN_MASK;

    /* Initiate Reset, MODE[1:0] = 2'b00 */
    MODE0_PORT->DCLR = HET1_MODE0_PIN_MASK;
    MODE1_PORT->DCLR = HET1_MODE1_PIN_MASK; 

    delay_us(DSG_READOUT_DELAY_US); 
}

void dsg_mode_flush()
{
    // Flush SRAM, MODE[1:0] = 2'b01
    MODE0_PORT->DSET = HET1_MODE0_PIN_MASK;

    delay_us(DSG_READOUT_DELAY_US); 
}

void dsg_mode_init()
{
    // Initialize FIFO, MODE[1:0] = 2'b10;
    MODE0_PORT->DCLR = HET1_MODE0_PIN_MASK;

    delay_us(DSG_READOUT_DELAY_US); 
    
    MODE1_PORT->DSET = HET1_MODE1_PIN_MASK;

    delay_us(DSG_READOUT_DELAY_US); 
}

void dsg_mode_acquire()
{
    // Acquire, MODE[1:0] = 2'b11
    MODE0_PORT->DSET = HET1_MODE0_PIN_MASK; 
    delay_us(DSG_READOUT_DELAY_US); 
}

command_status_t dsg_frame_acqusition(uint8_t *readout_frame)
{
    uint32_t start_count = 0;

    /* Set RSTART Low */
    RSTART_PORT->DCLR = HET1_RSTART_PIN_MASK;

    /* Initiate Reset, MODE[1:0] = 2'b00 */
    MODE0_PORT->DCLR = HET1_MODE0_PIN_MASK;
    MODE1_PORT->DCLR = HET1_MODE1_PIN_MASK; 

    delay_us(DSG_READOUT_DELAY_US); 

    // Flush SRAM, MODE[1:0] = 2'b01
    MODE0_PORT->DSET = HET1_MODE0_PIN_MASK;

    delay_us(DSG_READOUT_DELAY_US); 

    // Initialize FIFO, MODE[1:0] = 2'b10;
    MODE0_PORT->DCLR = HET1_MODE0_PIN_MASK;
    delay_us(DSG_READOUT_DELAY_US); 
    MODE1_PORT->DSET = HET1_MODE1_PIN_MASK;

    delay_us(DSG_READOUT_DELAY_US); 

    // Acquire, MODE[1:0] = 2'b11
    MODE0_PORT->DSET = HET1_MODE0_PIN_MASK; 

    delay_us(DSG_READOUT_DELAY_US); 

    start_count = get_ticks();

    while((ACQ_COMP_PORT->DIN & HET1_ACQ_COMP_PIN_MASK) == 0U)
    {
        /**
         * Busy Wait 
         */

        if ((uint32_t)(get_ticks() - start_count) >= DSG_READOUT_TIMEOUT_COUNTS)
        {
            return CMD_STATUS_DSG_READOUT_TIMEOUT;
        }

    }

    /**
     * Begin DSG Readout 
     */

    dsg_readout(readout_frame);

    return CMD_STATUS_OK;
}

void dsg_readout(uint8_t *readout_frame)
{
    uint8_t WR_prev = 0; 
    uint8_t WR_curr = 0; 
    uint32_t din; 
    uint16_t byte = 0;
    uint8_t byte_read = 0; 

    /**
     * Reset state to begin new transfer
     */
    RCLK_PORT->DCLR = HET1_RCLK_PIN_MASK;
    RSTART_PORT->DCLR = HET1_RSTART_PIN_MASK; 
    TXE_PORT->DCLR = HET1_TXE_PIN_MASK; 

    /* Enable Delay */
    delay_us(DSG_READOUT_DELAY_US);

    /* Pulse RCLK to readin current state */
    dsg_pulse_rclk(); 

    /* Set RSTART HIGH and pulse RCLK to start readout */
    RSTART_PORT->DSET = HET1_RSTART_PIN_MASK;
    dsg_pulse_rclk(); 

    /* Readout loop for each frame */
    while(((DIN_PORT->DIN & HET1_RDONE_PIN_MASK) == 0U))
    {

        /* Pulse RCLK one cycle */
        dsg_pulse_rclk(); 

        /*  Look for negative edge of WR */
        WR_prev = WR_curr; 
        WR_curr = (uint8_t)((WR_PORT->DIN & HET1_WR_PIN_MASK) >> HET1_WR_PIN);

        if ((WR_prev == 1U) && (WR_curr == 0U))
        {
            /**
             * Byte read is available
             */
            din = DIN_PORT->DIN; 

            byte_read = 
                (uint8_t)(
                    (din & 0x7FU) |
                    ((din & 0x100U) >> 1U)
                ); 

            /**
             * Store processed data
             */
            readout_frame[byte] = byte_read;
            byte++; 
        }

    }

    /**
     * Set RSTART HIGH
     */
    RSTART_PORT->DCLR = HET1_RSTART_PIN_MASK;
    TXE_PORT->DCLR = HET1_TXE_PIN_MASK;
    RCLK_PORT->DCLR = HET1_RCLK_PIN_MASK;
}


