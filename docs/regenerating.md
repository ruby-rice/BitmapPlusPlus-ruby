# Regenerating

Three artifact families in this gem are generated rather than hand-edited:

| Artifact | Tool | Source of truth |
|---|---|---|
| C++ bindings — `ext/BitmapPlusPlus-rb.{cpp,hpp}`, the project wrapper, the central include, and the CMake build files | [ruby-bindgen](https://ruby-rice.github.io/ruby-bindgen/) | `ext/BitmapPlusPlus.hpp` driven by `ext/rice-bindings.yaml` and `ext/cmake-bindings.yaml` |
| Markdown API docs — `docs/api/**` | [rice-doc](https://ruby-rice.github.io/4.x/packaging/documentation/) | the compiled `.so`, configured by `docs/rice-doc.yaml` |
| RBS type signatures — `sig/**` | [rice-rbs](https://ruby-rice.github.io/4.x/packaging/rbs/) | the compiled `.so` |

The conveniences attached in `ext/refinements/bitmap_plus_plus-rb.cpp`
(inspect, to_s, size, empty?, Pixel#assign) are **not** regenerated — they
live in a directory ruby-bindgen never touches.

## 1. Regenerate the bindings

```powershell
cd C:\Source\ruby-bindgen

# 1a. Rice C++ bindings (per-header + project wrapper + central include)
bundle exec ruby -Ilib bin/ruby-bindgen C:\Source\BitmapPlusPlus-ruby\ext\rice-bindings.yaml

# 1b. CMake build files. Must run AFTER 1a — it scans the output dir for *-rb.cpp.
bundle exec ruby -Ilib bin/ruby-bindgen C:\Source\BitmapPlusPlus-ruby\ext\cmake-bindings.yaml
```

The Rice run writes `BitmapPlusPlus-rb.{cpp,hpp}` (per-header binding),
`bitmap_plus_plus_ruby-rb.{cpp,hpp}` (project wrapper), and
`bitmap_plus_plus_ruby_include.hpp` (central include — preserved across
subsequent runs once it exists). The CMake run writes `CMakeLists.txt` and
`CMakePresets.json`.

ruby-bindgen overwrites the project wrapper and `CMakeLists.txt` every run,
so two `// Manual` edits need to be re-applied:

1. `ext/bitmap_plus_plus_ruby-rb.cpp` — include the refinements header and
   call `Init_BitmapPlusPlus_Refinements()` and `Init_Rice_Api()` from the
   `Init_bitmap_plus_plus_ruby` body.
2. `ext/CMakeLists.txt` — `add_subdirectory("refinements")`, and swap the
   `FetchContent_Declare(rice ...)` block to `SOURCE_DIR` for local
   development. See [ruby-bindgen's Updating Bindings guide](https://ruby-rice.github.io/ruby-bindgen/updating_bindings/)
   for the patterns the project relies on.

Then rebuild with the appropriate CMake preset; see [Installation](installation.md).

## 2. Regenerate the API docs

`rice-doc` introspects the compiled extension, so build first.

```powershell
$env:SSL_CERT_FILE = "C:\msys64\usr\ssl\certs\ca-bundle.crt"
cd C:\Source\BitmapPlusPlus-ruby
ruby C:\Source\rice\bin\rice-doc.rb docs\rice-doc.yaml
```

`SSL_CERT_FILE` is needed on Windows because `rice-doc`'s `cppreference`
resolver fetches an index XML over HTTPS at startup; without a cert bundle,
Ruby's net/http rejects the connection with
`certificate verify failed (unable to get local issuer certificate)`.

`docs/rice-doc.yaml`'s `extension:` key points at the compiled `.so`. The
Windows build now writes to `lib/<RUBY_MAJOR>.<RUBY_MINOR>/`, so the value
is `../lib/4.0/bitmap_plus_plus_ruby.so`. Linux/macOS builds drop the
extension into `lib/` directly.

## 3. Regenerate the RBS signatures

`rice-rbs` also introspects the compiled extension. No network calls, but
it pulls in net/http transitively, so the same git-bash openssl gotcha
applies — run from PowerShell.

```powershell
cd C:\Source\BitmapPlusPlus-ruby
ruby C:\Source\rice\bin\rice-rbs.rb --output sig lib/4.0/bitmap_plus_plus_ruby.so
```

The extension path is resolved against cwd, so a relative path works as
long as you `cd` to the repo root first. On Linux/macOS use `lib/<X.Y>` or
`lib/` as appropriate.

## Order matters

```
edit C++ headers / bindings.yaml
        │
        ▼
  ruby-bindgen (Rice)      → ext/*-rb.{cpp,hpp}, _include.hpp
        │
        ▼
  ruby-bindgen (CMake)     → ext/CMakeLists.txt, CMakePresets.json
        │
        ▼
  re-apply manual edits
        │
        ▼
  cmake --build            → lib/<X.Y>/bitmap_plus_plus_ruby.so
        │
        ▼
  rice-doc / rice-rbs      → docs/api/**, sig/**
```

Each step depends on the previous output: `rice-doc` and `rice-rbs` will
silently produce stale results if the `.so` wasn't rebuilt after the
ruby-bindgen step.

## Further Reading

- [ruby-bindgen Documentation](https://ruby-rice.github.io/ruby-bindgen/)
- [Rice Packaging: Documentation Generation](https://ruby-rice.github.io/4.x/packaging/documentation/)
- [Rice Packaging: RBS Signature Files](https://ruby-rice.github.io/4.x/packaging/rbs/)
