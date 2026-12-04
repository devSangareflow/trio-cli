bats_require_minimum_version 1.5.0

# Player names longer than 49 characters, which do not fit in the initial
# buffer used to read a line, and are stored without truncation

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
  INVALID=$EXAMPLES/invalid
  MAX="Maximilienne-Gabrielle de La Rochefoucauld-Montmorency"
  ALICE="Alice-Anne-Sophie Marguerite Eleonore de Beauchamp-Villeneuve du Lac-Saint-Jean et des Mille-Iles"
  BOB="Bob-Bartholomew Theodore Augustin Lefebvre-Desrosiers"
  CHARLIE="Charlie-Charlotte Josephine Amelie Tremblay-Gagnon-Bouchard"
}

@test "trio init < long_names.init produces expected TRIO stream" {
  run $TRIO init < $EXAMPLES/long_names.init
  assert_success
  assert_output "$(cat $EXAMPLES/long_names.trio)"
}

@test "trio validate < long_names.trio prints valid" {
  run $TRIO validate < $EXAMPLES/long_names.trio
  assert_success
  assert_output 'valid'
}

@test "trio validate < long_names_game02.trio prints valid" {
  run $TRIO validate < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output 'valid'
}

@test "trio players < long_names.trio prints full names" {
  run $TRIO players < $EXAMPLES/long_names.trio
  assert_success
  assert_output "Alice
$MAX
Charlie"
}

@test "trio current < long_names.trio prints full name" {
  run $TRIO current < $EXAMPLES/long_names.trio
  assert_success
  assert_output "$MAX"
}

@test "trio current < long_names_game02.trio prints full name" {
  run $TRIO current < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output "$CHARLIE"
}

@test "trio known < long_names_game02.trio prints full names" {
  run $TRIO known < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output "$ALICE: lowest card is 3, highest card is 11
$BOB: lowest cards are 4 6, highest card is 11
$CHARLIE: no known card"
}

@test "trio trios < long_names_game02.trio prints full names" {
  run $TRIO trios < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output "$ALICE: 1 12
$BOB: 2
$CHARLIE: none"
}

@test "trio score < long_names_game02.trio prints full names" {
  run $TRIO score < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output "$ALICE: 2
$BOB: 1
$CHARLIE: 0"
}

@test "trio winner < long_names_game02.trio prints full name" {
  run $TRIO winner < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output "$ALICE"
}

@test "trio turn < long_names_game02.trio prints full name" {
  run $TRIO turn < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output "$ALICE's lowest"
}

@test "trio view a < long_names_game02.trio prints full names" {
  run $TRIO view a < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output "$(cat $EXAMPLES/long_names_game02.trio.alice.view)"
}

@test "trio view b < long_names_game02.trio prints full names" {
  run $TRIO view b < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output "$(cat $EXAMPLES/long_names_game02.trio.bob.view)"
}

@test "trio view c < long_names_game02.trio prints full names" {
  run $TRIO view c < $EXAMPLES/long_names_game02.trio
  assert_success
  assert_output "$(cat $EXAMPLES/long_names_game02.trio.charlie.view)"
}

@test "trio ask c lowest < long_names.trio keeps full names in TRIO stream" {
  run $TRIO ask c lowest < $EXAMPLES/long_names.trio
  assert_success
  assert_line --index 2 "  b: $MAX"
}

@test "trio validate accepts names that differ only after 30 characters" {
  run $TRIO validate < $EXAMPLES/long_names_same_prefix.trio
  assert_success
  assert_output 'valid'
}

@test "trio validate detects duplicate long player name" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_long_player_name.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate player name '$BOB'"
}
