bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio hand a < examples/game01.trio prints hand a" {
  run $TRIO hand a < $EXAMPLES/game01.trio
  assert_output '1 1 2 4 6 7 9 11 12'
}

@test "trio hand b < examples/game01.trio prints hand b" {
  run $TRIO hand b < $EXAMPLES/game01.trio
  assert_output '2 3 4 5 8 9 10 12 12'
}

@test "trio hand c < examples/game01.trio prints hand c" {
  run $TRIO hand c < $EXAMPLES/game01.trio
  assert_output '3 4 5 6 7 8 9 10 11'
}

@test "trio hand a < examples/game02.trio prints hand a" {
  run $TRIO hand a < $EXAMPLES/game02.trio
  assert_output '3 5 5 11'
}

@test "trio hand b < examples/game02.trio prints hand b" {
  run $TRIO hand b < $EXAMPLES/game02.trio
  assert_output '4 6 8 8 10 11 11'
}

@test "trio hand c < examples/game02.trio prints hand c" {
  run $TRIO hand c < $EXAMPLES/game02.trio
  assert_output '3 4 6 7 7 9 9 10'
}
