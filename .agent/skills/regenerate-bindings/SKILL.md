---
name: regenerate-bindings
description: Regenerate the Rice C++ bindings and CMake build files in BitmapPlusPlus-ruby's ext/ directory by invoking ruby-bindgen. Generation overwrites ext/BitmapPlusPlus-rb.{cpp,hpp}, ext/bitmap_plus_plus_ruby-rb.{cpp,hpp}, ext/bitmap_plus_plus_ruby_include.hpp, ext/CMakeLists.txt, and ext/CMakePresets.json. Two of those files (bitmap_plus_plus_ruby-rb.cpp and CMakeLists.txt) carry mandatory manual edits to wire up ext/refinements/ — those must be re-applied after every regeneration. Do not run without explicit user authorization.
---

# Regenerate BitmapPlusPlus-ruby Bindings

The C++ bindings under `ext/` are produced by
[ruby-bindgen](../../../../ruby-bindgen/) from `ext/BitmapPlusPlus.hpp`.
The library is a single header, so generation is a two-step pipeline
(Rice C++ → CMake) with no per-header matching or version gating.

## Configuration files

- `ext/rice-bindings.yaml` — drives Rice C++ generation. Project name
  `bitmap_plus_plus_ruby` sets the init function (`Init_bitmap_plus_plus_ruby`)
  and the `.so` filename so `lib/bitmap-plus-plus.rb` keeps working.
- `ext/cmake-bindings.yaml` — drives `CMakeLists.txt` and
  `CMakePresets.json`. `include_dirs` puts `ext/` on the compiler include
  path because the generated `BitmapPlusPlus-rb.cpp` uses
  `#include <BitmapPlusPlus.hpp>` (angle brackets).

## Regeneration

From the ruby-bindgen source checkout (git-bash on Windows is fine):

```bash
cd /c/Source/ruby-bindgen

# 1. Generate Rice C++ source
bundle exec ruby -Ilib bin/ruby-bindgen /c/Source/BitmapPlusPlus-ruby/ext/rice-bindings.yaml

# 2. Generate CMake build files (must run after Rice generation —
#    the CMake step scans the output dir for *-rb.cpp files)
bundle exec ruby -Ilib bin/ruby-bindgen /c/Source/BitmapPlusPlus-ruby/ext/cmake-bindings.yaml
```

The Rice step writes `BitmapPlusPlus-rb.{cpp,hpp}` (the per-header
binding), `bitmap_plus_plus_ruby-rb.{cpp,hpp}` (the project wrapper that
defines `Init_bitmap_plus_plus_ruby`), and `bitmap_plus_plus_ruby_include.hpp`
(the centralized Rice include).

The CMake step writes `CMakeLists.txt` and `CMakePresets.json`.

## Mandatory manual edits after regeneration

ruby-bindgen overwrites the project wrapper and CMake files on every run,
so three hooks must be re-applied each time. All are marked `// Manual` in
the source so they're easy to find.

(`ext/bitmap_plus_plus_ruby_include.hpp` is *not* in this list — `rice.rb`
line 421 preserves it once it exists, so any project-wide includes that
can safely appear in every TU live there.)

**1. `ext/bitmap_plus_plus_ruby-rb.hpp`** — add `<rice/api.hpp>`. It
defines `Init_Module_Registry` without `inline`, so it can only be
included by ONE translation unit; the wrapper hpp is that unit. Putting
it in `bitmap_plus_plus_ruby_include.hpp` instead produces an
`LNK2005 Init_Module_Registry already defined` link failure.

```cpp
#pragma once

#include <rice/rice.hpp>
// Manual: <rice/api.hpp> defines Init_Module_Registry without `inline`, so it
// can only be pulled into ONE translation unit — the project wrapper's.
#include <rice/api.hpp>
```

**2. `ext/bitmap_plus_plus_ruby-rb.cpp`** — add the refinements include
and the two extra init calls (refinements + Rice introspection):

```cpp
#include "./BitmapPlusPlus-rb.hpp"
// Manual: refinements add Ruby-side conveniences (inspect/to_s/size/empty?/assign)
#include "refinements/bitmap_plus_plus-rb.hpp"

extern "C"
void Init_bitmap_plus_plus_ruby()
{
  return Rice::detail::cpp_protect([]
  {
      Init_BitmapPlusPlus();
      // Manual: must run after the generated init so the classes already exist
      Init_BitmapPlusPlus_Refinements();
      // Manual: populate Rice's introspection registry so rice-doc / rice-rbs
      // can read class/method metadata from the loaded .so
      Init_Rice_Api();
  });
}
```

**3. `ext/CMakeLists.txt`** — add `add_subdirectory("refinements")` to
the Subdirectories section:

```cmake
# Subdirectories
# Manual: refinements/ holds Ruby-side conveniences attached to the generated classes
add_subdirectory("refinements")
```

`ext/refinements/` itself (the `bitmap_plus_plus-rb.cpp/.hpp` and
`CMakeLists.txt` inside it) is **never** touched by ruby-bindgen.

## Adding new refinements

When you need Ruby behavior that isn't in the C++ API
(`inspect`/`to_s`/`size`/`empty?`/etc.), add it to
`ext/refinements/bitmap_plus_plus-rb.cpp`, not to the generated
`BitmapPlusPlus-rb.cpp`. The refinement reopens the class with
`Rice::Data_Type<T> var;` (default-construct — this rebinds to the
existing registration; `Data_Type<T>::klass()` creates a fresh Type and
triggers Rice's "already bound to a different type" error).

Include order inside the refinement `.cpp` matters: the library header
first, then the `-rb.hpp` (which pulls Rice via the central include).
Different orders across translation units cause ODR violations that
surface as the same "already bound" runtime error.

## Build and verify

```powershell
# From a Developer Command Prompt or via vcvars64.bat
cd C:\Source\BitmapPlusPlus-ruby\ext
cmake --preset msvc-release
cmake --build --preset msvc-release

cd C:\Source\BitmapPlusPlus-ruby
bundle exec rake test
```

The Windows preset writes the extension to
`lib/<Ruby_MAJOR>.<Ruby_MINOR>/bitmap_plus_plus_ruby.so`;
`lib/bitmap-plus-plus.rb` `require`s it from that version-prefixed path.
Linux/macOS presets drop it directly in `lib/`.

## Hard rules

- **Never run a regeneration without explicit user authorization.** It
  overwrites the project wrapper and CMake files, removing the two
  required manual edits above until you re-apply them.
- **Re-apply all three manual edits after every regeneration.** Tests
  fail immediately if you forget the refinements edits — `Pixel#assign`,
  `Bitmap#size`, `#empty?`, the custom `inspect`/`to_s` all live there.
  The build fails outright if you forget the `<rice/api.hpp>` edit (the
  `Init_Rice_Api()` call won't link).
- **Run the CMake config after the Rice config**, not before — the CMake
  step scans `output:` for `*-rb.cpp` files, so an empty output produces
  an empty source list.
- **Don't add convenience methods to the generated `BitmapPlusPlus-rb.cpp`** —
  they'll be wiped on the next regeneration. Use `ext/refinements/` instead.
