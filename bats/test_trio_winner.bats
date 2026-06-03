bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio winner < examples/game01.trio prints none" {
  run $TRIO winner < $EXAMPLES/game01.trio
  assert_output 'none'
}

@test "trio winner < examples/game02.trio prints the winner" {
  run $TRIO winner < $EXAMPLES/game02.trio
  assert_output 'Alice'
}
