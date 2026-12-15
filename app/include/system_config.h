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

#ifndef _SYSTEM_CONFIG_H_
#define _SYSTEM_CONFIG_H_

#include <stdint.h>

#include "HL_sys_common.h"

#include "uart_protocol.h"
//#include "uart_driver.h"
#include "dsg_driver.h"
#include "dsg_registers.h"
#include "command_status_types.h"
#include "acquisition_types.h"
#include "system_config_types.h"


// extern const system_config_t default_system_config; 
// extern system_config_t system_config; 


void system_config_init(void);

command_status_t system_config_apply_all(void);

command_status_t system_config_reset(void); 

command_status_t system_config_write_reg(
    dsg_register_t reg,
    uint16_t reg_value
);

command_status_t system_config_read_reg(
    dsg_register_t reg,
    uint8_t *response
);

command_status_t system_config_write_tx(
    dsg_register_t reg,
    uint8_t value
);

command_status_t system_config_set(
    uart_command_t *command
);

command_status_t system_config_get(
    uart_command_t *command,
    uint8_t *response
);

command_status_t system_config_update_acq_mode(void);

uint32_t system_config_get_averages(void); 

void system_config_update_averages(void);

void system_config_write_attenuators(
    digital_attenuators_t rx_atten
); 

void system_config_write_atten1(
    uint8_t atten_value
);

void system_config_write_atten2(
    uint8_t atten_value
);

void system_config_write_atten3(
    uint8_t atten_value
);

#endif // _SYSTEM_CONFIG_H_
