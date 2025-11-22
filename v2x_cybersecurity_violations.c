
/* V2X cybersecurity violations sample - DAIFEND test file */

#include <stdio.h>
#include <string.h>

// Plaintext V2X message (UNR155-V2X-003, ISO21434-COMM-001)
typedef struct {
    char  senderId[16];
    char  payload[128];
    int   latitude;
    int   longitude;
} V2X_Message;

// Hardcoded V2X symmetric key (AUTOSAR-005 analogue)
static const char* kV2XKey = "V2X_SECRET_KEY";

void SendV2X(const V2X_Message* msg)
{
    // Missing authentication & encryption for V2X broadcast
    printf("Broadcasting V2X from %s: %s\n", msg->senderId, msg->payload);

    // No GNSS spoofing detection, no integrity protection
}

void ProcessV2X(const V2X_Message* msg)
{
    // No verification of senderId or payload contents
    if (strstr(msg->payload, "PRIORITY") != NULL)
    {
        // Unsafe trust in V2X payload
        printf("Granting priority to sender %s\n", msg->senderId);
    }
}
