# Ghost Harness — BCM Connector Pinout Reference
*Last updated: 2026-05-22 | Status: TEMPLATE — fill from SIP diagrams + dealer teardown*

## Overview

The OEM BCM on 2014-2023 Harley Touring models uses a **48-way Molex connector** (MX150-family or equivalent).
The BCM sits under the seat/left side panel on Touring models.

**Namz OEM-type connector kit (2014-2024):**
- Available from Namz Custom Cycle Products
- Buy this for Ghost BCM prototype — don't source terminals retail
- UK source: https://www.hogparts.co.uk/namz-custom-cycle-products-oem-type-radio-bcm-connector-kit-for-2014-2024-harley-davidson-touring-models-p28813
- US source (California Motorcycles): https://california-motorcycles.com/en/products/connector-kit-for-radio-or-body-control-module-for-harley-davidson-233741

---

## BCM Connector A (Confirmed Signals — from aftermarket adapter data)

| Pin | Signal | Wire Color | Notes |
|-----|--------|-----------|-------|
| TBD | Brake light output | TBD | BCM-controlled, drives tail/brake |
| TBD | Accessory power output | TBD | BCM-switched accessory |
| TBD | Permanent battery power | Red/Orange (approx) | Through P&A fuse |
| TBD | CAN High | White/Red stripe | HDLAN CANH |
| TBD | CAN Low | White/Black | HDLAN CANL |
| TBD | Ground | Black/Green | |
| TBD | Left turn input/output | TBD | |
| TBD | Right turn input/output | TBD | |
| TBD | Running light output | TBD | |
| TBD | Headlight output | TBD | |

> **ACTION: Pull full 48-pin map from SIP diagram for your 2018 RG and 2022 SG.**
> Use dealer Digital Tech scan to confirm active pins before you design the PCB.

---

## BCM Connector B (if applicable)

> Some years have a second BCM connector. Confirm from SIP diagram.
> Fill this table after pulling the 2018 wiring diagram from SIP.

| Pin | Signal | Wire Color | Notes |
|-----|--------|-----------|-------|
| — | To be filled | — | — |

---

## DLC (Data Link Connector) Pinout — Confirmed

**Connector ID:** [91A] — 4-pin, under seat or left panel area

| Pin | Signal | Wire Color |
|-----|--------|-----------|
| 1 | CAN High | White/Red stripe |
| 2 | Ground | Black/Green |
| 3 | CAN Low | White/Black |
| 4 | Battery positive (unswitched) | Red/Orange |

> This is your sniffer connection point during Phase 1. Non-invasive — does not require cutting or tapping wires.

---

## Rear Fender / Tail Light Harness

From Custom Dynamics BCM rear fender harness ID guide:
https://support.customdynamics.com/hc/en-us/articles/360057828574-BCM-Touring-rear-fender-harness-identification

> Pull this guide and document the exact connector used at the tail light.
> This is the most common aftermarket tap point — you need to know exactly what's there.

Known signals at rear fender connector:
- Brake light power (BCM-controlled)
- Left turn
- Right turn
- Running light
- Ground

---

## Front Lighting Harness

> Note: 2021 Road King harness differs from 2018 RG / 2022 SG at the front end.
> Road King: no fairing, no fairing-mounted speakers, no headlight aim sensor (check)
> Road Glide / Street Glide: fairing harness, speaker connectors, headlight aim sensor (some years)

Validate front harness differences from SIP by comparing:
- 2018 Road Glide (FLTRX) wiring diagram — front section
- 2022 Street Glide (FLHX) wiring diagram — front section
- 2021 Road King (FLHRX) wiring diagram — front section

---

## Competitor Connector Analysis

### Custom Dynamics MPR-BCM Adapter (study this)
- Product: https://www.customdynamics.com/14-newer-touring-wiring-adapter-for-harley-davidson
- This adapter is the most widely-used BCM tap product on the market
- It plugs into the BCM connector on the bike and gives you tapped access to key signals
- Buy one, tear it down, document exactly which pins it taps and what it does with them
- This tells you: (1) which pins are accessible without full BCM removal, (2) what signals are useful for PnP accessories

**Confirmed from product data:**
- Taps: constant running power, brake only, brake/left turn, brake/right turn, ground
- Connector: matches OEM BCM connector (same Namz-family housing)
- Brown wire = BCM output
- Red wire (single) = brake strobe only function

---

## Connector Sourcing — OEM Part Numbers

> Fill this table from dealer microfiche request.
> Ask your dealer parts desk for the harness-side (not bike-side) connector PNs for BCM and DLC on:
> - 2018 Touring
> - 2021 Touring
> - 2022 Touring

| Year | Connector | OEM PN | Namz PN | Notes |
|------|-----------|--------|---------|-------|
| 2018 | BCM 48-way | TBD | TBD | |
| 2021 | BCM 48-way | TBD | TBD | |
| 2022 | BCM 48-way | TBD | TBD | |
| All | DLC [91A] | TBD | TBD | 4-pin |
| All | Rear fender | TBD | TBD | |
| All | Front turn L | TBD | TBD | |
| All | Front turn R | TBD | TBD | |

---

## Teardown Notes — 2018 Road Glide BCM

*Fill this section when you physically access the BCM on the donor bike.*

- BCM location: _______________
- Connector count: _______________
- Connector color/key: _______________
- Photos saved to: `../assets/photos/2018-rg-bcm/`
- Wire colors documented: Y / N
- Compared to SIP diagram: Y / N

---

## Teardown Notes — 2022 Street Glide BCM

*Fill this section when you physically access the BCM on the 2022 SG.*

- BCM location: _______________
- Connector count: _______________
- Connector color/key: _______________
- Photos saved to: `../assets/photos/2022-sg-bcm/`
- Differences from 2018: _______________
