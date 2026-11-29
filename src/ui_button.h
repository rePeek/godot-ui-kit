#pragma once

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/variant/callable.hpp>

namespace godot {

// Stateful scene node: fluent calls configure this node, never create a copy.
class UiButton : public Button {
    GDCLASS(UiButton, Button)
public:
    enum Variant { DEFAULT, PRIMARY, SECONDARY, DANGER, WARNING, SUCCESS, INFO, GHOST, LINK, TEXT };
    enum Size { SMALL, MEDIUM, LARGE };
private:
    Variant variant = DEFAULT;
    Size button_size = MEDIUM;
    bool selected_state = false;
    bool loading_state = false;
    bool requested_disabled = false;
    bool outlined = false;
    double radius = 6.0;
    double angle = 0.0;
    Callable click_handler;
    String palette_signature;
    void refresh_style(bool theme_change_only = false);
    void activate();
protected:
    static void _bind_methods();
    void _notification(int what);
public:
    UiButton();
    void _process(double delta) override;
    void _draw() override;
    void set_variant(Variant value);
    Variant get_variant() const { return variant; }
    void set_button_size(Size value);
    Size get_button_size() const { return button_size; }
    void set_selected(bool value);
    bool is_selected() const { return selected_state; }
    void set_loading(bool value);
    bool is_loading() const { return loading_state; }
    UiButton *label(const String &value);
    UiButton *icon(const Ref<Texture2D> &value);
    UiButton *with_variant(Variant value);
    UiButton *primary();
    UiButton *secondary();
    UiButton *danger();
    UiButton *ghost();
    UiButton *with_size(Size value);
    UiButton *small();
    UiButton *large();
    UiButton *outline(bool value = true);
    UiButton *rounded(double value);
    UiButton *selected(bool value = true);
    UiButton *loading(bool value = true);
    // Use this instead of inherited set_disabled while loading, so application
    // intent is preserved when loading ends.
    UiButton *with_disabled(bool value = true);
    UiButton *tooltip(const String &value);
    UiButton *on_click(const Callable &value);
};
}
VARIANT_ENUM_CAST(godot::UiButton::Variant);
VARIANT_ENUM_CAST(godot::UiButton::Size);
