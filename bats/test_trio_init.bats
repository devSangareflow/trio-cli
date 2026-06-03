bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio init < examples/game01.init produces a valid .trio file" {
  run bash -c "$TRIO init < $EXAMPLES/game01.init | $TRIO validate"
  assert_success
  assert_output 'valid'
}

@test "trio init < examples/game01.init preserves players" {
  run $TRIO init < $EXAMPLES/game01.init
  assert_line 'current: a'
  assert_output --partial 'a: Alice'
  assert_output --partial 'b: Bob'
  assert_output --partial 'c: Charlie'
}

@test "trio init < examples/game01.init sets empty turn" {
  run $TRIO init < $EXAMPLES/game01.init
  assert_output --partial 'turn:'
}

@test "trio init < examples/game01.init sets all board_state to ?" {
  run $TRIO init < $EXAMPLES/game01.init
  assert_output --partial 'board_state: ? ? ? ? ? ? ? ? ?'
}

@test "trio init < examples/game01.init sets all known to 0" {
  run $TRIO init < $EXAMPLES/game01.init
  assert_output --partial 'lowest: 0'
  assert_output --partial 'highest: 0'
}

@test "trio init < examples/game01.init sets all trios to empty" {
  run $TRIO init < $EXAMPLES/game01.init
  assert_output --partial 'trios:'
}

@test "trio init < examples/game01.init preserves board and hands" {
  run $TRIO init < $EXAMPLES/game01.init
  assert_output --partial 'board: 3 7 11 2 8 5 10 1 6'
  assert_output --partial 'a: 1 1 2 4 6 7 9 11 12'
}
