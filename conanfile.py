
from conan import ConanFile


class Aoc2026Cpp(ConanFile):
    name = "aoc2026_cpp"
    version = "1.0.0"

    settings = "os", "arch", "compiler", "build_type"

    requires = "fmt/11.0.2"

    generators = "CMakeDeps", "CMakeToolchain"
