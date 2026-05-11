# BitmapPlusPlus Ruby

Ruby bindings for [BitmapPlusPlus](https://github.com/baderouaich/BitmapPlusPlus), a simple, fast, and lightweight C++ library for creating and manipulating 24-bit BMP images.

## Features

- Create and manipulate 24-bit BMP images
- Drawing primitives: lines, rectangles, triangles, circles
- Fill operations for shapes
- Pixel-level access and manipulation
- Image transformations: flip (horizontal/vertical), rotate (90 degrees)
- Load and save BMP files
- 32 predefined colors
- Iterator support for pixel enumeration

## About This Project

This gem serves as both a useful library and a **practical example of using [Rice](https://github.com/ruby-rice/rice) and [ruby-bindgen](https://github.com/ruby-rice/ruby-bindgen) to create Ruby bindings for C++ libraries**.

Rice is a C++ header-only library that makes it easy to create Ruby extensions. ruby-bindgen drives the binding generation from C++ headers. See the [Rice Guide](rice-guide.md) page for the Rice features demonstrated, and [Regenerating](regenerating.md) for the end-to-end workflow.

## License

This gem is available under the [BSD-2-Clause License](https://github.com/ruby-rice/BitmapPlusPlus-ruby/blob/main/LICENSE).

## Acknowledgments

- [BitmapPlusPlus](https://github.com/baderouaich/BitmapPlusPlus) - The original C++ library by Bader Ouaich
- [Rice](https://github.com/ruby-rice/rice) - C++ to Ruby binding library
