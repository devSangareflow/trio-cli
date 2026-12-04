bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio ask b lowest < game01.trio produces expected TRIO stream" {
  run $TRIO ask b lowest < $EXAMPLES/game01.trio
  assert_output "$(cat $EXAMPLES/game01_after_ask_b_lowest.trio)"
}

@test "trio ask b lowest < game01_after_ask_b_lowest.trio ends turn on mismatch" {
  run $TRIO ask b lowest < $EXAMPLES/game01_after_ask_b_lowest.trio
  assert_output "$(cat $EXAMPLES/game01_after_ask_b_lowest_ask_b_lowest.trio)"
}

@test "trio ask a lowest < game01_after_ask_a_lowest.trio keeps turn on matching values" {
  run $TRIO ask a lowest < $EXAMPLES/game01_after_ask_a_lowest.trio
  assert_output "$(cat $EXAMPLES/game01_after_ask_a_lowest_ask_a_lowest.trio)"
}

@test "trio ask a lowest < game01_after_ask_a_lowest_ask_a_lowest.trio ends turn on third differing value" {
  run $TRIO ask a lowest < $EXAMPLES/game01_after_ask_a_lowest_ask_a_lowest.trio
  assert_output "$(cat $EXAMPLES/game01_after_ask_a_lowest_ask_a_lowest_ask_a_lowest.trio)"
}

@test "trio ask b lowest < game04.trio collects trio from a player's hand" {
  run $TRIO ask b lowest < $EXAMPLES/game04.trio
  assert_output "$(cat $EXAMPLES/game04_after_ask_b_lowest.trio)"
}

@test "trio ask b lowest < game01_after_flip_5.trio ends turn on mismatch (mixed flip+ask)" {
  run $TRIO ask b lowest < $EXAMPLES/game01_after_flip_5.trio
  assert_output "$(cat $EXAMPLES/game01_after_flip_5_ask_b_lowest.trio)"
}

@test "trio ask b lowest < game01_after_flip_4.trio keeps turn on matching values (mixed flip+ask)" {
  run $TRIO ask b lowest < $EXAMPLES/game01_after_flip_4.trio
  assert_output "$(cat $EXAMPLES/game01_after_flip_4_ask_b_lowest.trio)"
}

@test "trio ask b lowest < game06.trio collects trio with mixed ask+flip+ask actions" {
  run $TRIO ask b lowest < $EXAMPLES/game06.trio
  assert_output "$(cat $EXAMPLES/game06_after_ask_b_lowest.trio)"
}

@test "trio ask c lowest < game08.trio collects trio split across two players' hands" {
  run $TRIO ask c lowest < $EXAMPLES/game08.trio
  assert_output "$(cat $EXAMPLES/game08_after_ask_c_lowest.trio)"
}

@test "trio ask c lowest < game09.trio keeps known lowest count for remaining known card" {
  run $TRIO ask c lowest < $EXAMPLES/game09.trio
  assert_output "$(cat $EXAMPLES/game09_after_ask_c_lowest.trio)"
}

@test "trio ask c highest < game10.trio keeps known highest count for remaining known card" {
  run $TRIO ask c highest < $EXAMPLES/game10.trio
  assert_output "$(cat $EXAMPLES/game10_after_ask_c_highest.trio)"
}

@test "trio ask a lowest < game01.trio prints error on stderr when player asks themselves" {
  run --separate-stderr $TRIO ask a lowest < $EXAMPLES/game01.trio
  assert_failure 1
  assert_stderr --partial "error: player 'a' cannot ask themselves"
}

@test "trio ask a lowest < game12.trio prints error on stderr when player has no card left" {
  run --separate-stderr $TRIO ask a lowest < $EXAMPLES/game12.trio
  assert_failure 1
  assert_stderr --partial "error: player 'a' has no card left to reveal"
}

@test "trio ask a highest < game12.trio prints error on stderr when player has no card left" {
  run --separate-stderr $TRIO ask a highest < $EXAMPLES/game12.trio
  assert_failure 1
  assert_stderr --partial "error: player 'a' has no card left to reveal"
}

@test "trio ask b lowest < game13.trio prints error on stderr when both cards were revealed" {
  run --separate-stderr $TRIO ask b lowest < $EXAMPLES/game13.trio
  assert_failure 1
  assert_stderr --partial "error: player 'b' has no card left to reveal"
}

@test "trio ask b highest < game13.trio prints error on stderr when both cards were revealed" {
  run --separate-stderr $TRIO ask b highest < $EXAMPLES/game13.trio
  assert_failure 1
  assert_stderr --partial "error: player 'b' has no card left to reveal"
}

@test "trio ask c lowest < game12.trio reports asking themselves before no card left" {
  run --separate-stderr $TRIO ask c lowest < $EXAMPLES/game12.trio
  assert_failure 1
  assert_stderr --partial "error: player 'c' cannot ask themselves"
  refute_stderr --partial "no card left"
}

@test "trio ask b lowest < game12.trio is allowed when player has cards left" {
  run $TRIO ask b lowest < $EXAMPLES/game12.trio
  assert_success
  assert_output --partial "current: a"
}

@test "trio ask without player key prints error on stderr" {
  run --separate-stderr $TRIO ask
  assert_failure 1
  assert_stderr --partial "error: missing player key"
}

@test "trio ask with invalid player key prints error on stderr" {
  run --separate-stderr $TRIO ask d lowest
  assert_failure 1
  assert_stderr --partial "error: invalid player key 'd'"
}

@test "trio ask without direction prints error on stderr" {
  run --separate-stderr $TRIO ask b
  assert_failure 1
  assert_stderr --partial "error: missing direction"
}

@test "trio ask with invalid direction prints error on stderr" {
  run --separate-stderr $TRIO ask b middle
  assert_failure 1
  assert_stderr --partial "error: invalid direction 'middle'"
}
