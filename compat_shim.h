// compat_shim.h
// Force-included shim so legacy WiFiNINA headers (which use the `arduino`
// namespace introduced in the mbed-based API) compile when mixed with the
// ESP32 Arduino core that does not define that namespace.
#pragma once

#ifdef __cplusplus
#ifndef ARDUINO_NAMESPACE_DEFINED
#define ARDUINO_NAMESPACE_DEFINED
namespace arduino {
    // Alias the ESP32 core IPAddress and String into the arduino namespace
    // so that WiFiNINA headers that reference arduino::IPAddress compile.
    using ::IPAddress;
    using ::String;
}
#endif  // ARDUINO_NAMESPACE_DEFINED
#endif  // __cplusplus
