bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio prints Trio" {
  run $TRIO
  assert_output 'Trio'
}

@test "trio players < examples/game01.trio prints the players" {
  run $TRIO players < $EXAMPLES/game01.trio
  assert_line --index 0 'a: Alice'
  assert_line --index 1 'b: Bob'
  assert_line --index 2 'c: Charlie'
}

@test "trio current < examples/game01.trio prints the current player" {
  run $TRIO current < $EXAMPLES/game01.trio
  assert_output 'Alice'
}

@test "trio current < examples/game02.trio prints the current player" {
  run $TRIO current < $EXAMPLES/game02.trio
  assert_output 'Charlie'
}

@test "trio trios < examples/game01.trio prints the trios" {
  run $TRIO trios < $EXAMPLES/game01.trio
  assert_line --index 0 'Alice: none'
  assert_line --index 1 'Bob: none'
  assert_line --index 2 'Charlie: none'
}

@test "trio trios < examples/game02.trio prints the trios" {
  run $TRIO trios < $EXAMPLES/game02.trio
  assert_line --index 0 'Alice: 1 12'
  assert_line --index 1 'Bob: 2'
  assert_line --index 2 'Charlie: none'
}
