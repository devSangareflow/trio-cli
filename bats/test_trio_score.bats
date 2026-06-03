bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio score < examples/game01.trio prints the scores" {
  run $TRIO score < $EXAMPLES/game01.trio
  assert_line --index 0 'Alice: 0'
  assert_line --index 1 'Bob: 0'
  assert_line --index 2 'Charlie: 0'
}

@test "trio score < examples/game02.trio prints the scores" {
  run $TRIO score < $EXAMPLES/game02.trio
  assert_line --index 0 'Alice: 2'
  assert_line --index 1 'Bob: 1'
  assert_line --index 2 'Charlie: 0'
}
