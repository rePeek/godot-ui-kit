extends Control

func _ready() -> void:
	var column := VBoxContainer.new()
	column.position = Vector2(32, 32)
	column.add_theme_constant_override("separation", 12)
	add_child(column)
	for variant in range(UiButton.TEXT + 1):
		var row := HBoxContainer.new()
		column.add_child(row)
		for size in [UiButton.SMALL, UiButton.MEDIUM, UiButton.LARGE]:
			var button := UiButton.new().label("Button %s" % variant).with_variant(variant).with_size(size)
			button.on_click(func(): print("Pressed: ", button.text))
			row.add_child(button)
	column.add_child(UiButton.new().label("Selected").primary().selected())
	column.add_child(UiButton.new().label("Disabled").with_disabled())
	column.add_child(UiButton.new().label("Saving…").primary().loading())
	column.add_child(UiButton.new().label("Outline").primary().outline().rounded(12))
