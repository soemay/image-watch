# Image Watch (Fork) for Visual Studio

Visual Studio extension providing a watch window for visualizing in-memory images (bitmaps) when debugging native C++ code.

# Required Workloads and Components

Workloads
- .NET Desktop Development
- Desktop Development with C++
- Visual Studio Extension Development

Components
- C++ Spectre Mitigated libraries for x64/86 (Latest MSVC) 
- Windows 10 SDK
- .NET Framework 4.7.2 targeting pack

# Getting started

1) Open ImageWatch.sln in Visual Studio 2022 or later.
2) Choose Debug or Release configuration.
3) Select "Build" > "Build Solution".
4) To run tests:
    * Open "Test" > "Test Explorer".
    * Select "Run All ..." or "Run".
        * Note: Tests can be grouped by Traits; Categories "Perf" and "Slow" might be better suited for Release configuration.
5) To run the extension:
    * Open context menu for ImageWatch.Packaging project in Solution Explorer.
    * Select "Set as Startup Project".
    * Select "Debug" > "Start Debugging"

# Additional notes

Project Test/ConsoleApplication1 is provided as a sample OpenCV application to manually test Image Watch functionality on.
Once its required dependencies are acquired (e.g., through vcpkg), it can be added to the solution build via "Build" > "Configuration Manager".

## OpenCV CUDA images

Image Watch can visualize `cv::cuda::GpuMat` objects. The GPU pixels are not
copied when locals are enumerated or when only the matrix metadata is read.
Adding an actively displayed `GpuMat` to Image Watch, expanding its preview, or
refreshing it performs a blocking `cudaMemcpy2D()` into a temporary host
buffer in the paused debuggee. The buffer is released after Image Watch copied
the pixels.

Function evaluation and OpenCV debug symbols must be available for the
download to work. The transfer can report failure when the CUDA context is
invalid or if the debugger cannot evaluate `cudaMemcpy2D()`.
