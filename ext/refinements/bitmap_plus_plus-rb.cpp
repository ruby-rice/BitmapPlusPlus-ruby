// Refinements: convenience methods added on top of the generated bindings.
//
// Each method here reopens a class that was already defined in
// BitmapPlusPlus-rb.cpp and attaches Ruby-friendly behavior that has no
// direct C++ counterpart (inspect/to_s, predicate helpers, member-wise
// assignment for plain-old-data structs).

// Include order matches the generated *-rb.cpp files: the library header
// is seen before Rice's templates so all translation units agree on what
// `bmp::Pixel` / `bmp::Bitmap` resolve to (avoids Rice's "already bound to
// a different type" ODR error).
#include "../BitmapPlusPlus.hpp"
#include "bitmap_plus_plus-rb.hpp"

using namespace Rice;

void Init_BitmapPlusPlus_Refinements()
{
  // bmp::Pixel — default-constructing Data_Type<T> reopens the class that
  // BitmapPlusPlus-rb.cpp already registered, the same way Ruby's open
  // classes work.
  Data_Type<bmp::Pixel> rb_cBmpPixel;

  rb_cBmpPixel
    // bmp::Pixel has no operator= worth wrapping (it's POD with implicit
    // copy), so expose a member-wise copy as #assign for symmetry with
    // Bitmap#assign.
    .define_method("assign", [](bmp::Pixel& self, const bmp::Pixel& other)
    {
      self.r = other.r;
      self.g = other.g;
      self.b = other.b;
    },
      Arg("other"))

    .define_method("inspect", [](const bmp::Pixel& self) -> std::string
    {
      return "#<Bmp::Pixel r=" + std::to_string(self.r) +
             " g=" + std::to_string(self.g) +
             " b=" + std::to_string(self.b) + ">";
    })

    .define_method("to_s", [](const bmp::Pixel& self) -> std::string
    {
      return "Pixel(" + std::to_string(self.r) + ", " +
             std::to_string(self.g) + ", " +
             std::to_string(self.b) + ")";
    });

  // bmp::Bitmap — reopen the generated class.
  Data_Type<bmp::Bitmap> rb_cBmpBitmap;

  rb_cBmpBitmap
    .define_method("inspect", [](const bmp::Bitmap& self) -> std::string
    {
      return "#<Bmp::Bitmap " + std::to_string(self.width()) + "x" +
             std::to_string(self.height()) + ">";
    })

    .define_method("to_s", [](const bmp::Bitmap& self) -> std::string
    {
      return "Bitmap(" + std::to_string(self.width()) + ", " +
             std::to_string(self.height()) + ")";
    })

    .define_method("size", [](const bmp::Bitmap& self) -> std::size_t
    {
      return static_cast<std::size_t>(self.width()) *
             static_cast<std::size_t>(self.height());
    })

    // bmp::Bitmap defines operator! to test emptiness; Ruby idiom is #empty?.
    .define_method("empty?", [](const bmp::Bitmap& self) -> bool
    {
      return !self;
    });
}
