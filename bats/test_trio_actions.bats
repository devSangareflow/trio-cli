bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
  INVALID=$EXAMPLES/invalid
}

@test "trio actions < game01.trio prints all actions at the beginning of a turn" {
  run $TRIO actions < $EXAMPLES/game01.trio
  assert_success
  assert_output "flip 1
flip 2
flip 3
flip 4
flip 5
flip 6
flip 7
flip 8
flip 9
ask b lowest
ask b highest
ask c lowest
ask c highest
show lowest
show highest"
}

@test "trio actions < game02.trio omits taken position and current player" {
  run $TRIO actions < $EXAMPLES/game02.trio
  assert_success
  assert_output "flip 1
flip 2
flip 4
flip 5
flip 6
flip 7
flip 8
flip 9
ask a lowest
ask a highest
ask b lowest
ask b highest
show lowest
show highest"
}

@test "trio actions < game01_after_flip_5.trio omits position flipped this turn" {
  run $TRIO actions < $EXAMPLES/game01_after_flip_5.trio
  assert_success
  assert_output "flip 1
flip 2
flip 3
flip 4
flip 6
flip 7
flip 8
flip 9
ask b lowest
ask b highest
ask c lowest
ask c highest
show lowest
show highest"
}

@test "trio actions < game02_after_flip_2.trio omits taken and flipped positions" {
  run $TRIO actions < $EXAMPLES/game02_after_flip_2.trio
  assert_success
  assert_output "flip 1
flip 4
flip 5
flip 6
flip 7
flip 8
flip 9
ask a lowest
ask a highest
ask b lowest
ask b highest
show lowest
show highest"
}

@test "trio actions < game12.trio omits players with no card left to reveal" {
  run $TRIO actions < $EXAMPLES/game12.trio
  assert_success
  assert_output "flip 1
flip 2
flip 3
flip 4
flip 5
flip 6
flip 7
flip 8
flip 9
ask b lowest
ask b highest"
}

@test "trio actions < game13.trio omits asked player with no card left to reveal" {
  run $TRIO actions < $EXAMPLES/game13.trio
  assert_success
  assert_output "flip 1
flip 2
flip 3
flip 4
flip 5
flip 6
flip 7
flip 8
flip 9
ask c lowest
ask c highest
show lowest
show highest"
}

@test "every action printed by trio actions < game02.trio is accepted" {
  while read -r action; do
    run $TRIO $action < $EXAMPLES/game02.trio
    assert_success
  done < <($TRIO actions < $EXAMPLES/game02.trio)
}

@test "every action not printed by trio actions < game12.trio is rejected" {
  local printed
  printed=$($TRIO actions < $EXAMPLES/game12.trio)
  for action in "flip "{1..9} "ask "{a,b,c}" "{lowest,highest} \
                "show "{lowest,highest}; do
    if ! grep -qx "$action" <<< "$printed"; then
      run $TRIO $action < $EXAMPLES/game12.trio
      assert_failure 1
    fi
  done
}

@test "trio actions with invalid stream prints the same error as validate" {
  run --separate-stderr $TRIO actions < $INVALID/board_invalid_value.invalid
  assert_failure 1
  assert_stderr "error: invalid board value 13"
}

@test "trio actions with extra parameter prints error on stderr" {
  run --separate-stderr $TRIO actions foo < $EXAMPLES/game01.trio
  assert_failure 1
  assert_stderr --partial "error: too many arguments"
}
