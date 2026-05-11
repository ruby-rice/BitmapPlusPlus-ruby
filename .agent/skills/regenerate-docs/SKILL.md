---
name: regenerate-docs
description: Regenerate the markdown API documentation under docs/api/ by running rice-doc against the compiled extension. rice-doc introspects the loaded .so (so the extension must be built first), reads docs/rice-doc.yaml, and writes one markdown file per Ruby class. Output overwrites whatever is currently in docs/api/.
---

# Regenerate BitmapPlusPlus-ruby API Docs

`docs/api/*.md` is produced by [rice-doc](../../../../rice/bin/rice-doc.rb)
introspecting the compiled `.so`. Anything the generator can't see (a
class that didn't get registered, a method skipped via the binding
config, a Rice metadata regression) won't appear in the docs.

## Configuration

`docs/rice-doc.yaml` controls:

- `extension:` — path (relative to the YAML) of the compiled extension to
  load. On Windows the build now drops it at `lib/<RUBY_MAJOR>.<RUBY_MINOR>/`,
  so the path is `../lib/4.0/bitmap_plus_plus_ruby.so`. Linux/macOS
  builds drop it at `lib/`, so adjust if you regenerate from one of those.
- `output:` — directory the markdown files are written under (`./api`).
- `namespaces:` — resolver per top-level namespace. `Std` uses
  `cppreference` (fetches a tagfile over HTTPS at startup); `Rice` uses
  the built-in `rice` resolver.

## Prerequisites

- The extension must be built. See the regenerate-bindings skill for
  build invocation; `lib/<Ruby_VERSION>/bitmap_plus_plus_ruby.so` (or
  `lib/bitmap_plus_plus_ruby.so` on Linux/macOS) must exist.
- The `libxml-ruby` gem must be installed (`gem install libxml-ruby`).
- Network access at startup — the `cppreference` resolver fetches its
  index XML. If you've cut off network, drop the `Std:` block in
  `rice-doc.yaml` (cost: Std types lose their cppreference links).

## Run

Use **PowerShell**, not git-bash, on Windows — git-bash's PATH puts a
different openssl DLL ahead of Ruby's and `openssl.so` fails to load
with Windows error 127 (`ERROR_PROC_NOT_FOUND`). PowerShell uses Ruby's
own DLLs and works:

```powershell
$env:SSL_CERT_FILE = "C:\msys64\usr\ssl\certs\ca-bundle.crt"
cd C:\Source\BitmapPlusPlus-ruby
ruby C:\Source\rice\bin\rice-doc.rb docs\rice-doc.yaml
```

`SSL_CERT_FILE` is required by Ruby's net/http on this Windows install —
without it, the cppreference fetch fails with
`certificate verify failed (unable to get local issuer certificate)`.

The command prints `Bmp::Bitmap (1/27)` ... `Std::Vector... (26/27)` as
it walks each registered Ruby class.

## After running

```sh
git diff --stat docs/api/
git status docs/
```

Inspect the diff before committing. Two kinds of changes you'll see:

- **Binding surface changes** — methods appearing/disappearing because
  the underlying ruby-bindgen output changed (e.g. `Bmp::Bitmap#to_bool`
  was added when ruby-bindgen took over generation of `operator bool()`).
- **rice-doc introspection regressions** — same Ruby surface, but
  rice-doc labels a parameter type incorrectly (e.g. `initialize_copy`
  is currently mislabeled `Integer` despite the binding declaring
  `Arg("other")` of type `Bmp::Bitmap`). These are upstream bugs in
  rice-doc — don't try to "fix" them in the docs; file against rice-doc.

Commit the regenerated docs as a focused commit on their own.

## Hard rules

- **Always rebuild the extension first.** rice-doc inspects what's
  currently loaded in the `.so`; a stale build produces a stale diff.
- **Never run from git-bash on this machine.** The openssl LoadError
  (Windows error 127) is environmental and will block you at
  `require 'openssl'`. Use PowerShell.
- **Don't hand-edit `docs/api/*.md`.** Anything you change there is
  destroyed on the next regeneration. Real doc fixes go upstream in
  Rice / rice-doc.
