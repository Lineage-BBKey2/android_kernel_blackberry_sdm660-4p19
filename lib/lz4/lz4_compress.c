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

#define LZ4_FAST_DEC_LOOP 0
#include "lz4_vendor.c.inc"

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
