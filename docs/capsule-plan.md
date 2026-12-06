# fishtvt capsule plan (prototype housing)

Drafted 2026-12-05 (America/New_York) from the repo docs (`README.md`, `docs/architecture.md`, `docs/build-plan.md`, `docs/technical-facts.md`, `docs/bill-of-materials.md`, `hardware/`). This is a plan only. It has not been added to the repo.

Written for Jake, Tom, and Nick. Jake is newer to hardware, so this stays blunt and step-by-step. Numbers marked **[repo]** are already in the knowledge base. Numbers marked **[est]** or **[unverified]** still need a tape measure and a kitchen scale before anyone cuts a final hole.

**Do this first, before buying housing parts:** measure and weigh the transducer, then measure the assembled OpenEcho shield (headers and screw terminal included) and the Hosyond ESP32-S3 board. The repo still lists those as open questions. The sizes below are good enough to buy prototype parts, not to freeze a 3D model.

---

## 0. The short version

You cannot fit this build into a Deeper-sized tennis ball. The OpenEcho shield is about 69 × 53.8 mm, and a Deeper Start / PRO+ 2 is only about 65 mm across. Prototype 1 should be a short **3-inch PVC can**: cheap, openable, and ready this week from a hardware store. It will be taller and heavier than a Deeper, but it will still float, sit upright, and cast on a medium or heavy spinning rod for shorter distances. A 3D-printed puck comes next, once the seal and layout are proven. A custom smaller driver board is what it takes later if you want something close to Deeper size and weight.

The transducer face must sit in the water, pointing straight down, with no air gap. The lead labelled **GND is not ground**. It is a driven output (OUTB). It must never touch circuit ground or any metal. The shell must not be metal or carbon fiber, and the ESP32 antenna must sit in the dry top, above the waterline, or the phone link dies.

For prototype 1, do not cut a charging hole. Use a threaded lid above the waterline, open it, and plug USB-C into the charger board inside.

---

## 1. Form factor, size, and weight

### What you're packing

| Part | Size | Weight | Source |
|---|---|---|---|
| OpenEcho TUSS4470 shield v002 | 69 × 53.8 × 1.6 mm PCB. Remeasure height after headers and the transducer terminal are soldered. | not recorded | **[repo]** `docs/architecture.md` |
| Hosyond ESP32-S3 N16R8 (PCB Wi-Fi antenna, 2× USB-C) | Typical boards like this are about 57 × 28 mm PCB, about 64 × 29 × 13 mm overall, about 11 g. **Measure yours.** | **[unverified]** for this exact Hosyond board | common N16R8 dual-USB-C footprint |
| Wuxi Lianhui LH-SS200-02A, 200 kHz, 14° beam | About Ø42 × 30 mm tall, from a Neumi post, not from the Alibaba listing. **Measure and weigh it.** | **[unverified]** | **[repo]** |
| Adafruit LiPo #258, 3.7 V 1200 mAh | 62 × 34 × 5 mm | 23 g | **[repo]** / Adafruit |
| Adafruit BQ24074 charger #4755 | About 38 × 33 mm; taller if you leave the DC jack on (about 13 mm) | about 10 g **[est]** | Adafruit fab print |
| Pololu S7V8F3 #2122 | 11 × 17 × 3 mm | 0.6 g | Pololu |
| AITRIP Type-C MT3608 (already in hand) | Typical boards are about 30 × 17 × 6 mm. **Measure yours.** | a few grams **[est]** | common Type-C MT3608 footprint |
| Jumpers, XT30 leads, tape, desiccant, ballast | — | budget 30–80 g **[est]** | — |

The shield is the problem child. It is Arduino-Uno shaped, and it is not stacked on the ESP32; the two boards sit side by side and get jumpered. That needs more floor space than a single stacked pair.

### How this compares to a Deeper

Official and product-sheet numbers, not guesses:

| Unit | Size | Weight | Notes |
|---|---|---|---|
| Deeper Start | About 60 × 65 × 65 mm | 60–65 g | 50 m Wi-Fi, 6 h battery |
| Deeper PRO / older PRO+ | 65 mm diameter | about 100 g | 100 m Wi-Fi |
| Deeper PRO+ 2 | 65 mm diameter | 90–92 g | official sheet: 65 mm, 90 g |
| Deeper CHIRP+ 3 / 4 | not listed as larger on the compare page | 94 g | still a small puck |

