from conan import ConanFile


class Aoc2026Cpp(ConanFile):
    name = "aoc2026_cpp"
    version = "1.0.0"

    settings = "os", "arch", "compiler", "build_type"

    generators = "CMakeDeps", "CMakeToolchain"

    def requirements(self):
        self.requires("fmt/11.0.2")
        self.requires("z3/4.16.0")

        self.test_requires("gtest/1.15.0")
