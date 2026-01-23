#!/bin/sh
SCRIPT_DIR=$(cd `dirname $0` && pwd)
cd "$SCRIPT_DIR/client"
export PYOPENGL_PLATFORM=
exec "$SCRIPT_DIR/env/bin/python3" client.py