A 65 mm Deeper shell is smaller than the 69 mm shield in one direction, and that is before walls, wires, the charger, or the Ø42 mm transducer. **The Uno-sized shield will not fit in a Deeper-sized puck.** You can still build a castable bobber. It will just be a bigger float until you make a smaller board.

### Recommended shape

Think of a short, fat can, not a tennis ball and not a long pipe.

```
              fishing line
                    |
                 [eyelet]          <-- tie point at the top center, near the waterline
              ______|______
             /  orange lid  \      <-- threaded or O-ring lid, stays above water
            |  ESP32 antenna |     <-- PCB antenna in the dry top, no metal around it
            | charger, boost |
            | OpenEcho board |
     ~~~~~~~|~~~~~~~~~~~~~~~~|~~~~  waterline, about 1/3 of the way up
            | LiPo + ballast |     <-- heavy stuff low, so it self-rights
            |   transducer   |     <-- face in the water, flush or a hair proud, no air
             \______•_______/
```

**Prototype 1 (3-inch PVC can)**

- Outside: 3.5 in (88.9 mm) diameter. That is standard 3-inch Schedule 40 / DWV pipe.
- Inside: about 3.07 in (77.9 mm). The 69 mm shield fits across the tube with a few millimeters to spare. Put the 53.8 mm side next to the battery so the pack can sit beside the board, not only on top of it.
- Height: about 140–180 mm (5.5–7 in) once you include the bottom cap, a short pipe stub, and the threaded cleanout lid. Cut the pipe after you dry-fit the boards. Shorter is better for casting.
- All-up weight target: **300–450 g**. PVC is heavy. If it lands over 500 g, cut the pipe shorter, use less ballast, or move on to a printed shell. **[est]** until everything is on a scale.
- Castability: this will not fly like a 65 g Deeper Start. Treat it like a large slip bobber or a 3/4–1 oz lure. Use a medium or medium-heavy spinning rod and at least 10–15 lb line. Expect shorter casts, maybe 20–40 m **[est]**, which is still in the same neighborhood as the Wi-Fi estimate for a low antenna (about 40 m at 5 cm above water, **[repo]**).

**Printed v1.5 target (after PVC proves the layout)**

- About **100 mm diameter × 100–110 mm tall**.
- All-up weight **250–350 g**.
- A 250 g float in a 90 mm puck sits about 4 cm deep **[repo]**. A 100 mm puck with 30–50% reserve buoyancy should keep the antenna well above the water, even in chop.

**V2 target (needs a smaller custom board)**

- About **75–85 mm diameter**, under **200 g**, closer to a Deeper in the hand. Not possible with the current Uno-sized shield.

### Does the Uno-sized shield fit?

- **Yes**, in a 3-inch PVC can or in a printed puck about 100 mm across.
- **No**, in a 65 mm Deeper-style shell.
- Keep the current shield for prototype 1 and the first printed puck. Plan a smaller custom TUSS4470 board only if you later care about long casts and pocket size. Do not block the first capsule on that board.

---

## 2. Build options

### A. 3D print in PETG or ASA

**Pros:** lightest custom shape, you can put the antenna in a thin plastic top, the transducer well, the lid groove, and the line eye exactly where you want them. Best path for a castable puck.

**Cons:** FDM prints are porous. Layer lines wick water. You must design an O-ring gland correctly, print with 4+ perimeters, and coat the outside. You also need a printer or a print service, and a first print often needs a second try.

**Sealing a print:**

- PETG is the easy first plastic. It is tougher than PLA and does not mind water as much. ASA is better in sun and heat, and a bit more annoying to print.
- Do not use carbon-fiber or metal-filled filament. It can block Wi-Fi and it can give the transducer's OUTB lead a metal path to grab.
- Print 4 or more perimeters, 100% infill around the O-ring groove, threads, and transducer well, and no infill gaps in the outer wall.
- Coat the outside with a brush-on epoxy (Smooth-On XTC-3D is the usual one) or a thin coat of laminating epoxy. One or two coats, then a leak test before any electronics go in.
- PLA is fine for a dry fit mockup, not for the water housing.

