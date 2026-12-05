# Validation record — 7 November 2026

- `npm run build`: passed (generation, six geometry/consistency tests, Playwright export/layout/viewer checks).
- `npx tsc --noEmit`: passed.
- `scripts/verify_pdf.py`: passed; three guide pages and eight template pages, A4 page boxes, eight calibration squares, sixteen physical-size master outlines. PDF vector tolerance: 0.10 mm.
- Poppler renders inspected: all three guide pages; all eight template sheets in a contact sheet. Browser desktop viewer inspected. Corrected section overflow, footer interference and clipped exploded K-tab label, then regenerated and rechecked.
- 14 unique divider geometries, quantity two each. 26 U-frames and two tape bands for the pair. 52 distinct card mappings.
- Physical print calibration, material measurements, bond strength, card retention, tactile tab access, pocket fit and selective one-handed withdrawal: NOT RUN.
- Referenced five source images: NOT SUPPLIED. Independent historical research is documented in README.

This record supports digital fabrication geometry and document consistency only. It is not a certificate of physical usability or a claim that the retrieval mechanism works.

## Manufacturer-source audit update

Bicycle official catalogue nominal card size confirmed visually as 63 × 88 mm. Copag USA's official poker size is 2.5 × 3.5 inches (63.5 × 88.9 mm), retained as the larger design envelope. No cut dimensions changed. See MEASUREMENT-AUDIT.md and the viewer's Measurements tab.

Twelve geometry/solid/packing/source-profile tests passed. Browser checks passed for viewer navigation, 3D, mobile layout, all packed outlines, A4 page dimensions and actual transformed 50 mm calibration path segments. TypeScript check passed. Existing PDFs were preserved. Card thickness and physical performance remain unverified.
