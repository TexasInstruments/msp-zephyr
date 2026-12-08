/*
 * Copyright (c) 2025 Texas Instruments
 * Copyright (c) 2025 Linumiz GmbH
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _MSPM0_SOC_H
#define _MSPM0_SOC_H

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/m0p/dl_core.h>

void msp_delay_peripheral_startup(void);

/**
 * @brief Disable the prefetcher before entering a low power mode (CPU_ERR_03)
 *
 * With a prefetch pending while entering a low power mode, the prefetcher can
 * fetch bad data (all 0's) that is not overwritten on wake-up if the ISR runs
 * from SRAM or the wake-up is a HW event. Disable the prefetcher and read from
 * SHUTDOWN memory so the disable takes effect (see also CPU_ERR_02), then call
 * mspm0_prefetch_resume() after the WFI/WFE.
 *
 * Must be called with interrupts locked, immediately before WFI/WFE.
 *
 * @return CPUSS->CTL value from before the call, to be passed to
 *         mspm0_prefetch_resume(). The prefetcher is only re-enabled if it was
 *         enabled here, so code that deliberately runs with it disabled
 *         (CPU_ERR_02 flash paths) is not affected.
 */
static inline uint32_t mspm0_prefetch_suspend(void)
{
	uint32_t ctl = CPUSS->CTL;

	if ((ctl & CPUSS_CTL_PREFETCH_MASK) != 0U) {
		/* Clears only the prefetch bit, then reads SHUTDNSTORE0 + DSB */
		DL_CORE_configInstruction(ctl & CPUSS_CTL_ICACHE_MASK,
					  DL_CORE_PREFETCH_DISABLED,
					  ctl & CPUSS_CTL_LITEN_MASK);
	}

	return ctl;
}

/**
 * @brief Re-enable the prefetcher after wake-up (CPU_ERR_03)
 *
 * @param ctl Value returned by mspm0_prefetch_suspend()
 */
static inline void mspm0_prefetch_resume(uint32_t ctl)
{
	if ((ctl & CPUSS_CTL_PREFETCH_MASK) != 0U) {
		CPUSS->CTL |= CPUSS_CTL_PREFETCH_MASK;
	}
}

#endif /* _MSPM0_SOC_H */
