bats_require_minimum_version 1.5.0

setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  TRIO=$BATS_TEST_DIRNAME/../bin/trio
  EXAMPLES=$BATS_TEST_DIRNAME/../examples
  INVALID=$EXAMPLES/invalid
}

# Valid
# -----

@test "trio validate < examples/game01.trio prints valid" {
  run $TRIO validate < $EXAMPLES/game01.trio
  assert_success
  assert_output 'valid'
}

@test "trio validate < examples/game02.trio prints valid" {
  run $TRIO validate < $EXAMPLES/game02.trio
  assert_success
  assert_output 'valid'
}

@test "trio validate < examples/game12.trio prints valid" {
  run $TRIO validate < $EXAMPLES/game12.trio
  assert_success
  assert_output 'valid'
}

@test "trio validate < examples/game13.trio prints valid" {
  run $TRIO validate < $EXAMPLES/game13.trio
  assert_success
  assert_output 'valid'
}

# Missing section
# ---------------

@test "trio validate detects missing players section" {
  run --separate-stderr $TRIO validate < $INVALID/missing_players.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'players'"
}

@test "trio validate detects missing current key" {
  run --separate-stderr $TRIO validate < $INVALID/missing_current.invalid
  assert_failure 1
  assert_stderr --partial "error: missing key 'current'"
}

@test "trio validate detects missing turn section" {
  run --separate-stderr $TRIO validate < $INVALID/missing_turn.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'turn'"
}
@test "trio validate detects missing board_state key" {
  run --separate-stderr $TRIO validate < $INVALID/missing_board_state.invalid
  assert_failure 1
  assert_stderr --partial "error: missing key 'board_state'"
}

@test "trio validate detects missing known section" {
  run --separate-stderr $TRIO validate < $INVALID/missing_known.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'known'"
}

@test "trio validate detects missing trios section" {
  run --separate-stderr $TRIO validate < $INVALID/missing_trios.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'trios'"
}

@test "trio validate detects missing board key" {
  run --separate-stderr $TRIO validate < $INVALID/missing_board.invalid
  assert_failure 1
  assert_stderr --partial "error: missing key 'board'"
}

@test "trio validate detects missing hands section" {
  run --separate-stderr $TRIO validate < $INVALID/missing_hands.invalid
  assert_failure 1
  assert_stderr --partial "error: missing section 'hands'"
}

# Duplicate section
# -----------------

@test "trio validate detects duplicate players section" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_players.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate section 'players'"
}

@test "trio validate detects duplicate current key" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_current.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate key 'current'"
}

@test "trio validate detects duplicate turn section" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_turn.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate section 'turn'"
}

@test "trio validate detects duplicate board_state key" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_board_state.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate key 'board_state'"
}

@test "trio validate detects duplicate known section" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_known.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate section 'known'"
}

@test "trio validate detects duplicate trios section" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_trios.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate section 'trios'"
}

@test "trio validate detects duplicate board key" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_board.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate key 'board'"
}

@test "trio validate detects duplicate hands section" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_hands.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate section 'hands'"
}

# Wrong number of entries
# -----------------------

@test "trio validate detects too few players" {
  run --separate-stderr $TRIO validate < $INVALID/players_too_few.invalid
  assert_failure 1
  assert_stderr --partial "error: players section must have exactly 3 entries"
}

@test "trio validate detects too many players" {
  run --separate-stderr $TRIO validate < $INVALID/players_too_many.invalid
  assert_failure 1
  assert_stderr --partial "error: players section must have exactly 3 entries"
}

@test "trio validate detects too few trios entries" {
  run --separate-stderr $TRIO validate < $INVALID/trios_too_few.invalid
  assert_failure 1
  assert_stderr --partial "error: trios section must have exactly 3 entries"
}

@test "trio validate detects too many trios entries" {
  run --separate-stderr $TRIO validate < $INVALID/trios_too_many.invalid
  assert_failure 1
  assert_stderr --partial "error: trios section must have exactly 3 entries"
}

@test "trio validate detects too few hands entries" {
  run --separate-stderr $TRIO validate < $INVALID/hands_too_few.invalid
  assert_failure 1
  assert_stderr --partial "error: hands section must have exactly 3 entries"
}

@test "trio validate detects too many hands entries" {
  run --separate-stderr $TRIO validate < $INVALID/hands_too_many.invalid
  assert_failure 1
  assert_stderr --partial "error: hands section must have exactly 3 entries"
}

@test "trio validate detects too few board values" {
  run --separate-stderr $TRIO validate < $INVALID/board_too_few.invalid
  assert_failure 1
  assert_stderr --partial "error: board must have exactly 9 values"
}

