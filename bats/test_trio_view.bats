bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
}

@test "trio view a < examples/game01.trio prints alice view" {
  run $TRIO view a < $EXAMPLES/game01.trio
  assert_output "$(cat $EXAMPLES/game01.trio.alice.view)"
}

@test "trio view b < examples/game01.trio prints bob view" {
  run $TRIO view b < $EXAMPLES/game01.trio
  assert_output "$(cat $EXAMPLES/game01.trio.bob.view)"
}

@test "trio view c < examples/game01.trio prints charlie view" {
  run $TRIO view c < $EXAMPLES/game01.trio
  assert_output "$(cat $EXAMPLES/game01.trio.charlie.view)"
}

@test "trio view a < examples/game02.trio prints alice view" {
  run $TRIO view a < $EXAMPLES/game02.trio
  assert_output "$(cat $EXAMPLES/game02.trio.alice.view)"
}

@test "trio view b < examples/game02.trio prints bob view" {
  run $TRIO view b < $EXAMPLES/game02.trio
  assert_output "$(cat $EXAMPLES/game02.trio.bob.view)"
}

@test "trio view c < examples/game02.trio prints charlie view" {
  run $TRIO view c < $EXAMPLES/game02.trio
  assert_output "$(cat $EXAMPLES/game02.trio.charlie.view)"
}
