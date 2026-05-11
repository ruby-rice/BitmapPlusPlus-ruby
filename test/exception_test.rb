# frozen_string_literal: true

require_relative "helper"

class ExceptionTest < Minitest::Test
  def test_constructor
    exception = Bmp::Exception.new("test error")
    assert_instance_of(Bmp::Exception, exception)
  end
end
