
/* AUTOSAR Classic vulnerable example - DAIFEND test file */

#include "Rte_VehicleSpeed.h"
#include "Com.h"
#include "CanIf.h"
#include "Dcm.h"
#include "NvM.h"
#include "Crypto.h"
#include "WdgM.h"

/* Hardcoded security key (AUTOSAR-005, ISO21434-STOR-002) */
#define DIAG_UNLOCK_KEY   "1234"

/* Hardcoded CAN ID (CAN-002) */
#define CAN_DIAG_REQ_ID   0x7DF

static uint8 rxBuffer[64];
static uint8 txBuffer[64];

void VehSpd_DiagnosticHandler(void)
{
    Std_ReturnType ret;
    uint8 dlc;
    PduInfoType pdu;

    /* Missing watchdog servicing (EMB-001, AUTOSAR-017) */
    /* WdgM_ExecuteCheckPoint(...);  -- NOT CALLED */

    /* Receive diagnostic CAN frame without authentication (CAN-003, DIAG-001) */
    pdu.SduDataPtr = rxBuffer;
    pdu.SduLength  = sizeof(rxBuffer);
    ret = CanIf_Receive(CAN_DIAG_REQ_ID, &pdu);
    if (ret != E_OK)
    {
        return;
    }

    /* Unvalidated DLC (CAN-004): using pdu.SduLength directly as DLC */
    dlc = (uint8)pdu.SduLength;

    /* Potential buffer overflow: using dlc without upper bound check */
    for (uint8 i = 0; i < dlc; i++)
    {
        /* No range check on rxBuffer[i] */
        txBuffer[i] = rxBuffer[i] + 1;
    }

    /* Missing security access check on UDS service (DIAG-001, DIAG-003) */
    /* TODO: Implement SecurityAccess (0x27) before processing sensitive services */

    /* Insecure COM signal transmission without validation (AUTOSAR-003, ISO21434-COMM-001) */
    sint16 vehicleSpeed = *(sint16*)&rxBuffer[2];
    Com_SendSignal(ComConf_ComSignal_VehicleSpeed, &vehicleSpeed);
}

void VehSpd_Init(void)
{
    Std_ReturnType ret;

    /* Missing Crypto stack initialization check (AUTOSAR-004) */
    Crypto_Init(NULL_PTR);          /* No return value check */

    /* Improper NVM access: writing plain-text key (AUTOSAR-018, ISO21434-STOR-002) */
    NvM_RequestResultType result;
    uint8 keyData[4] = DIAG_UNLOCK_KEY;   /* Unencrypted diagnostic key */

    ret = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_DiagKeyBlock, keyData);
    /* Missing error handling (AUTOSAR-024) */
}

TASK(VehicleSpeedTask)
{
    /* Task without proper protection / priority review (AUTOSAR-007, AUTOSAR-027) */
    VehSpd_DiagnosticHandler();

    /* Missing watchdog checkpoint */
    TerminateTask();
}
