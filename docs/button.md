# UiButton

A persistent Godot `Button` subclass with fluent configuration, inspired by
GPUI Component's Button. No factory or transient builder: every fluent method
returns the same node. The caller owns it until it is added to the scene tree.
This is an initial subset, not a full GPUI API port.

## GDScript

```gdscript
var save := UiButton.new().label("Save").primary().small().tooltip("Save document")
save.on_click(func(): print("save"))
add_child(save)
save.loading(true)
save.loading(false)
```

## C++

```cpp
#include "ui_button.h"
auto *save = memnew(godot::UiButton);
save->label("Save")->primary()->small()->outline()->on_click(callback);
add_child(save);
```

- `with_variant`: DEFAULT, PRIMARY, SECONDARY, DANGER, WARNING, SUCCESS,
  INFO, GHOST, LINK, TEXT. Shortcuts: primary, secondary, danger, ghost.
- `with_size`: SMALL, MEDIUM, LARGE. Shortcuts: small, large.
- `label`, `icon(Texture2D)`, `tooltip`, `outline(bool)`, `rounded(radius)`.
- `selected(bool)` is presentation only, independent of native toggle state.
- `loading(bool)` adds an animated trailing spinner, disables activation, and
  restores the previous disabled intent. Spinner space is always reserved so
  loading never changes minimum width. The label/icon remain visible.
- Use `with_disabled(bool)` to change disabled intent during loading. Do not
  change inherited `disabled` directly during loading: that bypasses intent
  tracking. Native Button signals remain available.
- `on_click(Callable)` replaces the fluent callback; it takes no arguments.
  It does not accumulate connections. Ordinary `pressed.connect()` also works.

The inspector exposes variant, button_size, selected_state and loading_state;
these names avoid collisions with fluent methods. Outline/radius and callbacks
are currently runtime fluent configuration, not serialized inspector fields.

## Native Theme integration

Colors can be defined in a Godot `Theme` under the `UiButton` type:
`primary`, `danger`, `warning`, `success`, `info`, `surface`, `foreground`,
`muted`, `border`. Missing tokens use a neutral dark fallback palette.
Parent themes and runtime token changes are supported. Example:

```gdscript
var palette := Theme.new()
palette.set_color("primary", "UiButton", Color("3478f6"))
palette.set_color("surface", "UiButton", Color("f0f0f0"))
palette.set_color("foreground", "UiButton", Color("202020"))
palette.set_color("muted", "UiButton", Color("777777"))
palette.set_color("border", "UiButton", Color("cccccc"))
container.theme = palette
```

State StyleBoxes are derived locally from these tokens. Typography/geometry
currently use initial fixed defaults; this is not a complete design system.
Keyboard activation/focus/shortcuts use Godot's native Button behavior and
InputMap, rather than introducing a second input dispatcher.

Not yet implemented: custom variants, custom loading icons, arbitrary child
layout, dropdown caret, compact mode, tooltip placement/delay, open/expanded
accessibility metadata, or keyboard-only focus rings.

## Run

From the repository root, inside `nix develop` (or with SCons/Godot installed):

```sh
scons platform=linux use_llvm=yes -j8
godot --path project res://button_gallery.tscn
godot --headless --path project --script res://test_ui_button.gd
```

Built against the template's Godot 4.3 API baseline; runtime smoke tests use
Godot 4.7.2. Other engines/platforms and the CMake build are not yet validated.
