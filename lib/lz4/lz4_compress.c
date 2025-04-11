/*
 * LZ4 - Fast LZ compression algorithm
 * Copyright (C) 2011 - 2016, Yann Collet.
 * BSD 2 - Clause License (http://www.opensource.org/licenses/bsd - license.php)
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *	* Redistributions of source code must retain the above copyright
 *	  notice, this list of conditions and the following disclaimer.
 *	* Redistributions in binary form must reproduce the above
 * copyright notice, this list of conditions and the following disclaimer
 * in the documentation and/or other materials provided with the
 * distribution.
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 * You can contact the author at :
 *	- LZ4 homepage : http://www.lz4.org
 *	- LZ4 source repository : https://github.com/lz4/lz4
 *
 *	Changed for kernel usage by:
 *	Sven Schmidt <4sschmid@informatik.uni-hamburg.de>
 */

/*-************************************
 *	Dependencies
 **************************************/

/*
 * Keep the vendored API private. The kernel's block helpers take a caller
 * workspace and its decoder is built separately.
 */
#define LZ4_FREESTANDING 1
#define LZ4_FAST_DEC_LOOP 0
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

static int LZ4_compress_destSize_extState(void *state, const char *src, char *dst,
					 int *srcSizePtr, int targetDstSize,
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

#include <linux/lz4.h>
#include <linux/module.h>

static bool lz4_valid_workspace(const void *wrkmem)
{
	BUILD_BUG_ON(LZ4_MEM_COMPRESS != sizeof(lz4_vendor_stream));
	BUILD_BUG_ON(__alignof__(LZ4_stream_t) !=
		     __alignof__(lz4_vendor_stream));
	return wrkmem &&
	       LZ4_isAligned(wrkmem, LZ4_stream_t_alignment());
}

int LZ4_compress_fast(const char *src, char *dst, int srcSize,
		      int dstCapacity, int acceleration, void *wrkmem)
{
	if (!lz4_valid_workspace(wrkmem))
		return 0;
	return LZ4_compress_fast_extState(wrkmem, src, dst, srcSize,
					 dstCapacity, acceleration);
}
EXPORT_SYMBOL(LZ4_compress_fast);

int LZ4_compress_default(const char *src, char *dst, int srcSize,
			 int dstCapacity, void *wrkmem)
{
	return LZ4_compress_fast(src, dst, srcSize, dstCapacity, 1, wrkmem);
}
EXPORT_SYMBOL(LZ4_compress_default);

int LZ4_compress_destSize(const char *src, char *dst, int *srcSizePtr,
			 int targetDstSize, void *wrkmem)
{
	if (!lz4_valid_workspace(wrkmem))
		return 0;
	return LZ4_compress_destSize_extState(wrkmem, src, dst, srcSizePtr,
					     targetDstSize, 1);
}
EXPORT_SYMBOL(LZ4_compress_destSize);

LZ4_stream_t *LZ4_initStream(void *buffer, size_t size);

LZ4_stream_t *LZ4_initStream(void *buffer, size_t size)
{
	return (void *)lz4_vendor_init_stream(buffer, size);
}

void LZ4_resetStream(LZ4_stream_t *stream)
{
	lz4_vendor_reset_stream((void *)stream);
}

int LZ4_loadDict(LZ4_stream_t *stream, const char *dictionary, int dictSize)
{
	return lz4_vendor_load_dict((void *)stream, dictionary, dictSize);
}
EXPORT_SYMBOL(LZ4_loadDict);

int LZ4_saveDict(LZ4_stream_t *stream, char *safeBuffer, int dictSize)
{
	return lz4_vendor_save_dict((void *)stream, safeBuffer, dictSize);
}
EXPORT_SYMBOL(LZ4_saveDict);

int LZ4_compress_fast_continue(LZ4_stream_t *stream, const char *src,
			       char *dst, int srcSize, int dstCapacity,
			       int acceleration)
{
	return lz4_vendor_compress_continue((void *)stream, src, dst,
					   srcSize, dstCapacity, acceleration);
}
EXPORT_SYMBOL(LZ4_compress_fast_continue);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_DESCRIPTION("LZ4 compressor");
