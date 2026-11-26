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

# Option -t|--type
# ----------------

@test "trio actions -t ask < game02.trio prints only ask actions" {
  run $TRIO actions -t ask < $EXAMPLES/game02.trio
  assert_success
  assert_output "ask a lowest
ask a highest
ask b lowest
ask b highest"
}

@test "trio actions -t flip < game02.trio prints only flip actions" {
  run $TRIO actions -t flip < $EXAMPLES/game02.trio
  assert_success
  assert_output "flip 1
flip 2
flip 4
flip 5
flip 6
flip 7
flip 8
flip 9"
}

@test "trio actions --type show < game02.trio prints only show actions" {
  run $TRIO actions --type show < $EXAMPLES/game02.trio
  assert_success
  assert_output "show lowest
show highest"
}

@test "trio actions --type show,ask < game02.trio keeps the order of actions" {
  run $TRIO actions --type show,ask < $EXAMPLES/game02.trio
  assert_success
  assert_output "ask a lowest
ask a highest
ask b lowest
ask b highest
show lowest
show highest"
}

@test "trio actions -t flip,ask,show < game02.trio prints all actions" {
  run $TRIO actions -t flip,ask,show < $EXAMPLES/game02.trio
  assert_success
  assert_output "$($TRIO actions < $EXAMPLES/game02.trio)"
}

@test "trio actions -t with a repeated type ignores the repetition" {
  run $TRIO actions -t show,show,show < $EXAMPLES/game02.trio
  assert_success
  assert_output "show lowest
show highest"
}

@test "trio actions -t flip -t show combines the types of both occurrences" {
  run $TRIO actions -t flip -t show < $EXAMPLES/game02.trio
  assert_success
  assert_output "$($TRIO actions -t flip,show < $EXAMPLES/game02.trio)"
  assert_line --index 0 "flip 1"
  assert_line --index 8 "show lowest"
}

@test "trio actions accepts the forms --type=<types> and -t<types>" {
  run $TRIO actions --type=ask -tshow < $EXAMPLES/game02.trio
  assert_success
  assert_output "$($TRIO actions -t ask,show < $EXAMPLES/game02.trio)"
}

@test "trio actions -t show < game12.trio prints nothing when no such action is possible" {
  run $TRIO actions -t show < $EXAMPLES/game12.trio
  assert_success
  assert_output ""
}

@test "trio actions -t without value prints error on stderr" {
  run --separate-stderr $TRIO actions -t < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: missing value for option 'type'"
}

@test "trio actions --type without value prints error on stderr" {
  run --separate-stderr $TRIO actions --type < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: missing value for option 'type'"
}

@test "trio actions -t with invalid type prints error on stderr" {
  run --separate-stderr $TRIO actions -t flip,jump < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: invalid action type 'jump'"
}

@test "trio actions -t with empty type in the list prints error on stderr" {
  run --separate-stderr $TRIO actions -t flip,,ask < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: invalid action type ''"
}

@test "trio actions -t with empty list prints error on stderr" {
  run --separate-stderr $TRIO actions -t '' < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: invalid action type ''"
}

@test "trio actions with unknown short option prints error on stderr" {
  run --separate-stderr $TRIO actions -x < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: unknown option '-x'"
}

@test "trio actions with unknown long option prints error on stderr" {
  run --separate-stderr $TRIO actions --foo < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: unknown option '--foo'"
}

@test "trio actions with non-option argument after -t prints error on stderr" {
  run --separate-stderr $TRIO actions -t flip foo < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: too many arguments"
}

@test "trio actions reports only the first error, from left to right" {
  run --separate-stderr $TRIO actions -t bad -x foo < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: invalid action type 'bad'"
  run --separate-stderr $TRIO actions -x -t bad foo < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: unknown option '-x'"
  run --separate-stderr $TRIO actions foo -x -t bad < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr "error: too many arguments"
}

@test "trio actions detects option errors before reading the stream" {
  run --separate-stderr $TRIO actions -t jump < $INVALID/board_invalid_value.invalid
  assert_failure 1
  assert_stderr "error: invalid action type 'jump'"
}

@test "trio actions -t with invalid stream prints the same error as validate" {
  run --separate-stderr $TRIO actions -t ask < $INVALID/board_invalid_value.invalid
  assert_failure 1
  assert_stderr "error: invalid board value 13"
}
