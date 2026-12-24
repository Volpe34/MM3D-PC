#!/usr/bin/env bash
# Majora's Mask 3D with Project Restoration (./SetupRestoration.sh prepares it).
# Its saves are in data/savedata_restoration, apart from the original game's.
MM3D_VARIANT=restoration exec "$(dirname -- "$(readlink -f -- "$0")")/Play.sh" "$@"
