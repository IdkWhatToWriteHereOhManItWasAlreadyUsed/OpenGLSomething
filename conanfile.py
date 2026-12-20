import os
from conan import ConanFile
from conan.tools.cmake import cmake_layout
from conan.tools.files import copy


class MyProjectConan(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps", "CMakeToolchain"

    default_options = {
        # "sdl/*:wayland": True,
        # "sdl/*:x11": True,
        "imgui/*:with_sdl3_binding": True,
        "sdl/*:wayland": True,
        "sdl/*:x11": True,
        "glad/*:gl_profile": "compatibility",
        "glad/*:gl_version": "4.6",
    }

    def requirements(self):
        self.requires("sdl/3.4.16")
        self.requires("glm/1.0.3")
        self.requires("stb/cci.20240531")
        self.requires("imgui/1.92.8")
        self.requires("nlohmann_json/3.12.0")
        self.requires("spdlog/1.17.0")
        self.requires("gtest/1.18.0")
        self.requires("glad/0.1.36")
        self.requires("opengl/system")

    def generate(self):
        imgui_res = os.path.join(self.dependencies["imgui"].package_folder, "res", "bindings")
        copy(self, "*opengl3*", imgui_res, os.path.join(self.source_folder, "bindings"))

    def layout(self):
        cmake_layout(self)
