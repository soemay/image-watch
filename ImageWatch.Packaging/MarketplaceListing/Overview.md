Image Watch (Fork) is a watch window for viewing in-memory images and matrices when debugging native C++ code.

The current version has built-in support for OpenCV image types (e.g. cv::Mat) and Eigen matrices. To enable user-defined image types please refer to the Image Watch documentation.

This version works with Visual Studio 2026.

Quick Start: Simply break in the debugger and select View > Other Windows > Image Watch (Fork). Alternatively, click on the magnifying glass icon next to an image variable in your Locals window or on the debugger Data Tip.

This extension is based on the official Image Watch code, which Microsoft has open-sourced in April 2026 and the fork https://github.com/patrikhuber/image-watch. As the official Microsoft repository is archive-only (Microsoft discontinued the extension), development has continued in the fork at https://github.com/soemay/image-watch. 

In this first release (2.0.0-beta) of the new fork, the following things were fixed/added:


Supported target platforms: Windows on x86/x64.

![Screenshot of the Image Watch window](image.png)
