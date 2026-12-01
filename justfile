addon := "project/addons/ui_kit"

[private]
default:
    @just --list

# src 层：纯 CMake，产物只在 build/ 下
[group('dev')]
configure preset="debug":
    cmake --preset {{preset}}

[group('dev')]
build preset="debug": (configure preset)
    cmake --build --preset {{preset}}
    ln -sfn build/{{preset}}/compile_commands.json compile_commands.json

[group('dev')]
test preset="debug": (build preset)
    ctest --preset {{preset}}

[group('dev')]
clean preset="debug":
    cmake --build --preset {{preset}} --target clean
    rm -rf {{addon}}/bin
    rm -f compile_commands.json

# godot 层：把 build/<preset> 装进 demo 工程，preset 可选 debug / release
[group('godot')]
godot_install preset="debug": (build preset)
    cmake --install build/{{preset}} --prefix {{addon}}

[group('godot')]
godot_import preset="debug": (godot_install preset)
    -godot --headless --path project --import

[group('godot')]
godot_test preset="debug": (godot_import preset)
    godot --headless --path project --script res://test_ui_button.gd

[group('godot')]
godot_run preset="debug": (godot_install preset)
    godot --path project --editor

# 发布包只含 release：在 build/ 下装一棵临时树，dist/ 只留交付物
[group('package')]
package preset="release": (build preset)
    rm -rf build/package dist
    cmake --install build/{{preset}} --prefix build/package/addons/ui_kit
    cp {{addon}}/ui_kit.gdextension build/package/addons/ui_kit/
    mkdir -p dist
    cd build/package && cmake -E tar cf ../../dist/ui_kit.zip --format=zip addons
