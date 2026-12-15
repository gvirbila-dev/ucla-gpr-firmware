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

#include "uart_driver.h"
//#include "system_config.h"


/* -------------------------------------------------------------------------- */
/* UART CONFIGURATION                                                         */
/* -------------------------------------------------------------------------- */

typedef struct 
{
    /* data */
    uint8_t *data;
    uint32_t remaining;
    uint32_t chunk_size;
    bool busy; 

} uart_tx_state_t;

static uart_tx_state_t g_uart_tx = {0};



void uart_init(void)
{
    /*
     * Initialize the SCI/LIN module as configured in HALCoGen.
     */
    sciInit(); 

    /*
     * Set UART baud rate to 921,600 baud. Baudrate defined 
     *
     * This is included here explicitly so the baud rate is visible in this
     * handoff code, even if HALCoGen also sets the same baud rate.
     */
    sciSetBaudrate(SCI_REG, SCI_BAUDRATE); 

    /**
     * DMA Setup. Required for RX 
     */
    
    // Map SCI receive hardware request line to DMA channel 0
    //dmaReqAssign(DMA_CH0, SCI3_RX_DMA_REQ); 
    // Map SCI transmit hardware request line to DMA channel 1
    //dmaReqAssign(DMA_CH1, SCI3_TX_DMA_REQ); 

    // Map SCI receive hardware request line to DMA channel 0
    dmaReqAssign(DMA_CH0, SCI1_RX_DMA_REQ); 
    // Map SCI transmit hardware request line to DMA channel 1
    dmaReqAssign(DMA_CH1, SCI1_TX_DMA_REQ); 
    
    // RX
    g_dma_packet_rx.SADD         = SCI_RD_ADDR;                 // Source Address
    g_dma_packet_rx.DADD         = RX_BUFF_ADDR;                // Destination Address
    g_dma_packet_rx.CHCTRL       = 0U;
    g_dma_packet_rx.FRCNT        = UART_RX_PACKET_SIZE;
    g_dma_packet_rx.ELCNT        = 1U;
    g_dma_packet_rx.ELSOFFSET    = 0U;
    g_dma_packet_rx.ELDOFFSET    = 0U;
    g_dma_packet_rx.FRDOFFSET    = 0U;
    g_dma_packet_rx.FRSOFFSET    = 0U; 
    g_dma_packet_rx.PORTASGN     = PORTB_READ_PORTA_WRITE;      // Section 20.1.2, PortB peripheral, PortA L2 Flash, L2 SRAM
    g_dma_packet_rx.RDSIZE       = ACCESS_8_BIT;
    g_dma_packet_rx.WRSIZE       = ACCESS_8_BIT; 
    g_dma_packet_rx.TTYPE        = FRAME_TRANSFER; 
    g_dma_packet_rx.ADDMODERD    = ADDR_FIXED;
    g_dma_packet_rx.ADDMODEWR    = ADDR_INC1;
    g_dma_packet_rx.AUTOINIT     = AUTOINIT_OFF;

    g_dma_packet_tx.SADD         = TX_BUFF_ADDR;               // Source Address
    g_dma_packet_tx.DADD         = SCI_TD_ADDR;                 // Destination Address
    g_dma_packet_tx.CHCTRL       = 0U;
    g_dma_packet_tx.FRCNT        = UART_COMMAND_SIZE;
    g_dma_packet_tx.ELCNT        = 1U;
    g_dma_packet_tx.ELSOFFSET    = 0U;
    g_dma_packet_tx.ELDOFFSET    = 0U;
    g_dma_packet_tx.FRDOFFSET    = 0U;
    g_dma_packet_tx.FRSOFFSET    = 0U; 
    g_dma_packet_tx.PORTASGN     = PORTA_READ_PORTB_WRITE;   // Section 20.1.2, PortB peripheral, PortA L2 Flash, L2 SRAM
    g_dma_packet_tx.RDSIZE       = ACCESS_8_BIT;
    g_dma_packet_tx.WRSIZE       = ACCESS_8_BIT; 
    g_dma_packet_tx.TTYPE        = FRAME_TRANSFER; 
    g_dma_packet_tx.ADDMODERD    = ADDR_INC1;
    g_dma_packet_tx.ADDMODEWR    = ADDR_FIXED;
    g_dma_packet_tx.AUTOINIT     = AUTOINIT_OFF;

    /// Enable DMA
    dmaEnable();
}


