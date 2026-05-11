---
name: regenerate-rbs
description: Regenerate the RBS type signatures under sig/ by running rice-rbs against the compiled extension. rice-rbs introspects the loaded .so (so the extension must be built first) and writes one .rbs file per Ruby class. Output overwrites whatever is currently in sig/.
---

# Regenerate BitmapPlusPlus-ruby RBS Signatures

`sig/**/*.rbs` is produced by [rice-rbs](../../../../rice/bin/rice-rbs.rb)
introspecting the compiled `.so`. The same machinery `rice-doc` uses for
the markdown docs powers `rice-rbs` for type signatures, so the two tools
tend to surface the same regressions and improvements.

## Prerequisites

- The extension must be built. See the regenerate-bindings skill for
  build invocation; `lib/<Ruby_VERSION>/bitmap_plus_plus_ruby.so` (Windows)
  or `lib/bitmap_plus_plus_ruby.so` (Linux/macOS) must exist.
- No network access is needed — unlike `rice-doc`, `rice-rbs` doesn't
  fetch a cppreference tagfile.

## Run

Use **PowerShell**, not git-bash, on Windows. git-bash's PATH puts a
different openssl DLL ahead of Ruby's; even though `rice-rbs` doesn't
hit the network, `require 'rice'` pulls in net/http transitively and
fails to load there with Windows error 127. PowerShell uses Ruby's own
DLLs and works:

```powershell
cd C:\Source\BitmapPlusPlus-ruby
ruby C:\Source\rice\bin\rice-rbs.rb --output sig lib/4.0/bitmap_plus_plus_ruby.so
```

The extension path is resolved against cwd via `File.expand_path`, so a
relative path like `lib/4.0/bitmap_plus_plus_ruby.so` works as long as
you `cd` to the repo root first. On Linux/macOS use `lib/<X.Y>` (or
just `lib/`) as appropriate.

The command prints `Writing rbs files to ...` and then one class name
per line as each is processed.

## After running

```sh
git diff --stat sig/
git status sig/
```

Inspect before committing. Expected change classes:

- **Binding surface changes** — methods appearing/disappearing because
  ruby-bindgen output changed (e.g. `Bmp::Bitmap#to_bool` was added
  when ruby-bindgen took over generation of `operator bool()`).
- **Method ordering shuffles** — rice-rbs walks classes in a different
  order from run to run; the line-level diff is bigger than the
  semantic diff.
- **Introspection regressions** — same Ruby surface, rice-rbs labels a
  parameter type wrong (e.g. `initialize_copy` currently shows
  `(other: Integer) -> Integer` despite the binding declaring
  `Arg("other")` of type `Bmp::Bitmap`). File against rice-rbs; don't
  patch the rbs file.

Commit the regenerated sig files as a focused commit on their own.

## Hard rules

- **Always rebuild the extension first.** rice-rbs inspects what's
  currently loaded in the `.so`; a stale build produces a stale diff.
- **Never run from git-bash on this machine.** Ruby's openssl extension
  fails to load there with Windows error 127. Use PowerShell.
- **Don't hand-edit `sig/**/*.rbs`.** Anything you change there is
  destroyed on the next regeneration. Real fixes go upstream in Rice /
  rice-rbs.
