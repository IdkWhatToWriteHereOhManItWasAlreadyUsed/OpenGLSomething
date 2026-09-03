from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, cmake_layout


class OpenGLSomethingConan(ConanFile):
    name = "OpenGLSomething"
    version = "0.1.0"
    license = "MIT"
    settings = "os", "compiler", "build_type", "arch"
    exports_sources = "CMakeLists.txt", "src/*", "res/*"
    generators = "CMakeDeps"

    @property
    def _glfw_version(self):
        return "3.4"

    @property
    def _glew_version(self):
        return "2.2.0"

    @property
    def _glm_version(self):
        return "1.0.3"

    @property
    def _nlohmann_json_version(self):
        return "3.11.3"

    @property
    def _stb_version(self):
        return "cci.20240531"

    def requirements(self):
        self.requires(f"glfw/{self._glfw_version}")
        self.requires(f"glew/{self._glew_version}")
        self.requires(f"glm/{self._glm_version}")
        self.requires(f"nlohmann_json/{self._nlohmann_json_version}")
        self.requires(f"stb/{self._stb_version}")

    def layout(self):
        cmake_layout(self)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.generate()
