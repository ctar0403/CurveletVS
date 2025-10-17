# Curvelet Visual Studio 2022 Project

This project provides a clean, ready-to-compile Visual Studio 2022 Community solution for the Curvelet library on Windows 64-bit, implementing the USDDT-Version (fdct_usfft_cpp).

## Project Structure

```
CurveletVS/
├── src/                    # Curvelet library source files
│   ├── fdct_usfft.hpp      # Main header file
│   ├── fdct_usfft.cpp      # Forward transform implementation
│   ├── afdct_usfft.cpp     # Adjoint transform implementation
│   ├── ifdct_usfft.cpp     # Inverse transform implementation
│   ├── fdct_usfft_param.cpp # Parameter computation
│   ├── *.hpp               # Supporting header files
│   └── CurveletLib.vcxproj # Static library project
├── test/                   # Test application
│   ├── main.cpp            # Main test program
│   ├── bmp.hpp/.cpp        # BMP image handling (no external libs)
│   └── CurveletTest.vcxproj # Console application project
├── thirdparty/             # Third-party dependencies
│   └── fftw/               # FFTW pre-compiled binaries
│       ├── fftw3.h         # FFTW header
│       ├── libfftw3-3.dll  # FFTW runtime DLL
│       └── libfftw3-3.lib  # FFTW import library
└── CurveletVS.sln          # Visual Studio solution file
```

## Build Requirements

- **Visual Studio 2022 Community** (free download from Microsoft)
- **Windows 10/11 64-bit**
- No additional installers or package managers required

## Build Instructions

1. **Open the Solution**:
   - Launch Visual Studio 2022 Community
   - File → Open → Project/Solution
   - Navigate to `CurveletVS/CurveletVS.sln` and open it

2. **Build Configuration**:
   - Set active configuration to `Release` or `Debug` (both work)
   - Set active platform to `x64`
   - Build → Build Solution (or press F7)

3. **Run the Test**:
   - Set `CurveletTest` as the startup project (right-click → Set as Startup Project)
   - Debug → Start Without Debugging (or press Ctrl+F5)

## What the Test Does

The test application demonstrates:

1. **Creates a synthetic test image** (256x256 checkerboard pattern)
2. **Performs forward curvelet transform** using 4 scales and 8 angles
3. **Applies coefficient thresholding** to simulate denoising (removes small coefficients)
4. **Performs inverse transform** to reconstruct the image
5. **Saves results** as BMP files for visual inspection

### Output Files
- `test_input.bmp` - Original synthetic test image
- `test_output.bmp` - Reconstructed image after thresholding

## Configuration Details

### Project Settings
- **Platform**: x64 (64-bit)
- **Toolset**: Visual Studio 2022 (v143)
- **C++ Standard**: C++17
- **Runtime Library**: Multi-threaded (/MT for Release, /MTd for Debug)

### FFTW Integration
- Pre-compiled FFTW 3.3.5 DLLs are included in `thirdparty/fftw/`
- No separate FFTW installation required
- Library automatically linked via project settings

## Runtime Requirements

To run the compiled executable:

1. **Copy FFTW DLL**: Copy `thirdparty/fftw/libfftw3-3.dll` to the same directory as the executable
2. **Run**: Execute `CurveletTest.exe` from command line or double-click

The application is completely self-contained and requires no additional runtime installations.

## Technical Notes

- **Memory Management**: Uses custom matrix/vector classes optimized for FFT operations
- **Complex Numbers**: All computations use `std::complex<double>`
- **Threading**: Single-threaded implementation (FFTW can be configured for multi-threading if needed)
- **Image Format**: BMP support implemented without external libraries

## Troubleshooting

### Build Errors
- Ensure you're using Visual Studio 2022 (not older versions)
- Verify x64 platform is selected
- Check that all source files are included in the project

### Runtime Errors
- Ensure `libfftw3-3.dll` is in the executable directory
- Verify Windows 10/11 64-bit
- Check console output for specific error messages

### Performance
- Release build is significantly faster than Debug
- Transform time depends on image size and number of scales/angles
- Typical 256x256 image processes in under 1 second on modern hardware

## License

This implementation is based on the CurveLab library by Lexing Ying. Please refer to the original CurveLab documentation for licensing information.