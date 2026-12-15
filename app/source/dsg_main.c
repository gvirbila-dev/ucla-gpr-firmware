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


// Generated Includes
#include "HL_sys_common.h"
#include "HL_system.h"
#include "HL_rti.h"
#include "HL_het.h"
#include "HL_gio.h"
#include "HL_sys_dma.h"

// Standard Includes
#include "stdio.h"

// Application Includes
#include "dsg_interface_pins.h"
#include "uart_driver.h"
#include "uart_protocol.h"
#include "dsg_driver.h"
#include "acquisition.h"
#include "system_config.h"
#include "timer.h"

#include "gpr_frame_bytes.h"    // 

// RX Receive Buffer
#pragma DATA_ALIGN(rx_buffer, 32)
#pragma DATA_SECTION(rx_buffer, ".non_cache_ram")
uint8_t rx_buffer[UART_RX_BUFFER_SIZE];

// Response Buffer
#pragma DATA_ALIGN(response_buffer, 32)
#pragma DATA_SECTION(response_buffer, ".non_cache_ram")
uint8_t response_buffer[UART_RX_BUFFER_SIZE]; 

// TX transmit buffer
#pragma DATA_ALIGN(tx_buffer, 32)
#pragma DATA_SECTION(tx_buffer, ".non_cache_ram")
uint8_t tx_buffer[UART_TX_BUFFER_COUNT][UART_TX_BUFFER_SIZE];

#pragma DATA_ALIGN(usart_response, 32)
#pragma DATA_SECTION(usart_response, ".non_cache_ram")
uint8_t usart_response[DSG_RESPONSE_FRAME_SIZE]; 

uint8_t usart_command[DSG_COMMAND_FRAME_SIZE] = {0};

static uint8_t tx_buffer_index = 0U;

/**
 * Version 
 */
const uint8_t version[2U] = 
{
    0x01,   /* Major */
    0x00    /* Minor */
};


/* ------------------------------------------------------------------------------------------------------------------ */
/*                                                                                                                    */
/*                                                                                                                    */
/*                                         MAIN PROGRAM                                                               */
/*                                                                                                                    */
/*                                                                                                                    */
/* ------------------------------------------------------------------------------------------------------------------ */
/*
 * Startup sequence:
 *
 *      1. Initialize MCU clocks and system hardware.
 *      2. Initialize SCI/LIN1 UART.
 *      3. Initialize RTI timer.
 *      4. Force UART baud rate to 921,600.
 *      5. Start RTI counter block 0.
 *      6. Load DSG default register values.
 *      7. Enter infinite command-processing loop.
 */


