# Bill of materials

Prices are what was recorded at the time, not live prices. **Unknown** means it was never written down. Status is as of **2026-11-18** (America/New_York) unless a row says otherwise.

The Elegoo kit is the **ELEGOO UNO R3 Most Complete Starter Kit**, Amazon ASIN [B01CZTLHGE](https://www.amazon.com/dp/B01CZTLHGE). It includes a 9 V 1 A supply, a USB cable, 65 jumper wires, 20 female-to-male DuPont wires, a prototype expansion shield, and a GY-521 module, plus the Uno itself. It does **not** include stacking headers, screw terminals, jumper caps, XT30 connectors, or a multimeter. A different kit, [B01D8KOZF4](https://www.amazon.com/dp/B01D8KOZF4), was looked at by mistake; that is not what the team has.

There are **3 OpenEcho PCBs** and **1 transducer**.

## In hand

### First wave (arrived by 2026-10-12)

| Item | Qty | Where | Link / identifier | Price recorded | Who paid / ordered | Notes |
|---|---|---|---|---|---|---|
| Hosyond ESP32-S3-WROOM-1 dev board, dual-mode, N16R8 (16 MB flash, 8 MB octal PSRAM) | 3-pack | Amazon | [B0F5QCK6X5](https://www.amazon.com/dp/B0F5QCK6X5) | $20 | Tom ordered and paid $20 | The "brain": code, Wi‑Fi, Bluetooth, onboard regulator |
| OpenEcho TUSS4470 PCB, almost certainly v002 | 3 | JLCPCB, from Neumi's Gerber, BOM, and CPL (OpenEcho itself was sold out) | Design: [github.com/Neumi/open_echo](https://github.com/Neumi/open_echo). Fabricator: [jlcpcb.com](https://jlcpcb.com) | ~$70 | Jake ordered | Exact invoice total, order date, and which through-hole parts JLC soldered are **unknown**. Doc said ~2 weeks lead time. Confirm silkscreen `ver: 002 2025-05-02`. |
| Wuxi Lianhui LH-SS200-02A 200 kHz transducer | 1 | Alibaba | [listing](https://www.alibaba.com/product-detail/Range-customization-lakes-river-surveys-no_1600829423846.html) | $40 (shipped) | Jake ordered | Waterproof, no built-in circuit, MOQ 1, ~10 cm run. Neumi rates it 3 stars: ~2 m in air, >30 m in water at 20 V, 200 kHz ±4 kHz, PZT-4, 14° ±1° beam, 1500 pF, 500 Ω shunt, −20 to 70 °C, ABS. Doc said "shipped by November"; memory records it arrived by 2026-10-12. |
| YIHUA 926 III 60W LED soldering iron station kit (helping hands, extra tips, lead-free solder, sucker, tweezers, °C/°F, auto sleep, calibration) | 1 | **unknown** store / ASIN | **unknown** | $50 | Ordered and shipped to Tom; who paid is **unknown** | |
| ELEGOO UNO R3 Most Complete Starter Kit | 1 | Amazon | [B01CZTLHGE](https://www.amazon.com/dp/B01CZTLHGE) | $60 | Ordered and shipped to Tom; who paid is **unknown** | Includes the Uno used for the first wired test |

### Jake workbench (2026-11-29)

| Item | Qty | Where | Link / identifier | Price recorded | Who paid / ordered | Notes |
|---|---|---|---|---|---|---|
| ELEGOO Mega 2560 R3 starter kit (full bundle) | 1 | **unknown** store / ASIN | See [hardware/inventory.md](../hardware/inventory.md) | **unknown** | Jake | On hand 2026-11-29. Full component list and bobber-relevance notes in inventory. Possible future Uno upgrade for SRAM headroom; not integrated with OpenEcho yet. |

### Arduino-test add-ons (ordered ~2026-10-16 by Jake's dad on Amazon Prime; arrived by 2026-11-18)

These were the "send to dad" copy-paste list. Prices below are **as of 2026-10-16**. Variant notes were verified so the default or named option is the right one. The white vs black 12 V supply is not a functional difference; the list used the white default, ASIN B09J25Y4LW.

| Item | Qty / option to pick | ASIN / link | Price on 2026-10-16 | Who paid / ordered | Notes |
|---|---|---|---|---|---|
| Stacking header set compatible with Arduino UNO R3 and Leonardo | 5-set | [B0756KRCFX](https://www.amazon.com/dp/B0756KRCFX) | $10.49 | Jake's dad ordered on Prime; who ultimately paid is **unknown** | For stacking the OpenEcho shield on the Uno |
| 2-pin 3.5 mm screw terminal blocks (listing was a 40-piece pack) | pack as listed | [B07B791NMQ](https://www.amazon.com/dp/B07B791NMQ) | $7.99 | same | Transducer connection at J2. The doc described "green 40PCS 2P 2Pin… 10A 300V" |
| California JOS 2.54 mm jumper caps | pick **Mixed** | [B0BRK334XH](https://www.amazon.com/dp/B0BRK334XH) | $4.97 | same | Selects 200 kHz (and other) cap options on the shield |
| XT30 pigtails, 16 AWG, 10 cm silicone | 3-pair | [B0GWGSDGZ7](https://www.amazon.com/dp/B0GWGSDGZ7) | $8.92 | same | Connects the MT3608 to OpenEcho |
| 12 V 2 A power supply, 5.5×2.1 mm, center-positive, Class 2 / UL listed | default **white** is fine | [B09J25Y4LW](https://www.amazon.com/dp/B09J25Y4LW) | $8.99 | same | Bench supply into the Uno barrel jack. Black option is [B09J25NPPB](https://www.amazon.com/dp/B09J25NPPB). The Google Doc still has an older search-result link with ASIN B0GV3KZPZ5; the verified dad list used B09J25Y4LW. Which color actually arrived is **unknown**. |
| AITRIP Type-C MT3608 boost modules | pick **5 PCS Type-C** | [B0C6KHYJJN](https://www.amazon.com/dp/B0C6KHYJJN) | $5.99 | same | Nick had a cheaper Addicore single-module link; the team bought this Amazon 5-pack after the Oct 16 sourcing discussion. **Measure each module unloaded before connecting** — they can ship set as high as 28 V. |
| AstroAI AM33D digital multimeter | pick **Blue**, not the "Test Kit" option | [B01ISAMUA6](https://www.amazon.com/dp/B01ISAMUA6) | $14.39 | same | Essential before applying drive voltage |

Pack total at those prices: **$61.74**, which matches the "~$62" figure given with the list.

A cheaper-sourcing pass around 2026-10-16 compared a SparkFun-plus-Amazon split at about **$54–58** against about **$62** for this all-Amazon cart. AliExpress was judged not worth it. Line-item quotes from that research were not recovered in full for this knowledge base. Jake chose all Amazon through his dad. He prefers not buying a 20-pack when one piece would do; some of these listings are still packs because that is how they are sold.

## Not recorded as ordered (as of 2026-11-18)

### Battery and charging (Oda Cafe list, with one later substitution)

| Item | Link | Price recorded | Status | Notes |
|---|---|---|---|---|
| Adafruit 3.7 V 1200 mAh protected LiPo, product **#258** | [adafruit.com/product/258](https://www.adafruit.com/product/258) | $9.95 | Not recorded as ordered | JST-PH connector. Charge at ≤500 mA. Continuous discharge limit 1.2 A; the Oda Cafe notes say final system-current suitability "remains to be confirmed." 62 × 34 × 5 mm, 23 g. |
| Adafruit BQ24074 charger, product **#4755** | [adafruit.com/product/4755](https://www.adafruit.com/product/4755) | $14.95 | Not recorded as ordered | Ships set to 1000 mA; **solder the 500 mA jumper** for this cell. Charge time about 2.5–3 h [est]. |
| Pololu S13V10F5 5 V regulator, product **#4083** | [pololu.com/product/4083](https://www.pololu.com/product/4083) | $9.95 | Not recorded as ordered | This was the Oda Cafe plan (battery/charger LOAD → 5 V → ESP32 onboard 3.3 V LDO). The Nov 18 plan **recommends replacing or joining it with the S7V8F3** below. 12.1 × 8.9 × 4.2 mm. 10–20 mA idle, no enable pin. |
| Pololu S7V8F3 3.3 V regulator, product **#2122** | [pololu.com/product/2122](https://www.pololu.com/product/2122) | $9.95 | Not recorded as ordered; this is the recommended buy | 2.7–11.8 V in, SHDN pin, under 0.1 mA idle. Estimated runtime ~7 h vs ~4.5 h on the 5 V chain. |
| ATTEND 303D-L186F020, puck-side magnetic charging connector | [DigiKey](https://www.digikey.com/en/products/detail/attend-technology/303D-L186F020/27545561) | $9.04 | Not ordered. As of 2026-11-18: 0 in stock, 12-week lead time on DigiKey | IP67, 4 mm pitch |
| ATTEND 303D-L186M020, charger-side magnetic connector | [DigiKey](https://www.digikey.com/en/products/detail/attend-technology/303D-L186M020/27545511) | $9.97 | Same backorder situation | |
| ATTEND 303-0011 O-ring | [DigiKey](https://www.digikey.com/en/products/detail/attend-technology/303-0011/27545506) | $0.37 | As of 2026-11-18, the build plan said this O-ring was in stock | Only useful with the ATTEND pair |
| Reed switch + magnet, 10 kΩ NTC, 1 A PTC | **unknown** specific listings | about $5–7 [est] | Not recorded as ordered | For a sealed magnet on/off on the S7V8F3 SHDN pin, temperature sense, and a battery fuse |
| Alternative charging port: generic IP67/IP68 2-pin magnetic pogo, or a Qi receiver coil into the BQ24074 | **unknown** specific listings | **unknown** | Idea only | Suggested because the ATTEND parts are backordered |

ATTEND pair + O-ring was recorded as **$19.38** together.

### Tools and consumables mentioned but not fully tracked

| Item | Status | Notes |
|---|---|---|
| Multimeter | In hand (AstroAI AM33D, arrived by 2026-11-18) | Called essential so the team does not fry parts |
| Flux, solder wick, 22 AWG wire | **unknown** whether already owned | Phase 1 buy estimate about $20–30 |
| Wire strippers, flush cutters, flux pen/syringe, rosin-core solder | Documented as "don't need it now but good for future"; ownership **unknown** | The soldering station kit already includes some solder and a sucker |
| 470 µF low-ESR caps (ESP32 rail) and 100 µF (MT3608 input) | Not recorded as ordered | Phase 4 estimate about $1–5 |
| Coax / extra shielded cable | Buy only if transducer leads are extended past about 10 cm | OpenEcho note: longer leads should use coax. **Do not** tie the shield to circuit ground; the terminal labelled GND is a drive output. |
| Puck v1 materials (PETG/ASA, O-rings, marine epoxy, silica gel, eyelet) | Not started | Estimate about $25–50 |

### Links considered but not used for the actual buy

- Addicore MT3608: [addicore.com/products/mt3608-step-up-adjustable-dc-dc-switching-boost-converter](https://www.addicore.com/products/mt3608-step-up-adjustable-dc-dc-switching-boost-converter). Nick's cheaper option; held, then the Amazon 5-pack was purchased instead.
- The Google Doc's older 12 V search link (`B0GV3KZPZ5`) is not the verified dad-list item.

## Rough remaining spend

For a sealed, working v1, the Nov 18 plan estimated about **$90–130**, mostly power parts and the puck. That figure is an estimate and does not include items already in hand.
