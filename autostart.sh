#!/bin/sh

# launches a program in background only if its not already running
add_program() {
  [ "$#" -gt 0 ] || return 2
  program="$1"
  shift

  if ! pidof -x "$program" >/dev/null 2>&1; then
    "$program" "$@" &
  fi
}

~/.fehbg
add_program pipewire
add_program picom
add_program "$HOME/.dwm/scripts/clock.sh"
