bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
}

@test "trio prints 'Trio' on stdout" {
  run $TRIO
  assert_output 'Trio'
}
