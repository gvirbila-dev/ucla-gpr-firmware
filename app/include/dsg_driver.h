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

#ifndef _DSG_USART_INTERFACE_H_
#define _DSG_USART_INTERFACE_H_

#include "HL_sys_common.h"
#include "HL_het.h"
#include "HL_gio.h"

#include "uart_protocol_types.h"
#include "command_status_types.h"
#include "dsg_interface_pins.h"
#include "dsg_registers.h"
#include "timer.h"



//#include "uart_protocol.h"
//#include "acquisition.h"
//#include "timer.h"

#define DSG_COMMAND_FRAME_SIZE      4U      // Size of USART Command in bytes
#define DSG_RESPONSE_FRAME_SIZE     3U
#define DSG_READOUT_FRAME_SIZE      16384U  // Readout frame size in bytes (16 Channels) * (256 Address) * (4 bytes per word)

#define DSG_USART_DELAY_MS          2U      // Delay in milliseconds
#define DSG_USART_DELAY_US          10U     // Delay in microseconds
#define DSG_READOUT_DELAY_MS        1U
#define DSG_READOUT_DELAY_US        5U    // Delay in microseconds

#define ENABLE_DSG_READOUT_DELAY    0U

#define RTI_COUNTS_PER_US           (10.530714286F)
#define DSG_ACQ_TIME_US             (1.024F)
#define DSG_ACQ_COUNTS_PER_AVG      (11U)
#define DSG_ACQ_TIMEOUT_PERIODS     (2U)

#define DSG_USART_TIMEOUT_MS        (500U)
#define DSG_READOUT_TIMEOUT_MS      (3000U)
#define DSG_USART_TIMEOUT_COUNTS    (RTI_COUNTS_PER_MS * DSG_USART_TIMEOUT_MS)
#define DSG_READOUT_TIMEOUT_COUNTS  (RTI_COUNTS_PER_MS * DSG_READOUT_TIMEOUT_MS)

extern uint8_t usart_command[DSG_COMMAND_FRAME_SIZE];
extern uint8_t usart_response[DSG_RESPONSE_FRAME_SIZE];
extern uint8_t readout_frame[DSG_READOUT_FRAME_SIZE];

void dsg_pulse_rclk(void);
void dsg_usart_reset(void);
void dsg_clk_cycle(void);
void dsg_clk_high(void);
void dsg_clk_low(void);

void dsg_build_usart_command(
    uint8_t function_request, 
    uint8_t register_address, 
    uint16_t register_data, 
    uint8_t *command_frame
);

command_status_t dsg_usart_write_command(
    uint8_t *command_frame, 
    uint8_t *response
); 

command_status_t dsg_read_register(
    uint8_t register_addresss,
    uint8_t *response
);

command_status_t dsg_write_register(
    uint8_t register_address,
    uint16_t register_data
);

command_status_t dsg_frame_acqusition(
    uint8_t *readout_frame
); 

void dsg_readout(
    uint8_t *frame_readout
);

#endif // _DSG_USART_INTERFACE_H_
