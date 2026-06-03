bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio validate < examples/game01.trio prints valid" {
  run $TRIO validate < $EXAMPLES/game01.trio
  assert_success
  assert_output 'valid'
}

@test "trio validate < examples/game02.trio prints valid" {
  run $TRIO validate < $EXAMPLES/game02.trio
  assert_success
  assert_output 'valid'
}

@test "trio validate detects invalid current player key" {
  run --separate-stderr $TRIO validate < $EXAMPLES/current_invalid_key.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid current player key 'd'"
}
