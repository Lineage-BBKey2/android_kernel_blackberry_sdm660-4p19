#!/bin/sh
# SPDX-License-Identifier: GPL-2.0-only
set -eu

pahole=$1
objcopy=$2
base=$3
module=$4

if ! help=$("$pahole" --help) || ! printf '%s\n' "$help" | grep -q -- '--btf_base'; then
	printf 'Module BTF requires pahole with --btf_base support.\n' >&2
	exit 1
fi

set --
case "$help" in
	*--btf_features*) set -- --btf_features=var ;;
	*)
		for kind in enum64 decl_tag type_tag; do
			flag=--skip_encoding_btf_$kind
			case "$help" in
				*"$flag"*) set -- "$@" "$flag" ;;
			esac
		done
		;;
esac

LLVM_OBJCOPY="$objcopy" "$pahole" "$@" -J --btf_base "$base" "$module"
