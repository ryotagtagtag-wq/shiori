extends Control

var gm
var return_scene := "res://scenes/Field.tscn"

func _ready() -> void:
	gm = get_node("/root/GameManager")
	_update_status()
	$VBoxContainer/SaveSlot1.pressed.connect(_on_save.bind(1))
	$VBoxContainer/SaveSlot2.pressed.connect(_on_save.bind(2))
	$VBoxContainer/SaveSlot3.pressed.connect(_on_save.bind(3))
	$VBoxContainer/LoadSlot1.pressed.connect(_on_load.bind(1))
	$VBoxContainer/LoadSlot2.pressed.connect(_on_load.bind(2))
	$VBoxContainer/LoadSlot3.pressed.connect(_on_load.bind(3))
	$VBoxContainer/BackButton.pressed.connect(_on_back)

func _update_status() -> void:
	var txt := "マップID: %d\n位置: %d,%d\nHP: %d/%d\nMP: %d/%d\nATK: %d\nDEF: %d" % [
		int(gm.player["map_id"]), int(gm.player["tile_x"]), int(gm.player["tile_y"]),
		int(gm.player["hp"]), int(gm.player["max_hp"]),
		int(gm.player["mp"]), int(gm.player["max_mp"]),
		int(gm.player["atk"]), int(gm.player["def"])]
	$VBoxContainer/StatusLabel.text = txt

func _on_save(slot: int) -> void:
	gm.save(slot)
	_update_status()

func _on_load(slot: int) -> void:
	if gm.load(slot):
		get_tree().change_scene_to_file(return_scene)

func _on_back() -> void:
	get_tree().change_scene_to_file(return_scene)
