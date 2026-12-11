extends Node2D

var gm
var enemy := {
	"name": "スライム",
	"hp": 30.0,
	"max_hp": 30.0,
	"atk": 8.0,
	"def": 2.0
}
var turn := "player"
var battle_over := false

func _ready() -> void:
	gm = get_node("/root/GameManager")
	$UI/CommandContainer/AttackButton.pressed.connect(_on_attack)
	$UI/CommandContainer/MagicButton.pressed.connect(_on_magic)
	$UI/CommandContainer/ItemButton.pressed.connect(_on_item)
	$UI/CommandContainer/RunButton.pressed.connect(_on_run)
	_update_status()
	_show_message("スライムが現れた！")

func _process(_delta: float) -> void:
	if battle_over:
		return
	if turn == "enemy":
		_enemy_turn()

func _update_status() -> void:
	$PlayerHP.text = "HP %d/%d" % [int(gm.player["hp"]), int(gm.player["max_hp"])]
	$EnemyHP.text = "HP %d/%d" % [int(enemy["hp"]), int(enemy["max_hp"])]

func _show_message(text: String) -> void:
	$MessageLabel.text = text

func _on_attack() -> void:
	if turn != "player" or battle_over:
		return
	var damage := _calc_damage(float(gm.player["atk"]), enemy["def"])
	enemy["hp"] -= damage
	_show_message("ダメージ %d 与えた！" % [int(damage)])
	_update_status()
	if enemy["hp"] <= 0:
		battle_over = true
		_show_message("勝利！")
		get_tree().create_timer(1.0).timeout.connect(_on_victory)
		return
	turn = "enemy"

func _on_magic() -> void:
	if turn != "player" or battle_over:
		return
	_show_message("魔法（未実装）。")
	turn = "enemy"

func _on_item() -> void:
	if turn != "player" or battle_over:
		return
	_show_message("アイテム（未実装）。")
	turn = "enemy"

func _on_run() -> void:
	if turn != "player" or battle_over:
		return
	_show_message("逃げ切った！")
	get_tree().create_timer(1.0).timeout.connect(_on_victory)

func _enemy_turn() -> void:
	var damage := _calc_damage(enemy["atk"], float(gm.player["def"]))
	gm.player["hp"] -= damage
	_show_message("敵の攻撃！ %d ダメージ" % [int(damage)])
	_update_status()
	if gm.player["hp"] <= 0:
		battle_over = true
		_show_message("敗北…")
		get_tree().create_timer(1.0).timeout.connect(_on_defeat)
		return
	turn = "player"

func _calc_damage(atk: float, def: float) -> int:
	var d := atk - def
	if d < 0:
		d = 0
	return int(d)

func _on_victory() -> void:
	get_tree().change_scene_to_file("res://scenes/Field.tscn")

func _on_defeat() -> void:
	gm.new_game()
	get_tree().change_scene_to_file("res://scenes/Title.tscn")
