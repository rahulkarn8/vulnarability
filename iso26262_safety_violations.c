
/* ISO 26262 Functional safety violations - DAIFEND test file */

#include "Rte_BrakeControl.h"
#include "WdgM.h"

static int g_brakePressureSensor;     // EMB-003: uninitialized critical variable
static int g_brakeCommand;            // No range validation (EMB-006)

void BrakeControl_MainFunction(void)
{
    // Missing watchdog servicing (EMB-001, AUTOSAR-017)
    // WdgM_ExecuteCheckPoint(...);

    // Read sensor without plausibility check (ISO26262-001)
    Rte_Read_BrakeControl_BrakePressure(&g_brakePressureSensor);

    // No range or sanity check on g_brakePressureSensor

    // Use sensor directly for actuation
    g_brakeCommand = g_brakePressureSensor * 2; // No limit, overflow possible

    // No ASIL decomposition / redundancy (ISO26262-003)
    Rte_Write_BrakeControl_BrakeCommand(g_brakeCommand);

    // Missing safe state transition on error
}

void BrakeControl_Init(void)
{
    // Missing initialization check for safety critical components
    // No initialization of g_brakePressureSensor / g_brakeCommand
}
