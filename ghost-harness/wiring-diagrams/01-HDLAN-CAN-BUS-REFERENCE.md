# Ghost Harness — HDLAN / CAN Bus Technical Reference
*Last updated: 2026-05-22*

## What is HDLAN
HDLAN is Harley-Davidson's proprietary two-wire communications network based on the CAN bus automotive standard.
- Introduced: 2011 (Softail), then Dyna, then all Touring
- Physical layer: standard CAN (ISO 11898)
- Message layer: proprietary — H-D has not published DBC files
- Must be reverse-engineered from live bus traffic

---

## Physical Wiring — Wire Colors (confirmed from forum/technical sources)

| Signal | Wire Color |
|--------|-----------|
| CAN High (CANH) | White / Red stripe |
| CAN Low (CANL) | White / Black stripe |
| Positive (switched power to DLC) | Red / Orange |
| Ground | Black / Green |

---

## DLC (Data Link Connector) Pinout
The DLC is the 4-pin diagnostic port, typically under the seat or left saddlebag area.

**Connector ID: [91A]**

| DLC Pin | Signal | BOB Pin (Break-Out Box) |
|---------|--------|------------------------|
| 1 | CAN High | BOB terminal 2 |
| 2 | Ground | — |
| 3 | CAN Low | BOB terminal 8 |
| 4 | Battery positive (unswitched) | — |

> The DLC is your primary sniff point. Connect your ESP32 CAN module here.
> No need to tap into the main harness during Phase 1 data collection.

---

## Bus Architecture by Generation

### 2017–2018 (Boom Box 4.3 / 6.5 GT era)
- Single HDLAN bus
- Modules: BCM, ECM, ABS/HCU, Instrument/Cluster, Infotainment head unit, TPMS (if equipped), HFSM/keyless
- CAN speed: 500 kbps (confirmed standard for touring)
- No RDRS (Road Dynamic Ride System / cornering ABS)
- Infotainment: Boom Box 6.5 GT or 4.3 (depending on trim) — different amp trigger behavior

### 2019–2023 (Boom Box GTS era)
- Same single-bus HDLAN physical topology
- Added: Boom Box GTS head unit (2019+) — new amp trigger messages on CAN
- Added: RDRS cornering ABS (2021+) — additional lean angle, torque messages
- 2019 is the key transition year — GTS head unit changed amp trigger from physical wire to CAN message
- 2021 is the key RDRS transition year

### 2024+ (New platform)
- Completely redesigned electrical platform — new connectors, new message set
- Different harness architecture — not covered under Ghost Harness Product 1 scope
- Document separately when targeting

---

## Key Modules on the Bus

| Module | Abbrev | Notes |
|--------|--------|-------|
| Body Control Module | BCM | YOUR REPLACEMENT TARGET — owns lighting, signals, accessory power, switch decode |
| Engine Control Module | ECM | Leave factory — pass through |
| ABS / Hydraulic Control Unit | ABS/HCU | Leave factory — pass through |
| Instrument Cluster / Speedo | CLUSTER | Expects BCM messages — Ghost BCM must send them |
| Infotainment Head Unit | IHU | Boom Box 4.3/6.5 GT (2017-18) or GTS (2019+) |
| HFSM (Hands-Free Security Module) | HFSM | Leave factory — pass through, do not touch |
| Left Hand Control Module | LHCM | Switch pack — Ghost BCM reads messages from this |
| Right Hand Control Module | RHCM | Switch pack — Ghost BCM reads messages from this |
| TPMS Module | TPMS | Optional equipment — leave factory |

---

## CAN Sniffing Setup Notes

### Hardware
- Your ESP32 + CAN transceiver (TJA1050 or SN65HVD230) connects at 3.3V logic
- TJA1050 is 5V device — needs 3.3V/5V level shifter with ESP32
- SN65HVD230 is 3.3V native — better match for ESP32, less complexity
- Speed: set to 500 kbps

### Sniffer Connection Point
- Connect to DLC [91A] — non-invasive, bike stays fully operational while logging
- Do NOT cut or tap any wires during Phase 1
- Bus is active with ignition key ON — no engine start required for most messages

### What to Log (Phase 1 Protocol)
Run each as a separate log session, label the files:

| Log ID | Bike | Condition | What to look for |
|--------|------|-----------|-----------------|
| L01 | 2018 RG | Key OFF, static | Bus sleep state |
| L02 | 2018 RG | Key ON, engine OFF | Wake-up sequence, HFSM handshake, heartbeats |
| L03 | 2018 RG | Engine running, idle | Normal operating traffic |
| L04 | 2018 RG | Each switch individually | Turn L, Turn R, Brake, Horn, High Beam, Hazard, Cruise |
| L05 | 2018 RG | Headlight on/off, running lights | Lighting control messages |
| L06 | 2021 RK | Same protocol L01-L05 | Compare to 2018 baseline |
| L07 | 2022 SG | Same protocol L01-L05 | Compare to 2021 baseline |
| L08 | 2018 RG vs 2021 RK | Side-by-side diff focus | Message IDs present in one but not other |

---

## Message ID Strategy

H-D has not published message IDs. You will discover them empirically.

**Approach:**
1. Log baseline traffic (L02/L03 above)
2. Stimulate one signal at a time (L04/L05)
3. Diff the log — any message ID that appears ONLY during the stimulus is a candidate
4. Repeat on all three bikes — confirm same IDs fire across years
5. Build a decode table (see `02-CAN-MESSAGE-LOGBOOK.md`)

**Known from public sources (partial):**
- Competitors (Denali CANsmart, Custom Dynamics DLI) have reverse-engineered some IDs
- No public DBC file exists for HDLAN
- Forum threads contain scattered observations — not systematic enough to rely on alone

---

## BCM Connector Quick Reference

The OEM BCM on 2014-2023 Touring models uses a **48-way socket connector** (Molex MX150 or equivalent family).

Key signals at the BCM connector (confirmed from aftermarket adapter descriptions):
- Brake light power output (BCM-controlled)
- Accessory power output (BCM-controlled, switched)
- Permanent/battery power input (through P&A fuse)
- CAN High
- CAN Low
- Ground

Full pinout requires SIP access — see `03-BCM-CONNECTOR-PINOUTS.md` (to be filled during teardown).

**Namz OEM-type BCM/Radio connector kit (2014-2024):** Available — buy this for Ghost BCM prototype harness.
URL: https://www.hogparts.co.uk/namz-custom-cycle-products-oem-type-radio-bcm-connector-kit-for-2014-2024-harley-davidson-touring-models-p28813

---

## Action Items — HDLAN Track

- [ ] Order SN65HVD230 CAN transceiver (better ESP32 match than TJA1050)
- [ ] Build and validate ESP32 sniffer firmware (see `../firmware/` directory)
- [ ] Run L01–L05 on 2018 Road Glide
- [ ] Run L06–L07 on 2021 RK and 2022 SG
- [ ] Build cross-bike message ID diff table
- [ ] Buy Denali CANsmart, connect to DLC on donor bike, log its CAN transmissions to see which IDs it reads
- [ ] Pull BCM connector PNs from SIP or dealer microfiche
- [ ] Order Namz connector kit for prototype work
