# Pocket index / cardstock prototype R1

A reproducible fabrication study for two 26-card indexes. Open `index.html` for the interactive layer viewer. The complete SVG guide, eight A4 template sheets, cut list and 52-card mapping are embedded in `index.html`, alongside the interactive solid 3D assembly. Use the section buttons to browse everything in the viewer. This is a geometrically checked prototype, **not a physically validated or performance-ready index**.

## Loading and layout choices

Use **Loading & layouts** to select 1 × 52, 2 × 26, or 4 × 13. Every module has 14 dividers and 13 rank gaps. Select a rank to see its actual cards spread front-to-back between the two named divider sheets. **Inspect this gap in 3D** isolates those two dividers, the spacer and the cards. Module selection changes the suit labels in the solid model. Layout selection synchronizes the loading view, 3D model and packed parts.

| Layout | Suit order per module, front to back | Cards per gap | Finished spacer | Bare depth per module |
|---|---|---:|---:|---:|
| 1 × 52 | A: H, C, D, S | 4 | 1.90 mm | 28.9 mm |
| 2 × 26 | A: H, C; B: D, S | 2 | 1.20 mm | 19.8 mm |
| 4 × 13 | A: H; B: C; C: D; D: S | 1 | 0.90 mm | 15.9 mm |

The accepted **working card-thickness assumption is 0.32 mm**; divider cardstock remains 0.30 mm. These are design inputs, not a universal paper specification. Finished spacer thickness includes adhesive. All three layouts use the same cutout shapes, but divider/spacer quantities and band lengths change. The printed patterns state the selected spacer thickness and tape dimensions.

These are alternative builds. Glued modules are not detachable or convertible by pulling them apart: reconfiguration requires rebuilding with matching spacers, reinforcement and extra dividers. The 52-card build has four cards sharing each gap; selecting an inner card is particularly uncertain. The 13-card modules have only one card per gap and therefore no same-gap suit selection. No layout is physically performance-validated.

The illustrated assembly guide, reusable master inventory and historical audit retain their original 2 × 26 reference quantities and are labelled accordingly. Use Print parts for the selected layout’s complete fabrication set.

## Packed parts for printing

Open `parts.html`, or the viewer's **Print parts** tab. This is the complete cut-every-piece layout, not the reusable-master set. The default one-pair batch includes 28 dividers, 26 U-frame spacers and 2 tape-band patterns across **12 A4 sheets**. Two pairs fit on **24 sheets**; three on **35 sheets**. Choose 1–10 pairs to prepare a larger run. The packing algorithm groups materials and combines the last spacer and tape-pattern pages when they fit and checks labels, outlines and margins for overlap.

Print at **100% / actual size**, A4 portrait, single-sided, one document page per physical sheet. Disable fit-to-page and browser headers/footers. Both 50 mm calibration rulers must measure correctly before cutting. Black solid lines are cut boundaries, brown dashed lines are tape folds, and pale shaded areas mark U-frame bonding footprints. **Dividers do not fold.** D00 bonds on its rear, D13 on its front, and intermediate dividers on both faces. U-frame centres are waste, open to the top.

The `parts.html` file is standalone, with the layout and batch controls embedded. **Download SVG sheets** produces a ZIP of individual true-size SVG sheets for the selected batch. The default batch's SVG sheets also live in `output/parts-svg/`. No PDF is required or generated.

Plain printer paper is a cutting/tracing pattern; it is not automatically thick enough for a functional part. Transfer the patterns to the specified cardstock/board/tape, or print directly only if your printer supports the required stock. Preserve the pair/index/part IDs, cut on line centres, and verify the bonded spacer thickness before making the full batch.

## True 3D viewer

The assembly pane uses Three.js/WebGL with closed, extruded meshes: 14 dividers at 0.30 mm thickness, 13 U-frames at 1.20 mm, 26 cards at 0.32 mm, and three exterior reinforcement faces. All meshes derive from `src/geometry/model.ts` through `src/geometry/solid.ts`. SVG drawings remain for the guide and cutting templates.

Drag to orbit freely, scroll or pinch to zoom, right-drag to pan; use Front, Rear, Side, Top or Reset view for reproducible angles. Cards, spacers and reinforcement can be hidden. The layer slider and exploded-view button operate on actual mesh positions. Reinforcement is hidden for partial/exploded assemblies.

Download 3D model exports the currently visible solids as GLB, with millimetres converted to metres. The viewer runtime is bundled inline in the HTML: it works from disk without a CDN or network connection, provided the browser supports WebGL. No friction, flex, glue behavior or retrieval simulation is implied by the solid model.

## HTML-first workflow

The viewer is the primary deliverable. All instructions and diagrams are inline HTML/SVG, with no PDF embed or PDF dependency. Select a section before printing; only that section prints. Use the SVG templates section for fabrication and verify the calibration square on the physical print. Individual SVG masters remain downloadable from Parts & card map. Existing PDFs remain under “Project notes and retained PDFs.”

