extends SceneTree

func _init() -> void:
	var greeter := DonGreeter.new()
	var message := greeter.greet("Jack")
	if message != "Hello, Jack! Greetings from C++.":
		push_error("Unexpected greeting: " + message)
		quit(1)
		return

	if greeter.greet("Zoë 世界") != "Hello, Zoë 世界! Greetings from C++.":
		push_error("UTF-8 conversion failed")
		quit(1)
		return

	print(message)
	quit(0)
