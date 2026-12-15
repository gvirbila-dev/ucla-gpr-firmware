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

#include "HL_sys_common.h"


#include "dsg_interface_pins.h"
#include "digital_attenuator_driver.h"


void attenuator_write_reg(
    digital_attenuators_t rx_atten
)
{

    int8_t bit; 

    /**
     * Write CLK low
     */
    attenuator_clk_low();
    delay_ms(ATTEN_WRITE_DELAY_MS);

    /**
     * Set LE Low to begin transation
     */
    HETPORT2->DCLR = HET2_ATTN_LE_PIN_MASK; 

    for (bit = 4; bit >= 0; bit--)
    {
        /**
         * Attenuator 1
         */
        if ((rx_atten.atten1_value & (1U << bit)) != 0U)
        {
            HETPORT2->DSET = HET2_ATTN_DATA1_PIN_MASK; 
        }
        else
        {
            HETPORT2->DCLR = HET2_ATTN_DATA1_PIN_MASK; 
        }

        /**
         * Attenuator 2
         */
        if ((rx_atten.atten2_value & (1U << bit)) != 0U)
        {
            HETPORT2->DSET = HET2_ATTN_DATA2_PIN_MASK; 
        }
        else
        {
            HETPORT2->DCLR = HET2_ATTN_DATA2_PIN_MASK; 
        }

        /**
         * Attenuator 3
         */
        if ((rx_atten.atten3_value & (1U << bit)) != 0U)
        {
            HETPORT2->DSET = HET2_ATTN_DATA3_PIN_MASK; 
        }
        else
        {
            HETPORT2->DCLR = HET2_ATTN_DATA3_PIN_MASK; 
        }

        /**
         * Cycle Clock
         */
        attenuator_clk_high();
        delay_ms(ATTEN_WRITE_DELAY_MS);
        attenuator_clk_low();
        delay_ms(ATTEN_WRITE_DELAY_MS);
        

    }

    /**
     * Write Stop Bit Low
     */
    HETPORT2->DCLR = HET2_ATTN_DATA1_PIN_MASK;
    HETPORT2->DCLR = HET2_ATTN_DATA2_PIN_MASK;
    HETPORT2->DCLR = HET2_ATTN_DATA3_PIN_MASK;
    /**
     * Cycle Clock
     */
    attenuator_clk_high();
    delay_ms(ATTEN_WRITE_DELAY_MS);
    attenuator_clk_low();
    delay_ms(ATTEN_WRITE_DELAY_MS);

    /**
     * Latch Data
     */
    HETPORT2->DSET = HET2_ATTN_LE_PIN_MASK; 

}

void attenuator_clk_high(void)
{
    HETPORT2->DSET = HET2_ATTN_CLK_PIN_MASK;
}

void attenuator_clk_low(void)
{
    HETPORT2->DCLR = HET2_ATTN_CLK_PIN_MASK; 
}

void attenuator_cycle_clk(void)
{
    /**
     * Cycle Digital Attenuator Clock 
     */

     HETPORT2->DSET = HET2_ATTN_CLK_PIN_MASK; 
     delay_us(ATTEN_WRITE_DELAY_US); 
     HETPORT2->DCLR = HET2_ATTN_CLK_PIN_MASK; 
     delay_us(ATTEN_WRITE_DELAY_US); 
}
