# Ghost Labs — Project Master
*Last updated: 2026-05-22*

## What We're Building

**Product 1: Ghost BCM (Street)**
Full body control module replacement for 2017–2023 Harley-Davidson Road Glide and Street Glide (Touring platform).

- Replaces: OEM BCM
- Passes through: HFSM (security), ECM (engine), ABS/HCU (brakes) — untouched
- Owns: All lighting, turn signals, accessory power channels, switch decode, dash CAN messages, audio amp triggers, USB power
- HDLAN-compatible: Transmits BCM messages so cluster, ABS, infotainment see "factory" behavior
- Dual ABS mode: Mode 1 (factory ABS present), Mode 2 (ABS-deleted build) — customer selects
- Config: Bluetooth app
- Connectors: Plug-and-play via OEM-type Namz connectors
- SKUs: 2017-18 variant and 2019-23 variant (or single SKU with mode select)
- Target retail: $1,500–$3,500

**Product 2: Ghost Race Kit** *(post-Product 1, ~18-30 months out)*
EMU Black ECU + Ghost BCM (race firmware) + custom dash.
Track/drag bike use. "Closed course only." No HFSM, no OBD, no ABS integration.

---

## Donor Fleet

| Bike | Year | Architecture | Role |
|------|------|-------------|------|
| 2018 Road Glide | 2018 | Pre-GTS, no RDRS | Primary dev mule |
| 2021 Road King | 2021 | GTS + RDRS debut | RDRS validation |
| 2022 Street Glide | 2022 | GTS + RDRS | Production validation |

Plus: friend network for additional bikes when needed.

---

## Key Relationships

- **Dealer:** [Name TBD] — dealer principal on board. Schedule structure conversation before pitching investors. Offer founding advisor role (1-2% equity, vesting 2-3yr) + first dealer rights.
- **Investors/Partners:** Solo with partner/investor money. Formalize before spending.

---

## Architecture Decisions (Locked)

| Decision | Choice | Rationale |
|----------|--------|-----------|
| BCM replacement strategy | Full BCM replacement | Customer wants complete control |
| HFSM handling | Pass-through (do not touch) | Crypto attack impractical and illegal; passthrough is functionally invisible |
| ECM handling | Leave factory ECM | Keeps bike street-legal, avoids engine cal work |
| ABS handling | Dual mode, customer selects | Covers both factory-ABS and ABS-deleted builds |
| RDRS handling | Ignore (graceful degradation) | RDRS module runs independently; may show warning lamp — documented |
| CAN strategy | Full HDLAN node (read + transmit) | Must transmit BCM messages for cluster/modules |
| Connectivity | Bluetooth app config | Industry standard, matches competitors |
| Install style | PnP with OEM connectors | Required for target market |
| Product 2 ECU | ECUMaster EMU Black | Race-only, strong community support, skip HFSM entirely |

---

## Project Directory

```
ghost-harness/
├── docs/                    # Strategy, specs, business
│   ├── 00-PROJECT-MASTER.md (this file)
│   ├── 01-PHASE1-PLAN.md
│   ├── 02-BCM-FUNCTIONAL-SPEC.md
│   ├── 03-HARDWARE-ARCHITECTURE.md
│   ├── 04-DONOR-FLEET-STRATEGY.md
│   ├── 05-COMPETITOR-TEARDOWN.md
│   ├── 06-DEALER-ENGAGEMENT.md
│   ├── 07-INVESTOR-PITCH.md
│   └── 08-RACE-KIT-NOTES.md
├── wiring-diagrams/         # Electrical reference
│   ├── 00-WIRING-SOURCES-MASTER.md
│   ├── 01-HDLAN-CAN-BUS-REFERENCE.md
│   ├── 02-YEAR-BY-YEAR-ARCHITECTURE.md
│   ├── 03-BCM-CONNECTOR-PINOUTS.md (template — fill from SIP)
│   └── 04-CAN-MESSAGE-LOGBOOK.md (fill from sniffer sessions)
├── firmware/                # ESP32 sniffer + Ghost BCM firmware
│   ├── esp32-can-sniffer/
│   └── ghost-bcm/
└── hardware/                # PCB design, BOM, schematics
```

---

## Immediate Next Steps

1. **This week:** Have dealer structure conversation (see `docs/06-DEALER-ENGAGEMENT.md`)
2. **This week:** Register on H-D SIP, pull 2018 + 2022 wiring diagrams, save PDFs to this repo
3. **Order now:** SN65HVD230 CAN transceiver + SD card module for ESP32 sniffer (~$15 total)
4. **Order now:** Denali CANsmart for competitor teardown (~$200)
5. **Week 1-2:** Get dealer baseline scan on all 3 bikes (Digital Tech, all modules)
6. **Week 1-2:** Build sniffer, validate it logs on bench, then connect to 2018 RG DLC
7. **Week 2:** Start CAN log sessions L01–L05 on 2018 Road Glide
