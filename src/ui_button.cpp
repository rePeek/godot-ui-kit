#include "ui_button.h"
#include <godot_cpp/classes/style_box_flat.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/callable_method_pointer.hpp>

namespace godot {
void UiButton::_bind_methods() {
#define BIND0(name) ClassDB::bind_method(D_METHOD(#name), &UiButton::name)
#define BIND1(name) ClassDB::bind_method(D_METHOD(#name, "value"), &UiButton::name)
    BIND1(set_variant); BIND0(get_variant);
    BIND1(set_button_size); BIND0(get_button_size);
    BIND1(set_selected); BIND0(is_selected);
    BIND1(set_loading); BIND0(is_loading);
    BIND1(label); BIND1(icon); BIND1(with_variant); BIND1(with_size);
    BIND0(primary); BIND0(secondary); BIND0(danger); BIND0(ghost);
    BIND0(small); BIND0(large); BIND1(rounded); BIND1(tooltip); BIND1(on_click);
    ClassDB::bind_method(D_METHOD("outline", "value"), &UiButton::outline, DEFVAL(true));
    ClassDB::bind_method(D_METHOD("selected", "value"), &UiButton::selected, DEFVAL(true));
    ClassDB::bind_method(D_METHOD("loading", "value"), &UiButton::loading, DEFVAL(true));
    ClassDB::bind_method(D_METHOD("with_disabled", "value"), &UiButton::with_disabled, DEFVAL(true));
#undef BIND0
#undef BIND1
    ADD_PROPERTY(PropertyInfo(godot::Variant::INT, "variant", PROPERTY_HINT_ENUM, "Default,Primary,Secondary,Danger,Warning,Success,Info,Ghost,Link,Text"), "set_variant", "get_variant");
    ADD_PROPERTY(PropertyInfo(godot::Variant::INT, "button_size", PROPERTY_HINT_ENUM, "Small,Medium,Large"), "set_button_size", "get_button_size");
    // Distinct names avoid collisions with the fluent methods.
    ADD_PROPERTY(PropertyInfo(godot::Variant::BOOL, "selected_state"), "set_selected", "is_selected");
    ADD_PROPERTY(PropertyInfo(godot::Variant::BOOL, "loading_state"), "set_loading", "is_loading");
    BIND_ENUM_CONSTANT(DEFAULT); BIND_ENUM_CONSTANT(PRIMARY); BIND_ENUM_CONSTANT(SECONDARY);
    BIND_ENUM_CONSTANT(DANGER); BIND_ENUM_CONSTANT(WARNING); BIND_ENUM_CONSTANT(SUCCESS);
    BIND_ENUM_CONSTANT(INFO); BIND_ENUM_CONSTANT(GHOST); BIND_ENUM_CONSTANT(LINK); BIND_ENUM_CONSTANT(TEXT);
    BIND_ENUM_CONSTANT(SMALL); BIND_ENUM_CONSTANT(MEDIUM); BIND_ENUM_CONSTANT(LARGE);
}
UiButton::UiButton() {
    set_mouse_filter(MOUSE_FILTER_STOP);
    connect("pressed", callable_mp(this, &UiButton::activate));
    set_process(false);
    refresh_style();
}
void UiButton::_notification(int what) {
    if (what == NOTIFICATION_RESIZED) queue_redraw();
    if (what == NOTIFICATION_THEME_CHANGED || what == NOTIFICATION_ENTER_TREE) refresh_style(true);
}
void UiButton::activate() {
    if (!loading_state && !is_disabled() && click_handler.is_valid()) click_handler.call();
}
void UiButton::set_variant(Variant value) {
    ERR_FAIL_COND(value < DEFAULT || value > TEXT);
    variant = value; refresh_style();
}
void UiButton::set_button_size(Size value) {
    ERR_FAIL_COND(value < SMALL || value > LARGE);
    button_size = value; refresh_style();
}
void UiButton::set_selected(bool value) { selected_state = value; refresh_style(); }
void UiButton::set_loading(bool value) {
    if (loading_state == value) return;
    if (value) requested_disabled = is_disabled();
    loading_state = value;
    set_disabled(requested_disabled || loading_state);
    set_process(value);
    refresh_style();
    queue_redraw();
}
void UiButton::_process(double delta) {
    // Protect against external writes to the inherited disabled property.
    if (loading_state && !is_disabled()) set_disabled(true);
    angle += delta * 5.0;
    queue_redraw();
}
void UiButton::_draw() {
    if (!loading_state) return;
    const Vector2 center(get_size().x - 13, get_size().y / 2);
    draw_arc(center, 5, angle, angle + 4.5, 24, get_theme_color("font_disabled_color"), 1.5, true);
}
void UiButton::refresh_style(bool theme_change_only) {
    // Semantic tokens live in the native Theme under the UiButton type.
    auto token = [this](const char *name, Color fallback) {
        return has_theme_color(name, "UiButton") ? get_theme_color(name, "UiButton") : fallback;
    };
    Color accent = token("primary", Color(0.28, 0.53, 0.94));
    if (variant == DANGER) accent = token("danger", Color(0.86, 0.25, 0.29));
    if (variant == WARNING) accent = token("warning", Color(0.85, 0.59, 0.18));
    if (variant == SUCCESS) accent = token("success", Color(0.20, 0.65, 0.43));
    if (variant == INFO) accent = token("info", Color(0.16, 0.61, 0.78));
    const Color surface = token("surface", Color(0.17, 0.18, 0.21));
    const Color ink = token("foreground", Color(0.94, 0.94, 0.96));
    const Color muted = token("muted", Color(0.48, 0.49, 0.53));
    const Color border = token("border", Color(0.29, 0.30, 0.34));
    const String signature = accent.to_html() + surface.to_html() + ink.to_html() + muted.to_html() + border.to_html();
    if (theme_change_only && signature == palette_signature) return;
    // Store before applying overrides, which themselves emit theme changes.
    palette_signature = signature;
    const bool plain = variant == GHOST || variant == LINK || variant == TEXT;
    const bool colored = variant == PRIMARY || (variant >= DANGER && variant <= INFO);
    Color fill = colored ? accent : surface;
    if (plain || outlined) fill.a = 0;
    if (selected_state) fill = accent.darkened(0.3);
    const Color foreground = (outlined || variant == LINK || variant == TEXT) ? accent : ink;
    const int height = button_size == SMALL ? 26 : button_size == LARGE ? 38 : 32;
    const int padding = button_size == SMALL ? 8 : button_size == LARGE ? 16 : 12;
    for (const char *state : {"normal", "hover", "pressed", "hover_pressed", "disabled"}) {
        Ref<StyleBoxFlat> box; box.instantiate();
        Color bg = fill;
        const String s(state);
        if (s == "hover") bg = fill.a == 0 ? Color(accent, 0.15) : fill.lightened(0.12);
        if (s == "pressed" || s == "hover_pressed") bg = fill.a == 0 ? Color(accent, 0.25) : fill.darkened(0.15);
        if (s == "disabled" && !loading_state) bg = surface.darkened(0.25);
        box->set_bg_color(bg);
        box->set_corner_radius_all(int(radius));
        box->set_border_width_all((outlined || (!plain && !colored)) ? 1 : 0);
        box->set_border_color(outlined ? accent : border);
        // Reserve spinner space in every state to prevent layout shifts.
        box->set_content_margin(SIDE_LEFT, padding);
        box->set_content_margin(SIDE_RIGHT, padding + 20);
        box->set_content_margin(SIDE_TOP, (height - 16) / 2.0);
        box->set_content_margin(SIDE_BOTTOM, (height - 16) / 2.0);
        add_theme_stylebox_override(state, box);
    }
    Ref<StyleBoxFlat> focus; focus.instantiate();
    focus->set_bg_color(Color(0, 0, 0, 0));
    focus->set_border_width_all(2); focus->set_border_color(accent);
    focus->set_corner_radius_all(int(radius));
    add_theme_stylebox_override("focus", focus);
    add_theme_font_size_override("font_size", button_size == SMALL ? 12 : 14);
    add_theme_constant_override("icon_max_width", button_size == LARGE ? 20 : 16);
    for (const char *name : {"font_color", "font_hover_color", "font_pressed_color", "font_hover_pressed_color", "font_focus_color"})
        add_theme_color_override(name, foreground);
    add_theme_color_override("font_disabled_color", loading_state ? foreground : muted);
}
UiButton *UiButton::label(const String &v) { set_text(v); return this; }
UiButton *UiButton::icon(const Ref<Texture2D> &v) { set_button_icon(v); return this; }
UiButton *UiButton::with_variant(Variant v) { set_variant(v); return this; }
UiButton *UiButton::primary() { return with_variant(PRIMARY); }
UiButton *UiButton::secondary() { return with_variant(SECONDARY); }
UiButton *UiButton::danger() { return with_variant(DANGER); }
UiButton *UiButton::ghost() { return with_variant(GHOST); }
UiButton *UiButton::with_size(Size v) { set_button_size(v); return this; }
UiButton *UiButton::small() { return with_size(SMALL); }
UiButton *UiButton::large() { return with_size(LARGE); }
UiButton *UiButton::outline(bool v) { outlined = v; refresh_style(); return this; }
UiButton *UiButton::rounded(double v) { radius = MAX(0.0, v); refresh_style(); return this; }
UiButton *UiButton::selected(bool v) { set_selected(v); return this; }
UiButton *UiButton::loading(bool v) { set_loading(v); return this; }
UiButton *UiButton::with_disabled(bool v) { requested_disabled = v; set_disabled(v || loading_state); return this; }
UiButton *UiButton::tooltip(const String &v) { set_tooltip_text(v); return this; }
UiButton *UiButton::on_click(const Callable &v) { click_handler = v; return this; }
}
