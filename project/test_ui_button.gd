extends SceneTree

var clicks := 0

func _initialize() -> void:
	call_deferred("run")

func run() -> void:
	var button := UiButton.new()
	root.add_child(button)
	assert(button.label("Save").primary().small().outline().rounded(8) == button)
	assert(button.text == "Save")
	assert(button.get_variant() == UiButton.PRIMARY)
	assert(button.get_button_size() == UiButton.SMALL)
	var texture := GradientTexture2D.new()
	assert(button.icon(texture) == button)
	assert(button.get_button_icon() == texture)
	button.selected()
	assert(button.is_selected())
	assert(not button.toggle_mode)
	assert(not button.button_pressed)
	button.on_click(func(): clicks += 1)
	button.emit_signal("pressed")
	assert(clicks == 1)
	button.loading()
	assert(button.is_loading() and button.disabled)
	button.emit_signal("pressed")
	assert(clicks == 1)
	button.loading(false)
	assert(not button.disabled)
	button.with_disabled().loading().loading(false)
	assert(button.disabled)
	button.with_disabled(false).loading().with_disabled().loading(false)
	assert(button.disabled)
	button.with_disabled(false)
	await process_frame
	var before := button.get_combined_minimum_size()
	button.loading()
	await process_frame
	assert(button.get_combined_minimum_size() == before)
	button.loading(false)
	for variant in range(UiButton.TEXT + 1):
		assert(button.with_variant(variant) == button)
	var palette := Theme.new()
	palette.set_color("primary", "UiButton", Color.RED)
	button.theme = palette
	button.primary().selected(false).outline(false)
	await process_frame
	assert(button.get_theme_stylebox("normal").bg_color == Color.RED)
	palette.set_color("primary", "UiButton", Color.BLUE)
	await process_frame
	assert(button.get_theme_stylebox("normal").bg_color == Color.BLUE)
	button.queue_free()
	print("UiButton tests passed")
	quit()
