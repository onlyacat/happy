# Happy Coder C++

C++ rewrite of Happy Coder CLI, a tool for using Claude Code, Codex, and Gemini from anywhere with end-to-end encryption.

## Features

- Command line interface for Claude Code, Codex, and Gemini
- Session management with local and remote modes
- End-to-end encryption
- Cross-platform support (Windows, macOS, Linux)
- Performance optimized

## Dependencies

- C++17 or higher
- CMake 3.15 or higher
- Boost 1.70 or higher (program_options, system, filesystem)
- OpenSSL
- nlohmann-json
- Google Test (for testing)

## Building

### Linux

1. Install dependencies:

```bash
# Ubuntu/Debian
sudo apt-get install build-essential cmake libboost-all-dev libssl-dev nlohmann-json3-dev libgtest-dev

# Fedora/CentOS
sudo dnf install gcc-c++ cmake boost-devel openssl-devel nlohmann-json-devel gtest-devel
```

2. Build the project:

```bash
mkdir -p build
cd build
cmake ..
cmake --build .
```

### macOS

1. Install dependencies using Homebrew:

```bash
brew install cmake boost openssl nlohmann-json googletest
```

2. Build the project:

```bash
mkdir -p build
cd build
cmake ..
cmake --build .
```

### Windows

1. Install dependencies using vcpkg:

```bash
vcpkg install boost-program-options boost-system boost-filesystem openssl nlohmann-json gtest
```

2. Build the project:

```bash
mkdir -p build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release
```

## Running Tests

```bash
cd build
ctest
```

## Installation

```bash
# Linux/macOS
cd build
sudo cmake --install .

# Windows (run as administrator)
cd build
cmake --install . --config Release
```

## Usage

```bash
# Start Claude session
happy

# Start Codex session
happy codex

# Start Gemini session
happy gemini

# Help
happy --help
```

## Configuration

Configuration files are stored in `~/.happy/config.json`.

## License

MIT License