@test "trio validate detects too many board values" {
  run --separate-stderr $TRIO validate < $INVALID/board_too_many.invalid
  assert_failure 1
  assert_stderr --partial "error: board must have exactly 9 values"
}

@test "trio validate detects too few board_state values" {
  run --separate-stderr $TRIO validate < $INVALID/board_state_too_few.invalid
  assert_failure 1
  assert_stderr --partial "error: board_state must have exactly 9 values"
}

@test "trio validate detects too many board_state values" {
  run --separate-stderr $TRIO validate < $INVALID/board_state_too_many.invalid
  assert_failure 1
  assert_stderr --partial "error: board_state must have exactly 9 values"
}

# Empty player name
# ------------------

@test "trio validate detects empty name for player a" {
  run --separate-stderr $TRIO validate < $INVALID/empty_player_name.invalid
  assert_failure 1
  assert_stderr --partial "error: player 'a' has an empty name"
}

@test "trio validate detects empty name for player b" {
  run --separate-stderr $TRIO validate < $INVALID/empty_player_b_name.invalid
  assert_failure 1
  assert_stderr --partial "error: player 'b' has an empty name"
}

@test "trio validate detects empty name for player c" {
  run --separate-stderr $TRIO validate < $INVALID/empty_player_c_name.invalid
  assert_failure 1
  assert_stderr --partial "error: player 'c' has an empty name"
}

# Wrong player keys
# -----------------

@test "trio validate detects wrong key 'a' in players section" {
  run --separate-stderr $TRIO validate < $INVALID/players_wrong_a_key.invalid
  assert_failure 1
  assert_stderr --partial "error: expected key 'a' in players section, got 'd'"
}

@test "trio validate detects wrong key 'b' in players section" {
  run --separate-stderr $TRIO validate < $INVALID/players_wrong_b_key.invalid
  assert_failure 1
  assert_stderr --partial "error: expected key 'b' in players section, got 'd'"
}

@test "trio validate detects wrong key 'c' in players section" {
  run --separate-stderr $TRIO validate < $INVALID/players_wrong_c_key.invalid
  assert_failure 1
  assert_stderr --partial "error: expected key 'c' in players section, got 'd'"
}

@test "trio validate detects wrong key 'a' in trios section" {
  run --separate-stderr $TRIO validate < $INVALID/trios_wrong_a_key.invalid
  assert_failure 1
  assert_stderr --partial "error: expected key 'a' in trios section, got 'd'"
}

@test "trio validate detects wrong key 'b' in trios section" {
  run --separate-stderr $TRIO validate < $INVALID/trios_wrong_b_key.invalid
  assert_failure 1
  assert_stderr --partial "error: expected key 'b' in trios section, got 'd'"
}

@test "trio validate detects wrong key 'c' in trios section" {
  run --separate-stderr $TRIO validate < $INVALID/trios_wrong_c_key.invalid
  assert_failure 1
  assert_stderr --partial "error: expected key 'c' in trios section, got 'd'"
}

@test "trio validate detects wrong key 'a' in hands section" {
  run --separate-stderr $TRIO validate < $INVALID/hands_wrong_a_key.invalid
  assert_failure 1
  assert_stderr --partial "error: expected key 'a' in hands section, got 'd'"
}

@test "trio validate detects wrong key 'b' in hands section" {
  run --separate-stderr $TRIO validate < $INVALID/hands_wrong_b_key.invalid
  assert_failure 1
  assert_stderr --partial "error: expected key 'b' in hands section, got 'd'"
}

@test "trio validate detects wrong key 'c' in hands section" {
  run --separate-stderr $TRIO validate < $INVALID/hands_wrong_c_key.invalid
  assert_failure 1
  assert_stderr --partial "error: expected key 'c' in hands section, got 'd'"
}

# Wrong values
# ------------

@test "trio validate detects invalid board_state value" {
  run --separate-stderr $TRIO validate < $INVALID/board_state_invalid_value.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid board_state value 'X'"
}

@test "trio validate detects invalid board value" {
  run --separate-stderr $TRIO validate < $INVALID/board_invalid_value.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid board value 13"
}

@test "trio validate detects invalid trios value" {
  run --separate-stderr $TRIO validate < $INVALID/trios_invalid_value.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid trios value 0"
}

@test "trio validate detects invalid known lowest value" {
  run --separate-stderr $TRIO validate < $INVALID/known_lowest_invalid.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid known lowest value 3"
}

@test "trio validate detects invalid hand value" {
  run --separate-stderr $TRIO validate < $INVALID/hand_invalid_value.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid hand value 13"
}

