#!/usr/bin/env bash
# Adds the game with Project Restoration (leoetlino's MM3D mod). Run ./Setup.sh first.
# The original game stays: Play.sh starts it, PlayRestoration.sh starts this one.
exec "$(dirname -- "$(readlink -f -- "$0")")/Setup.sh" --restoration "$@"
