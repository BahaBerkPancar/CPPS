#!/bin/bash
set -eu

/usr/bin/make
exercise=$PWD
btc=$exercise/btc
tmp=$(/usr/bin/mktemp -d)
trap '/bin/rm -rf -- "$tmp"' EXIT
failed=0

check() {
    local name=$1 expected_status=$2 directory=$3 expected_out=$4 expected_err=$5
    shift 5
    local status=0
    (cd -- "$directory" && "$@") > "$tmp/out" 2> "$tmp/err" || status=$?
    if [[ $status -ne $expected_status ]]; then
        echo "FAIL $name (exit $status, expected $expected_status)"
        failed=1
    elif /usr/bin/diff -u "$expected_out" "$tmp/out" &&
         /usr/bin/diff -u "$expected_err" "$tmp/err"; then
        echo "PASS $name"
    else
        echo "FAIL $name"
        failed=1
    fi
}

: > "$tmp/empty"
/bin/cat > "$tmp/example.out" <<'OUTPUT'
2011-01-03 => 3 = 0.9
2011-01-03 => 2 = 0.6
2011-01-03 => 1 = 0.3
2011-01-03 => 1.2 = 0.36
2011-01-09 => 1 = 0.32
2012-01-11 => 1 = 7.1
OUTPUT
printf '%s\n' 'Error: not a positive number.' 'Error: bad input => 2001-42-42' > "$tmp/input.err"
/bin/cat "$tmp/example.out" > "$tmp/input.out"
printf '%s\n' '2010-01-11 => 10 = 0' >> "$tmp/input.out"
check 'checked-in input.txt' 0 "$exercise" "$tmp/input.out" "$tmp/input.err" "$btc" "$exercise/input.txt"

# The checked-in fixture has a valid final row in place of the oversized value.
/usr/bin/sed '$s/.*/2012-01-11 | 2147483648/' "$exercise/input.txt" > "$tmp/example.in"
/bin/cat "$tmp/input.err" > "$tmp/example.err"
printf '%s\n' 'Error: too large a number.' >> "$tmp/example.err"
check 'subject example' 0 "$exercise" "$tmp/example.out" "$tmp/example.err" "$btc" "$tmp/example.in"

printf '%s\n' 'date | value' '2011-01-03 | 1000' > "$tmp/boundary.in"
printf '%s\n' '2011-01-03 => 1000 = 300' > "$tmp/boundary.out"
check '1000 accepted' 0 "$exercise" "$tmp/boundary.out" "$tmp/empty" "$btc" "$tmp/boundary.in"

printf '%s\n' '2011-01-03 | 1000.01' > "$tmp/oversized.in"
printf '%s\n' 'Error: too large a number.' > "$tmp/oversized.err"
check '1000.01 rejected' 0 "$exercise" "$tmp/empty" "$tmp/oversized.err" "$btc" "$tmp/oversized.in"

printf '%s\n' '2011-01-03 | ' '2011-01-03 |' '2011-01-03 | 1' > "$tmp/blank.in"
printf '%s\n' 'Error: bad input => 2011-01-03 |' 'Error: bad input => 2011-01-03 |' > "$tmp/blank.err"
printf '%s\n' '2011-01-03 => 1 = 0.3' > "$tmp/one.out"
check 'blank values and recovery' 0 "$exercise" "$tmp/one.out" "$tmp/blank.err" "$btc" "$tmp/blank.in"

printf '%s\n' '2011-01-03 | 1' > "$tmp/headerless.in"
check 'headerless first row' 0 "$exercise" "$tmp/one.out" "$tmp/empty" "$btc" "$tmp/headerless.in"

printf '%s\n' 'date | value' 'date | value' ' 2011-01-03 | 1.2.3 ' '2011-01-0x | 1' '2011-01-03 | 1' > "$tmp/bad.in"
printf '%s\n' 'Error: bad input => date | value' 'Error: bad input => 2011-01-03 | 1.2.3' 'Error: bad input => 2011-01-0x | 1' > "$tmp/bad.err"
check 'later header and malformed rows' 0 "$exercise" "$tmp/one.out" "$tmp/bad.err" "$btc" "$tmp/bad.in"

check 'run from /' 0 / "$tmp/one.out" "$tmp/empty" "$btc" "$tmp/headerless.in"

printf '%s\n' 'date,exchange_rate' '2011-01-03,2' > "$tmp/data.csv"
printf '%s\n' '2011-01-03 => 1 = 2' > "$tmp/local.out"
check 'working directory database takes precedence' 0 "$tmp" "$tmp/local.out" "$tmp/empty" "$btc" "$tmp/headerless.in"

printf '%s\n' 'Error: could not open file.' > "$tmp/missing.err"
check 'missing input' 1 "$exercise" "$tmp/empty" "$tmp/missing.err" "$btc" "$tmp/missing.txt"

/bin/mkdir "$tmp/no-database"
/bin/cp "$btc" "$tmp/no-database/btc"
check 'missing database' 1 "$tmp/no-database" "$tmp/empty" "$tmp/missing.err" "$tmp/no-database/btc" "$tmp/headerless.in"

printf 'Error: usage: %s <input_file>\n' "$btc" > "$tmp/usage.err"
check 'no argument' 1 "$exercise" "$tmp/empty" "$tmp/usage.err" "$btc"

exit "$failed"
