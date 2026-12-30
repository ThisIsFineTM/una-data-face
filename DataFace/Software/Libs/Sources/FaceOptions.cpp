#include "FaceOptions.hpp"

#include "SDK/AppConfig/AppConfig.hpp"

namespace
{
/// The options in Output/app-manifest.json. The two must agree: check with
/// validate_app_config.py --check <manifest> --check-bounds <this file>.
constexpr char kConfigFile[] = "app_config.json";
constexpr SDK::AppConfig::Field kConfigFields[] = {
    SDK::AppConfig::intField("clockStyle", 0, 0, 2),
    SDK::AppConfig::boolField("temperatureCelsius", false),
    SDK::AppConfig::boolField("pressureInchesHg", false),
};
} // namespace

FaceOptions FaceOptions::load(const SDK::Kernel& kernel)
{
    const SDK::AppConfig config(kernel, kConfigFile, kConfigFields);

    FaceOptions options;
    options.clock   = static_cast<ClockOption>(config.getInt("clockStyle"));
    options.celsius = config.getBool("temperatureCelsius");
    options.inHg    = config.getBool("pressureInchesHg");
    return options;
}
