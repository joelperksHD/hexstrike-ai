# Ghost Harness — CAN Message Logbook
*Last updated: 2026-05-22 | Status: TEMPLATE — fill from sniffer sessions*

## How to Use This File
When you run sniffer sessions on your bikes, document every message ID you isolate here.
One row per message ID. Confirm or correct the decode on multiple bikes.

---

## Message ID Decode Table

| Msg ID (hex) | Bike confirmed on | Trigger | Cycle time (ms) | Byte length | Decode (partial) | Confidence | Notes |
|-------------|------------------|---------|----------------|-------------|-----------------|-----------|-------|
| TBD | — | — | — | — | — | — | Fill from L02 |

---

## Priority Message IDs to Find

These are the IDs Ghost BCM **must** transmit correctly or something breaks.

| Priority | Signal | Why Critical |
|----------|--------|-------------|
| P0 | BCM heartbeat / keepalive | Every module throws U0140 if this stops |
| P0 | Dash/cluster display messages | Speedo, fuel, volt meter, turn indicators all depend on BCM |
| P1 | Turn signal L command | Left turn relay drive |
| P1 | Turn signal R command | Right turn relay drive |
| P1 | Brake light command | Brake light output |
| P1 | Running light command | Running light output |
| P1 | Headlight command | High/low beam |
| P2 | Audio amp trigger (2019+) | Without this the amp never powers on on GTS bikes |
| P2 | Audio amp trigger (2017-18) | Physical wire, NOT CAN — confirm this with 2018 RG log |
| P2 | Accessory power outputs | Aux/accessory channels |
| P3 | HFSM passthrough messages | Must relay unchanged |
| P3 | ABS module status messages | May need to relay for dash to show correct ABS status |

---

## Session Log Index

| Session ID | Date | Bike | Condition | Log file name | Notes |
|-----------|------|------|-----------|--------------|-------|
| L01 | TBD | 2018 RG | Key OFF | `2018rg_L01_keyoff.csv` | |
| L02 | TBD | 2018 RG | Key ON, engine OFF | `2018rg_L02_keyon.csv` | |
| L03 | TBD | 2018 RG | Engine idle | `2018rg_L03_idle.csv` | |
| L04a | TBD | 2018 RG | Left turn signal | `2018rg_L04a_lturn.csv` | |
| L04b | TBD | 2018 RG | Right turn signal | `2018rg_L04b_rturn.csv` | |
| L04c | TBD | 2018 RG | Brake | `2018rg_L04c_brake.csv` | |
| L04d | TBD | 2018 RG | Horn | `2018rg_L04d_horn.csv` | |
| L04e | TBD | 2018 RG | High beam | `2018rg_L04e_hibeam.csv` | |
| L04f | TBD | 2018 RG | Hazards | `2018rg_L04f_hazard.csv` | |
| L05 | TBD | 2018 RG | Headlight on/off | `2018rg_L05_headlight.csv` | |
| L06 | TBD | 2021 RK | Full protocol | `2021rk_L06_full.csv` | |
| L07 | TBD | 2022 SG | Full protocol | `2022sg_L07_full.csv` | |
| L08 | TBD | Diff | 2018 vs 2021 | `diff_2018v2021.csv` | Cross-gen comparison |

---

## RDRS-Specific Messages (2021+)

These message IDs will appear on 2021 RK and 2022 SG but NOT on 2018 RG.
They are RDRS / cornering ABS messages — Ghost BCM does NOT need to transmit these (RDRS module is left factory).

| Msg ID (hex) | Signal | Source module | Ghost BCM action |
|-------------|--------|--------------|-----------------|
| TBD | Engine torque | ECM → RDRS | Passthrough / ignore |
| TBD | Throttle position | ECM → RDRS | Passthrough / ignore |
| TBD | Lean angle | IMU → RDRS | Passthrough / ignore |
| TBD | Wheel speed front | ABS → RDRS | Passthrough / ignore |
| TBD | Wheel speed rear | ABS → RDRS | Passthrough / ignore |

---

## Amp Trigger Confirmation

**Critical question: Does the 2018 RG send an amp trigger on CAN, or is it a physical wire?**

Expected answer based on research: **2017-18 = physical wire, NOT CAN.**

Confirm by:
1. Running L03 (engine idle) on 2018 RG
2. Start audio — check if any CAN message changes when audio is active vs inactive
3. If NO CAN change → amp trigger is physical wire (confirmed for 2017-18)
4. Run same test on 2021 RK → should see a CAN message change when audio active (2019+ GTS behavior)

Document result here:

| Bike | Amp trigger type | CAN ID (if applicable) | Physical wire color (if applicable) |
|------|-----------------|----------------------|-----------------------------------|
| 2018 RG | TBD | TBD | TBD |
| 2021 RK | TBD | TBD | TBD |
| 2022 SG | TBD | TBD | TBD |
