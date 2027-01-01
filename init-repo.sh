#!/usr/bin/env bash
set -euo pipefail

git init -b main
git add .
git commit -m "Initial commit: Qt 6 librsvg imageformat plugin with HiDPI scaling and CI"
echo "Repository initialized! Next, add your GitHub remote and push:"
echo "  git remote add origin https://github.com/<your-username>/qt6-rsvg-imageformat.git"
echo "  git push -u origin main"
