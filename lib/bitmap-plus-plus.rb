# frozen_string_literal: true

# On Windows the compiled extension lives in a Ruby-version-prefixed
# subdirectory (lib/3.4, lib/4.0, ...) so multiple Ruby ABIs can coexist.
# On Linux/macOS the .so/.bundle is dropped directly in lib/.
if RUBY_PLATFORM =~ /mingw|mswin/
  major, minor, _ = RUBY_VERSION.split(".")
  require "#{major}.#{minor}/bitmap_plus_plus_ruby.so"
else
  require "bitmap_plus_plus_ruby"
end

require "bitmap-plus-plus/version"
