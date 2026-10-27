#!/bin/bash
cd "$(dirname "$0")"

open_editor() {
  if command -v kate >/dev/null; then nohup kate "$1" >/dev/null 2>&1 &
  elif command -v code >/dev/null; then nohup code "$1" >/dev/null 2>&1 &
  else konsole --nofork -e nano "$1"; fi
}

while true; do
  ACTION=$(kdialog --title "ShiftC" --menu "What do you want to do?" \
    compile "Compile a file" \
    edit "Edit a file" \
    new "Create new file" \
    quit "Quit")

  if [ -z "$ACTION" ] || [ "$ACTION" = "quit" ]; then break; fi

  case "$ACTION" in
    compile)
      FILE=$(kdialog --getopenfilename "$PWD/tests" "*.sc|ShiftLang files")
      if [ -n "$FILE" ]; then
        konsole --nofork --workdir "$PWD" -e bash -c './shiftc "$1"; echo; read -p "Press Enter to close..."' bash "$FILE"
      fi ;;
    edit)
      FILE=$(kdialog --getopenfilename "$PWD/tests" "*.sc|ShiftLang files")
      [ -n "$FILE" ] && open_editor "$FILE" ;;
    new)
      FILE=$(kdialog --getsavefilename "$PWD/tests/new.sc" "*.sc|ShiftLang files")
      if [ -n "$FILE" ]; then touch "$FILE"; open_editor "$FILE"; fi ;;
  esac
done
