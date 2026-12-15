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

#ifndef _UART_PROTOCOL_TYPES_H_
#define _UART_PROTOCOL_TYPES_H_

#include "HL_sys_common.h"

#define UART_SYNC_BYTE                  (0xA5U)
#define UART_SYNC_SIZE                  (1U)
#define UART_HEADER_SIZE                (4U) // 1-byte packet type, 2 bytes payload length
#define UART_FRAME_COUNT_SIZE           (2U) // 2-byte frame count 
#define UART_CRC_SIZE                   (4U)

#define UART_SYNC_OFFSET                (0U)
#define UART_TYPE_OFFSET                (1U)
#define UART_LENGTH_OFFSET              (2U)
#define UART_PAYLOAD_OFFSET             (4U)

#define UART_RX_PAYLOAD_SIZE            (6U)
#define UART_RX_PACKET_SIZE             (UART_HEADER_SIZE + \
                                        UART_RX_PAYLOAD_SIZE + \
                                        UART_CRC_SIZE)
#define UART_RX_CRC_LENGTH              (UART_RX_PACKET_SIZE - \
                                        UART_CRC_SIZE - \
                                        UART_SYNC_SIZE)

#define UART_RX_SYNC_OFFSET             (0U)
#define UART_RX_TYPE_OFFSET             (1U)
#define UART_RX_LENGTH_OFFSET           (2U)
#define UART_RX_PAYLOAD_OFFSET          (4U)
#define UART_RX_CRC_OFFSET              (10U)


#define UART_TX_MAX_PAYLOAD_SIZE        (16384U)
#define UART_TX_MAX_PACKET_SIZE         (UART_HEADER_SIZE + \
                                        UART_TX_MAX_PAYLOAD_SIZE + \
                                        UART_CRC_SIZE)

#define UART_RESPONSE_BUFFER_SIZE       (32U)
#define UART_RX_BUFFER_SIZE             (32U)
#define UART_TX_BUFFER_COUNT            (2U)
#define UART_TX_BUFFER_SIZE             (16416U)
    
#define UART_DMA_MAX_FRAMES             (8191U)

#define CMD_VALUE_FUNCTION_SHIFT        (24U)
#define CMD_VALUE_REGISTER_SHIFT        (16U)
#define CMD_VALUE_REGISTER_VALUE_SHIFT  (0U)

#define CMD_VALUE_BYTE_MASK             (0xFFU)
#define CMD_VALUE_WORD_MASK             (0xFFFFU)

typedef enum
{
    CMD_NOP                     = 0x00U,

    /* Configuration */
    CMD_SET_SETTING             = 0x01U,    // 1U
    CMD_GET_SETTING             = 0x02U,
    CMD_WRITE_REG               = 0x03U,
    CMD_READ_REG                = 0x04U, 
    CMD_LOAD_DEFAULTS           = 0x05U,

    /* Acquisition */
    CMD_ACQ_RUN                 = 0x10U,    // 16U
    CMD_ACQ_STOP                = 0x11U,
    CMD_SET_ACQ_LENGTH          = 0x12U, 

    /* Attenuators */
    CMD_SET_ATTEN1              = 0x20,     // 32U
    CMD_SET_ATTEN2              = 0x21,
    CMD_SET_ATTEN3              = 0x22,

    /* Information */
    CMD_GET_STATUS              = 0x30U,    
    CMD_GET_VERSION             = 0x31U

} message_type_t;


typedef enum
{
    PKT_CMD         = 0x00,
    PKT_CMD_STATUS  = 0x01,
    PKT_DATA_FRAME  = 0x02

} packet_type_t; 

/**
* 31          24 23          16 15                    0
* +--------------+--------------+----------------------+
* |   Function   |  Register    |     Register Data    |
* +--------------+--------------+----------------------+
 */

typedef struct
{
    uint8_t     type;
    uint8_t     parameter;
    uint32_t    data;

} uart_command_t;



#endif //_UART_PROTOCOL_TYPES_H_