### B. Off-the-shelf waterproof boxes or float shells

**Pros:** a gasketed box (Pelican micro, an IP67 project box, a dry box) is already a lid with a seal. Good for a dock or boat test this weekend.

**Cons:** most boxes are rectangular, so they tumble when you cast and they sit ugly in the water. Ready-made fishing-float shells rarely have a flat well for a Ø42 mm transducer. You still have to cut a clean hole and seal it.

Use a box only as a bench or dock stand-in, not as the castable bobber.

### C. PVC or acrylic tube with end caps

**Pros:** you can buy it today, it is cheap, you can open it, and 3-inch pipe is a known DIY underwater-housing trick (the Cave Pearl Project has used PVC caps and O-rings in real water for years). PVC is also non-metal, so it is safe around the transducer leads and the antenna.

**Cons:** heavier than a print. A threaded plumbing cleanout is made for drain pipes, not for 10 m of depth. For a floating bobber whose lid stays above the water, that is good enough if you leak-test it. Acrylic looks nicer but costs more and needs acrylic cement, which is less beginner-friendly.

**3-inch PVC dimensions:** Schedule 40 / DWV is 88.9 mm outside, 77.9 mm inside. That is the smallest common pipe the 69 mm shield can actually enter.

### Recommended first prototype (fast and cheap)

**3-inch PVC can, this week, no printer required.**

Buy a 2 ft stick of 3-inch PVC DWV/Sch 40, a 3-inch slip cap for the bottom, and a 3-inch cleanout adapter with plug for the top. Dry-fit everything at the store. The slip cap gets glued on and becomes the transducer well. The cleanout plug is the lid. Keep that lid in the dry half, above the waterline, so it only has to beat splashes, not hold deep pressure.

Cost for the shell parts is about $30–40 at Home Depot or Lowe's, before paint and epoxy. You can have a leak-testable body the same day.

### V2 path

1. Prototype 1 PVC can: prove waterproofing, packing, ballast, and Wi-Fi with the lid closed.
2. Printed PETG/ASA puck, about 100 × 100–110 mm, O-ring lid, coated outside, same internal layout. This is the first version that is actually nice to cast.
3. Optional later: a smaller custom driver board, then a 75–85 mm shell that starts to feel like a Deeper.
4. Only after OTA works and the leak tests pass should you commit to a glued-shut cosmetic shell.

You can start a simple CAD model of the printed puck now, in parallel, but do not wait on a printer to do the first water test.

---

## 3. Transducer mounting (200 kHz)

The face has to touch water. A trapped air bubble, or a layer of air behind a plastic window, will kill a 200 kHz ping. Point it straight down, centered under the weight, because a tilt of more than about 5° walks the 14° beam off the bottom **[repo]**.

### Option 1: Through-hull, face in the water (recommended)

Cut a hole in the bottom cap just big enough for the transducer body. Set the face flush with the bottom, or a millimeter proud. Seal around the body with marine epoxy putty, not around the face. Leave the face clean.

**Pros:** best acoustic path, full range, matches how this transducer is meant to be used.  
**Cons:** you have cut a hole under the waterline, so the seal has to be right. You get one good try with a permanent epoxy. Practice the fit on a scrap cap if you want a rehearsal.

### Option 2: Potted into the bottom

Same idea, but you bed the whole lower housing in epoxy in a well, so the body is locked in and only the face is exposed.

**Pros:** very strong, good strain relief if you also strain-relieve the cable inside.  
**Cons:** almost permanent. A botched potting job can bury the face or soak the cable jacket. Measure twice, and keep epoxy off the face.

### Option 3: Shoot-through (no hole, ping through the plastic)

This is how some boat "in-hull" 200 kHz transducers work: a thin, solid plastic window with **zero air**, usually coupled with epoxy or oil.

