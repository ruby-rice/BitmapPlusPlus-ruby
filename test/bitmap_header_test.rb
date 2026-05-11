# frozen_string_literal: true

require_relative "helper"

class BitmapHeaderTest < Minitest::Test
  def test_default_constructor
    header = Bmp::BitmapHeader.new
    assert_instance_of(Bmp::BitmapHeader, header)
  end

  def test_magic
    header = Bmp::BitmapHeader.new
    header.magic = 0x4D42
    assert_equal(0x4D42, header.magic)
  end

  def test_file_size
    header = Bmp::BitmapHeader.new
    header.file_size = 1024
    assert_equal(1024, header.file_size)
  end

  def test_reserved1
    header = Bmp::BitmapHeader.new
    header.reserved1 = 0
    assert_equal(0, header.reserved1)
  end

  def test_reserved2
    header = Bmp::BitmapHeader.new
    header.reserved2 = 0
    assert_equal(0, header.reserved2)
  end

  def test_offset_bits
    header = Bmp::BitmapHeader.new
    header.offset_bits = 54
    assert_equal(54, header.offset_bits)
  end

  def test_size
    header = Bmp::BitmapHeader.new
    header.size = 40
    assert_equal(40, header.size)
  end

  def test_dimensions
    header = Bmp::BitmapHeader.new
    header.width = 640
    header.height = 480
    assert_equal(640, header.width)
    assert_equal(480, header.height)
  end

  def test_planes
    header = Bmp::BitmapHeader.new
    header.planes = 1
    assert_equal(1, header.planes)
  end

  def test_bits_per_pixel
    header = Bmp::BitmapHeader.new
    header.bits_per_pixel = 24
    assert_equal(24, header.bits_per_pixel)
  end

  def test_compression
    header = Bmp::BitmapHeader.new
    header.compression = 0
    assert_equal(0, header.compression)
  end

  def test_size_image
    header = Bmp::BitmapHeader.new
    header.size_image = 921600
    assert_equal(921600, header.size_image)
  end

  def test_pixels_per_meter
    header = Bmp::BitmapHeader.new
    header.x_pixels_per_meter = 2835
    header.y_pixels_per_meter = 2835
    assert_equal(2835, header.x_pixels_per_meter)
    assert_equal(2835, header.y_pixels_per_meter)
  end

  def test_color_table
    header = Bmp::BitmapHeader.new
    header.clr_used = 256
    header.clr_important = 0
    assert_equal(256, header.clr_used)
    assert_equal(0, header.clr_important)
  end
end
