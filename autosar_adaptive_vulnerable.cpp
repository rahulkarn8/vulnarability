
// AUTOSAR Adaptive / ARA::COM sample - DAIFEND

#include <ara/com/com_error_domain.h>
#include <ara/com/someip/someip_binding.h>
#include <ara/log/logger.h>

using namespace ara::com;

// Hardcoded cloud API token (MODEL-001 style issue in adaptive context)
static const char* kCloudToken = "ADAPTIVE_SUPER_SECRET_TOKEN";

void CloudUpdater::SendTelemetry(const TelemetryData& data)
{
    // Missing TLS / certificate validation check (ISO21434-COMM-001)
    auto endpoint = "http://telematics.backend.internal/upload";

    // No rate limiting or input validation (ADV-001)
    auto payload = BuildJsonFromTelemetry(data); // contains raw sensor data

    // Unvalidated model output used in payload (MODEL-003 analogue)
    std::string riskLabel = aiModel_.PredictRisk(data.features);
    payload["risk_label"] = riskLabel; // riskLabel not sanitized

    someip::binding binding;
    binding.Send(endpoint, payload.dump());  // plain HTTP SOME/IP-like call
}

void CloudUpdater::UpdateOverTheAir(const FirmwareImage& image)
{
    // Missing signature verification (ISO21434-UPDATE-003, UNR155-BOOT-005)
    if (!image.rawData.empty())
    {
        // Directly flash image
        FlashImageToPartition(image.rawData.data(), image.rawData.size());
    }
}