/* CRC32 */
uint32_t uart_crc32(
    const uint8_t *data,
    uint32_t length
)
{
    uint32_t crc = 0xFFFFFFFFU;
    uint32_t i;
    uint32_t bit; 

    for (i = 0U; i < length; i++)
    {
        crc ^= (uint32_t)data[i];

        for (bit = 0U; bit < 8U; bit++)
        {
            if ((crc & 1U) != 0U)
            {
                crc = (crc >> 1U) ^ 0xEDB88320U;
            }
            else
            {
                crc >>= 1U;
            }
        }
    }

    return crc ^ 0xFFFFFFFFU; 
}

/* -------------------------------------------------------------------------- */
/* FLUSH RECEIVE BUFFER.                                                      */
/* -------------------------------------------------------------------------- */
/*
 * Flushes the receive buffer on a receive timeout
 *
 * This is used for simple status messages such as:
 *
 *      GPR UART Ready
 *      GPR Set OK
 *      GPR Timeout
 */

 void flush_uart_rec_buffer(sciBASE_t *sci) {

    // Local volatile variable
    volatile uint32_t dummy_read;

    while((sci->FLR & 0x00000200U) == 0x00000200U) {
        dummy_read = sci->RD; // 
    }
 }
 

/* -------------------------------------------------------------------------- */
/* PACKET VALUE CONVERSION                                                    */
/* -------------------------------------------------------------------------- */
/*
 * Converts bytes 2 through 5 of the command packet into a 32-bit value.
 *
 * The packet format is big-endian:
 *
 *      pkt[2] = most significant byte
 *      pkt[5] = least significant byte
 *
 * Example:
 *
 *      pkt[2] = 0x00
 *      pkt[3] = 0x00
 *      pkt[4] = 0x00
 *      pkt[5] = 0xFF
 *
 *      value = 255
 */
uint32_t bytes_to_u32(uint8_t *pkt)
{
    return ((uint32_t)pkt[0U] << 24) |
           ((uint32_t)pkt[1U] << 16) |
           ((uint32_t)pkt[2U] <<  8) |
           ((uint32_t)pkt[3U] <<  0);
}

void uart_receive_dma_reset(void)
{
    uint32_t dummy;

    /* 
     * Stop SCI from generating RX DMA requests
     */
    SCI_REG->CLEARINT  = SCI_SET_RX_DMA; 

    /* 
     * Disable DMA hardware trigger
    */
    dmaREG->HWCHENAR    = SCI_RX_DMA_MASK; 

    /* 
     *Flush SCI RD Buffer for stale byte that might have been received after timeout
    */
   if ((SCI_REG->FLR & SCI_RX_READY) != 0U)
   {
        dummy = SCI_REG->RD;
        (void) dummy; 
   }
   /*
    * Clear rx buffer for debugging
   */
    memset(rx_buffer, 0, sizeof(rx_buffer)); 

    /* Clear stale DMA status flags */
    dmaREG->FTCFLAG     = SCI_RX_DMA_MASK; 
    dmaREG->BTCFLAG     = SCI_RX_DMA_MASK;
    dmaREG->HBCFLAG     = SCI_RX_DMA_MASK;
    dmaREG->LFSFLAG     = SCI_RX_DMA_MASK; 

    /* 
        Reload control packet
        *   SADD    = SCI_RD_ADDR
        *   DADD    = RXD_BUFF_ADDR
        *   ELCNT   = 1U
        *   FRCNT   = CMD_LEN
    */

   g_dma_packet_rx.SADD   = SCI_RD_ADDR;
   g_dma_packet_rx.DADD   = RX_BUFF_ADDR;
   g_dma_packet_rx.ELCNT  = 1U;
   g_dma_packet_rx.FRCNT  = UART_RX_PACKET_SIZE;

   dmaSetCtrlPacket(SCI_RX_DMA_CH, g_dma_packet_rx);

   /* Re-enable DMA */
   //dmaSetChEnable(SCI_RX_DMA_CH, DMA_HW);
   dmaREG->HWCHENAS = SCI_RX_DMA_CH; 

   /* Allow for requests again */
   SCI_REG->SETINT = SCI_SET_RX_DMA;
}

