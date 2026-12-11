<!-- Generated file: edit the source in the dev repository. sha256:d2789c70cfd77e9d -->
<h1 align="center">
  <a href="https://xeofoundry.github.io/xeoIFC-apps/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="docs/showcase/readme/xeoIFC-logo-on-dark.svg">
      <img src="docs/showcase/readme/xeoIFC-logo-on-light.svg" width="320" alt="xeoIFC">
    </picture>
  </a>
</h1>

<h3 align="center">Apps, native library and showcases built on the xeoIFC toolkit</h3>

<p align="center">
  <a href="https://xeofoundry.github.io/xeoIFC-apps/showcase/garabit/"><img src="docs/showcase/readme/Garabit-viaduct-bearing-xeoIFC.webp"
  width="100%" alt="xeoIFC Web with the Garabit viaduct: a bearing of the arch, cut by a section plane, with the element tree and the property panel"></a>
</p>

<p align="center"><sub>In the picture: xeoIFC Web with the Garabit viaduct. 9 IFC files in one scene, 678,768 rivets. See the
<a href="https://xeofoundry.github.io/xeoIFC-apps/showcase/garabit/">showcase</a>.</sub></p>

> [!TIP]
> Quick start: open [xeoIFC Web](https://xeofoundry.github.io/xeoIFC-apps/) and drop an `.ifc` or `.ifczip` file on it. The
> file is processed in your browser; nothing is uploaded.

This repository holds the applications on [xeoIFC](https://github.com/xeofoundry/xeoIFC), the IFC toolkit for reading,
querying, tessellating, converting and writing IFC (IFC 2x3 to IFC 4.3). The toolkit itself, the command-line converter and the
WebAssembly library, is in the [xeoIFC repository](https://github.com/xeofoundry/xeoIFC).

| | Platform | Built on | Download |
|---|---|---|---|
| [xeoIFC Web](#1-xeoifc-web) | Browser (WebGPU) | WebAssembly library | [Open in the browser](https://xeofoundry.github.io/xeoIFC-apps/) |
| [xeoIFC Qt](#2-xeoifc-qt) | Windows, Linux | `xeoifc.dll`, C++ / Qt 6 | `xeoifc-qt-windows-amd64.zip` |
| [xeoIFC gpui](#3-xeoifc-gpui) | Windows | `xeoifc.dll`, Rust / gpui | `xeoifc-gpui-windows-amd64.zip` |
| [xeoIFC WPF](#4-xeoifc-wpf) | Windows | `xeoifc.dll`, C# / WPF | `xeoifc-wpf-windows-amd64.zip` |
| [Native library](#5-native-library) | Windows x64, Linux x64 and arm64 | C ABI | `xeoifc-lib-<platform>.zip` |

Downloads: [Releases](https://github.com/xeofoundry/xeoIFC-apps/releases/). The desktop viewers ship ready to run, with their
source code (MIT) in the `source/` folder of the zip.

## 1. xeoIFC Web

xeoIFC Web is a browser IFC viewer on the xeoIFC WebAssembly library. IFC files are processed in the browser with
WebAssembly and WebGPU; nothing is uploaded.

<a href="https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-web/">
  <img width="900" alt="xeoIFC Web showing the Viadotto Acerno bridge - click for the live version of this view" src="https://github.com/user-attachments/assets/c5272d82-81b3-41b8-8290-16657814b002" />
</a>

Click the image for the [live version of this view](https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-web/): the
showcase page of xeoIFC Web, with the running viewer and the calls it makes to the library. Or open the model (Viadotto Acerno,
IFC 4.3) in the [full viewer](https://xeofoundry.github.io/xeoIFC-apps/?load=Viadotto-Acerno.ifczip).

xeoIFC Web supports
- Loading of any number of files into one scene.
- Selecting elements in the tree view or 3D view, show element properties and property sets/quantities.
- Search for GUIDs, names, types etc.
- Load terrain from public GIS databases around georeferenced IFC models.
- Export of selected elements to a new IFC file (split).
- Export of several loaded files to a new IFC file (merge).
- Export to I3S scene layer packages (`.slpk`) for Esri ArcGIS, global or local:
  [Esri ArcGIS export](https://github.com/xeofoundry/xeoIFC/blob/main/esri/README.md).
- BCF, Minimap, storey shift, clip planes, measuring tool, compare revisions tool.
- File types: .ifc,.ifczip,.jt,.stp,.step,.glb,.bcf,.bcfzip,.las,.laz

A model on the web opens directly with `?load=`, for example
`https://xeofoundry.github.io/xeoIFC-apps/?load=Viadotto-Acerno.ifczip`.

To build your own web application on the same library, use the
[WebAssembly library](https://github.com/xeofoundry/xeoIFC/blob/main/webassembly/README.md) (`xeoifc-wasm.zip`).

## 2. xeoIFC Qt

<a href="https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-qt/">
  <img width="900" alt="xeoIFC Qt, an open-source desktop IFC viewer on xeoifc.dll: steel frame, ducts and plumbing of a clinic building, with a selected duct and its flow properties - click for the showcase page" src="docs/showcase/readme/xeoIFC-Qt-Clinic.png" />
</a>

<sub>In the picture: structure, HVAC, plumbing and electrical models of the Medical Clinic sample building in one scene, with a
selected duct and its properties.</sub>

xeoIFC Qt is an open-source (MIT) desktop IFC viewer for Windows and Linux: about 4,500 lines of C++ with Qt 6 Widgets on
`xeoifc.dll`. It loads large IFC files and many files at once, shows the model tree and the properties, finds elements and
writes a selection, or several loaded files, to a new IFC file (split and merge).

Click the image for the [showcase page](https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-qt/) with the calls it
makes and measured load times. `xeoifc-qt-windows-amd64.zip` is ready to run and has the source code, a Visual Studio
solution and a CMake project in `source/`.

## 3. xeoIFC gpui

<a href="https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-gpui/">
  <img width="900" alt="xeoIFC gpui, an open-source desktop IFC viewer in Rust on xeoifc.dll, with the Duplex model - click for the showcase page" src="docs/showcase/xeoifc-gpui/xeoifc-gpui.png" />
</a>

xeoIFC gpui is an open-source (MIT) desktop IFC viewer for Windows without Qt: about 1,900 lines of Rust with gpui, the UI
framework of the Zed editor, on `xeoifc.dll`. The [showcase page](https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-gpui/)
shows how a gpui window hosts the 3D view of the library. `xeoifc-gpui-windows-amd64.zip` is ready to run and has the Cargo
project in `source/`.

## 4. xeoIFC WPF

<a href="https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-wpf/">
  <img width="900" alt="xeoIFC WPF, an open-source desktop IFC viewer in C# on xeoifc.dll, with the Duplex model - click for the showcase page" src="docs/showcase/xeoifc-wpf/xeoifc-wpf.png" />
</a>

xeoIFC WPF is an open-source (MIT) desktop IFC viewer for Windows in C#: about 6,500 lines of C# and XAML with WPF on .NET 10,
on `xeoifc.dll` through P/Invoke, with the features of xeoIFC Qt. The
[showcase page](https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-wpf/) shows how a WPF window hosts the 3D view of the
library. `xeoifc-wpf-windows-amd64.zip` is ready to run (it needs the .NET 10 Desktop Runtime) and has the .NET project in
`source/`.

## 5. Native library

`xeoifc.dll` (`libxeoifc.so` on Linux) exposes the xeoIFC toolkit through one plain C header, `xeoifc.h`, for desktop and
server applications in C++, C# (P/Invoke), Python (ctypes), Delphi, Java (JNA) and other languages. The three viewers above are
built on it. A host can use any subset of its function groups: the document API session, the IFC export (split and merge),
background load jobs with progress callbacks, and the wgpu renderer drawing into a native window handle.

| Package | Contents |
|---|---|
| `xeoifc-lib-windows-amd64.zip` | `include/xeoifc.h`, `lib/windows-x64/xeoifc.dll` (with `xeoifc.dll.lib`), licence, notices |
| `xeoifc-lib-linux-amd64.zip` | `include/xeoifc.h`, `lib/linux-x64/libxeoifc.so`, licence, notices |
| `xeoifc-lib-linux-arm64.zip` | `include/xeoifc.h`, `lib/linux-arm64/libxeoifc.so`, licence, notices |

The same small program, which loads an IFC file, finds the external walls with one document API query and writes them to a new
IFC file, is in [examples](examples) in three languages:

| Folder | Language |
|---|---|
| [examples/c](examples/c) | C11, CMake |
| [examples/csharp](examples/csharp) | C# (.NET 8, P/Invoke) |
| [examples/python](examples/python) | Python 3.8+ (ctypes, no packages) |

Library details: [Native library](native/README.md). Every platform and recipe:
[Build on xeoIFC](https://xeofoundry.github.io/xeoIFC/showcase/integrate/).

## 6. Showcases

| Showcase | What it shows |
|---|---|
| [The Garabit viaduct](https://xeofoundry.github.io/xeoIFC-apps/showcase/garabit/) | Eiffel's viaduct from his 1889 memoir and the IGN LiDAR survey: 9 federated IFC 4.3 files, an alignment, 33,000 plates and bars, 678,768 rivets, georeferenced, in xeoIFC Web |
| [A villa from one picture](https://xeofoundry.github.io/xeoIFC-apps/showcase/villa/) | A furnished villa with pool and terrain, written as IFC by a script that an AI assistant generated from one picture with the `xeoifc` command-line tool |
| [xeoIFC Web](https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-web/), [Qt](https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-qt/), [gpui](https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-gpui/), [WPF](https://xeofoundry.github.io/xeoIFC-apps/showcase/xeoifc-wpf/) | The viewers, the library calls they make and measured load times |

All showcases: [xeofoundry.github.io/xeoIFC-apps/showcase/](https://xeofoundry.github.io/xeoIFC-apps/showcase/)

## Licence

The viewer applications and the example programs are MIT licensed (the `LICENSE` file in each source folder). The xeoIFC
libraries they use are covered by the
[xeoIFC Testing License](https://xeofoundry.github.io/xeoIFC/xeoIFC-Testing-License.txt): everything runs without a licence
key, for testing and evaluation, and the files the library writes then carry an "Evaluation version" mark. Commercial and
production use needs a licence.

Contact: [contact@creoox.com](mailto:contact@creoox.com?subject=xeoIFC%20licence), ask for single-user license, server
license, or custom build and support.

### Send us your hardest file

Send up to three IFC files that your current engine struggles with. Within 48 hours you get back, privately: a
self-contained HTML viewer of each file, rendered views, and the load time and memory. No commitment.

## Third-party software

[LICENSE](LICENSE) lists the open-source components of the packages: those compiled into the native library
(`xeoifc.dll`, in the library packages and the desktop viewers), the Rust crates of the xeoIFC gpui viewer and Qt.
Each package carries the same `LICENSE` and the licence texts of the components it contains, one folder per component,
in `third_party/licenses/lib/` (and `third_party/licenses/gpui/`, `third_party/licenses/qt/` in those viewers). The
notices of xeoIFC Web: [THIRD-PARTY-NOTICES.txt](https://xeofoundry.github.io/xeoIFC-apps/THIRD-PARTY-NOTICES.txt)
