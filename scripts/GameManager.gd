extends Node

const SAVE_DIR := "user://saves/"
const SLOT_COUNT := 3
const FLAG_COUNT := 256

var menu_return_scene := "res://scenes/Field.tscn"

var player := {
	"map_id": 0,
	"tile_x": 0,
	"tile_y": 0,
	"facing": 3,
	"hp": 100.0,
	"max_hp": 100.0,
	"mp": 50.0,
	"max_mp": 50.0,
	"atk": 10.0,
	"def": 5.0
}
var flags: Array[int] = [0, 0, 0, 0, 0, 0, 0, 0]
var choice_history: Array[int] = []
var current_map_id := 0
var current_node := 0
var play_time_ms := 0
var items: Array[int] = []
var game_over := false

func _ready() -> void:
	var da := DirAccess.open("user://")
	if da != null and not da.dir_exists_absolute("saves"):
		da.make_dir_absolute("saves")

func slot_path(slot: int) -> String:
	return "user://saves/slot%02d.sav" % [slot]

func save(slot: int) -> bool:
	if slot < 1 or slot > SLOT_COUNT:
		return false
	var cfg := ConfigFile.new()
	cfg.set_value("meta", "slot", slot)
	cfg.set_value("meta", "map_id", player["map_id"])
	cfg.set_value("meta", "tile_x", player["tile_x"])
	cfg.set_value("meta", "tile_y", player["tile_y"])
	cfg.set_value("meta", "facing", player["facing"])
	cfg.set_value("meta", "hp", player["hp"])
	cfg.set_value("meta", "mp", player["mp"])
	cfg.set_value("meta", "atk", player["atk"])
	cfg.set_value("meta", "def", player["def"])
	cfg.set_value("meta", "play_time_ms", play_time_ms)
	cfg.set_value("meta", "current_node", current_node)
	cfg.set_value("items", "count", items.size())
	for i in range(items.size()):
		cfg.set_value("items", "item_%d" % [i], items[i])
	cfg.set_value("flags", "bitmap", _array_to_csv(flags))
	cfg.set_value("history", "choices", _array_to_csv(choice_history))
	var err = cfg.save(slot_path(slot))
	return err == OK

func load(slot: int) -> bool:
	if slot < 1 or slot > SLOT_COUNT:
		return false
	var path = slot_path(slot)
	if not FileAccess.file_exists(path):
		return false
	var cfg := ConfigFile.new()
	var err = cfg.load(path)
	if err != OK:
		return false
	player["map_id"] = cfg.get_value("meta", "map_id", 0)
	player["tile_x"] = cfg.get_value("meta", "tile_x", 0)
	player["tile_y"] = cfg.get_value("meta", "tile_y", 0)
	player["facing"] = cfg.get_value("meta", "facing", 3)
	player["hp"] = cfg.get_value("meta", "hp", 100.0)
	player["mp"] = cfg.get_value("meta", "mp", 50.0)
	player["atk"] = cfg.get_value("meta", "atk", 10.0)
	player["def"] = cfg.get_value("meta", "def", 5.0)
	play_time_ms = cfg.get_value("meta", "play_time_ms", 0)
	current_node = cfg.get_value("meta", "current_node", 0)
	flags = _csv_to_array(cfg.get_value("flags", "bitmap", ""))
	choice_history = _csv_to_array(cfg.get_value("history", "choices", ""))
	var item_count = cfg.get_value("items", "count", 0)
	items = []
	for i in range(item_count):
		items.append(cfg.get_value("items", "item_%d" % [i], 0))
	return true

func new_game() -> void:
	player = {
		"map_id": 0,
		"tile_x": 0,
		"tile_y": 0,
		"facing": 3,
		"hp": 100.0,
		"max_hp": 100.0,
		"mp": 50.0,
		"max_mp": 50.0,
		"atk": 10.0,
		"def": 5.0
	}
	flags = [0, 0, 0, 0, 0, 0, 0, 0]
	choice_history = []
	current_map_id = 0
	current_node = 0
	play_time_ms = 0
	items = []
	game_over = false

func is_flag_set(flag_id: int) -> bool:
	if flag_id < 0 or flag_id >= FLAG_COUNT:
		return false
	return (flags[flag_id >> 5] >> (flag_id & 31)) & 1 == 1

func set_flag(flag_id: int) -> void:
	if flag_id < 0 or flag_id >= FLAG_COUNT:
		return
	flags[flag_id >> 5] |= (1 << (flag_id & 31))

func add_choice(choice_id: int) -> void:
	choice_history.push_back(choice_id)

func _array_to_csv(arr: Array) -> String:
	var s := ""
	for i in range(arr.size()):
		if i > 0:
			s += ","
		s += str(arr[i])
	return s

func _csv_to_array(s: String) -> Array[int]:
	var out: Array[int] = []
	if s == "":
		return out
	for p in s.split(","):
		if p != "":
			out.push_back(p.to_int())
	return out
