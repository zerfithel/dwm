#!/bin/sh

# launches a program in background only if its not already running
add_program() {
  program="${1:-}"
  [ -n "$program" ] || return 2

  if ! pidof -x "$program" >/dev/null 2>&1; then
    "$program" &
  fi
}

~/.fehbg
add_program pipewire
add_program picom
add_program ~/.dwm/scripts/clock.sh
