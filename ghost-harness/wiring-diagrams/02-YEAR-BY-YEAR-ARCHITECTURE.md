# Ghost Harness — Year-by-Year Electrical Architecture
*Last updated: 2026-05-22*

## Purpose
Documents what changed between model years in the electrical system.
Ghost BCM must handle all variations in its target window (2017–2023).
This file tracks confirmed differences so we know whether one SKU can cover all years or if we need year-specific firmware/hardware.

---

## 2017 Model Year

**Infotainment:** Boom Box 6.5 GT (or 4.3 on base trims)
**ABS:** Standard on most Touring trims
**Security:** HFSM (standard keyless fob on premium trims)
**RDRS:** None
**SIP Part Number:** 94000402
**SIP Wall Chart:** https://serviceinfo.harley-davidson.com/sip/content/document/view?id=84334
**SIP Full PDF:** https://serviceinfo.harley-davidson.com/sip/content/document/view?id=79810

**Known electrical notes:**
- Amp trigger on Boom Box 6.5 GT is a physical wire signal (not CAN-based)
- BCM connector family: 48-way, same family used through 2023
- Turn signal load sensitivity — LED conversions can trigger BCM error codes (load detection circuit)

**Donor bike status:** ✅ Own 2018 RG (close enough for this year's architecture)

---

## 2018 Model Year

**Infotainment:** Boom Box 6.5 GT (standard on RG/SG Special), Boom Box 4.3 on base
**ABS:** Standard
**Security:** HFSM
**RDRS:** None
**SIP Part Number:** 94000510
**SIP Wall Chart:** https://serviceinfo.harley-davidson.com/sip/content/document/view?id=239371

**Known electrical notes:**
- Same basic architecture as 2017
- Amp trigger: physical wire (not CAN)
- 2018 is the **primary dev platform** — simplest generation, fewest modules

**Donor bike status:** ✅ Own 2018 Road Glide — PRIMARY DEV MULE

---

## 2019 Model Year — KEY TRANSITION YEAR

**Infotainment:** **Boom Box GTS** (new platform — replaces 6.5 GT)
**ABS:** Standard
**Security:** HFSM
**RDRS:** None
**SIP Part Number:** 94000568
**SIP Wall Chart:** https://serviceinfo.harley-davidson.com/sip/content/document/view?id=1463966551648382215
**SIP Full PDF:** https://serviceinfo.harley-davidson.com/sip/service/document/1465450758951458058

**Known electrical changes vs 2018:**
- **Boom Box GTS amp trigger changed from physical wire to CAN message** — this is the critical difference
  - 2017-18: amp trigger = dedicated signal wire out of head unit
  - 2019+: amp trigger = CAN message; Ghost BCM must generate this message OR the amp never turns on
- GTS head unit speaks a different subset of HDLAN messages than 4.3/6.5 GT
- New speaker configurations available on some trims

**Ghost BCM implication:** Firmware needs a 2017-18 mode and a 2019-23 mode for audio amp trigger behavior.

**Donor bike status:** ❌ No 2019 owned — must infer from 2021 RK logs + SIP diagrams

---

## 2020 Model Year

**Infotainment:** Boom Box GTS (same as 2019)
**ABS:** Standard
**Security:** HFSM
**RDRS:** None
**SIP Part Number:** 94000729
**SIP Wall Chart:** https://serviceinfo.harley-davidson.com/sip/content/document/view?id=1463966524972637450

**Known electrical notes:**
- Same architecture as 2019 GTS platform
- No major electrical changes confirmed — treat as 2019-equivalent until sniffing says otherwise

**Donor bike status:** ❌ Not owned

---

## 2021 Model Year — KEY TRANSITION YEAR

**Infotainment:** Boom Box GTS
**ABS:** Standard + **RDRS cornering ABS introduced**
**Security:** HFSM
**RDRS:** ✅ YES — first year with Road Dynamic Ride System (cornering ABS + traction control)
**SIP direct URL:** Not confirmed — pull via VIN lookup with 2021 RK

**Known electrical changes vs 2020:**
- RDRS module added — communicates engine torque, throttle, lean angle over CAN
- ABS/HCU upgraded to RDRS-capable unit
- Additional CAN messages flowing (throttle, lean, torque context for cornering ABS)
- IMU (Inertial Measurement Unit) added for lean angle sensing
- Road King vs RG/SG: different front harness (no fairing), same BCM family

**Ghost BCM Product 1 approach:** RDRS runs independently — don't integrate. Ghost BCM ignores RDRS messages, lets RDRS module do its thing. Customer may see RDRS warning lamp — documented as expected behavior.

**Donor bike status:** ✅ Own 2021 Road King — RDRS VALIDATION PLATFORM
Note: Road King has no fairing — front lighting harness differs from RG/SG. BCM itself is same family.

---

## 2022 Model Year

**Infotainment:** Boom Box GTS
**ABS:** Standard + RDRS
**Security:** HFSM
**RDRS:** ✅ YES
**SIP Wall Chart (PDF):** https://serviceinfo.harley-davidson.com/sip/content/document/pdf/web/viewer?pdfUrl=/sip/service/document/1711521959239196993

**Known electrical notes:**
- Same architecture as 2021 RDRS platform
- Minor refinements — treat as 2021-equivalent until sniffing says otherwise
- Custom Dynamics BCM adapter explicitly lists 2022 SG ST (FLHXST) and RG ST (FLTRXST)

**Donor bike status:** ✅ Own 2022 Street Glide — PRODUCTION VALIDATION PLATFORM

---

## 2023 Model Year

**Infotainment:** Boom Box GTS
**ABS:** Standard + RDRS
**Security:** HFSM
**RDRS:** ✅ YES
**SIP direct URL:** Not confirmed — pull via SIP search

**Known electrical notes:**
- Last year of the Project Rushmore / BCM-equipped touring platform
- Should be electrically very similar to 2022
- Custom Dynamics adapter covers 2023 — confirms compatible harness family

**Donor bike status:** ❌ Not owned — validate from 2022 SG data + SIP

---

## 2024 Model Year — OUT OF SCOPE (Product 1)

**Platform:** Completely redesigned
**Infotainment:** New platform
**Connectors:** Different
**BCM:** Different architecture

SIP 2024 Wall Chart: https://serviceinfo.harley-davidson.com/products/1781536524999856471/2024/documents/1864726081557066112?group=9

**Decision: Exclude from Product 1. Document separately for Product 1.5 or Product 3.**

---

## SKU Decision Matrix

| Variable | 2017-18 | 2019-23 | Impact |
|----------|---------|---------|--------|
| Amp trigger | Physical wire | CAN message | Firmware mode select |
| RDRS | None | 2021+ | Firmware handles gracefully |
| Infotainment | 4.3 / 6.5 GT | GTS | Different CAN message subset |
| BCM connector family | 48-way | 48-way (same) | Same hardware |
| Harness topology | Same | Same | Same PnP adapter |

**Preliminary SKU recommendation: ONE hardware SKU, year-mode jumper or app-select for 2017-18 vs 2019-23 firmware behavior.**
Final decision deferred until cross-bike CAN logs confirm or deny.

---

## Cross-Bike Diff Protocol

When you run the sniffer sessions (L06–L08 in `01-HDLAN-CAN-BUS-REFERENCE.md`), specifically look for:

1. **Message IDs present on 2021/2022 but NOT on 2018** → these are RDRS/IMU messages, document them
2. **Message IDs with different data payloads between years at the same trigger** → these indicate year-specific encoding
3. **Message IDs for amp trigger** → critical: confirm whether 2021 RK sends amp trigger on CAN (it should, being post-2019) vs what 2018 RG sends

Fill in the `03-BCM-CONNECTOR-PINOUTS.md` file as you gather data from teardown and SIP diagrams.
