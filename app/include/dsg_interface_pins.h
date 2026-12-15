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


#ifndef _DSG_INTERFACE_PINS_H_
#define _DSG_INTERFACE_PINS_H_


#include "HL_gio.h"
#include "HL_het.h"


#define HETPORT1                    hetPORT1
#define HETPORT2                    hetPORT2 

// GPR Data Interface Pins (Eval Board Settings) 
#define DIN_PORT                    hetPORT1 

// D0 Input Pin
#define D0_PORT                     hetPORT1
#define HET1_D0_PIN                 0U
#define HET1_D0_PIN_MASK            (1U << HET1_D0_PIN)

// D1 Input Pin
#define D1_PORT                     hetPORT1
#define HET1_D1_PIN                 1U
#define HET1_D1_PIN_MASK            (1U << HET1_D1_PIN)

// D2 Input Pin
#define D2_PORT                     hetPORT1
#define HET1_D2_PIN                 2U
#define HET1_D2_PIN_MASK            (1U << HET1_D2_PIN)

// D3 Input Pin
#define D3_PORT                     hetPORT1
#define HET1_D3_PIN                 3U
#define HET1_D3_PIN_MASK            (1U << HET1_D3_PIN)

// D4 Input Pin
#define D4_PORT                     hetPORT1
#define HET1_D4_PIN                 4U
#define HET1_D4_PIN_MASK            (1U << HET1_D4_PIN)

// D4 Input Pin
#define D5_PORT                     hetPORT1
#define HET1_D5_PIN                 5U
#define HET1_D5_PIN_MASK            (1U << HET1_D5_PIN)

// D6 Input Pin
#define D6_PORT                     hetPORT1
#define HET1_D6_PIN                 7U
#define HET1_D6_PIN_MASK            (1U << HET1_D6_PIN)

// D7 Input Pin
#define D7_PORT                     hetPORT1
#define HET1_D7_PIN                 8U
#define HET1_D7_PIN_MASK            (1U << HET1_D7_PIN)

// TXE Output Pin
#define TXE_PORT                    hetPORT1
#define HET1_TXE_PIN                9U
#define HET1_TXE_PIN_MASK           (1U << HET1_TXE_PIN)

// WR Input Pin
#define WR_PORT                     hetPORT1
#define HET1_WR_PIN                 10U
#define HET1_WR_PIN_MASK            (1U << HET1_WR_PIN)

// ACQ_COMP Input Pin
#define ACQ_COMP_PORT               hetPORT1
#define HET1_ACQ_COMP_PIN           11U
#define HET1_ACQ_COMP_PIN_MASK      (1U << HET1_ACQ_COMP_PIN)

// Mode0 Output Pin
#define MODE0_PORT                  hetPORT1
#define HET1_MODE0_PIN              12U
#define HET1_MODE0_PIN_MASK         (1U << HET1_MODE0_PIN)

// Mode1 Output Pin
#define MODE1_PORT                  hetPORT1
#define HET1_MODE1_PIN              14U
#define HET1_MODE1_PIN_MASK         (1U << HET1_MODE1_PIN)

// RSTART Output Pin
#define RSTART_PORT                 hetPORT1
#define HET1_RSTART_PIN             15U
#define HET1_RSTART_PIN_MASK        (1U << HET1_RSTART_PIN)

// RDONE Input Pin
#define RDONE_PORT                  hetPORT1
#define HET1_RDONE_PIN              16U
#define HET1_RDONE_PIN_MASK         (1U << HET1_RDONE_PIN)

// RCLK Output Pin
#define RCLK_PORT                   hetPORT1
#define HET1_RCLK_PIN               20U
#define HET1_RCLK_PIN_MASK          (1U << HET1_RCLK_PIN)

// USART Pins (Eval Board Settings)
// USX Input Pin
#define USX_PORT                    hetPORT2 
#define HET2_USX_PIN                0U
#define HET2_USX_PIN_MASK           (1U << HET2_USX_PIN)

// UMX Ouput Pin
#define UMX_PORT                    hetPORT2
#define HET2_UMX_PIN                1U
#define HET2_UMX_PIN_MASK           (1U << HET2_UMX_PIN)

// UCK Output Pin
#define UCK_PORT                    hetPORT2
#define HET2_UCK_PIN                2U
#define HET2_UCK_PIN_MASK           (1U << HET2_UCK_PIN)

// FSMRES Output Pin
#define FSMRES_PORT                 hetPORT2
#define HET2_FSMRES_PIN             3U
#define HET2_FSMRES_PIN_MASK        (1U << HET2_FSMRES_PIN)

// Digital Attenuator Pins
#define ATTN_DATA1_PORT             hetPORT2
#define HET2_ATTN_DATA1_PIN         4U
#define HET2_ATTN_DATA1_PIN_MASK    (1U << HET2_ATTN_DATA1_PIN)

#define ATTN_DATA2_PORT             hetPORT2
#define HET2_ATTN_DATA2_PIN         5U
#define HET2_ATTN_DATA2_PIN_MASK    (1U << HET2_ATTN_DATA2_PIN)

#define ATTN_DATA3_PORT             hetPORT2
#define HET2_ATTN_DATA3_PIN         6U
#define HET2_ATTN_DATA3_PIN_MASK    (1U << HET2_ATTN_DATA3_PIN)