void uart_ready_to_receive(void)
{
    uint32_t dummy = 0;
    /**
     *  Disable SCI RX DMA Trigger
     */
    SCI_REG->CLEARINT = SCI_RX_INT | SCI_SET_RX_DMA | SCI_SET_RX_DMA_ALL;

    /**
     * Disable RX DMA from listening to SCI RX
     */
    dmaREG->HWCHENAR = SCI_RX_DMA_MASK;

    /**
     * Read any stale bytes in the SCI RD buffer 
     */
    while ((SCI_REG->FLR & SCI_RX_READY) != 0U)
    {
        dummy = SCI_REG->RD; 
        (void)dummy;
    }

    /**
     *  Clear SCI RX DMA BTC and FTC flags
     */
    dmaREG->BTCFLAG = SCI_RX_DMA_MASK;
    dmaREG->FTCFLAG = SCI_RX_DMA_MASK;
    dmaREG->HBCFLAG = SCI_RX_DMA_MASK;
    dmaREG->LFSFLAG = SCI_RX_DMA_MASK;

    /**
     * Reset SCI RX DMA packet control 
     */
    dmaSetCtrlPacket(SCI_RX_DMA_CH, g_dma_packet_rx);

    /**
     *  Enable SCI RX DMA to listen 
     */
    dmaREG->HWCHENAS = SCI_RX_DMA_MASK;

    /**
     * Enable SCI RX to trigger DMA
     */
    SCI_REG->SETINT = SCI_RX_INT | SCI_SET_RX_DMA | SCI_SET_RX_DMA_ALL; 

}

void uart_rx_packet_received(void)
{
    /**
     * Stop the SCI from sending more RX triggers 
     */
    SCI_REG->CLEARINT = SCI_RX_INT;

    /**
     *  Disable the RX DMA hardware channel listener 
     */
    dmaREG->HWCHENAR = SCI_RX_DMA_MASK;

}

bool uart_validate_rx_packet(const uint8_t *data)
{
    uint32_t received_crc;
    uint32_t calculated_crc;

    /* Validate synchronization byte */
    if (data[UART_RX_SYNC_OFFSET] != UART_SYNC_BYTE)
    {
        return false;
    }

    /* Extract received CRC */
    received_crc = ((uint32_t)data[UART_RX_CRC_OFFSET]       << 24U) |
                   ((uint16_t)data[UART_RX_CRC_OFFSET + 1U]  << 16U) |
                   ((uint32_t)data[UART_RX_CRC_OFFSET + 2U]  << 8U)  |
                   ((uint32_t)data[UART_RX_CRC_OFFSET + 3U]  << 0U);

    /* Calculated CRC over command and data */
    calculated_crc = uart_crc32(&data[UART_RX_TYPE_OFFSET], UART_RX_CRC_LENGTH);

    return (received_crc == calculated_crc); 
}


static void uart_tx_start_chunk(void)
{
    uint32_t count; 

    count = (g_uart_tx.remaining > UART_DMA_MAX_FRAMES)
        ? UART_DMA_MAX_FRAMES : g_uart_tx.remaining; 

    g_uart_tx.chunk_size = count; 

    /* Disable TX DMA */
    dmaREG->HWCHENAR = SCI_TX_DMA_MASK; 

    SCI_REG->CLEARINT = SCI_TX_INT | SCI_SET_TX_DMA; 

    /* Clear DMA flags */
    dmaREG->BTCFLAG = SCI_TX_DMA_MASK;
    dmaREG->FTCFLAG = SCI_TX_DMA_MASK;
    dmaREG->LFSFLAG = SCI_TX_DMA_MASK; 
    dmaREG->HBCFLAG = SCI_TX_DMA_MASK; 

    /* Configure DMA control packet */
    g_dma_packet_tx.SADD = (uint32_t)g_uart_tx.data;
    g_dma_packet_tx.DADD = SCI_TD_ADDR;
    g_dma_packet_tx.ELCNT = 1U;
    g_dma_packet_tx.FRCNT = count; 

    dmaSetCtrlPacket(SCI_TX_DMA_CH, g_dma_packet_tx); 

    /* Enable TX DMA */
    dmaREG->HWCHENAS = SCI_TX_DMA_MASK; 

    SCI_REG->SETINT = SCI_TX_INT | SCI_SET_TX_DMA; 
        
}

