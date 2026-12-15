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

#ifndef _DIGITAL_ATTEN_INTERFACE_H_
#define _DIGITAL_ATTEN_INTERFACE_H_

#include "HL_sys_common.h"
#include "dsg_interface_pins.h"
#include "timer.h"

#define ATTEN_WRITE_DELAY_US    10U     // Attenuator delay value us
#define ATTEN_WRITE_DELAY_MS    10U    // Attenuator delay value ms

typedef struct 
{
    uint8_t atten1_value;
    uint8_t atten2_value;
    uint8_t atten3_value;

} digital_attenuators_t; 


void attenuator_clk_high(void);
void attenuator_clk_low(void); 
void attenuator_cycle_clk(void); 

void attenuator_write_reg(
    digital_attenuators_t rx_atten
);


#endif // _DIGITAL_ATTEN_INTERFACE_H_
