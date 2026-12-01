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
nix develop       # 可选但推荐

just build        # 只编译，产物落在 build/debug/
just godot_run    # 装进 demo 工程 + 打开编辑器（Button gallery）
just godot_test   # 装进 demo 工程 + import + 跑 Button 脚本测试
just package      # 只打 release 包到 dist/ui_kit.zip
```

命令分三组（`just --list` 可见）：`dev` 是纯 CMake 操作，`godot_*` 负责把 `build/` 的产物装进 `project/addons/ui_kit/` 再交给 Godot，`package` 出发布包。

Release 使用 `cmake --preset release` 和 `cmake --build --preset release`。
扩展入口为 `ui_kit_library_init`。构建产物只落在 `build/<preset>/`，CMake 不知道 Godot 工程的存在；部署由 `cmake --install` 完成：

```sh
just godot_install          # cmake --install build/debug --prefix project/addons/ui_kit
just godot_install release  # 也支持装 release
```

```
project/addons/ui_kit/
├── ui_kit.gdextension      # 入库，声明 ./bin/... 各平台库路径
└── bin/                    # 由 cmake --install 填充，被 gitignore
```

库名里已含平台/目标/架构，所有平台共用一个 `bin/`。`just package` 只打 **release**：装到 `build/package/` 的临时树后压缩成 `dist/ui_kit.zip`，包内路径 `addons/ui_kit/...`，解到任意 Godot 工程根目录即可用（AssetLib 也是这个结构）。注意只含 release 库的包不能在编辑器或 debug 模板里加载，必须用 `--export-release` 导出的游戏验证。

测试分两层：

- **src 层**（`just test`）：`ctest --preset debug`，不启动 Godot；当前无 C++ 用例，加 `tests/CMakeLists.txt` 后自动纳入。
- **Godot 层**（`just godot_test`）：部署 addon 后跑 `project/test_ui_button.gd`。

- 实现：`src/ui_button.h`、`src/ui_button.cpp`
- 画廊：`project/button_gallery.tscn`
- 测试：`project/test_ui_button.gd`
- API：[Button 文档](docs/button.md)

## 许可证

[MIT License](LICENSE.md)。第三方依赖保留各自许可证。
