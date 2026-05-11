#pragma once

#include "../bitmap_plus_plus_ruby_include.hpp"

// Manual additions to the generated Bmp::Pixel and Bmp::Bitmap bindings.
// These wrap behavior that is convenient in Ruby but isn't part of the
// C++ API (or doesn't translate one-to-one), so it isn't auto-generated.
// See docs/cpp/customizing.md in ruby-bindgen for the refinements pattern.

void Init_BitmapPlusPlus_Refinements();
