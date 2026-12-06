# BarcodeTools for U++

A modular, standards-compliant linear barcode encoder and rendering library built natively for the [U++](https://www.ultimatepp.org) framework.

The nest includes a headless encoder package (`Barcode`), a raster and GUI rendering package (`BarcodeDraw`), a Unicode terminal/TUI rendering package (`BarcodeText`), and three example applications (`BarcodeGenerator`, `BarcodeHeadless`, and `BarcodeUnicode`).

## Packages

| Package | Role |
| --- | --- |
| **`Barcode`** | Headless linear barcode encoder (EAN-13, ISBN-10/13, and Code 128) and vector SVG exporter. Suitable for servers, CLI tools, and services without GUI dependencies. |
| **`BarcodeDraw`** | Anti-aliased raster rendering onto any U++ `Draw` surface, `Image` generation with alpha transparency, U++ `Font` selection, and PNG export. |
| **`BarcodeText`** | Headless Unicode block-element renderer for terminal emulators and TUIs, mapping modules 1:1 to character columns for scanner-reliable output with zero GUI dependencies. |
| **`BarcodeGenerator`** | Example desktop GUI application demonstrating live barcode preview, ISBN part builder, theme presets, clipboard integration, and PNG/SVG export. |
| **`BarcodeHeadless`** | Headless barcode generator example using `Barcode` and `BarcodeDraw` to render and open a PNG image. |
| **`BarcodeUnicode`** | Console/TUI barcode example using `Barcode` and `BarcodeText` to render barcodes directly in a terminal using Unicode block characters. |

## Key Features

- **Modular Headless, TUI & Raster Separation:** Use `Barcode` on its own for pure-logic encoding, check-digit validation, and SVG output, add `BarcodeText` for zero-GUI Unicode terminal output, or pull in `BarcodeDraw` when you need `Draw`, `Image`, or PNG rendering.
- **Standards-Compliant Symbologies:** Supports ISO 2108 ISBN-10 / ISBN-13 (with automatic ISBN-10 to `978`-prefixed ISBN-13 conversion and part assembly), ISO/IEC 15420 EAN-13 (with optional 2-digit or 5-digit add-on codes), and ISO/IEC 15417 Code 128 (with optimal switching across Code Sets A, B, and C).
- **Unified Vector & Raster Styling (`Barcode::Style`):** Share a single style configuration across both SVG and raster/PNG output, supporting custom foreground/background `Color` values, quiet-zone and module sizing, optional human-readable text and ISBN headers, and transparent backgrounds.
- **Scanner-Reliable Unicode TUI Rendering (`BarcodeText`):** Maps each module 1:1 to terminal columns (`U+2588` / space) so bar-to-space width ratios remain exact, outputting UTF-8 `String`, UTF-32 `WString`, line vectors, or direct `Stream` output with configurable bar height, quiet zones, ISBN headers, human-readable digits, polarity inversion (`BarcodeTextStyle::invert`), and character-grid measurement via `GetBarcodeTextSize`.
- **Clean Vector & Raster Output:** Generates crisp vector SVGs for print and publishing workflows, alongside anti-aliased `Image` and PNG exports with full alpha channel support.

## Example Code

### Raster / PNG (`BarcodeDraw`)

```cpp
#include <BarcodeDraw/BarcodeDraw.h>

using namespace Upp;

CONSOLE_APP_MAIN
{
	if(Barcode bc; bc.EncodeIsbn("979-887-2219-66-8")) {
		String path = GetTempFileName() + ".png";
		if(String png = BarcodeToPng(bc, 600); !IsNull(png) && SaveFile(path, png))
			LaunchWebBrowser(path);
	}
}
```

### Unicode / Terminal (`BarcodeText`)

```cpp
#include <BarcodeText/BarcodeText.h>

using namespace Upp;

CONSOLE_APP_MAIN
{
	if(Barcode bc; bc.EncodeIsbn("978-0-13-110362-7")) {
		BarcodeTextStyle st;
		st.invert = true; // light bars on dark terminal background
		WriteBarcodeText(Cout(), bc, st);
	}
}
```

## Screenshot (Example App)

<img width="867" height="727" alt="image" src="https://github.com/user-attachments/assets/533bf4ef-3bfe-47d4-b4f5-c9a125a479b1" />