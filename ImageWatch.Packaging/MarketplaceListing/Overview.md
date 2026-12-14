Image Watch (Fork) is a watch window for viewing in-memory images and matrices when debugging native C++ code.

The current version has built-in support for OpenCV image types (e.g. cv::Mat or cv::cuda::GpuMat) and Eigen matrices. To enable user-defined image types please refer to the Image Watch documentation.

This version works with Visual Studio 2026.

Quick Start: Simply break in the debugger and select View > Other Windows > Image Watch (Fork). Alternatively, click on the magnifying glass icon next to an image variable in your Locals window or on the debugger Data Tip.

This extension is based on the official Image Watch code, which Microsoft has open-sourced in April 2026 and the fork https://github.com/patrikhuber/image-watch. As the official Microsoft repository is archive-only (Microsoft discontinued the extension), development has continued in the fork at https://github.com/soemay/image-watch. 

In this first release (2.0.0-beta) of the new fork, the following things were fixed/added:

- Added `cv::cuda::GpuMat` visualization with on-demand GPU-to-host pixel
  downloads during preview and refresh operations.
- Added OpenCV 5.1 type decoding, including the five-bit depth field, float16,
  bool, and other OpenCV 5 depth types, while retaining OpenCV 4 compatibility.
- Fixed OpenCV 5 channel counts above 128 and made Mat/GpuMat Natvis version
  detection independent of x86/x64 pointer width.
- Prevented GpuMat type registration from affecting the existing OpenCV
  `cv::Mat` and `cv::Mat_<*>` visualizations.
- Rebranded the extension as **Image Watch (Fork)**, assigned independent
  VSIX/package/service identities, and updated publisher and license metadata.
- Updated MessagePack to 2.5.303.
- Fixed Visual Studio threading warnings by enforcing UI-thread access and
  using Joinable Task Factory transitions for deferred work.

Supported target platforms: Windows on x86/x64.

![Screenshot of the Image Watch window](image.png)