#define ATTN_CLK_PORT               hetPORT2
#define HET2_ATTN_CLK_PIN           7U
#define HET2_ATTN_CLK_PIN_MASK      (1U << HET2_ATTN_CLK_PIN)

#define ATTN_LE_PORT                hetPORT2
#define HET2_ATTN_LE_PIN            8U
#define HET2_ATTN_LE_PIN_MASK       (1U << HET2_ATTN_LE_PIN)

// Power Good Monitor Pins
#define PG_P1P2VD_PORT              hetPORT2
#define HET2_PG_P1P2VD_PIN          13U
#define HET2_PG_P1P2VD_PIN_MASK     (1U << HET2_PG_P1P2VD_PIN)
#define PG_P1P8VD_PORT              hetPORT2
#define HET2_PG_P1P8VD_PIN          14U
#define HET2_PG_P1P8VD_PIN_MASK     (1U << HET2_PG_P1P8VD_PIN)
#define PG_P1P1VD_PORT              hetPORT2
#define HET2_PG_P1P1VD_PIN          15U
#define HET2_PG_P1P1VD_PIN_MASK     (1U << HET2_PG_P1P1VD_PIN)
#define PG_P3P3VA_PORT              hetPORT2
#define HET2_PG_P3P3VA_PIN          16U
#define HET2_PG_P3P3VA_PIN_MASK     (1U << HET2_PG_P3P3VA_PIN)
#define PG_P1P8VA_PORT              hetPORT2
#define HET2_PG_P1P8VA_PIN          17U
#define HET2_PG_P1P8VA_PIN_MASK     (1U << HET2_PG_P1P8VA_PIN)
#define PG_P1P2VA_C_PORT            hetPORT2
#define HET2_PG_P1P2VA_C_PIN        18U
#define HET2_PG_P1P2VA_C_PIN_MASK   (1U << HET2_PG_P1P2VA_C_PIN)
#define PG_P1P2VA_A_PORT            hetPORT2
#define HET2_PG_P1P2VA_A_PIN        21U
#define HET2_PG_P1P2VA_A_PIN_MASK   (1U << HET2_PG_P1P2VA_A_PIN)

// TMS570 GPIO Pins
// Output Pins
#define GPIOB_PORT          gioPORTB
#define GPIOB_PIN0          0U
#define GPIOB_PIN0_MASK     (1U << GPIOB_PIN0)

#define GPIOB_PORT          gioPORTB
#define GPIOB_PIN1          1U
#define GPIOB_PIN1_MASK     (1U << GPIOB_PIN1)

#define GPIOB_PORT          gioPORTB
#define GPIOB_PIN2          2U
#define GPIOB_PIN2_MASK     (1U << GPIOB_PIN2)

#define GPIOB_PORT          gioPORTB
#define GPIOB_PIN3          3U
#define GPIOB_PIN3_MASK     (1U << GPIOB_PIN3)

#define GPIOB_PORT          gioPORTB
#define GPIOB_PIN4          4U
#define GPIOB_PIN4_MASK     (1U << GPIOB_PIN4)


/**
 * Group Macro
 */

#define HETPORT1_INPUTS      ( \
    HET1_D0_PIN_MASK | \
    HET1_D1_PIN_MASK | \
    HET1_D2_PIN_MASK | \
    HET1_D3_PIN_MASK | \
    HET1_D4_PIN_MASK | \
    HET1_D5_PIN_MASK | \
    HET1_D6_PIN_MASK | \
    HET1_D7_PIN_MASK | \
    HET1_WR_PIN_MASK | \
    HET1_ACQ_COMP_PIN_MASK | \
    HET1_RDONE_PIN_MASK )

#define HETPORT1_OUTPUTS    ( \
    HET1_TXE_PIN_MASK | \
    HET1_MODE0_PIN_MASK | \
    HET1_MODE1_PIN_MASK | \
    HET1_RSTART_PIN_MASK | \
    HET1_RCLK_PIN_MASK )

#define HETPORT2_INPUTS     ( \
    HET2_USX_PIN_MASK | \
    HET2_PG_P1P2VD_PIN_MASK | \
    HET2_PG_P1P8VD_PIN_MASK | \
    HET2_PG_P1P1VD_PIN_MASK |\
    HET2_PG_P3P3VA_PIN_MASK | \
    HET2_PG_P1P8VA_PIN_MASK | \
    HET2_PG_P1P2VA_C_PIN_MASK | \
    HET2_PG_P1P2VA_A_PIN_MASK)

#define HETPORT2_OUTPUTS    ( \
    HET2_UMX_PIN_MASK | \
    HET2_UCK_PIN_MASK | \
    HET2_FSMRES_PIN_MASK | \
    HET2_ATTN_DATA1_PIN_MASK | \
    HET2_ATTN_DATA2_PIN_MASK | \
    HET2_ATTN_DATA3_PIN_MASK | \
    HET2_ATTN_CLK_PIN_MASK | \
    HET2_ATTN_LE_PIN_MASK )


#define GPIOB_OUTPUTS       ( \
    GPIOB_PIN0_MASK | \
    GPIOB_PIN1_MASK | \
    GPIOB_PIN2_MASK | \
    GPIOB_PIN3_MASK | \
    GPIOB_PIN4_MASK )


void dsg_interface_init(void);

#endif // _DSG_INTERFACE_PINS_H_
