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

#ifndef _SYSTEM_CONFIG_TYPES_H_
#define _SYSTEM_CONFIG_TYPES_H_

#include "HL_sys_common.h"
#include "acquisition_types.h"
#include "digital_attenuator_driver.h"


typedef enum
{
    SETTING_CTRL_SJ          = 0x00U,
    SETTING_CTRL_CLK_BUF     = 0x01U,
    SETTING_CTRL_CM          = 0x02U,
    SETTING_CTRL_P_TH        = 0x03U,
    SETTING_CTRL_NB_TH       = 0x04U,
    SETTING_CTRL_NA_TH       = 0x05U,

    SETTING_A_SEL_IN_P       = 0x06U,
    SETTING_A_SEL_IN_N       = 0x07U,
    SETTING_B_SEL_IN_P       = 0x08U,
    SETTING_B_SEL_IN_N       = 0x09U,

    SETTING_BIN_CB           = 0x0AU, // 10U
    SETTING_BIN_FB           = 0x0BU, // 11U
    SETTING_BIN_CA           = 0x0CU, // 12U
    SETTING_BIN_FA           = 0x0DU, // 13U

    SETTING_PDAB             = 0x0EU, // 14U
    SETTING_RESET_AB         = 0x0FU, // 15U
    SETTING_CAL_RSTB_AB      = 0x10U, // 16U
    SETTING_CAL_EN_AB        = 0x11U, // 17U
    SETTING_DELAY_AB         = 0x12U, // 18U
    SETTING_PD2_AB           = 0x13U, // 19U
    SETTING_CM_BIAS          = 0x14U, // 20U

    SETTING_RO_ENABLE        = 0x15U, // 21U
    SETTING_RO_DIV           = 0x16U, // 22U

    SETTING_TX_DB            = 0x17U, // 23U
    SETTING_TX_DA            = 0x18U, // 24U
    SETTING_TX_LATCH         = 0x19U, // 25U

    SETTING_RX_ATT1          = 0x1AU, // 26U
    SETTING_RX_ATT2          = 0x1BU, // 27U
    SETTING_RX_ATT3          = 0x1CU, // 28U

    SETTING_AVERAGES_LL      = 0x1DU, // 29U
    SETTING_AVERAGES_LH      = 0x1EU, // 30U
    SETTING_AVERAGES_HL      = 0x1FU, // 31U
    SETTING_AVERAGES_HH      = 0x20U, // 32U

    SETTING_PULSE_START      = 0x21U, // 33U
    SETTING_PULSE_STOP       = 0x22U, // 34U
    SETTING_CAL_MODE         = 0x23U, // 35U

    SETTING_ATTEN1           = 0x24U, // 36U
    SETTING_ATTEN2           = 0x25U, // 37U
    SETTING_ATTEN3           = 0x26U, // 38U

    /**
     * TODO:
     */
    SETTING_REG_ACCESS       = 0xF0U 

} setting_id_t;

typedef struct {
    /* ADC configuration registers */
    uint8_t CTRL_SJ;            // ADDR 0L
    uint8_t CTRL_CLK_BUF;       // ADDR 0H
    uint8_t CTRL_CM;            // ADDR 1L
    uint8_t CTRL_P_TH;          // ADDR 1H  
    uint8_t CTRL_NB_TH;         // ADDR 2L
    uint8_t CTRL_NA_TH;         // ADDR 2H

    uint8_t A_SEL_IN_P;         // ADDR 3L
    uint8_t A_SEL_IN_N;         // ADDR 3H
    uint8_t B_SEL_IN_P;         // ADDR 4L
    uint8_t B_SEL_IN_N;         // ADDR 4H

    uint8_t BIN_CB;             // ADDR 5L
    uint8_t BIN_FB;             // ADDR 5H
    uint8_t BIN_CA;             // ADDR 6L
    uint8_t BIN_FA;             // ADDR 6H
    uint8_t PDAB;               // ADDR 7L
    uint8_t RESET_AB;           // ADDR 7H
    uint8_t CAL_RSTB_AB;        // ADDR 8L
    uint8_t CAL_EN_AB;          // ADDR 8H

    uint8_t DELAY_AB;           // ADDR 9L
    uint8_t PD2_AB;             // ADDR 9H
    uint8_t CM_BIAS;            // ADDR 14L
    /* Readout clock registers */
    uint8_t RO_ENABLE;          // ADDR 10L
    uint8_t RO_DIV;             // ADDR 10H
    /* Transmit registers */
    uint8_t TX_DB;              // ADDR 11L
    uint8_t TX_DA;              // ADDR 12L
    uint8_t TX_LATCH;           // ADDR 13L

    /* DSG processor registers */
    uint8_t AVERAGES_LL;         // ADDR 60L 
    uint8_t AVERAGES_LH;         // ADDR 60H
    uint8_t AVERAGES_HL;         // ADDR 61L
    uint8_t AVERAGES_HH;         // ADDR 61H
    uint8_t PULSE_START;         // ADDR 62L
    uint8_t PULSE_STOP;          // ADDR 62H
    uint8_t CAL_MODE;            // ADDR 63L

    /* Derived */
    uint32_t averages; 
    uint32_t acq_timeout_counts; 

    /* Receiver registers */

    digital_attenuators_t rx_atten;

    /* DSG Operation */
    //uint32_t PULSESTART;
    //uint32_t PULSESTOP;

    /*Acquisition Settings */
    uint16_t ACQ_LENGTH; 
    uint8_t  ACQ_STATUS; 

} system_config_t;

#endif // _SYSTEM_CONFIG_TYPES_H_
