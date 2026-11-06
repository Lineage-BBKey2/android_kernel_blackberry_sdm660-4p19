/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Keep the vendored API private. The kernel's block helpers take a caller
 * workspace and its decoder is built separately.
 */
#define LZ4_FREESTANDING 1
#define LZ4LIB_VISIBILITY static __attribute__((unused))
#define LZ4_PUBLISH_STATIC_FUNCTIONS
#define LZ4_STATIC_LINKING_ONLY
#define LZ4_DISABLE_DEPRECATE_WARNINGS
#define LZ4_memcpy __builtin_memcpy
#define LZ4_memmove __builtin_memmove
#define LZ4_memset __builtin_memset

#define LZ4_stream_t lz4_vendor_stream
#define LZ4_stream_t_internal lz4_vendor_stream_internal
#define LZ4_streamDecode_t lz4_vendor_decode_stream
#define LZ4_streamDecode_t_internal lz4_vendor_decode_internal
#define LZ4_compressBound lz4_vendor_compress_bound
#define LZ4_compress_default lz4_vendor_compress_default
#define LZ4_compress_fast lz4_vendor_compress_fast
#define LZ4_compress_destSize lz4_vendor_compress_destsize
#define LZ4_initStream lz4_vendor_init_stream
#define LZ4_resetStream lz4_vendor_reset_stream
#define LZ4_loadDict lz4_vendor_load_dict
#define LZ4_saveDict lz4_vendor_save_dict
#define LZ4_compress_fast_continue lz4_vendor_compress_continue
#define LZ4_decompress_safe lz4_vendor_decompress_safe
#define LZ4_decompress_safe_partial lz4_vendor_decompress_partial
#define LZ4_decompress_safe_continue lz4_vendor_decompress_continue
#define LZ4_decompress_fast lz4_vendor_decompress_fast
#define LZ4_decompress_fast_continue lz4_vendor_decompress_fast_continue
#define LZ4_decompress_safe_usingDict lz4_vendor_decompress_with_dict
#define LZ4_decompress_fast_usingDict lz4_vendor_decompress_fast_with_dict
#define LZ4_setStreamDecode lz4_vendor_set_decode_stream

LZ4LIB_VISIBILITY int LZ4_compress_destSize_extState(void *state,
	const char *src, char *dst, int *srcSizePtr, int targetDstSize,
	int acceleration);

#include "upstream/lz4.h"

/* These library internals have unqualified prototypes in the release. */
LZ4LIB_VISIBILITY int LZ4_compress_forceExtDict(lz4_vendor_stream *stream,
	const char *src, char *dst, int srcSize);
LZ4LIB_VISIBILITY int LZ4_decompress_safe_forceExtDict(const char *src,
	char *dst, int compressedSize, int dstCapacity,
	const void *dictStart, size_t dictSize);
LZ4LIB_VISIBILITY int LZ4_decompress_safe_partial_forceExtDict(const char *src,
	char *dst, int compressedSize, int targetOutputSize, int dstCapacity,
	const void *dictStart, size_t dictSize);

#include "upstream/lz4.c"

#undef LZ4_stream_t
#undef LZ4_stream_t_internal
#undef LZ4_streamDecode_t
#undef LZ4_streamDecode_t_internal
#undef LZ4_compressBound
#undef LZ4_compress_default
#undef LZ4_compress_fast
#undef LZ4_compress_destSize
#undef LZ4_initStream
#undef LZ4_resetStream
#undef LZ4_loadDict
#undef LZ4_saveDict
#undef LZ4_compress_fast_continue
#undef LZ4_decompress_safe
#undef LZ4_decompress_safe_partial
#undef LZ4_decompress_safe_continue
#undef LZ4_decompress_fast
#undef LZ4_decompress_fast_continue
#undef LZ4_decompress_safe_usingDict
#undef LZ4_decompress_fast_usingDict
#undef LZ4_setStreamDecode
#undef likely
#undef unlikely
#undef UINT_MAX
#undef LZ4_MEMORY_USAGE
#undef LZ4_MAX_INPUT_SIZE
#undef LZ4_COMPRESSBOUND
#undef LZ4_HASHLOG
#undef LZ4_HASHTABLESIZE
#undef LZ4_HASH_SIZE_U32
#undef LZ4_STREAM_MINSIZE
#undef LZ4_STREAMDECODE_MINSIZE