## Deliverables

- `output/assembly-guide.pdf`: three illustrated instruction pages.
- `output/cutout-templates.pdf`: eight true-size A4 master sheets; each master appears once, with quantity to trace. This is not a nested print-every-piece set.
- `templates/svg/`: 14 divider masters + U-frame + reinforcement-band master, with physical millimetre dimensions.
- `output/cut-list.csv`: quantities for the complete pair.
- `output/card-map.csv`: all 52 card positions.
- `src/data/design.json`: generated dimensions and mapping.
- `output/screenshots/`: browser and independently rasterized PDF renders.
- `output/browser-validation.json`, `output/pdf-validation.json`: export checks.

## Run locally

Node 20+ and Google Chrome are required. Python 3 serves the optional local preview. No PDF toolchain is needed for normal development.

```sh
cd /Users/rahul.bhatt/personal/magic/pocket-index
npm ci
npm run build
npx tsc --noEmit
npm start
```

Visit http://localhost:4174. The viewer also works directly from disk. It has no network dependencies. `npm run generate` regenerates HTML, SVG, CSV and JSON. `npm test` checks geometry and consistency; `npm run check:viewer` runs Playwright against the HTML viewer, including inline sections, controls, responsive layout and print CSS. Normal builds do not create or modify PDFs. Chrome is selected with Playwright's `channel: 'chrome'`; adapt this if using another installed browser. For an optional PDF, select Assembly guide or SVG templates in the viewer, then use Print / Save as PDF. Templates print as eight A4 sheets at 1:1. The existing PDF files are retained as prior snapshots and may not track future HTML changes. The original export/verification scripts remain as historical utilities; they are not part of the build.

## Official measurement audit

See `MEASUREMENT-AUDIT.md` and the viewer’s Measurements tab. Bicycle’s official catalogue lists Rider Back cards as **63 × 88 mm**. The model keeps a **63.5 × 88.9 mm design envelope**, also supported by Copag’s official poker-card listing. This is deliberately larger than the published Bicycle size; the two figures are not exact conversions. Card thickness remains unverified. No cutting-pattern resize is needed for either nominal size.

## Design decisions and dimensions

The coordinate origin is the bottom-left of D00 viewed from the front. x runs right, y up, z from D00 toward D13. All sheet bottom-left coordinates align; there is no cumulative lateral or vertical out-jog. Divider i starts at z = i × (0.30 + 1.20). Each gap starts behind its named front divider. Cards are loaded into that gap, not in front of its tab.

| Parameter | Nominal mm | Evidence / status |
|---|---:|---|
| Card | 63.5 × 88.9 × 0.32 | Larger design envelope; Bicycle published nominal is 63 × 88; thickness unmeasured |
| Divider body | 72 × 82 × 0.30 | Design choice; measure actual stock |
| Tab width / x start | 20 / 2, 26, 50 | Computed outlines |
| Tab top height | 100–120, 5 mm steps | Computed; tactile comfort untested |
| U-frame | 72 × 76; rails 3; floor 6 | Proposed retention geometry |
| Gap including bonded frame | 1.20 | Target after adhesive cures |
| Clear inside width | 66 | 2.50 wider than nominal card |
| Free depth beyond two cards | 0.56 | 1.20 − 2 × 0.32 |
| Card top height | 94.9 | 6 + 88.9; projects 12.9 above body |
| Bare envelope | 72 × 120 × 19.8 | 14 × 0.30 + 13 × 1.20 |
| Tape-wrapped envelope | ~72 × 120.15 × 20.1 | Assumes 0.15 tape; excludes swelling |

The frame is bonded to both adjacent divider faces. Its side rails retain cards; its floor supports their bottom edges. The upper 6 mm of the divider body, plus tabs, is unbonded. Adhesive must not extend into the 66 mm opening. The two outer divider surfaces are the only surfaces touched by the reinforcement band. The band crosses the exterior underside, never the pocket mouths.

The minimum *validated* running clearance is unknown. Proposed manufacturing limits: cut ±0.25 mm; measured cards no wider than 63.8 mm or thicker than 0.35 each; finished gap at least 1.10 mm. Worst-case budget then leaves 1.70 mm total width clearance and 0.40 depth clearance. These budgets do not account for burrs, moisture, deformation, glue squeeze-out or finger pressure. Reject or regenerate if actual materials fall outside them.

### Reuse analysis

Normalized polygon signatures identify 14 distinct divider outlines: five left-tab heights, four centre heights, four right heights, one untabbed back. They are not interchangeable within each family. Each is required once per index, twice per pair. U-frame S01 is identical in every gap: 13 per index / 26 per pair. T01 is one exterior tape band per index / two per pair. Total: 28 dividers, 26 spacers, 2 bands. A nominal 1.20 mm board plus glue will be too thick: choose thinner stock so the **finished bonded coupon** measures 1.20, or update the gap and regenerate.

## Printing and assembly

