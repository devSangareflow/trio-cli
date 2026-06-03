bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio board < examples/game01.trio prints the board" {
  run $TRIO board < $EXAMPLES/game01.trio
  assert_output '? ? ? ? ? ? ? ? ?'
}

@test "trio board < examples/game02.trio prints the board" {
  run $TRIO board < $EXAMPLES/game02.trio
  assert_output '? ? _ ? ? 4 ? ? ?'
}
