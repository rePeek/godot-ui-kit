default:
    @just --list

configure preset="debug":
    cmake --preset {{preset}}

build preset="debug": (configure preset)
    cmake --build --preset {{preset}}

test preset="debug": (build preset)
    godot --headless --path project --editor --import
    godot --headless --path project --script res://test_ui_button.gd

run preset="debug": (build preset)
    godot --path project

editor preset="debug": (build preset)
    godot --path project --editor

clean preset="debug":
    cmake --build --preset {{preset}} --target clean
