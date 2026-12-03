# ofxSlug

An openFrameworks addon for rendering font outlines on the GPU with the Slug algorithm. It uses [slughorn](https://github.com/AlphaPixel/slughorn) to convert FreeType outlines into curve and band textures and adapts slughorn's OpenGL example shader. Slug shader code Copyright 2017 by Eric Lengyel. slughorn is Copyright AlphaPixel and contributors; its MIT license is in [SLUGHORN-LICENSE](SLUGHORN-LICENSE).

![example](example.png)

## Requirements and setup

- Desktop OpenGL 3.3 or newer and the OF programmable renderer. Request it before creating the window (`settings.setGLVersion(3, 3)`). OpenGL ES and the legacy renderer are not supported.
- C++20 or newer and a recent openFrameworks with FreeType. Set the C++ language standard in your project.
- Add `ofxSlug` to the project using the project generator or `addons.make`. Install or symlink this directory into your OF `addons` directory if the generator cannot find external addons.

## Usage

`ofxSlug` manages named fonts and styles and offers `draw`, `drawFormatted`, `drawColumn`, and `drawFormattedColumn`.

```cpp
ofxSlug fonts;
fonts.setup();
fonts.addFont("regular", "regular.ttf");
fonts.addFont("bold", "bold.ttf");
fonts.addStyle("body", ofxSlug::Style("regular", 24, ofColor::white));
fonts.addStyle("bodyBold", ofxSlug::Style("bold", 24, ofColor::white));
fonts.setDefaultStyle("body");

// In draw():
ofRectangle bounds = fonts.drawFormattedColumn(
    "<body>Hello <bodyBold>world</bodyBold>. "
    "<style color='#ff8844'>Orange</style><br/>Next line.</body>",
    40, 40, 500, OF_ALIGN_HORZ_LEFT);
```

Named style tags may be nested. `<style id="styleName">` also selects a registered style. A `<style>` or named tag accepts `font`, `size`, `color` (`#rgb`, `#rgba`, `#rrggbb`, `#rrggbbaa`), and `spacing` attributes. Text uses XML syntax: line breaks are `<br/>`, and literal `&` and `<` must be escaped. `<p>` starts/ends a line. `drawColumn` and `drawFormattedColumn` take the column x position and the first line baseline as y, including when the first line has mixed font sizes. Both return the line-box rectangle, whose top may be above the supplied baseline. Single-line `draw` uses a baseline. Alignment may be left, center, or right. Tabs advance to the next tab stop, including at the start of a line; `fonts.tabWidth` sets the spacing in space advances (default 4). By default fonts include U+0020–U+00FF; pass a UTF-8 string containing all needed glyphs as the optional third argument to `addFont` to choose a different set.

Layout uses unkerned glyph advances in input order and batches consecutive glyphs using the same font. Use a separate font for each weight or italic style. Call `fonts.clear()` while the OpenGL context is active, such as in `exit()`.

The example uses the adjacent `ofxTimeMeasurements` addon for CPU and GPU timing. Press `D` to toggle layout guides and `M` to turn timing collection and its overlay on or off. Press `T` to enter the timing menu, use the arrow keys to select a sample, and Enter to enable or disable its section. In debug mode, the magenta rectangle is the returned paragraph line-box bounds, white boxes are individual line boxes, orange lines are baselines, red blocks show word advances, cyan blocks show spaces, and vertical guides mark the requested column width. These are layout measurements, not tight glyph-ink bounds. Pass `true` as the final `debug` argument to `drawColumn` or `drawFormattedColumn` to display the guides in your own app. The ofxSlug addon itself does not depend on ofxTimeMeasurements.

The example follows the main FontStash2 demo: move the mouse to change column alignment while column widths animate. Its `bin/data` contains free fonts ready to use:

- **Noto Sans JP** (proportional, with Japanese glyphs), **Source Sans 3** (proportional; regular, bold and italic), and **Source Code Pro** (monospaced; regular and bold) are licensed under the SIL Open Font License 1.1. Their individual license files are alongside the fonts.
- **OpenMoji** provides the color emoji and is licensed under CC BY-SA 4.0; its license is alongside the font.

The example loads Noto Sans JP, Source Sans 3 Regular, Source Code Pro Regular and OpenMoji. The other included faces are available for experiments. Sources: [Noto Sans JP](https://github.com/google/fonts/tree/main/ofl/notosansjp), [Source Sans](https://github.com/adobe-fonts/source-sans), [Source Code Pro](https://github.com/adobe-fonts/source-code-pro), and [OpenMoji](https://openmoji.org/). Blur is not implemented.

## Fallback fonts and emoji

A global fallback can supply missing glyphs. To draw color emoji, supply an outline-based COLR/CPAL font with solid-color layers:

```cpp
fonts.addFont("emoji", "OpenMoji-color.ttf", ofxSlug::allEmoji);
fonts.setGlobalFallbackFont("emoji");
```

`ofxSlug::allEmoji` is a UTF-8 string of the 1,438 code points with the Unicode 17.0 Emoji property. A font only loads the code points it contains; loading the whole set takes more time and atlas memory than specifying the few characters you need. The set includes characters such as digits and modifiers used in emoji sequences, but it does not add shaping for sequences or variation selectors. Unicode data is used under the Unicode License v3 (see `UNICODE-LICENSE.txt`).

Register the fallback first, and include all desired characters in its glyph string: like every font in this addon, it loads U+0020–U+00FF by default. Fallback is used when the primary font lacks a loaded glyph; measurement, line wrapping, bounds and rendering all use the selected font. Pass an empty ID to disable it. Changes to fonts or fallback require cached layouts to be rebuilt.

COLR layers use the font palette and the text style opacity. Monochrome outlines use the text style color. COLRv1 gradients, masks and non-default blend modes, bitmap color fonts (including Apple Color Emoji and bitmap Noto Color Emoji), variation selectors, skin-tone combinations, flags and zero-width-joiner sequences are not supported. Unsupported COLRv1 paint falls back to the monochrome outline if available. The main example uses the included OpenMoji COLR/CPAL font; the document example can continue using the monochrome Noto Emoji font.

## Inspecting and reusing layout

The convenience drawing methods remain available. To inspect or edit a layout before drawing it, use the three stages:

```cpp
// Parse and lay out when the text, styles, or column width change.
auto items = fonts.parseStyledText("<body>Hello <bodyBold>world</bodyBold></body>");
auto layout = fonts.layoutLines(items, 500, OF_ALIGN_HORZ_LEFT, 3);
if(layout.truncated) {
    // More than three lines were needed.
}

for(size_t lineNumber = 0; lineNumber < layout.lines.size(); ++lineNumber) {
    for(const auto &item : layout.lines[lineNumber].items) {
        if(item.wordIndex != ofxSlug::noWord) {
            // Characters with the same wordIndex belong to the same word,
            // even across style changes or a line break within a long word.
        }
    }
}

// In draw(): x is the column origin; y is the first line's baseline.
fonts.drawLines(layout, 40, 40);
```

`parseText(text, style)` provides the same first stage for plain text. Parsed items contain UTF-8 codepoints and their styles. `layoutLines` remeasures and splits the text of its input items, so you can edit their text or styles before layout. Its final argument limits lines; zero means unlimited. The returned layout stores the column width, alignment, line metrics, item advances and `truncated` status. Word indices are zero-based, assigned in text order, and whitespace uses `noWord`; punctuation stays part of the word. They identify words in the decoded text, not byte offsets in the original XML.

You may inspect or modify the returned items, line metrics, width and alignment before drawing. Changing colors needs no relayout. If you change text, font, size or spacing, edit the parsed items and call `layoutLines` again; changing advances or line contents directly also requires updating the corresponding line metrics. Reuse a layout until text, metrics, loaded fonts, line-height settings or column width change. Drawing still builds and uploads glyph batches each time.

Use `fonts.drawPositionedLines(lines)` to batch measured lines at independent positions. Each `ofxSlug::PositionedLine` contains an x coordinate, a baseline y coordinate, and measured items. Use `layoutLines` to resolve tab stops and wrapping before drawing. The renderer preserves drawing order and submits consecutive glyphs that share an atlas together.

[`example-batch`](example-batch/) measures five lines in `setup()`, then animates one line's x position and draws the whole batch in `draw()`. The lines use different colors and sizes from the same font atlas. Generate the example with the openFrameworks Project Generator using `ofxSlug`. The Source Code Pro font and its license are bundled in `bin/data`.

## Text bounds

`fonts.getTextBounds(text, style, x, baselineY)` returns tight outline bounds in local coordinates for `draw()`, excluding antialiasing. Column methods return line-box bounds instead.

## Migration

The former `ofxSlug::Fonts` is now `ofxSlug`; replace `ofxSlug::Fonts fonts;` with `ofxSlug fonts;`. The old single-font `load`, `drawString`, `getStringBoundingBox`, `stringWidth`, and `drawParagraph` interface has been removed. Register fonts with `addFont` and use a `Style` with `draw` or `getTextBounds`. For formatted paragraphs, register styles and use `drawFormattedColumn`; its XML markup differs from the old HTML-like paragraph syntax.

Slughorn revision: `1e09656e5fe2da7a24c164fe8697187ebf28f673`. Its FreeType implementation is enabled in `slughorn.cpp`. The addon logs through the `ofxSlug` channel; set it to `OF_LOG_WARNING` to suppress routine notices.

## Document example

[`example-document`](example-document/) recreates a magazine page with GPU outline text, paragraph layout, mouse and joystick camera navigation, and CPU/GPU timings. Generate a project for that directory with the openFrameworks project generator; its `addons.make` lists the required addons. For SDL joystick support, install SDL2, define `OFX_GLFW_JOYSTICK_USE_SDL` for the whole generated project, and add SDL2 include/library paths and link SDL2 as described in the [ofxSoftCamera setup](../ofxSoftCamera/README.md). The example uses macOS Times New Roman fonts and includes the portrait and signature as raster assets.

Drag to orbit, middle-drag to pan, and scroll to zoom; the joystick flies the same camera. Move a stick or press a button to select a controller. Press 0 to reset the camera, J for joystick diagnostics, H for help, M to toggle timing, and T for the timing menu. Adjust joystick settings in `src/ofApp.cpp`.
