bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  INVALID=$BATS_TEST_DIRNAME/../examples/invalid
}

@test "trio board rejects invalid TRIO stream" {
  run --separate-stderr $TRIO board < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio current rejects invalid TRIO stream" {
  run --separate-stderr $TRIO current < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio hand rejects invalid TRIO stream" {
  run --separate-stderr $TRIO hand a < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio known rejects invalid TRIO stream" {
  run --separate-stderr $TRIO known < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio players rejects invalid TRIO stream" {
  run --separate-stderr $TRIO players < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio score rejects invalid TRIO stream" {
  run --separate-stderr $TRIO score < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio trios rejects invalid TRIO stream" {
  run --separate-stderr $TRIO trios < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio turn rejects invalid TRIO stream" {
  run --separate-stderr $TRIO turn < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio view rejects invalid TRIO stream" {
  run --separate-stderr $TRIO view a < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio winner rejects invalid TRIO stream" {
  run --separate-stderr $TRIO winner < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}
