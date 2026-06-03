bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio current < examples/game01.trio prints the current player" {
  run $TRIO current < $EXAMPLES/game01.trio
  assert_output 'Alice'
}

@test "trio current < examples/game02.trio prints the current player" {
  run $TRIO current < $EXAMPLES/game02.trio
  assert_output 'Charlie'
}
