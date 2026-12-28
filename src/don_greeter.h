#pragma once

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/string.hpp>

class DonGreeter : public godot::RefCounted
{
	GDCLASS(DonGreeter, godot::RefCounted)

protected:
	static void _bind_methods();

public:
	godot::String greet(const godot::String &name) const;
};
