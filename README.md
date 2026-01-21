# Audio Manipulation with C

A collection of C programs for digital audio processing that demonstrates low-level systems programming, binary file manipulation, and signal processing algorithms.

## 🎯 Project Overview

This project implements two audio manipulation utilities that process WAV files at the binary level:

1. **`addecho`** - Adds configurable echo effects to audio files
2. **`remvocals`** - Removes vocals from stereo audio tracks using channel subtraction

Both programs work directly with WAV file format specifications, manipulating audio data at the byte level without external libraries.

## 🛠️ Technologies Used

- **C Programming Language** - Systems-level programming
- **GCC Compiler** - With AddressSanitizer for memory safety (`-fsanitize=address`)
- **Make** - Build automation
- **WAV File Format** - Binary audio file format manipulation
- **POSIX APIs** - `getopt` for command-line argument parsing, `unistd.h` for system calls
- **Standard C Libraries** - `stdio.h`, `stdlib.h`, `ctype.h` for I/O, memory management, and character handling

## 🧠 Computer Science Principles Demonstrated

### 1. **Memory Management**
- Dynamic memory allocation with `malloc()` and proper deallocation with `free()`
- Circular buffer implementation for efficient echo delay storage
- Memory leak prevention and AddressSanitizer integration

### 2. **File I/O & Binary Data Processing**
- Binary file reading/writing (`fread`, `fwrite`)
- Direct manipulation of WAV file headers (44-byte header structure)
- Pointer arithmetic for precise byte-level access
- Type casting for multi-byte data interpretation

### 3. **Data Structures & Algorithms**
- **Circular Buffer**: Efficient delay line implementation for echo effect
- **Signal Processing**: Real-time audio sample manipulation
- **Channel Subtraction Algorithm**: Vocal removal via stereo channel difference

### 4. **Error Handling & Robustness**
- Comprehensive error checking for all file operations
- Input validation for command-line arguments
- Edge case handling (files shorter/longer than delay buffer)
- Graceful error messages and proper exit codes

### 5. **Systems Programming**
- Command-line interface design with `getopt`
- Binary data format parsing (WAV file structure)
- Low-level bit manipulation and sample processing

### 6. **Software Engineering Practices**
- Modular code organization with clear sections
- Build system integration (Makefile)
- Test scripts for validation (`cmp_test_DANNY.sh`, `crash_test_AHAMD.sh`)
- Documentation and code comments

## 📋 Programs

### `addecho` - Echo Effect Generator

Adds an echo effect to WAV audio files with configurable delay and volume scaling.

**Features:**
- Configurable delay (in samples)
- Adjustable echo volume scaling
- Handles edge cases (short/long audio files)
- Updates WAV file header to reflect new file size

**Usage:**
```bash
./addecho [-d delay] [-v volume_scale] input.wav output.wav
```

**Options:**
- `-d NUM` - Delay in samples before echo is added (default: 8000)
- `-v NUM` - Volume scaling factor (echo volume = original / NUM, default: 4)

**Examples:**
```bash
# Default settings (8000 sample delay, 1/4 volume)
./addecho input.wav output.wav

# Custom delay and volume
./addecho -d 12000 -v 2 input.wav echo.wav

# Options can be in any order
./addecho -v 4 -d 20000 input.wav output.wav
```

**How it works:**
1. Reads WAV file header (44 bytes) and updates file size fields
2. Uses a circular buffer to store delayed audio samples
3. Mixes original audio with scaled, delayed samples
4. Handles edge cases where audio is shorter or longer than delay buffer

### `remvocals` - Vocal Remover

Removes vocals from stereo WAV files by subtracting left and right channels.

**Usage:**
```bash
./remvocals input.wav output.wav
```

**How it works:**
- Reads stereo audio samples (left and right channels)
- Calculates difference: `(left - right) / 2`
- Writes the result to both channels (mono output)
- This technique exploits the fact that vocals are typically centered in stereo mixes

## 🚀 Building

Compile the project using the provided Makefile:

```bash
make addecho
```

The Makefile includes:
- `-Wall -Werror` for strict compilation warnings
- `-g` for debugging symbols
- `-fsanitize=address` for runtime memory error detection

**Clean build artifacts:**
```bash
make clean
```

## 📁 Project Structure

```
.
├── addecho.c          # Echo effect implementation
├── remvocals.c        # Vocal removal implementation
├── makefile           # Build configuration
├── test_files/        # Test audio files and scripts
│   ├── _sounds_in/    # Input test files
│   ├── _sounds_out/   # Expected output files
│   ├── cmp_test_DANNY.sh    # Comparison tests
│   └── crash_test_AHAMD.sh  # Error handling tests
└── _old_files/        # Previous versions (for reference)
```

## 🧪 Testing

The project includes comprehensive test scripts:

- **`cmp_test_DANNY.sh`** - Validates output against expected results for various parameter combinations
- **`crash_test_AHAMD.sh`** - Tests error handling and input validation

Run tests from the `test_files/` directory:
```bash
cd test_files
./cmp_test_DANNY.sh
./crash_test_AHAMD.sh
```

## 📝 Technical Details

### WAV File Format
- **Header Size**: 44 bytes
- **Sample Format**: 16-bit signed integers (`short`)
- **Header Fields Modified**: File size at byte positions 4 and 40

### Echo Algorithm
- Uses circular buffer (ring buffer) for O(1) delay access
- Time complexity: O(n) where n is number of samples
- Space complexity: O(d) where d is delay in samples

### Vocal Removal Algorithm
- Based on phase cancellation principle
- Assumes vocals are centered (same in both channels)
- Background instruments often have stereo separation, so they remain

## 🎓 Educational Value

This project demonstrates:
- Low-level systems programming in C
- Binary file format manipulation
- Real-time signal processing concepts
- Memory-efficient algorithms (circular buffers)
- Robust error handling and input validation
- Command-line tool development
- Build system integration

## 📄 License

This project appears to be an educational assignment demonstrating audio processing and systems programming concepts.

## 🔗 Related Resources

- [WAV File Format Specification](https://en.wikipedia.org/wiki/WAV)
- [Digital Signal Processing Basics](https://en.wikipedia.org/wiki/Digital_signal_processing)
- [AddressSanitizer Documentation](https://github.com/google/sanitizers/wiki/AddressSanitizer)
