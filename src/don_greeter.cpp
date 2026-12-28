#include "don_greeter.h"
#include "don/greeter.h"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void DonGreeter::_bind_methods()
{
	ClassDB::bind_method(D_METHOD("greet", "name"), &DonGreeter::greet);
}

String DonGreeter::greet(const String &name) const
{
	const CharString utf8 = name.utf8();
	const auto message = don::greet(std::string(utf8.get_data(), utf8.length()));
	return String::utf8(message.data(), message.size());
}
