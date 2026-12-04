bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio show lowest < game01.trio produces expected TRIO stream" {
  run $TRIO show lowest < $EXAMPLES/game01.trio
  assert_output "$(cat $EXAMPLES/game01_after_show_a_lowest.trio)"
}

@test "trio show lowest < game11.trio produces expected TRIO stream" {
  run $TRIO show lowest < $EXAMPLES/game11.trio
  assert_output "$(cat $EXAMPLES/game11_after_show_a_lowest.trio)"
}

@test "trio show lowest < game11_after_show_a_lowest.trio keeps turn on matching values" {
  run $TRIO show lowest < $EXAMPLES/game11_after_show_a_lowest.trio
  assert_output "$(cat $EXAMPLES/game11_after_show_a_lowest_show_a_lowest.trio)"
}

@test "trio show lowest < game11_after_show_a_lowest_show_a_lowest.trio collects own trio on third matching value" {
  run $TRIO show lowest < $EXAMPLES/game11_after_show_a_lowest_show_a_lowest.trio
  assert_output "$(cat $EXAMPLES/game11_after_show_a_lowest_show_a_lowest_show_a_lowest.trio)"
}

@test "trio show highest < game01_after_flip_5.trio ends turn on mismatch (mixed flip+show)" {
  run $TRIO show highest < $EXAMPLES/game01_after_flip_5.trio
  assert_output "$(cat $EXAMPLES/game01_after_flip_5_show_a_highest.trio)"
}

@test "trio show lowest < game12.trio prints error on stderr when current player has no card left" {
  run --separate-stderr $TRIO show lowest < $EXAMPLES/game12.trio
  assert_failure 1
  assert_stderr --partial "error: player 'c' has no card left to reveal"
}

@test "trio show highest < game12.trio prints error on stderr when current player has no card left" {
  run --separate-stderr $TRIO show highest < $EXAMPLES/game12.trio
  assert_failure 1
  assert_stderr --partial "error: player 'c' has no card left to reveal"
}

@test "trio show highest < game13.trio is allowed when current player has cards left" {
  run $TRIO show highest < $EXAMPLES/game13.trio
  assert_success
  assert_output --partial "current: b"
}

@test "trio show without direction prints error on stderr" {
  run --separate-stderr $TRIO show
  assert_failure 1
  assert_stderr --partial "error: missing direction"
}

@test "trio show with invalid direction prints error on stderr" {
  run --separate-stderr $TRIO show middle
  assert_failure 1
  assert_stderr --partial "error: invalid direction 'middle'"
}
