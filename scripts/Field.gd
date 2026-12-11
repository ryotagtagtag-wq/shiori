extends Node2D

const TILE_SIZE := 16
const MAP_WIDTH := 32
const MAP_HEIGHT := 32
const MOVE_COOLDOWN := 0.15

var gm
var player_sprite: Sprite2D
var camera: Camera2D
var dialogue_label: Label
var choice_container: VBoxContainer
var move_timer := 0.0
var choices: Array = []

func _ready() -> void:
	gm = get_node("/root/GameManager")
	player_sprite = $Player
	camera = $Camera2D
	dialogue_label = $UI/DialogueLabel
	choice_container = $UI/ChoiceContainer
	var tex := load("res://assets/gfx/character_hero.png")
	if tex != null:
		player_sprite.texture = tex
	_player_update_position()
	_show_dialogue("ここは…どこだ。名前も、来た道も、思い出せない。", [
		{"text": "案内人に話しかける", "action": "npc"},
		{"text": "栞を挟む（セーブ）", "action": "bookmark"},
	])

func _process(delta: float) -> void:
	move_timer += delta
	if move_timer < MOVE_COOLDOWN:
		return
	move_timer = 0.0
	var dx := 0
	var dy := 0
	if Input.is_key_pressed(KEY_UP) or Input.is_key_pressed(KEY_W):
		dy = -1
		gm.player["facing"] = 0
	elif Input.is_key_pressed(KEY_DOWN) or Input.is_key_pressed(KEY_S):
		dy = 1
		gm.player["facing"] = 1
	elif Input.is_key_pressed(KEY_LEFT) or Input.is_key_pressed(KEY_A):
		dx = -1
		gm.player["facing"] = 2
	elif Input.is_key_pressed(KEY_RIGHT) or Input.is_key_pressed(KEY_D):
		dx = 1
		gm.player["facing"] = 3
	if dx != 0 or dy != 0:
		_attempt_move(dx, dy)

func _input(event: InputEvent) -> void:
　	if event.is_key_pressed():
		if event.get_keycode() == KEY_ESCAPE or event.get_keycode() == KEY_X:
			_open_menu()
		elif event.get_keycode() == KEY_Z or event.get_keycode() == KEY_ENTER or event.get_keycode() == KEY_SPACE:
			_attempt_interact()

func _attempt_move(dx: int, dy: int) -> void:
	var nx: int = int(gm.player["tile_x"]) + dx
	var ny: int = int(gm.player["tile_y"]) + dy
	if nx < 0 or nx >= MAP_WIDTH or ny < 0 or ny >= MAP_HEIGHT:
		return
	gm.player["tile_x"] = nx
	gm.player["tile_y"] = ny
	_player_update_position()
	_check_encounter()

func _player_update_position() -> void:
	player_sprite.position = Vector2(int(gm.player["tile_x"]) * TILE_SIZE, int(gm.player["tile_y"]) * TILE_SIZE)
	camera.position = player_sprite.position

func _check_encounter() -> void:
	if randf() < 0.1:
		get_tree().change_scene_to_file("res://scenes/Battle.tscn")

func _attempt_interact() -> void:
	var tx: int = int(gm.player["tile_x"])
	var ty: int = int(gm.player["tile_y"])
	var facing: int = int(gm.player["facing"])
	match facing:
		0: ty -= 1
		1: ty += 1
		2: tx -= 1
		3: tx += 1
	if tx == 3 and ty == 4:
		_show_dialogue("おや、またひとり迷い人が。栞を挟むと、その瞬間が保存される。", [
			{"text": "栞を挟む（セーブ）", "action": "bookmark"},
			{"text": "別れる", "action": "none"},
		])
		return
	if tx == 10 and ty == 10:
		_show_dialogue("古都への道です。", [])
		return
	_show_dialogue("何もありません。", [])

func _show_dialogue(text: String, opts: Array) -> void:
	dialogue_label.text = text
	for c in choice_container.get_children():
		c.queue_free()
	choices = opts
	for i in range(opts.size()):
		var b := Button.new()
		b.text = opts[i]["text"]
		b.pressed.connect(_on_choice_selected.bind(i))
		choice_container.add_child(b)

func _on_choice_selected(index: int) -> void:
	var opt: Dictionary = choices[index]
	if opt.has("action"):
		if opt["action"] == "bookmark":
			_save_bookmark()
		elif opt["action"] == "npc":
			_show_dialogue("栞を探すといい。過去の栞へ戻れば、取り返しのつかない選択もやり直せる。", [])
			return
	_show_dialogue("承知しました。", [])

func _save_bookmark() -> void:
	gm.save(1)
	_show_dialogue("栞を挟みました。セーブ完了（スロット1）。", [])

func _open_menu() -> void:
	gm.menu_return_scene = "res://scenes/Field.tscn"
	get_tree().change_scene_to_file("res://scenes/Menu.tscn")
