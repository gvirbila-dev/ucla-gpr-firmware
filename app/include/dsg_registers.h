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

#ifndef _DSG_REGISTER_H_
#define _DSG_REGISTER_H_

#include "HL_sys_common.h"

/*
 * DSG USART command:
 *
 * Byte 0: Function request
 * Byte 1: Register address
 * Byte 2: Register data[15:8]
 * Byte 3: Register data[7:0]
 */

 /**
  * DSG USART response:
  * 
  * Byte 0: Register address
  * Byte 1: Register data[15:8]
  * Byte 2: Register data[7:0]
  */

#define DSG_USART_COMMAND_SIZE     4U
#define DSG_USART_RESPONSE_SIZE    3U

typedef enum
{
    DSG_FUNC_WRITE_REGISTER = 0x05U,
    DSG_FUNC_READ_REGISTER  = 0x06U

    /*
     * Add additional DSG functions here.
     */

} dsg_function_t;


/*
 * Physical 16-bit DSG register addresses.
 */
typedef enum
{
    DSG_REG0   = 0x00U,
    DSG_REG1   = 0x01U,
    DSG_REG2   = 0x02U,
    DSG_REG3   = 0x03U,
    DSG_REG4   = 0x04U,
    DSG_REG5   = 0x05U,
    DSG_REG6   = 0x06U,
    DSG_REG7   = 0x07U,
    DSG_REG8   = 0x08U,
    DSG_REG9   = 0x09U,
    DSG_REG10  = 0x0AU,
    DSG_REG11  = 0x0BU,
    DSG_REG12  = 0x0CU,
    DSG_REG13  = 0x0DU,
    DSG_REG14  = 0x0EU,

    DSG_REG60  = 0x3CU,
    DSG_REG61  = 0x3DU,
    DSG_REG62  = 0x3EU,
    DSG_REG63  = 0x3FU

} dsg_register_t;


/* ================================================================
 * Register 0
 *
 * [15:8] CTRL_CLK_BUF
 * [ 7:0] CTRL_SJ
 * ================================================================ */

#define DSG_REG0_CTRL_SJ_SHIFT              0U
#define DSG_REG0_CTRL_SJ_MASK               0x00FFU

#define DSG_REG0_CTRL_CLK_BUF_SHIFT         8U
#define DSG_REG0_CTRL_CLK_BUF_MASK          0xFF00U


/* ================================================================
 * Register 1
 *
 * [15:8] CTRL_P_TH
 * [ 7:0] CTRL_CM
 * ================================================================ */

#define DSG_REG1_CTRL_CM_SHIFT              0U
#define DSG_REG1_CTRL_CM_MASK               0x00FFU

#define DSG_REG1_CTRL_P_TH_SHIFT            8U
#define DSG_REG1_CTRL_P_TH_MASK             0xFF00U


/* ================================================================
 * Register 2
 *
 * [15:8] CTRL_NA_TH
 * [ 7:0] CTRL_NB_TH
 * ================================================================ */

#define DSG_REG2_CTRL_NB_TH_SHIFT           0U
#define DSG_REG2_CTRL_NB_TH_MASK            0x00FFU

#define DSG_REG2_CTRL_NA_TH_SHIFT           8U
#define DSG_REG2_CTRL_NA_TH_MASK            0xFF00U


/* ================================================================
 * Register 3
 *
 * [15:8] A_SEL_IN_N
 * [ 7:0] A_SEL_IN_P
 * ================================================================ */

#define DSG_REG3_A_SEL_IN_P_SHIFT           0U
#define DSG_REG3_A_SEL_IN_P_MASK            0x00FFU

#define DSG_REG3_A_SEL_IN_N_SHIFT           8U
#define DSG_REG3_A_SEL_IN_N_MASK            0xFF00U


/* ================================================================
 * Register 4
 *
 * [15:8] B_SEL_IN_N
 * [ 7:0] B_SEL_IN_P
 * ================================================================ */

#define DSG_REG4_B_SEL_IN_P_SHIFT           0U
#define DSG_REG4_B_SEL_IN_P_MASK            0x00FFU

#define DSG_REG4_B_SEL_IN_N_SHIFT           8U
#define DSG_REG4_B_SEL_IN_N_MASK            0xFF00U


/* ================================================================
 * Register 5
 *
 * Low byte  : BIN_CB
 * High byte : BIN_FB
 *
 * Exact bit widths are not encoded here because the structure only
 * identifies byte placement. Add narrower masks once confirmed.
 * ================================================================ */

#define DSG_REG5_BIN_CB_SHIFT               0U
#define DSG_REG5_BIN_CB_MASK                0x00FFU

#define DSG_REG5_BIN_FB_SHIFT               8U
#define DSG_REG5_BIN_FB_MASK                0xFF00U