**Pros:** no hole under the water, so the hull stays simpler.  
**Cons:** at 200 kHz, even a few millimeters of PVC or PETG costs you signal. A 3-inch PVC cap is fairly thick, so you will lose range and maybe get extra ringing. Any air, paint, or foam in that path ruins it. Fine as a five-minute experiment on the bench. Do not count on it for the real bobber.

**Pick for prototype 1:** through-hull, face in the water, sealed with marine epoxy putty. Pot it more thoroughly in the printed puck once you like the fit.

**Cable rules:**

- Keep the leads short, under about 10 cm, or use coax. Do not tie a cable shield to circuit ground **[repo]**.
- Braid or black to the shield's top pin (labelled GND, really OUTB). Center or red to the bottom SIG pin. If the leads look the same, try both ways in water and keep the quieter one.
- No metal clamps, screws, or chassis touching those leads. PVC and epoxy are the right materials here.
- Add a simple strain relief inside (a zip tie around a glued peg, or a dab of epoxy on the jacket) so a yank on the transducer cannot pull the screw terminal.

---

## 4. Sealing, charging, vent, and desiccant

### Lid: O-ring vs glued shut

**Prototype 1:** a threaded cleanout plug on top, with PTFE tape on the threads, and the lid kept above the waterline. Optional: a thin rubber washer or O-ring under the plug shoulder if you can find one that sits flat. This is serviceable. You can open it, move wires, and swap the desiccant.

**Printed v1.5:** a real face or radial O-ring lid (silicone or EPDM, a little silicone grease). Aim for about 15–25% squeeze. This is the right long-term seal.

**Glued-shut shell:** only after firmware OTA works, charging works without opening it, and you are tired of lid leaks. A glued shell that fails means cutting it open. Do not start there.

Leak test every new body **empty**, with a paper towel or tissue inside, in a bucket for 30 minutes, then overnight if you can. If the tissue is damp, fix the seal before any board goes in.

### Charging without opening it

The planned ATTEND 303D magnetic pair (puck-side 303D-L186F020, charger-side 303D-L186M020, O-ring 303-0011) is still the nicest purpose-built option in the repo, but as of 2026-11-18 DigiKey had **zero stock and a 12-week lead**. Treat them as at risk. Do not stall the housing on ATTEND parts.

| Method | Verdict | Notes |
|---|---|---|
| Open the lid and plug into the BQ24074 USB-C | **Do this on prototype 1** | Zero extra hull holes. The lid is already above water. Charge at home, not in the lake. |
| Sealed USB-C panel jack with a tethered cap | Good v1.5 option | Put it in the dry lid, not under water. Caps get lost, so tether it. Only as good as the cap and the gland. |
| Generic IP67 magnetic pogo (2-pin) | Good v2 option while ATTEND is backordered | Panel-mount the waterproof half in the lid. Confirm pinout and polarity with a meter before it touches the charger. Feed 5 V into the BQ24074 input, not straight into the LiPo. |
| Qi wireless coil into the BQ24074 input | Best "no hole, no contacts" v2 idea | Fully sealed, nothing to corrode. Alignment and heat inside a closed puck are the catch. Do not charge in a hot car or in the sun. |

Charge the #258 cell at **500 mA or less**. Solder the 500 mA jumper on the BQ24074. Do not charge below 0 °C or above about 45 °C. A light-colored body helps. A 10 kΩ NTC on the charger is worth adding for outdoor use **[repo]**.

Also plan a **reed switch and a magnet** on the S7V8F3 SHDN pin so you can turn it off without opening the puck. That is a sealing issue as much as a power issue.

### Pressure vent and desiccant

A sealed can heats up in the sun and cools in the water. That pressure swing can suck a little water past a weak lid. Put a small **M12 screw-in waterproof breather vent** (ePTFE, sometimes sold as a "Gore-style" or IP68 enclosure vent) in the **dry lid**, not under water. Air can move; water should not.

Drop in a **silica gel packet** (1–5 g) every time you close it. Replace it when the color beads change, or every few trips. This fights condensation, not a leak. A leak still has to be fixed.

---

## 5. Buoyancy, stability, line, and color

**Float math, in plain English:** if the whole bobber weighs 400 g, it needs more than 400 cm³ of submerged volume or it sinks. In fresh water, 1 g of weight needs about 1 cm³ of displaced water. Leave **30–50% reserve** so waves do not bury the antenna **[repo]**.

