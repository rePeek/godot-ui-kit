# UI Kit

Godot 原生 C++ UI 组件库，目前提供支持链式配置的 `UiButton`。
工程沿用 template 的 C++23、CMake presets、Ninja 和 `third_party/godot-cpp` 子模块结构，不包含模板 ExampleClass demo。

```gdscript
var save := UiButton.new().label("Save").primary().small().on_click(save_document)
add_child(save)
```

## 开发

需要 Godot 4.3+、CMake 3.25+、Ninja、Python 3 和支持 C++23 的编译器。

```sh
git submodule update --init --recursive
nix develop  # 可选
just build
just run     # Button gallery
just editor
just test    # Button 脚本测试
```

也可以直接运行：

```sh
cmake --preset debug
cmake --build --preset debug
godot --headless --path project --editor --import
godot --headless --path project --script res://test_ui_button.gd
godot --path project
```

Release 使用 `cmake --preset release` 和 `cmake --build --preset release`。
扩展入口为 `ui_kit_library_init`，库输出到 `project/bin/<platform>/`，与 `project/bin/ui_kit.gdextension` 对应。
`ctest` 仅作为可选 C++ 测试入口；Button 的运行时测试使用上面的 Godot 脚本命令。

- 实现：`src/ui_button.h`、`src/ui_button.cpp`
- 画廊：`project/button_gallery.tscn`
- 测试：`project/test_ui_button.gd`
- API：[Button 文档](docs/button.md)

## 许可证

[MIT License](LICENSE.md)。第三方依赖保留各自许可证。
