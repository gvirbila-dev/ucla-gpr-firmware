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

#ifndef _UART_DRIVER_H_
#define _UART_DRIVER_H_


#include "HL_sys_common.h"
#include "HL_sys_core.h"
#include "HL_sci.h"
#include "HL_rti.h"
#include "HL_reg_lin.h"
#include "HL_sys_dma.h"

#include "stdio.h"
#include "string.h"

#include "uart_protocol.h"
#include "uart_protocol_types.h"
#include "timer.h"


/*
 * HALCoGen name for the LIN1 / SCI1 peripheral.
 * On the TMS570, the LIN module can also operate as an SCI/UART.
 */
#define SCI_REG             sciREG1 // Moved sciREG1 to sciREG3 for availability on eval board

/*
 * Define SCI Baudrate
 */
#define SCI_BAUDRATE        921600U

/** 
 * Timout 
 * Maximum allowed time between received bytes before the packet is abandoned.
 */
#define RX_TIMEOUT_MS       500U
#define RX_TIMEOUT_COUNTS   (RTI_COUNTS_PER_MS * RX_TIMEOUT_MS)

/**
 * Multi Buffer Mode Defines
 */
#define LINRD0_REG          ((uint32_t)linREG1 + 0x64)
#define LINRD1_REG          ((uint32_t)linREG1 + 0x68)

// DMA Channels
#define SCI_RX_DMA_CH       DMA_CH0
#define SCI_TX_DMA_CH       DMA_CH1
// DMA flag masks
#define SCI_RX_DMA_MASK     (1U << SCI_RX_DMA_CH)
#define SCI_TX_DMA_MASK     (1U << SCI_TX_DMA_CH)

#define SCI_RD_ADDR         ((uint32_t)(&(SCI_REG->RD)) + 3U)
#define RX_BUFF_ADDR        (uint32_t)(&rx_buffer[0])
#define SCI_TD_ADDR         ((uint32_t)(&(SCI_REG->TD)) + 3U)
#define TX_BUFF_ADDR        (uint32_t)(&tx_buffer[0])
#define SCI_SET_TX_DMA      (1U << 16U)     // Section 29.7.4
#define SCI_SET_RX_DMA      (1U << 17U)     // Section 29.7.4
#define SCI_SET_RX_DMA_ALL  (1U << 18U)
#define SCI_TX_EMPTY        (1U << 11U)     // 29.7.8
#define SCI_RX_READY        (1U << 9U)
#define SCI_TX_READY        (1U << 8U)

// DMA Request
// Section 6.17.3, Table 6-41
//#define SCI3_RX_DMA_REQ     DMA_REQ30
//#define SCI3_TX_DMA_REQ     DMA_REQ31

#define SCI1_RX_DMA_REQ     DMA_REQ28
#define SCI1_TX_DMA_REQ     DMA_REQ29

#define UART_COMMAND_SIZE   6U
#define UART_RESPONSE_SIZE  6U

extern uint8_t rx_buffer[UART_RX_BUFFER_SIZE];
extern uint8_t response_buffer[UART_RESPONSE_BUFFER_SIZE]; 
extern uint8_t tx_buffer[UART_TX_BUFFER_COUNT][UART_TX_BUFFER_SIZE];

g_dmaCTRL g_dma_packet_rx, g_dma_packet_tx; 

// UART Initialization
void uart_init(void); 

void flush_uart_rec_buffer(sciBASE_t *sci);
uint32_t bytes_to_u32(uint8_t *pkt);  

/* UART receive */
void uart_receive_dma_reset(void); 
void uart_ready_to_receive(void);
void uart_rx_packet_received(void);

/* UART packet validation and decoding */
bool uart_validate_rx_packet(const uint8_t *data); 

/* UART transmit */
bool uart_tx_start(uint8_t *data, uint16_t length);
bool uart_tx_busy(void);
void uart_tx_service(void); 
uint32_t uart_finalize_packet(uint8_t *data, packet_type_t type, uint16_t packet_length); 
void uart_send_packet(uint8_t *data, uint16_t length);


#endif // _UART_DRIVER_H_
