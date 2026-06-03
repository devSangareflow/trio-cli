bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio known < examples/game01.trio prints the known cards" {
  run $TRIO known < $EXAMPLES/game01.trio
  assert_line --index 0 'Alice: no known card'
  assert_line --index 1 'Bob: no known card'
  assert_line --index 2 'Charlie: no known card'
}

@test "trio known < examples/game02.trio prints the known cards" {
  run $TRIO known < $EXAMPLES/game02.trio
  assert_line --index 0 'Alice: lowest card is 3, highest card is 11'
  assert_line --index 1 'Bob: lowest cards are 4 6, highest card is 11'
  assert_line --index 2 'Charlie: no known card'
}
