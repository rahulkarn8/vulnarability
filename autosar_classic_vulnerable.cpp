
// AUTOSAR Classic C++-style test file - DAIFEND

#include "Rte_EngineControl.h"
#include "Com.h"
#include "CanIf.h"
#include "Dcm.h"
#include "NvM.h"
#include "Crypto.h"

// Hardcoded PIN (AUTOSAR-005, AUTOSAR-026)
static const char* g_diagPin = "0000";

void EngineControl_DiagSession(void)
{
    uint8 rxBuf[64];
    PduInfoType pdu;
    pdu.SduDataPtr = rxBuf;
    pdu.SduLength  = sizeof(rxBuf);

    // Receive diagnostic message without SecOC (AUTOSAR-009, ISO21434-COMM-001)
    (void)CanIf_Receive(0x700, &pdu);

    // No check on return code (AUTOSAR-024)
    // No validation of session control request (DIAG-003)

    uint8 sessionType = rxBuf[0]; // Unvalidated

    // Insecure state transition (AUTOSAR-016, ISO26262-002)
    if (sessionType == 0x02) {
        // Jump directly to programming session without security access
        (void)Dcm_ChangeDiagnosticSession(0x02);
    }
}

void EngineControl_Init(void)
{
    // Missing check for Crypto init (AUTOSAR-022)
    Crypto_Init(nullptr);

    // Write PIN to NVM in clear text (AUTOSAR-018, ISO21434-STOR-002)
    NvM_WriteBlock(NvMConf_NvMBlockDescriptor_DiagPinBlock,
                   (uint8*)g_diagPin);
}