void main(void)
    {
    uart_command_t command; 
    command_status_t status;

    uint32_t start_count        = 0;

    uint32_t packet_length; 
    bool frame_valid            = false; 
    bool frame_timeout          = false; 
    uint16_t frame_count        = 0U; 

    /* Initialize system module */
    systemInit();
    gioInit(); 
    rtiInit();


    /*  
    Initialize DSG interface pins
    Defined in dsg_interface_pins.h
    */
    dsg_interface_init(); 

    /* Initialize UART interface */
    uart_init(); 

    /* Initialize timer */
    timer_init();

    /* Enable UART to begin receiving commands */
    uart_ready_to_receive();

    /* Load defualt DSG configuration defined in system_config.c */
    system_config_init();

    /* Apply default config setttings to DSG */
    status = system_config_apply_all();

    uint8_t status_payload = (uint8_t)status;

    uart_send_response(
        PKT_CMD_STATUS,
        &status_payload,
        1U
    );


    /*
     * Main command loop.
     *
     * This loop continuously waits for 6-byte UART command packets.
     * If a full packet is received, it is decoded and acted on.
     * If the packet times out, the partial packet is discarded and
     * CMD_STATUS_TIMEOUT message is sent. 
     * 
     */


    while (1) {

        /* Service ongoing UART transmission */
        uart_tx_service(); 

        /**
         *
         * Wait for command to arrive. 
         *      Check for DMA Block Transfer Complete (BTC) flag has been raised & 
         *          a timeout has not occured since arrival of first byte
         */
        if ((dmaREG->FTCFLAG & SCI_RX_DMA_MASK) != 0U)
        {
            /* First byte received */
            start_count = get_ticks();

            /* Wait for complete command or timeout */
            while((dmaREG->BTCFLAG & SCI_RX_DMA_MASK) == 0U) 
            {
                /* Advance and UART transmissions */
                uart_tx_service(); 

                if ((uint32_t)(get_ticks() - start_count) >= RX_TIMEOUT_COUNTS)
                {
                    
                    uint8_t status_payload = (uint8_t)CMD_STATUS_UART_TIMEOUT;

                    uart_send_response(
                        PKT_CMD_STATUS,
                        &status_payload,
                        1U
                    );

                    /* Timeout: failed to receive complete command within timeout limit */
                    break;
                }

            }

            /* Received complete command */
            if ((dmaREG->BTCFLAG & SCI_RX_DMA_MASK) != 0U)
            {

                /* Check for valid CRC */
                if (uart_decode_command(rx_buffer, &command))
                {
                    uart_handle_command(&command); 
                }
                else 
                {
                    /* Bad CRC */
                    uint8_t status_payload = (uint8_t)CMD_STATUS_CRC_ERROR;

                    /* UART Response */
                    uart_send_response(
                        PKT_CMD_STATUS,
                        &status_payload,
                        1U
                    );

                }
            };

            uart_ready_to_receive(); 
          
        }

        if (acquisition_is_running())
        {

            // Start of New Frame Acquisition - Set GPIB Debug Pin High
            GPIOB_PORT->DSET = GPIOB_PIN1_MASK;

            /***** Acquire ****/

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
            
            /* Increment Frame Count after commanding DSG for acquisition */
            frame_count += 1;


            // If frame is valid
            if (frame_valid && !frame_timeout)
            {
                // Write PIN1 high
                GPIOB_PORT->DSET = GPIOB_PIN0_MASK;

                /* Wait for previous DMA transmission to complete */
                while (uart_tx_busy())
                {
                    uart_tx_service();
                }

                /* Add frame count to UART packet */
                tx_buffer[tx_buffer_index][UART_HEADER_SIZE + 0U] = \
                    (uint8_t)(frame_count >> 8U & 0xFF); 
                tx_buffer[tx_buffer_index][UART_HEADER_SIZE + 1U] = \
                    (uint8_t)(frame_count >> 0U & 0xFF); 


                /* Add header and append CRC32 computed over payload */
                packet_length = uart_finalize_packet(
                    tx_buffer[tx_buffer_index],
                    PKT_DATA_FRAME,
                    (uint16_t)(UART_FRAME_COUNT_SIZE + system_config.ACQ_LENGTH)
                ); 

                /* Start non-blocking UART transaction */
                if (uart_tx_start(
                        tx_buffer[tx_buffer_index],
                        packet_length))
                {
                    /* Switch to available acquisition buffer */
                    tx_buffer_index ^= 1U; 
                }
                else
                {
                    continue; 
                }

                GPIOB_PORT->DCLR = GPIOB_PIN0_MASK; 

            }
            else
            {
                delay_ms(1U);
            }
 
            start_count = get_ticks();

            while((ACQ_COMP_PORT->DIN & HET1_ACQ_COMP_PIN_MASK) == 0U)
            {

                uart_tx_service(); 

                /* Busy Wait */
                if ((uint32_t)(get_ticks() - start_count) >= system_config.acq_timeout_counts)
                {

                    uint8_t status_payload = (uint8_t)CMD_STATUS_DSG_READOUT_TIMEOUT;

                    uart_send_response(
                        PKT_CMD_STATUS,
                        &status_payload,
                        1U
                    ); 

                    frame_timeout = true; 

                    break; 
                }

            }

            if (!frame_timeout)
            {

                /* Debug: Write GPIOB pin HIGH to for oscilloscope */
                // GPIOB_PORT->DSET = GPIOB_PIN2_MASK;

                /* Readout acqustion data */
                dsg_readout(&tx_buffer[tx_buffer_index][UART_HEADER_SIZE + \
                    UART_FRAME_COUNT_SIZE]);


                /* Debug: Write GPIOB pin LOW to for oscilloscope */
                // GPIOB_PORT->DCLR = GPIOB_PIN2_MASK; 

                frame_valid = true; 
            }
            else
            {
                frame_valid = false; 
                frame_timeout = false; 
            }

        }
        else
        {
            /* When performing radar acquisition, reset frame_valid and frame_count */
            frame_valid = false;
            frame_count = 0; 
        }

        /* Debug: End of Frame Acquisition - Set GPIOB debug pin LOW */
        // GPIOB_PORT->DCLR = GPIOB_PIN1_MASK; 

        
    }
}