bool uart_tx_start(
    uint8_t *data,
    uint16_t length
)
{
    if (g_uart_tx.busy)
    {
        return false; 
    }

    if ((data == NULL) || (length == 0U))
    {
        return false; 
    }

    g_uart_tx.data = data;
    g_uart_tx.remaining = (uint32_t)length;
    g_uart_tx.busy = true; 

    uart_tx_start_chunk();

    return true; 
}

void uart_tx_service(void)
{
    if (!g_uart_tx.busy)
    {
        return; 
    }

    /* Check for DMA block transfer completion */
    if ((dmaREG->BTCFLAG & SCI_TX_DMA_MASK) == 0U)
    {
        return; 
    }

    /* Check fo SCI TX register readiness */
    if ((SCI_REG->FLR & SCI_TX_READY) == 0U)
    {
        return; 
    }

    /* Disable the TX DMA request */
    SCI_REG->CLEARINT = SCI_TX_INT | SCI_SET_TX_DMA; 

    /* Advance source pointer */
    g_uart_tx.data += g_uart_tx.chunk_size;

    /* Update remaining transfer length */
    g_uart_tx.remaining -= g_uart_tx.chunk_size;

    /* Check if data is remaining */
    if (g_uart_tx.remaining > 0U)
    {
        uart_tx_start_chunk();
    }
    else
    {
        /* Completed packet transmission */
        g_uart_tx.busy = false; 
    }
}

bool uart_tx_busy(void)
{
    return g_uart_tx.busy; 
}

void uart_send_packet(uint8_t *data, uint16_t length)
{
   /* Wait for any previous transmission to complete */
   while(uart_tx_busy())
   {
        uart_tx_service(); 
   }
   
   /* Prepare packet and initiate transmission */
   if (!uart_tx_start(data, length))
   {
        return; 
   }

   /* Wait for transmission completion */
   while (uart_tx_busy())
   {
        uart_tx_service(); 
   }

}

uint32_t uart_finalize_packet
(
    uint8_t *data, 
    packet_type_t type,
    uint16_t payload_length
)
{
    uint32_t crc;
    uint32_t packet_length; 

    /* Insert SYNC byte header */
    data[UART_SYNC_OFFSET] = UART_SYNC_BYTE;
    packet_length = UART_HEADER_SIZE + (uint32_t)payload_length; 

    /* Populate header fields */
    data[UART_TYPE_OFFSET] = (uint8_t)type;
    data[UART_LENGTH_OFFSET + 0U] = (uint8_t)(payload_length >> 8U & 0xFFU);
    data[UART_LENGTH_OFFSET + 1U] = (uint8_t)(payload_length >> 0U & 0xFFU); 

    /* Calculate CRC across payload */
    crc = uart_crc32(
        &data[UART_TYPE_OFFSET],
        packet_length - UART_TYPE_OFFSET
    ); 

    /* Append CRC excluding the SYNC byte */
    data[packet_length + 0U] = (uint8_t)(crc >> 24U & 0xFFU);
    data[packet_length + 1U] = (uint8_t)(crc >> 16U & 0xFFU); 
    data[packet_length + 2U] = (uint8_t)(crc >> 8U  & 0xFFU);
    data[packet_length + 3U] = (uint8_t)(crc >> 0U  & 0xFFU);

    /* Return complete packet length */
    return packet_length + UART_CRC_SIZE; 
}


