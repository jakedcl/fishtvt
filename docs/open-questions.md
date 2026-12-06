# Open questions and gaps

Items the team still has to check or fill in. Nothing below was invented as an answer.

## Check by hand, on the hardware

- Read the OpenEcho silkscreen and confirm it says `ver: 002 2025-05-02`. v003 is a different board (onboard boost, 3-pin transducer terminal).
- Inspect J1, J4, and JP1–6 and list which through-hole parts JLCPCB actually soldered.
- Measure and weigh the transducer. Record cable type and which lead is which. The Bobber Stuff doc lists Ø42 × max 30 mm tall from a Neumi post, not from Alibaba; the Nov 18 plan still says to measure before designing the puck.
- Measure the Hosyond ESP32-S3 board, the AITRIP MT3608 board, the Adafruit BQ24074 (when it arrives), the ATTEND O-ring (if used), and transducer-cable strain relief.
- After soldering, remeasure assembled shield height.
- Confirm which USB-C port on the Hosyond board is the UART flash port [unverified in the plan].
- If feeding the ESP32 3V3 pin directly, check the board's VBUS / back-feed path before also plugging in USB.
- Measure real current and runtime with the AM33D in series, and replace the [est] figures in the power budget.
- Do an early Wi‑Fi-over-water test: a bare ESP32 in a zip bag on a foam float, walked away from with a phone.

## Status the record cannot settle

- Whether soldering of the main shield has actually started. A 2026-10-30 shared journal note said soldering had begun; the 2026-11-18 checklist still had Phase 1 unchecked and said nothing was done yet.
- Whether flux, wick, 22 AWG wire, wire strippers, and flush cutters are already on hand.
- Whether any battery, charging, or regulator parts were ordered after 2026-10-12. There is no later record of an order.
- Which 12 V supply arrived (white B09J25Y4LW vs black B09J25NPPB), and whether the shipped unit matches the verified dad list rather than the older Google Doc search link.
- Whether the Oda Cafe "system-current suitability remains to be confirmed" note on the 1200 mAh / 1.2 A cell has been closed out. The Nov 18 budget still uses estimates (SoftAP average 130 mA, TX peaks under the 1.2 A limit on the recommended chain).

## Facts only the team can fill

- Who paid for the soldering station ($50) and the Elegoo kit ($60), both shipped to Tom.
- Who ultimately paid for the ~$62 Amazon dad order (dad vs reimbursement).
- Exact JLCPCB invoice total, order date, and order number for the 3 boards (~$70 is the recorded figure).
- ASIN or store listing for the YIHUA 926 III soldering station.
- Formal team roles going forward, and Tom and Nick's last names / contact details if those should live in this knowledge base.
- Charging-port choice now that ATTEND F/M connectors are backordered: wait, generic magnetic pogo, or Qi coil.
- Whether to buy the S7V8F3 only, or still buy the S13V10F5 as well.
- Contents of any ChatGPT (or other) threads that were never pasted in. Those are not in this knowledge base. If they matter, export or paste them and fold in what's worth keeping.

## This knowledge base does not include

- Live inventory of Jake's workbench beyond what was recorded in chats, memory, and the Google Doc.
- Any edits to the Google Doc (it was read only).
- Code in the fishtvt repo (there is no firmware or app code there yet).
- A commit or push of these files to GitHub (deliberately not done).
