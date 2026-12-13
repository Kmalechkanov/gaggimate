#!/bin/sh
set -eu

: "${GAGGIMATE_HOST:?Set GAGGIMATE_HOST to the machine IP or hostname, with an optional port}"
case "$GAGGIMATE_HOST" in
    *[!a-zA-Z0-9.:-]*)
        echo "GAGGIMATE_HOST must be an IPv4 address or hostname, with an optional port" >&2
        exit 1
        ;;
esac
