bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio players < examples/game01.trio prints the players" {
  run $TRIO players < $EXAMPLES/game01.trio
  assert_line --index 0 'Alice'
  assert_line --index 1 'Bob'
  assert_line --index 2 'Charlie'
}

@test "trio players prints names longer than 30 characters without truncation" {
  run $TRIO players < <(sed 's/Bob/Jean-Baptiste Emmanuel Paul de La Fontaine/' $EXAMPLES/game01.trio)
  assert_success
  assert_output "Alice
Jean-Baptiste Emmanuel Paul de La Fontaine
Charlie"
}
