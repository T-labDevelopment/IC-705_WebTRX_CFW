# WebRTC stack selection / Rev.1 (2026-12-17)

Scope: IC-705 native CFW, standalone P2P, no SFU, no external gateway. Preserve stock radio functions. Selection is provisional, no third-party stack imported or built.

## Candidates and evidence
- libpeer (C, MIT): first feasibility candidate, upstream research snapshot 5b849de378545c31d34759a145413846953e1366. https://github.com/sepfy/libpeer . GitHub releases list empty at review; ESP registry 0.0.3 exists but this does not establish a production-stable release or equivalence to snapshot. Do not adopt HEAD as production dependency. Requires BSD-style socket transport, mbedTLS, libsrtp, usrsctp and other build dependencies. RTOS precedent: https://www.kendryte.com/k230_rtos/en/main/app_develop_guide/3rd-party/libpeer.html . Target IC-705 feasibility unverified.
- esp_peer: existing ESP32 reference commit already recorded in EMBEDDED_REFERENCES.md, component metadata version 1.5.7. CMake links target-specific libpeer_default.a and uses ESP-IDF network/time/TLS interfaces. Cannot relink the ESP32-P4 RISC-V archive on ARM. Reference architecture/protocol only. https://github.com/espressif/esp-webrtc-solution
- libdatachannel v0.25.0: second research candidate, stable release dated 2026-11-29, C++17 and OS/thread/socket dependencies; compare only if libpeer path fails. https://github.com/paullouisageneau/libdatachannel/releases/tag/v0.25.0
- Google WebRTC / Pion: protocol reference, not first port candidates due to platform/runtime footprint.
- Opus: official stable 1.6.1 (2026-01-14) candidate for ARM build and measured encoding/decoding; not yet integrated or pinned as a production dependency. https://opus-codec.org/downloads/ . Compare fixed-point and floating-point/NEON on Cortex-A9. Existing 48 kHz mono PCM16 and 20 ms frames as external reference. RTP Opus clock 48 kHz independent of input sample rate. Do not assume internal 48 kHz audio available.

## Critical WLAN boundary
ICAP SDK v1rc ABI3 pinned a955722109900952f11ebec508f15b1052498057 README/header: at most 2 connections, connected UDP, no public bind/sendto/recvfrom with sender address, no verified server certificates. Existing ICAP probe cannot establish general WebRTC ICE connectivity or securely enroll on production service. No credential transmission with unverified TLS.
TI CC3120 host driver documentation provides sl_Bind/sl_SendTo/sl_RecvFrom, nonblocking and certificate/domain verification options:
https://software-dl.ti.com/ecs/SIMPLELINK_CC3220_SDK/1_60_00_04/exports/docs/wifi_host_driver_api/html/group___socket.html
https://software-dl.ti.com/msp430/msp430_public_sw/mcu/msp430/simplelink_sdk_wifi_plugin/1_60_00_07/exports/simplelink_sdk_wifi_plugin_1_60_00_07/docs/wifi_host_driver_api/html/group___socket.html
These are chipset capabilities, NOT evidence of callable stock IC-705 APIs, compatible service pack or available sockets. Prefer existing MAIN CPU WLAN host processing; do not modify module firmware, take over SPI, or issue concurrent uncoordinated driver commands. Need stock firmware analysis, resource ownership and physical test. No raw memory access from ICAP sandbox.

## Required port boundary (design only)
| Capability | Required evidence |
|---|---|
| UDP | Bind, local address/port, sendto/recvfrom preserving source, bounded receive, STUN/TURN candidate checks using same socket |
| TCP/TLS | DNS, TCP partial IO, CA/hostname/time verification, reject unknown CA/wrong host/expired, credential storage |
| DTLS/SRTP | Authenticated signaling fingerprint binding, DTLS-SRTP negotiation, secure RNG, replay protection |
| SCTP | DataChannel reliability, ordering/fragmentation, control/state compatibility |
| RTOS | monotonic tick, bounded waits, synchronization, task ownership, stop/release, no UI/DSP starvation |
| Resource | actual code/rodata/BSS/heap/stack and peak handshake; existing WLAN/DV/RS-BA1 coexistence |
| Audio | stock AF timing, encode/decode load, packet loss/latency, no RF or settings bypass |

Software TLS over raw TCP is a fallback candidate only if verified WLAN TLS cannot be exposed; still requires secure entropy/time/trust store and measured memory. No insecure fallback. TURN is permitted within existing P2P protocol; not SFU. Do not assume a two-connected-socket shortcut suffices for ICE.

## Budget and evaluation
No measured free RAM/flash yet. Earlier 80 KiB image+BSS and 240 KiB region examples are app-specific, not universal available resources. At 48k mono PCM16, each 20 ms frame 1920 B; two directions x 4 frames = 15360 B payload alone (illustrative queue budget, excludes codec, DTLS/SCTP, stack and buffers). SD is storage, not working RAM.
Gate A: get WTRXPROB.LOG, determine flash/RAM layout and stock network API availability.
Gate B: compile pinned reviewed source/dependencies for ARM, measure map, stack/heap and codec cycle load. Stable releases preferred; no production pin until verified.
Gate C: local mock with verified TLS, UDP/ICE, DTLS-SRTP, SCTP/DataChannel interop, malformed packets and resource exhaustion.
Gate D: real service P2P receive/state, then authority and TX subject to stock protection and lawful testing. Keep client/server unchanged; no forced disconnect on local override.
If no safe UDP/secure TLS boundary is available, stop at feasibility findings rather than claim standalone WebRTC works.

Changes this revision: design document only; no dependency imports, CFW image, hardware tests, or existing ESP32/Android repository changes.

## Recovery gate (superseding constraint)
No physical modifications or direct hardware programming. Preserve stock bootloader and official update path. Gate A hardware work is on hold until the non-disassembly restoration gate in [RECOVERY_POLICY.md](RECOVERY_POLICY.md) passes. Host/ARM builds and offline analysis may continue. Do not substitute hardware upgrades for insufficient resources.