@test "trio validate detects invalid known highest value" {
  run --separate-stderr $TRIO validate < $INVALID/known_highest_invalid.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid known highest value 3"
}

# Invalid turn action format
# --------------------------

@test "trio validate detects invalid player key in turn action" {
  run --separate-stderr $TRIO validate < $INVALID/turn_invalid_player_key.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid turn action 'd lowest'"
}

@test "trio validate detects invalid direction in turn action" {
  run --separate-stderr $TRIO validate < $INVALID/turn_invalid_direction.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid turn action 'a middle'"
}

@test "trio validate detects invalid board position in turn action" {
  run --separate-stderr $TRIO validate < $INVALID/turn_invalid_board_position.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid turn action 'board 0'"
}

# Invalid known structure
# -----------------------

@test "trio validate detects missing lowest in known section" {
  run --separate-stderr $TRIO validate < $INVALID/known_missing_lowest.invalid
  assert_failure 1
  assert_stderr --partial "error: missing 'lowest' for player 'a' in known section"
}

@test "trio validate detects missing highest in known section" {
  run --separate-stderr $TRIO validate < $INVALID/known_missing_highest.invalid
  assert_failure 1
  assert_stderr --partial "error: missing 'highest' for player 'a' in known section"
}

@test "trio validate detects duplicate lowest in known section" {
  run --separate-stderr $TRIO validate < $INVALID/known_duplicate_lowest.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate 'lowest' for player 'a' in known section"
}

# Unsorted trios
# --------------

@test "trio validate detects unsorted trios for player a" {
  run --separate-stderr $TRIO validate < $INVALID/trios_a_not_sorted.invalid
  assert_failure 1
  assert_stderr --partial "error: trios of player 'a' are not sorted"
}

@test "trio validate detects unsorted trios for player b" {
  run --separate-stderr $TRIO validate < $INVALID/trios_b_not_sorted.invalid
  assert_failure 1
  assert_stderr --partial "error: trios of player 'b' are not sorted"
}

@test "trio validate detects unsorted trios for player c" {
  run --separate-stderr $TRIO validate < $INVALID/trios_c_not_sorted.invalid
  assert_failure 1
  assert_stderr --partial "error: trios of player 'c' are not sorted"
}

# Mismatched turn action values
# ------------------------------

@test "trio validate detects mismatched turn action values" {
  run --separate-stderr $TRIO validate < $INVALID/turn_values_mismatch.invalid
  assert_failure 1
  assert_stderr --partial "error: turn actions reveal different values (3 and 4)"
}

# Taken board position not in trios
# ----------------------------------

@test "trio validate detects taken board position not in trios" {
  run --separate-stderr $TRIO validate < $INVALID/taken_board_not_in_trios.invalid
  assert_failure 1
  assert_stderr --partial "error: taken board position 2 (value 3) is not in any player's trios"
}

# Duplicate player name
# ---------------------

@test "trio validate detects duplicate player name" {
  run --separate-stderr $TRIO validate < $INVALID/duplicate_player_name.invalid
  assert_failure 1
  assert_stderr --partial "error: duplicate player name 'Alice'"
}

# Unsorted hand
# -------------

@test "trio validate detects unsorted hand for player a" {
  run --separate-stderr $TRIO validate < $INVALID/hand_not_sorted.invalid
  assert_failure 1
  assert_stderr --partial "error: hand of player 'a' is not sorted"
}

@test "trio validate detects unsorted hand for player b" {
  run --separate-stderr $TRIO validate < $INVALID/hand_b_not_sorted.invalid
  assert_failure 1
  assert_stderr --partial "error: hand of player 'b' is not sorted"
}

@test "trio validate detects unsorted hand for player c" {
  run --separate-stderr $TRIO validate < $INVALID/hand_c_not_sorted.invalid
  assert_failure 1
  assert_stderr --partial "error: hand of player 'c' is not sorted"
}

# Wrong card counts
# -----------------

@test "trio validate detects known count exceeding hand size" {
  run --separate-stderr $TRIO validate < $INVALID/known_exceeds_hand.invalid
  assert_failure 1
  assert_stderr --partial "error: known_lowest of player 'a' (2) exceeds hand size (1)"
}

@test "trio validate detects wrong card count" {
  run --separate-stderr $TRIO validate < $INVALID/card_count_wrong.invalid
  assert_failure 1
  assert_stderr --partial "error: value 1 appears 4 times (expected 3)"
}

# Wrong values
# ------------

@test "trio validate detects invalid current player key" {
  run --separate-stderr $TRIO validate < $INVALID/current_invalid_key.invalid
  assert_failure 1
  assert_stderr --partial "error: invalid current player key 'd'"
}
