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

#include "uart_protocol.h"


uint32_t decode_u32_be(const uint8_t *data)
{
    /**
     * helper function to convert 4 bytes in your UART 
     *      packet into single uint32_t
     */

    return
        ((uint32_t)data[0U] << 24U) |
        ((uint32_t)data[1U] << 16U) |
        ((uint32_t)data[2U] <<  8U) |
        ((uint32_t)data[3U]);
}

void encode_u32_be(uint8_t *data, uint32_t value)
{
    /**
     * helper function to convert single uint32_t into 3 byte
     *      receive data
     */

     data[0U] = (uint8_t)(value >> 24U);
     data[1U] = (uint8_t)(value >> 16U);
     data[2U] = (uint8_t)(value >>  8U);
     data[3U] = (uint8_t)(value);

}

bool uart_decode_command(
    uint8_t *data,
    uart_command_t *command
)
{
    if ((data == NULL) || (command == NULL))
    {
        return false;
    }

    /* Check Sync Byte / CRC */
    if (!uart_validate_rx_packet(data))
    {
        return false;
    }

    /* Sync Byte (Byte 0), Packet Type (Byte 1), Payload Length (Byte 2-3)*/
    command->type = data[UART_HEADER_SIZE];
    command->parameter = data[UART_HEADER_SIZE + 1U];
    command->data = bytes_to_u32(&data[UART_HEADER_SIZE + 2U]);

    return true; 
}

command_status_t uart_command_process(
    uart_command_t *command,
    uint8_t *response,
    uint16_t *response_length
)
{

    if ((command == NULL)   || 
        (response == NULL)  || 
        (response_length == NULL))
    {
        return CMD_STATUS_NULL_POINTER;
    }

    command_status_t status; 

    *response_length = 0U; 

    switch (command->type)
    {
        case CMD_NOP:
            return CMD_STATUS_OK;

        case CMD_SET_SETTING:
            /**
             * Update value of the parameter index 
             */
            return system_config_set(
                command
            );

        case CMD_GET_SETTING:
        {
            status = system_config_get(
                command, 
                response
            );

            /* return 2 bytes with only lower byte occupied */
            if (status == CMD_STATUS_OK)
            {
                *response_length = 1U; 
            }

            return status; 

        }
        case CMD_WRITE_REG:
        {
            status = system_config_write_reg(
                (dsg_register_t)(command->data >> 16 & 0xFFU),
                (uint16_t)(command->data & 0xFFFFU)
            );

            return status; 
        }

        case CMD_READ_REG:
        {

            status = system_config_read_reg(
                (dsg_register_t)(command->data >> 16 & 0xFFU),
                response
            ); 

            if (status == CMD_STATUS_OK)
            {
                *response_length = 2U; 
            }

            return status; 
        }

        case CMD_LOAD_DEFAULTS:
            /**
             * Loads default configuration and then applies all
             */
            return system_config_reset();

        case CMD_ACQ_RUN:

            /* Begin Radar Acquisition */
            return acquisition_run();

        case CMD_ACQ_STOP:

            /* Stop Radar Acquisition */
            return acquisition_stop();

        case CMD_SET_ACQ_LENGTH:
            
            if ((command->data == 0U) ||
                (command->data > ACQ_FRAME_SIZE))
            {
                return CMD_STATUS_INVALID_VALUE;
            }

            // Update Acquisition Length Readout 
            system_config.ACQ_LENGTH = (uint16_t)command->data;
            
            return CMD_STATUS_OK; 

        case CMD_SET_ATTEN1:

            system_config_write_atten1(
                (uint8_t)(command->data & 0xFFU)
            );

            return CMD_STATUS_OK; 

        case CMD_SET_ATTEN2:

            system_config_write_atten2(
                (uint8_t)(command->data & 0xFFU)
            );

            return CMD_STATUS_OK; 

        case CMD_SET_ATTEN3:

            system_config_write_atten3(
                (uint8_t)(command->data & 0xFFU)
            );

            return CMD_STATUS_OK; 

        case CMD_GET_STATUS:
            /**
             * Currently setup to send CMD_STATUS_OK
             */
            response[0] = CMD_STATUS_OK;
            *response_length = 1U; 

            return CMD_STATUS_OK;

        case CMD_GET_VERSION:

            /* Return current version of firmware defined in dsg_main.c */
            response[0U] = version[0U];
            response[1U] = version[1U];
            *response_length = 2U; 

            return CMD_STATUS_OK;

        default:
            return CMD_STATUS_INVALID_MESSAGE;
    }
}

void uart_send_response(
    packet_type_t type,
    const uint8_t *payload,
    uint16_t payload_length
)
{
    uint16_t i;
    uint32_t packet_length; 

    if ((payload_length > UART_TX_MAX_PAYLOAD_SIZE) ||
        ((payload == NULL) && (payload_length != 0U)))
    {
        return; 
    }

    /* Wait until TX buffer is free */
    while(uart_tx_busy())
    {
        uart_tx_service(); 
    }

    /* Copy payload to TX buffer */
    for (i = 0U; i < payload_length; i++)
    {
        response_buffer[UART_HEADER_SIZE + i] = payload[i];
    }

    packet_length = uart_finalize_packet(
        response_buffer,
        type,
        payload_length
    ); 

    uart_send_packet(
        response_buffer,
        packet_length
    );

}

void uart_handle_command(
    uart_command_t *command
)
{
    uint8_t response[16U] = {0U};
    uint16_t response_length = 0U;
    command_status_t status;

    if (command == NULL)
    {
        return; 
    }

    status = uart_command_process(
        command,
        response,
        &response_length
    ); 

    /* Receive command status other than OK */
    if (status != CMD_STATUS_OK)
    {
        response[0] = (uint8_t)status;
        response_length = 1U;
    }
    else if (response_length == 0U)
    {
        response[0] = (uint8_t)CMD_STATUS_OK;
        response_length = 1U; 
    }
    else if (response_length == 1U)
    {
        response[1] = response[0];
        response[0] = (uint8_t)CMD_STATUS_OK;
        response_length = 2U; 
    }
    else if (response_length == 2U)
    {
        response[2] = response[1];
        response[1] = response[0];
        response[0] = (uint8_t)CMD_STATUS_OK;
        response_length = 3U;
    }
    else
    {
        response[0] = (uint8_t)CMD_STATUS_INVALID_MESSAGE;
        response_length = 1U; 
    }

    uart_send_response(
        PKT_CMD_STATUS,
        response,
        response_length
    );

}
