#!/usr/bin/env bash
#
# Build the library and test programs under Linux, using WSL if run on Windows.
# Arguments are passed to make, e.g.:
#   ./build.sh
#   ./build.sh clean
#   ./build.sh test/main
#
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")"

case "$(uname -s)" in
MINGW* | MSYS* | CYGWIN*)
    # Re-run this script in the default WSL distro.
    # MSYS_NO_PATHCONV stops Git Bash from rewriting the arguments.
    export MSYS_NO_PATHCONV=1
    exec wsl.exe --cd "$(cygpath -w "$PWD")" --exec bash ./build.sh "$@"
    ;;
esac

# make never refreshes an existing .depend, and one generated on Windows
# can be malformed, so always start without it.
rm -f .depend
exec make "$@"
