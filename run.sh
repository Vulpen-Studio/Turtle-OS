#!/usr/bin/env bash
# Run Turtle-OS in a window of its own: ./run.sh [--release] [--ide] [vulpen's options]
# Turtle-OS needs Vulpen-GPU, which builds and runs it: a checkout beside this repository,
# as ../Vulpen-GPU (the name a clone of it takes) or ../Vulpen, unless VULPEN names
# another folder. Vulpen's run.sh builds itself and the view, which it mounts from here:
# nothing of Turtle-OS goes into Vulpen.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
vulpen=${VULPEN:-$here/../Vulpen-GPU}
[[ -n ${VULPEN:-} || -x $vulpen/run.sh ]] || vulpen=$here/../Vulpen
if [[ ! -x $vulpen/run.sh ]]; then
  looked=${VULPEN:-../Vulpen-GPU or ../Vulpen}
  cat >&2 <<EOF
Turtle-OS needs Vulpen-GPU, and there is none at $looked. Clone it beside
this repository, at the release Turtle-OS is checked on:

  git clone -b v0.3.0 https://github.com/Vulpen-Studio/Vulpen-GPU.git "${here%/*}/Vulpen-GPU"

or set VULPEN to where it is: VULPEN=~/src/Vulpen-GPU ./run.sh
EOF
  exit 1
fi
# Vulpen's options come before a view, so the view goes last.
exec "$vulpen/run.sh" "$@" "$here/turtle-os/view.vlp"
