bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
}

@test "trio with unknown subcommand prints error on stderr" {
  run --separate-stderr $TRIO foo
  assert_failure 1
  assert_stderr --partial "error: unknown subcommand 'foo'"
}

@test "trio hand without player key prints error on stderr" {
  run --separate-stderr $TRIO hand
  assert_failure 1
  assert_stderr --partial "error: missing player key"
}

@test "trio hand with invalid player key prints error on stderr" {
  run --separate-stderr $TRIO hand d
  assert_failure 1
  assert_stderr --partial "error: invalid player key 'd'"
}

@test "trio players with extra parameter prints error on stderr" {
  run --separate-stderr $TRIO players foo
  assert_failure 1
  assert_stderr --partial "error: too many arguments"
}

@test "trio board with extra parameter prints error on stderr" {
  run --separate-stderr $TRIO board foo
  assert_failure 1
  assert_stderr --partial "error: too many arguments"
}

@test "trio score with extra parameter prints error on stderr" {
  run --separate-stderr $TRIO score foo
  assert_failure 1
  assert_stderr --partial "error: too many arguments"
}
