#!/usr/bin/env bash
# Build and publish the viewer to https://domguy.dev/prototypes/pocket-index/
set -euo pipefail
cd "$(dirname "$0")/.."
HOST="${POCKET_INDEX_HOST:-hetzner}"
DIR="${POCKET_INDEX_DIR:-/var/www/domguy.dev/prototypes/pocket-index}"
npm run build
stage="$(mktemp -d)"
trap 'rm -rf "$stage"' EXIT
mkdir -p "$stage/output" "$stage/templates"
cp index.html parts.html README.md MEASUREMENT-AUDIT.md "$stage/"
cp -R templates/svg "$stage/templates/"
cp output/cut-list.csv output/card-map.csv output/assembly-guide.pdf output/cutout-templates.pdf output/pocket-index.glb "$stage/output/"
# macOS rsync has no --chmod, so fix modes here (mktemp dirs start at 700) and let -a carry them.
chmod -R u=rwX,go=rX "$stage"
ssh "$HOST" "mkdir -p '$DIR'"
rsync -a --delete "$stage/" "$HOST:$DIR/"
echo "Published: https://domguy.dev/prototypes/pocket-index/"