Example from the repo: 250 g in a 90 mm puck floats about 4 cm deep. A 3-inch PVC can (88.9 mm outside) has a similar footprint. If prototype 1 comes in at 400 g, draft is roughly 6–7 cm **[est]** plus whatever the rounded cap adds. Still fine, as long as the ESP32 stays above that.

**Self-righting:**

- Heavy things low: transducer, battery, and extra ballast at the bottom.
- Light things high: ESP32 and antenna.
- Keep the can short and wide, not tall and skinny, or it will bob and tilt. If a 180 mm can feels tippy in a tub, cut it down or add a little foam under the lid.
- Add ballast last, in the tub, with tape-on fishing sinkers. Add a little, float it, check that it sits upright and the lid stays dry, then add more only if it is too tippy or too high. Do not glue ballast in until that looks right.
- Use the Elegoo GY-521 later to log tilt and ignore pings when it leans more than about 5° **[repo]**. That is software. The housing still has to be stable on its own.

**Line attachment:** a small stainless eye strap, pad eye, or heavy swivel, centered on the lid, close to the waterline height so a tug does not pull the can over. Do not tie to a side handle. Epoxy or screw the eye into the lid, then seal any screw holes. Check local fishing rules before clipping electronics to a line.

**Color:** make the top **bright orange or chartreuse** so you can find it. Deeper uses orange and black for a reason. Keep the body a **light** color overall so the LiPo does not bake. A white can with an orange lid is perfect. Avoid black.

---

## 6. Shopping list

Prices checked 2026-12-05 (America/New_York). Links below loaded unless noted. Amazon no-name listings go in and out of stock, so prototype 1 favors a hardware store, plus Adafruit, Pololu, and DigiKey.

You already have the OpenEcho shield, the Hosyond ESP32-S3, the LH-SS200-02A transducer, and the MT3608 boards. Do not buy those again.

### Already planned power parts (still needed)

| Item | Link | Price | Stock when checked | Notes |
|---|---|---|---|---|
| Adafruit 3.7 V 1200 mAh LiPo, #258 | [Adafruit](https://www.adafruit.com/product/258) or [DigiKey 1528-1838-ND](https://www.digikey.com/en/products/detail/adafruit-industries-llc/258/5054544) | $9.95 | Adafruit.com was out of stock. DigiKey showed 2,895 in stock at $9.95, ground shipping only (lithium rules). | 62 × 34 × 5 mm, 23 g, JST-PH. Charge at ≤500 mA. |
| Adafruit BQ24074 charger, #4755 | [adafruit.com/product/4755](https://www.adafruit.com/product/4755) | $14.95 | In stock | Solder the 500 mA jumper. |
| Pololu S7V8F3 3.3 V regulator, #2122 | [pololu.com/product/2122](https://www.pololu.com/product/2122) | $9.95 | Listed active, $9.95 | 11 × 17 × 3 mm. Use the SHDN pin with a reed switch later. |

Subtotal for the battery chain: **$34.85**, plus shipping.

### Prototype 1 shell (buy in person and dry-fit)

