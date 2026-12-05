# Manufacturer-source measurement audit — 7 November 2026

**Result: the existing cut dimensions accommodate both checked nominal card sizes. No resizing of the cutting patterns is required. Card thickness, stock thickness, adhesive behavior and retrieval remain unverified physically.**

## Official evidence

1. [Bicycle official 2025 Originals catalogue, printed page 14 / PDF page 1](https://de.bicyclecards.com/wp-content/uploads/sites/2/EU2024RETL002_RetailCat25_DE_ES_LowRes_Originals.pdf). The card-size icon lists **63 × 88 mm** beside Rider Back Standard Index 2-Pack and the other displayed Rider Back products. The page was visually inspected, including its product labels. The nearby **65 × 92 × 18 mm** measurement is labelled “Faltschachtel”: the tuck box, not a card. No card-thickness or manufacturing-tolerance value is supplied there.
2. [Copag USA, Copag Paper Single Deck](https://www.copagusa.com/collections/all/products/copag-paper-single-deck). The manufacturer lists poker cards as **2.5 × 3.5 inches**, exactly **63.5 × 88.9 mm** after conversion. This supports the larger design envelope; it is not a Bicycle-specific specification.
3. [Bicycle official custom-printing information](https://bicyclecards.com/custom-printing/). The manufacturer describes controlling stock attributes including thickness, but does not give a numerical standard-card thickness on this page. This does not verify the model's 0.32 mm assumption.

The two nominal sizes differ numerically; do not label them exact conversions of one another or infer cutting tolerances from the difference. I previously described 63.5 × 88.9 as the Bicycle size using a retailer listing. That statement is corrected here. Neither catalogue dimensions nor this audit measures the user's particular deck.

## Fit calculations (millimetres)

| Check | Bicycle published 63 × 88 | Larger model envelope 63.5 × 88.9 |
|---|---:|---:|
| Clear compartment width: 72 − 3 − 3 | 66 | 66 |
| Total lateral clearance | 3.00 | 2.50 |
| Clearance on each side when centred | 1.50 | 1.25 |
| Card bottom / floor top | 6 | 6 |
| Card top | 94 | 94.9 |
| Card protrusion above 82 mm divider body | 12 | 12.9 |
| Lowest 100 mm tab above card top | 6 | 5.1 |

The top is open. The 76 mm U-frame height is not a closed 76 mm-tall cavity: its rails support the card from y=6 to y=76, giving 70 mm of side support. Cards extend above these rails and above the divider body. Their full height therefore fits geometrically without bending.

## All construction dimensions

| Item | Dimension / calculation | Status |
|---|---|---|
| Divider body | 72 × 82 mm | Proposed geometry, checked |
| Divider thickness | 0.30 mm | Material assumption, not measured |
| Tab width | 20 mm | Checked against each polygon |
| Tab start x | 2, 26, 50 mm | Leaves 2 mm outer margins and 4 mm column gaps |
| Tab top heights | Left 100,105,110,115,120; centre/right 100,105,110,115 | Nominal 5 mm steps; checked |
| U-frame | 72 × 76 mm; rails 3 mm; bottom 6 mm | Checked against outline and solid |
| Finished bonded gap | 1.20 mm | Fabrication target, includes adhesive |
| Card thickness | 0.32 mm | Assumption only; not verified by the official sources |
| Two-card depth allowance | 1.20 − 2 × 0.32 = 0.56 mm | Conditional on assumed thickness |
| Divider front-to-front pitch | 0.30 + 1.20 = 1.50 mm | Checked across all 13 gaps |
| Bare total thickness | 14 × 0.30 + 13 × 1.20 = 19.80 mm | Nominal calculation; no double-counting cards inside gaps |
| Bare envelope | 72 × 120 × 19.80 mm | Checked |
| Tape thickness | 0.15 mm | Assumption only |
| Wrapped envelope | 72 × 120.15 × 20.10 mm | Idealized; excludes bend bulges, adhesive swelling and flex |
| Tape blank | 72 × 43.8 mm | Nominal zero-thickness development, not a verified finished wrap length |
| Tape bends | 12 and 31.8 mm from one end | Nominal sections: 12 / 19.8 / 12; fit around measured stack |
| Exterior overlaps | 12 mm on front and rear | Design choice; no pocket mouth is taped shut |
| Parts inventory | 28 dividers + 26 spacers + 2 tape patterns | Complete pair, all checked |
| Printed sheets | A4 210 × 297 mm at 100% | CSS and SVG physical dimensions checked |
| Calibration rulers | 50 mm horizontal and vertical | Actual rendered path lengths checked under print CSS |

The rigid 3D model depicts three tape faces meeting at sharp corners. It does not simulate a continuous tape bend, its neutral axis, compression or bend allowance. Real tape should be fitted over the actual stack and trimmed; the 43.8 mm blank is nominal. No precision fold or bond-strength claim follows from it.

## Tolerances and remaining limits

No manufacturing-tolerance figure was found in the cited product sources. The existing fabrication budget is an independent proposed scenario: 65.5 mm minimum opening with a 63.8 mm card leaves 1.7 mm total width clearance; 1.10 mm finished gap with two 0.35 mm cards leaves 0.40 mm total depth clearance. These are not Bicycle guarantees.

A 100 mm tab provides at least 5 mm above a card only when floor height plus card height is at most 95 mm. With the nominal 6 mm floor, that means card height ≤89 mm. Cutting errors can reduce the nominal 5 mm steps between tabs. Do not claim a guaranteed 5 mm tactile exposure after fabrication.

Corner radii were not supplied by the cited sources. The model uses an unrounded rectangular card envelope, conservatively checking the full width and height. Actual card bending, edge wear, glue intrusion, surface friction and selective two-card retrieval are outside dimensional validation.

Measure the actual deck: width and height of several cards, then the thickness of a counted stack divided by the number of cards. Also test the actual two-card pair in a cured sample compartment. Measure every printed sheet's calibration marks before cutting. These checks are still NOT RUN physically.

## Reproducible verification

`npm run build` regenerates the HTML/SVG artifacts and runs geometry, solid, packing, browser and printing checks. `npx tsc --noEmit` checks TypeScript. Manufacturer references live in `src/data/card-references.ts`; computed measurements in `output/measurement-audit.json`.

The viewer's Measurements tab presents the source distinction and calculations. Existing PDFs remain historical snapshots and were not regenerated.