1. Print A4 at actual size / 100%; turn off fit-to-page and browser headers. The design has at least 10 mm margins. Measure every sheet's 50 × 50 square in both directions. Proposed print gate: each side 50.0 ±0.25 mm. The exported PDF scale has been checked; your printer has not.
2. Trace each master the quantity shown. Cut on line centres. Chamfer exposed sharp corners by no more than 0.5 mm. Keep baseline edges straight. Mark IDs near the bottom. Do not score divider bodies.
3. Build D00 + S01 + D01 first. Apply a thin PVA layer only on both U-frame faces. Cure on release sheets under a flat light weight. Confirm measured gap and easy two-card insertion before building the other 12 gaps.
4. Continue D01 + S01 + D02 through D12 + S01 + D13. Check every compartment. Do not let clamps collapse the gaps; board thickness defines them.
5. Measure the complete depth. Cut tape length to 24 + measured depth (nominal 43.8). Fold at 12 and 12 + depth; wrap 12 mm up each exterior face. The master assumes 19.8 mm depth.
6. Load according to `card-map.csv` and guide page 3. A goes in the left pocket; B in the right. Both have D00 toward the body. Never mirror B. Card backs face D00. H/D are front; C/S back.

## Retrieval: unresolved functional limitation

The guide's A♥, 7♠ and K♦ sequences are trial motions, not proven handling instructions. Card-to-card friction may cause both cards to move. A 1.20 mm slot cannot admit a fingertip; access depends on bending the unbonded top of the cardstock and controlling an exposed face. Geometry alone cannot prove selective one-handed retrieval or that a 5 mm tab step is comfortable. No cards, material samples or pocket dimensions were available for physical checks.

Alternatives evaluated:

- **27 dividers per index, one card per gap:** strongest separation of suit access, but increases layers and requires a new tab scheme; not included as fabricated templates.
- **Two single-suit modules per pocket:** clear selection, but more pieces and harder pocket orientation.
- **Different card protrusion heights:** may aid one suit while obscuring the other; requires internal risers and increased height. Not implemented.
- **Left/right card offset:** two full-width cards cannot become two independently isolated lanes within 72 mm; a reliable version would be much wider or need a selector mechanism.

Do not promote this as ready for performance until a prototype passes the gates in `PHYSICAL-TESTS.md`. Smooth 0.30 mm polypropylene may improve wear, but requires a tested PP-compatible adhesive or another attachment design. Ordinary PVA-to-PP bonding is not established. Keep the cardstock coupon workflow first.

## Research and provenance

The source images named in the handoff (Annemann drawing, blue/grey photo, three previous illustrations) were **not attached**. No claims are made about matching those images.

- [Theodore Annemann, Practical Mental Magic, PDF pp. 65–66](https://cdnc.heyzine.com/files/uploaded/v3/0a94a2c40e0b06abd5da7531327fb34a247ef735.pdf), “Construction of the Annemann Billet Index.” This primary text specifies 14 different index parts and alternating narrow strips, mechanically fastened at the bottom. It holds folded paper billets. That supports distinct stepped outlines and spacers, but not full-size card clearances or this U-frame attachment.
- [Corinda, 13 Steps to Mentalism, Q5 discussion](https://www.magichourshow.com/_files/ugd/fa92be_9500ae3e33904d3481eb049630566bff.pdf): indexed search excerpts show grouped tabs and attribution to Patrick Page. Detailed Q5 fabrication was not independently reproduced here; this is not a Q5 replica.
- [Funtime Magic, Q5+](https://funtimemagic.com/q5-pocket-index/): product description refers to plastic film and an expanding spine. This is a vendor claim, not evidence that the proposed cardstock mechanism works.

The new 5/4/4 grouping, 72 mm body, U-frames, fixed gaps, card mapping and external band are proposed engineering choices. They differ from Annemann's billet dimensions and fastening. Research accessed 7 November 2026.

## What verification establishes

Automated tests cover polygon coordinates, true-size SVG metadata, derived quantities, 52 unique card identities, tab crown visibility from D00, horizontal column clearance, nominal/tolerance card envelopes and all 13 layer connections. Tab visibility tests include the card top at 94.9 mm. Tests do not establish flex, friction, retention, strength or usability.

Playwright checks page counts, content boundaries, SVG text clipping, text-to-text collisions (excluding intentionally overlapping oblique depth layers), viewer controls and mobile overflow. Visual inspection supplements those checks for arrows, lines and overall layout. The layer viewer and guide use the same polygon renderer as the masters; exploded positions add 7 mm per divider and half that extra spacing at each U-frame. Cards are shown only in closed gaps, with nominal dimensions.

Independent Python checks inspect the PDF page boxes and vector path bounding boxes: three guide pages, eight A4 template sheets, eight 50 mm squares and sixteen master outlines, within 0.10 mm export tolerance. Poppler renders are checked separately from browser screenshots. Physical print size still requires measuring your own printout.