| Item | Link | Price when checked | Notes |
|---|---|---|---|
| 3 in. × 2 ft PVC DWV Sch. 40 pipe | [Home Depot, Charlotte PVC073000200HA](https://www.homedepot.com/p/Charlotte-Pipe-3-in-x-2-ft-PVC-DWV-Sch-40-Pipe-PVC073000200HA/100533056) | about $14 | You will cut a short stub. A 10 ft stick is wasted. |
| 3 in. PVC DWV slip cap (bottom) | [Home Depot, Charlotte PVC001161000HD](https://www.homedepot.com/p/3-in-PVC-DWV-Cap-PVC001161000HD/203393254) | about $11 | This becomes the transducer well. Buy a second one as a practice cut if you want. |
| 3 in. PVC DWV cleanout adapter with plug (lid) | [Home Depot, Charlotte PVC-00105X-1000](https://www.homedepot.com/p/Charlotte-Pipe-3-in-PVC-DWV-Fitting-Cleanout-Adapter-with-Cleanout-Plug-PVC-00105X-1000/203944998) | about $13 | Threaded lid. Lowe's also carries the same style of 3-inch cleanout. Dry-fit on the pipe before you leave. |
| PVC primer and cement | Hardware store | about $10–15 | For the bottom cap and the cleanout adapter only. Do not glue the plug. |
| PTFE thread tape | Hardware store | about $2 | On the cleanout plug threads. |
| J-B Weld WaterWeld 2 oz epoxy putty | [Home Depot, 8277](https://www.homedepot.com/p/J-B-Weld-2-oz-Waterweld-Epoxy-8277/202528473) | about $7 | For the transducer through-hull. An Amazon listing for the same stick was unavailable when checked; the hardware-store one is the safer buy. PC-Marine putty is a backup. |
| Silica gel packets, 1–5 g | Hardware store, camera shop, or a small Amazon desiccant pack | about $6–8 | One or two packets per close-up. |
| Stainless eye strap or small pad eye | Hardware store marine / "stainless eye strap" | about $5–8 | Line tie, centered on the lid. |
| Fluorescent orange spray, plus any white primer you need | Hardware store | about $7 | Paint the lid or the top third. Keep the body light. |
| Egg sinkers or split shot for ballast | Tackle shop or Walmart | about $5–8 | Add in the tub, last. |
| Closed-cell foam scraps | A cheap kneeling pad, yoga-mat offcut, or pipe insulation | about $5 | Wedges the boards so they cannot rattle, and adds a little reserve buoyancy high up. |
| M12×1.5 waterproof enclosure vent | Search DigiKey or a hardware/electronics shop for "M12 x 1.5 IP68 breather vent" | about $8–15 for a small pack **[est]** | Screw it into the dry lid. Skip this on the very first leak-test cap if you want, then add it before electronics. Several Amazon vent listings were unavailable when checked, so do not count on a random ASINs staying live. |

Prototype 1 hardware-store bag: about **$70–90**, or about **$40** if you already have paint, tape, and sinkers. Plus the $35 battery chain when you are ready to go cordless.

### Buy later, not for the first can

| Item | Link / where | Price | When |
|---|---|---|---|
| ATTEND 303D-L186F020 + 303D-L186M020 + 303-0011 O-ring | [F](https://www.digikey.com/en/products/detail/attend-technology/303D-L186F020/27545561), [M](https://www.digikey.com/en/products/detail/attend-technology/303D-L186M020/27545511), [O-ring](https://www.digikey.com/en/products/detail/attend-technology/303-0011/27545506) | $19.38 together, as last recorded | Only if they come back in stock. 12-week lead as of 2026-11-18. |
| Generic IP67 2-pin magnetic pogo, panel mount | DigiKey / a vendor listing you can confirm is in stock | about $10–20 **[est]** | Printed puck, if ATTEND is still out. Meter the polarity first. |
| Qi receiver coil, 5 V out | Adafruit or similar 5 V Qi receiver | about $10 **[est]** | V2 fully sealed charging. |
| IP67 USB-C panel jack with a tethered cap | A panel-mount USB-C with a sealing cap, confirmed in stock before you buy | about $10–15 **[est]** | Printed-puck lid. One Amazon IP67 USB-C jack checked today was unavailable. |
| PETG or ASA filament, O-ring, silicone grease, XTC-3D or laminating epoxy | Print shop or Amazon / Smooth-On for XTC-3D | about $25–50 **[est]**, matches the repo puck-materials estimate | V1.5 printed puck. |
| Reed switch, magnet, 10 kΩ NTC, 1 A PTC | about $5–7 **[est]**, as in the BOM | — | Sealed on/off and battery safety, with the power parts. |

Do not buy a metal or carbon box. Do not buy a 2-inch tube; the shield will not fit.

---

## 7. Prototype 1 build checklist

Do these in order. If a step fails, stop and fix it. Do not jump ahead to "put the expensive boards in the can."

### A. Measure, then buy

1. Weigh and measure the transducer (diameter, height, cable length). Photograph both leads and label which one you used as SIG and which as "GND"/OUTB.
2. Measure the assembled shield, including headers and the screw terminal. Measure the ESP32 and one MT3608.
3. At Home Depot or Lowe's, dry-fit 3-inch pipe, the slip cap, and the cleanout adapter with plug. The shield should drop in with room for wires. Buy the list in section 6.
4. Order the LiPo (DigiKey if Adafruit is still out), the BQ24074, and the S7V8F3 if those are not already on the way.

### B. Make the empty shell

5. Cut a short pipe stub, about 80–100 mm to start. You can go shorter later; you cannot uncut.
6. Deburr the cuts with sandpaper. Dry-fit cap, pipe, and cleanout adapter.
7. Solvent-weld the bottom slip cap and the cleanout adapter to the pipe, following the primer/cement instructions. Leave the plug unglued. Cure as the can says, usually hours, not minutes.
8. Wrap PTFE tape on the plug threads. Close it firmly, not with a giant wrench.
9. **Leak test, empty:** tissue inside, lid closed, sit it in a bucket for 30 minutes, then longer if you can. The outside of the can can be wet. The tissue must stay dry. If it is damp, find the leak (usually threads or a cement gap) and fix it before cutting the transducer hole.

### C. Transducer hole

10. Mark the center of the bottom cap. Cut a hole just large enough for the transducer body. Go slowly. A step bit or a series of bigger holes is safer than one huge aggressive cut.
11. Dry-fit the transducer so the face is flush or slightly proud. The body should not rattle, and the face must be fully exposed, with no plastic lip in front of it.
12. Clean the PVC and the transducer body (not the face) with isopropyl alcohol. Bed it with WaterWeld or PC-Marine. Keep putty off the face and out of the cable jacket end. Shape a fillet on the outside and a fillet on the inside.
13. Strain-relieve the cable inside. Cure fully (WaterWeld is typically many hours; read the pack).
14. Leak test again, still with no electronics. Tissue inside. If this test fails, stop. Do not "just try it in the lake."

### D. Paint, line, vent, foam

15. Paint the top orange and keep the body light. Mask the transducer face completely.
16. Fit the eye strap on the lid. Seal any screw holes.
17. Add the M12 vent in the lid if you have it, on the dry side.
18. Cut foam wedges so the boards will sit still and the ESP32 will sit high, antenna up.

### E. Pack it (only after the wet tests are dry)

19. Wire the electronics on the bench first, and confirm it still pings and still serves the phone page. Flash OTA while you can still reach the USB ports easily.
20. Put desiccant in. Pack transducer connections, then battery and ballast low, then the shield, then the ESP32 at the top with the PCB antenna toward the lid and away from the battery pack.
21. Keep the transducer "GND"/OUTB lead away from every ground wire, screw, and other metal.
22. Close the lid. Float it in a tub. Check that it sits upright, the lid stays above water, and the antenna is in air. Add or move ballast until it does. Then, and only then, consider a light glue or tape to keep the ballast from sliding.
23. Join **fishtvt**, open the phone page, and dunk the transducer end in the tub. You are still inside the blind zone in a shallow tub; you are checking that it still pings and that the Wi-Fi holds with the lid closed.
24. After the tub, dry the lid threads, crack it open, and check the tissue or desiccant for any hint of water.

### F. First outside test

25. Take it to water at least 1 m deep (a dock, pond, or pool). The blind zone is about 80–100 cm, so a 12-inch jar or a shallow tub cannot show a real bottom.
26. Charge it at home by opening the lid and plugging into the BQ24074. Do not make a charging hole until this can has stayed dry for a few trips.
27. Weigh the finished can, measure its draft, and write both numbers down for the printed-puck CAD.

---

## 8. What to write down after prototype 1

These numbers are what the printed puck needs, and the repo still does not have them:

- Transducer diameter, height, weight, and cable type
- Assembled shield height and weight
- Hosyond board size and weight
- Finished can weight, draft, and whether it self-rights in chop
- Any leak, Wi-Fi drop, or tilt problem

Once those are in hand, v1.5 is a 100 mm PETG/ASA puck with an O-ring lid, the same through-hull transducer well, the antenna in the dry top, and a charging port or Qi coil so you can stop opening it.

