bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio flip 5 < game01.trio produces expected TRIO stream" {
  run $TRIO flip 5 < $EXAMPLES/game01.trio
  assert_output "$(cat $EXAMPLES/game01_after_flip_5.trio)"
}

@test "trio flip without position prints error on stderr" {
  run --separate-stderr $TRIO flip
  assert_failure 1
  assert_stderr --partial "error: missing board position"
}

@test "trio flip with invalid position prints error on stderr" {
  run --separate-stderr $TRIO flip x
  assert_failure 1
  assert_stderr --partial "error: invalid board position 'x'"
}

@test "trio flip with out-of-range position prints error on stderr" {
  run --separate-stderr $TRIO flip 0
  assert_failure 1
  assert_stderr --partial "error: invalid board position '0'"
}

@test "trio flip on taken position prints error on stderr" {
  run --separate-stderr $TRIO flip 3 < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr --partial "error: board position 3 is already taken"
}

@test "trio flip on position flipped by the last action of the turn prints error on stderr" {
  run --separate-stderr $TRIO flip 5 < $EXAMPLES/game01_after_flip_5.trio
  assert_failure 1
  assert_stderr --partial "error: board position 5 was already flipped this turn"
}

@test "trio flip on position flipped by an earlier action of the turn prints error on stderr" {
  run --separate-stderr $TRIO flip 4 < $EXAMPLES/game01_after_flip_4_ask_b_lowest.trio
  assert_failure 1
  assert_stderr --partial "error: board position 4 was already flipped this turn"
}

@test "trio flip on taken position reports taken before already flipped" {
  run --separate-stderr $TRIO flip 3 < $EXAMPLES/game02.trio
  assert_failure 1
  assert_stderr --partial "error: board position 3 is already taken"
  refute_stderr --partial "already flipped"
}

@test "trio flip on known position flipped during a previous turn is allowed" {
  run $TRIO flip 6 < $EXAMPLES/game02.trio
  assert_success
  assert_output --partial "board_state: ? ? _ ? ? K ? ? ?"
}

@test "trio flip 1 < game01_after_flip_5.trio ends turn on mismatch" {
  run $TRIO flip 1 < $EXAMPLES/game01_after_flip_5.trio
  assert_output "$(cat $EXAMPLES/game01_after_flip_5_flip_1.trio)"
}

@test "trio flip 2 < game02.trio keeps turn on matching values" {
  run $TRIO flip 2 < $EXAMPLES/game02.trio
  assert_output "$(cat $EXAMPLES/game02_after_flip_2.trio)"
}

@test "trio flip 1 < game02_after_flip_2.trio ends turn on mismatch" {
  run $TRIO flip 1 < $EXAMPLES/game02_after_flip_2.trio
  assert_output "$(cat $EXAMPLES/game02_after_flip_2_flip_1.trio)"
}

@test "trio flip 9 < game03.trio collects trio and advances player" {
  run $TRIO flip 9 < $EXAMPLES/game03.trio
  assert_output "$(cat $EXAMPLES/game03_after_flip_9.trio)"
}

@test "trio flip 5 < game01_after_ask_b_lowest.trio ends turn on mismatch (mixed ask+flip)" {
  run $TRIO flip 5 < $EXAMPLES/game01_after_ask_b_lowest.trio
  assert_output "$(cat $EXAMPLES/game01_after_ask_b_lowest_flip_5.trio)"
}

@test "trio flip 8 < game01_after_ask_a_lowest.trio keeps turn on matching values (mixed ask+flip)" {
  run $TRIO flip 8 < $EXAMPLES/game01_after_ask_a_lowest.trio
  assert_output "$(cat $EXAMPLES/game01_after_ask_a_lowest_flip_8.trio)"
}

@test "trio flip 4 < game05.trio collects trio with mixed flip+ask actions" {
  run $TRIO flip 4 < $EXAMPLES/game05.trio
  assert_output "$(cat $EXAMPLES/game05_after_flip_4.trio)"
}

@test "trio flip 1 < game07.trio collects trio with mixed ask+ask+flip actions" {
  run $TRIO flip 1 < $EXAMPLES/game07.trio
  assert_output "$(cat $EXAMPLES/game07_after_flip_1.trio)"
}
