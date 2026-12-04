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
  assert_output --partial 'actions'
  assert_output --partial '-t|--type'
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
