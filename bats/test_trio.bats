bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio prints help when no subcommand is provided" {
  run $TRIO
  assert_output --partial 'Usage'
  assert_output --partial 'players'
  assert_output --partial 'current'
  assert_output --partial 'board'
  assert_output --partial 'trios'
  assert_output --partial 'score'
  assert_output --partial 'winner'
  assert_output --partial 'turn'
  assert_output --partial 'help'
}

@test "trio help prints help" {
  run $TRIO help
  assert_output --partial 'Usage'
}

@test "trio players < examples/game01.trio prints the players" {
  run $TRIO players < $EXAMPLES/game01.trio
  assert_line --index 0 'Alice'
  assert_line --index 1 'Bob'
  assert_line --index 2 'Charlie'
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

@test "trio turn < examples/game01.trio prints none" {
  run $TRIO turn < $EXAMPLES/game01.trio
  assert_output 'none'
}

@test "trio turn < examples/game02.trio prints the turn actions" {
  run $TRIO turn < $EXAMPLES/game02.trio
  assert_line --index 0 "Alice's lowest"
}

@test "trio board < examples/game01.trio prints the board" {
  run $TRIO board < $EXAMPLES/game01.trio
  assert_output '? ? ? ? ? ? ? ? ?'
}

@test "trio board < examples/game02.trio prints the board" {
  run $TRIO board < $EXAMPLES/game02.trio
  assert_output '? ? _ ? ? 4 ? ? ?'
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

@test "trio winner < examples/game01.trio prints none" {
  run $TRIO winner < $EXAMPLES/game01.trio
  assert_output 'none'
}

@test "trio winner < examples/game02.trio prints the winner" {
  run $TRIO winner < $EXAMPLES/game02.trio
  assert_output 'Alice'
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
