"""Validate exported page boxes and actual vector outlines, not just HTML sizes."""
import json
from pathlib import Path
import pdfplumber
from pypdf import PdfReader
MM=72/25.4
report={}
model=json.loads(Path('src/data/design.json').read_text())
expected=[(d['widthMm'],d['bodyHeightMm']+d['tabHeightMm']) for d in model['dividers']]+[(72,76),(72,model['band']['length'])]
for name,count in [('assembly-guide',3),('cutout-templates',8)]:
    reader=PdfReader(f'output/{name}.pdf')
    assert len(reader.pages)==count
    for p in reader.pages:
        assert abs(float(p.mediabox.width)/MM-210)<.15
        assert abs(float(p.mediabox.height)/MM-297)<.15
    report[name]={'pages':count,'a4_page_boxes':'pass'}
with pdfplumber.open('output/cutout-templates.pdf') as pdf:
    for i,p in enumerate(pdf.pages):
        objs=p.rects+p.curves
        def has_size(w,h):
            return any(abs(o['width']/MM-w)<.10 and abs(o['height']/MM-h)<.10 for o in objs)
        assert has_size(50,50),f'calibration square page {i+1}'
        for w,h in expected[i*2:i*2+2]:
            assert has_size(w,h),f'outline {w}x{h} page {i+1}'
report['vector_geometry']={'calibration_squares':8,'master_outlines':16,'tolerance_mm':.10,'result':'pass'}
Path('output/pdf-validation.json').write_text(json.dumps(report,indent=2))
print(json.dumps(report,indent=2))
