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
