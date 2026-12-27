SCRIPT_PATH=$(readlink -f -- "$0")
SCRIPT_DIR=$(dirname -- "$SCRIPT_PATH")
exec /usr/bin/mono --gc-params=nursery-size=64m $MONO_OPTIONS $SCRIPT_DIR/../lib/mono/4.5/csc.exe "$@"
