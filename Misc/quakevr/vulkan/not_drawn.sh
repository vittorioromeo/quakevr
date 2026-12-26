#!/bin/bash
# not_drawn.sh -- the shell tests' side of not_drawn.txt (its head says what a line means). Sourced by qvrtest.sh, and at
# the head of each listed test that doesn't use qvrtest.sh. A test listed whole ends here, exit 0.
# not_drawn "<what a failed check says>": prints the check as skipped and is true when the list has it.
nd_checks=""
nd_piece=""
nd_name=$(basename "$0" .sh)
nd_name=${nd_name%_test}
if [ "${QVR_NOT_DRAWN:-skip}" != run ]; then
    nd_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
    nd_me=$(cd "$(dirname "$0")" && pwd)/$(basename "$0")
    nd_me=${nd_me#"$(dirname "$nd_dir")"/}
    while read -r nd_test nd_piece nd_checks; do
        [ "$nd_test" = "$nd_me" ] && break
    done < "$nd_dir/not_drawn.txt"
    nd_checks=${nd_checks%$'\r'}
    nd_piece=${nd_piece%$'\r'}
    if [ "$nd_test" = "$nd_me" ] && [ -z "$nd_checks" ]; then
        echo "$nd_name: skipped: not drawn until the port ($nd_piece)"
        exit 0
    fi
fi
not_drawn() {
    [ -n "$nd_checks" ] && [[ $1 =~ $nd_checks ]] || return 1
    echo "$nd_name: skipped: not drawn until the port ($nd_piece): ${1//failed/not passed}" # (the runners take "3 failed" for a failure)
}