/* ================================================================
 * Register 6
 *
 * Low byte  : BIN_CA
 * High byte : BIN_FA
 * ================================================================ */

#define DSG_REG6_BIN_CA_SHIFT               0U
#define DSG_REG6_BIN_CA_MASK                0x00FFU

#define DSG_REG6_BIN_FA_SHIFT               8U
#define DSG_REG6_BIN_FA_MASK                0xFF00U


/* ================================================================
 * Register 7
 *
 * Low byte  : PDAB
 * High byte : RESET_AB
 * ================================================================ */

#define DSG_REG7_PDAB_SHIFT                 0U
#define DSG_REG7_PDAB_MASK                  0x00FFU

#define DSG_REG7_RESET_AB_SHIFT             8U
#define DSG_REG7_RESET_AB_MASK              0xFF00U


/* ================================================================
 * Register 8
 *
 * Low byte  : CAL_RSTB_AB
 * High byte : CAL_EN_AB
 * ================================================================ */

#define DSG_REG8_CAL_RSTB_AB_SHIFT          0U
#define DSG_REG8_CAL_RSTB_AB_MASK           0x00FFU

#define DSG_REG8_CAL_EN_AB_SHIFT            8U
#define DSG_REG8_CAL_EN_AB_MASK             0xFF00U


/* ================================================================
 * Register 9
 *
 * Low byte  : DELAY_AB
 * High byte : PD2_AB
 * ================================================================ */

#define DSG_REG9_DELAY_AB_SHIFT             0U
#define DSG_REG9_DELAY_AB_MASK              0x00FFU

#define DSG_REG9_PD2_AB_SHIFT               8U
#define DSG_REG9_PD2_AB_MASK                0xFF00U


/* ================================================================
 * Register 10
 *
 * Low byte  : RO_ENABLE
 * High byte : RO_DIV
 * ================================================================ */

#define DSG_REG10_RO_ENABLE_SHIFT           0U
#define DSG_REG10_RO_ENABLE_MASK            0x00FFU

#define DSG_REG10_RO_DIV_SHIFT              8U
#define DSG_REG10_RO_DIV_MASK               0xFF00U


/* ================================================================
 * Register 11
 *
 * Low byte  : TX_DB
 * High byte : unused/reserved
 * ================================================================ */

#define DSG_REG11_TX_DB_SHIFT               0U
#define DSG_REG11_TX_DB_MASK                0x00FFU


/* ================================================================
 * Register 12
 *
 * Low byte  : TX_DA
 * High byte : unused/reserved
 * ================================================================ */

#define DSG_REG12_TX_DA_SHIFT               0U
#define DSG_REG12_TX_DA_MASK                0x00FFU


/* ================================================================
 * Register 13
 *
 * Low byte  : TX_LATCH
 * High byte : unused/reserved
 * ================================================================ */

#define DSG_REG13_TX_LATCH_SHIFT            0U
#define DSG_REG13_TX_LATCH_MASK             0x00FFU


/* ================================================================
 * Register 14
 *
 * Low byte  : CM_BIAS
 * High byte : unused/reserved
 * ================================================================ */

#define DSG_REG14_CM_BIAS_SHIFT             0U
#define DSG_REG14_CM_BIAS_MASK              0x00FFU


/* ================================================================
 * Register 60
 *
 * Low byte  : AVERAGES_LL
 * High byte : AVERAGES_LH
 * ================================================================ */

#define DSG_REG60_AVERAGES_LL_SHIFT         0U
#define DSG_REG60_AVERAGES_LL_MASK          0x00FFU

#define DSG_REG60_AVERAGES_LH_SHIFT         8U
#define DSG_REG60_AVERAGES_LH_MASK          0xFF00U


/* ================================================================
 * Register 61
 *
 * Low byte  : AVERAGES_HL
 * High byte : AVERAGES_HH
 * ================================================================ */

#define DSG_REG61_AVERAGES_HL_SHIFT         0U
#define DSG_REG61_AVERAGES_HL_MASK          0x00FFU

#define DSG_REG61_AVERAGES_HH_SHIFT         8U
#define DSG_REG61_AVERAGES_HH_MASK          0xFF00U


/* ================================================================
 * Register 62
 *
 * Low byte  : PULSE_START
 * High byte : PULSE_STOP
 * ================================================================ */

#define DSG_REG62_PULSE_START_SHIFT         0U
#define DSG_REG62_PULSE_START_MASK          0x00FFU

#define DSG_REG62_PULSE_STOP_SHIFT          8U
#define DSG_REG62_PULSE_STOP_MASK           0xFF00U


/* ================================================================
 * Register 63
 *
 * Low byte  : CAL_MODE
 * High byte : unused/reserved
 * ================================================================ */

#define DSG_REG63_CAL_MODE_SHIFT            0U
#define DSG_REG63_CAL_MODE_MASK             0x00FFU


#endif // _DSG_REGISTER_H_
