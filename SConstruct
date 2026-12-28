#!/usr/bin/env python
from pathlib import Path
import subprocess

env = SConscript("godot-cpp/SConstruct", {"api_version": "4.7"})
env.Append(CPPPATH=["src", "native/include"])

# CMake owns the native sources and their dependencies. SCons links its archive.
config = "Release" if env["target"] == "template_release" else "Debug"
build = f"build/{env['platform']}-{env['arch']}-{config}"
cmake = ".venv/bin/cmake" if Path(".venv/bin/cmake").exists() else "cmake"


def build_core(target, source, env):
    subprocess.run([cmake, "-S", ".", "-B", build, "-DBUILD_TESTING=OFF",
                    f"-DCMAKE_BUILD_TYPE={config}"], check=True)
    subprocess.run([cmake, "--build", build, "--config", config,
                    "--target", "don_core"], check=True)


core = env.Command(build + "/native/${LIBPREFIX}don_core${LIBSUFFIX}", [], build_core)
AlwaysBuild(core)
env.Prepend(LIBS=core)


name = "don" + env["suffix"]
if env["platform"] == "macos":
    name = "don.macos." + env["target"]
    target = f"bin/macos/lib{name}.framework/lib{name}"
else:
    target = f"bin/{env['platform']}/lib{name}{env.subst('$SHLIBSUFFIX')}"

Default(env.SharedLibrary(target, source=Glob("src/*.cpp")))
