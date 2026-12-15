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

#ifndef _UART_PROTOCOL_H_
#define _UART_PROTOCOL_H_

#include "HL_sys_common.h"

#include "system_config.h"
#include "acquisition.h"
#include "uart_protocol_types.h"
#include "command_status_types.h"
#include "acquisition_types.h"
#include "uart_driver.h"


extern uint8_t tx_buffer[UART_TX_BUFFER_COUNT][UART_TX_BUFFER_SIZE];
extern const uint8_t version[2U];

void encode_u32_be(
    uint8_t *data, 
    uint32_t value
);       

uint32_t decode_u32_be(
    const uint8_t *data
);             

/* Validate and decode received command */
bool uart_decode_command(
    uint8_t *data,
    uart_command_t *command
);

command_status_t uart_command_process(
    uart_command_t *command,
    uint8_t *response,
    uint16_t *response_length
);

void uart_send_response(
    packet_type_t type,
    const uint8_t *payload,
    uint16_t payload_length
);

void uart_handle_command(
    uart_command_t *command
); 


#endif // _UART_PROTOCOL_H_

