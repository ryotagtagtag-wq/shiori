extends Control

var gm

func _ready() -> void:
	gm = get_node("/root/GameManager")
	$VBoxContainer/StartButton.grab_focus()
	$VBoxContainer/StartButton.pressed.connect(_on_new_game)
	$VBoxContainer/LoadButton.pressed.connect(_on_load_pressed)
	$VBoxContainer/QuitButton.pressed.connect(_on_quit_pressed)

func _on_new_game() -> void:
	gm.new_game()
	get_tree().change_scene_to_file("res://scenes/Field.tscn")

func _on_load_pressed() -> void:
	gm.menu_return_scene = "res://scenes/Field.tscn"
	get_tree().change_scene_to_file("res://scenes/Menu.tscn")

func _on_quit_pressed() -> void:
	get_tree().quit()
