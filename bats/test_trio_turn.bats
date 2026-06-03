bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio turn < examples/game01.trio prints none" {
  run $TRIO turn < $EXAMPLES/game01.trio
  assert_output 'none'
}

@test "trio turn < examples/game02.trio prints the turn actions" {
  run $TRIO turn < $EXAMPLES/game02.trio
  assert_line --index 0 "Alice's lowest"
}
