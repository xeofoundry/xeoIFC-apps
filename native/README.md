<!-- Generated file: edit the source in the dev repository. sha256:57f65f29708f059a -->
# Native library

[Back to xeoIFC apps](../README.md#5-native-library)

`xeoifc.dll` (`libxeoifc.so` on Linux) exposes the whole xeoIFC toolkit through one plain C header, `xeoifc.h`. Download it
from the [releases page](https://github.com/xeofoundry/xeoIFC-apps/releases/): `xeoifc-lib-windows-amd64.zip`,
`xeoifc-lib-linux-amd64.zip` or `xeoifc-lib-linux-arm64.zip` (header, library, licence). Any program that
can call C loads it: C++, C# (P/Invoke), Python (ctypes), Delphi, Java (JNA); desktop GUI applications and headless server processes
alike. Small working programs in C, C# and Python are in [examples](../examples); the
[Build on xeoIFC](https://xeofoundry.github.io/xeoIFC/showcase/integrate/) page lists every platform and recipe. A host can use any subset of its function groups: the document API session, the IFC export (split and merge), background
load jobs with progress callbacks, and the wgpu renderer drawing into a native window handle.

Function groups and a C example:
[architecture/integration-map.md](https://github.com/xeofoundry/xeoIFC/blob/main/architecture/integration-map.md#native-library-xeoifcdll-c-abi-any-language)

Three open-source (MIT) desktop viewers are built on the library, each with its source code in the download:
[xeoIFC Qt](../README.md#2-xeoifc-qt) (C++ / Qt 6, Windows and Linux), [xeoIFC gpui](../README.md#3-xeoifc-gpui) (Rust / gpui,
Windows) and [xeoIFC WPF](../README.md#4-xeoifc-wpf) (C# / WPF, Windows).
