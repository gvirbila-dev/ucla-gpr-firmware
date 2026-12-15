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

#include "timer.h"

// my timer initialization
void timer_init(void) {
    // initialize RTI
    // Start RTI Counter
    rtiStartCounter(rtiREG1, rtiCOUNTER_BLOCK0); 
}

void delay_ticks(uint32_t delay_ticks) {
    
    uint32_t start = rtiREG1->CNT[0U].FRCx;

    while((uint32_t)(rtiREG1->CNT[0U].FRCx - start) < delay_ticks)
    {
        /**
         * Busy wait
         */
    }
}

// delay_ms function definition
void delay_ms(uint32_t milliseconds) {

    uint32_t delay_ticks = (uint32_t)(milliseconds * RTI_COUNTS_PER_MS);

    uint32_t start_count = rtiREG1->CNT[0U].FRCx;

    // Loop while less the millisecond argument
    while ((uint32_t)(rtiREG1->CNT[0U].FRCx - start_count) < delay_ticks)
    {
        /**
         * Busy wait
         */
    }
}

void delay_us(uint32_t  mircoseconds)
{
    /** 
     * Convert microsecond delay to RTI ticks (rounded)
     */
    uint32_t delay_ticks = (uint32_t)(
        (((uint64_t)mircoseconds * RTI_COUNTS_PER_MS) + 500ULL) / 1000ULL);

    uint32_t start_count = rtiREG1->CNT[0U].FRCx;
    
    while ((uint32_t)(rtiREG1->CNT[0U].FRCx - start_count) < delay_ticks)
    {
        /**
         * Busy wait
         */
    }
}

uint32_t get_ticks(void)
{
    return rtiREG1->CNT[0U].FRCx; 
}


