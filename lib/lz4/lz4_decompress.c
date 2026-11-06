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

#include "lz4_vendor.c.inc"

#include <linux/lz4.h>
#include <linux/module.h>

int LZ4_decompress_safe(const char *src, char *dst, int compressedSize,
			int dstCapacity)
{
	return lz4_vendor_decompress_safe(src, dst, compressedSize, dstCapacity);
}
EXPORT_SYMBOL(LZ4_decompress_safe);

int LZ4_decompress_safe_partial(const char *src, char *dst, int compressedSize,
				int targetOutputSize, int dstCapacity)
{
	return lz4_vendor_decompress_partial(src, dst, compressedSize,
					     targetOutputSize, dstCapacity);
}
EXPORT_SYMBOL(LZ4_decompress_safe_partial);

int LZ4_setStreamDecode(LZ4_streamDecode_t *stream, const char *dictionary,
			int dictSize)
{
	BUILD_BUG_ON(sizeof(*stream) != sizeof(lz4_vendor_decode_stream));
	BUILD_BUG_ON(__alignof__(LZ4_streamDecode_t) !=
		     __alignof__(lz4_vendor_decode_stream));
	return lz4_vendor_set_decode_stream((void *)stream, dictionary, dictSize);
}
EXPORT_SYMBOL(LZ4_setStreamDecode);

int LZ4_decompress_safe_continue(LZ4_streamDecode_t *stream, const char *src,
				 char *dst, int compressedSize, int dstCapacity)
{
	return lz4_vendor_decompress_continue((void *)stream, src, dst,
					      compressedSize, dstCapacity);
}
EXPORT_SYMBOL(LZ4_decompress_safe_continue);

/* Preserve the legacy exported ABI. The fast APIs require trusted input. */
int LZ4_decompress_fast(const char *src, char *dst, int originalSize);
int LZ4_decompress_fast(const char *src, char *dst, int originalSize)
{
	return lz4_vendor_decompress_fast(src, dst, originalSize);
}
EXPORT_SYMBOL(LZ4_decompress_fast);

int LZ4_decompress_fast_continue(LZ4_streamDecode_t *stream, const char *src,
				 char *dst, int originalSize);
int LZ4_decompress_fast_continue(LZ4_streamDecode_t *stream, const char *src,
				 char *dst, int originalSize)
{
	return lz4_vendor_decompress_fast_continue((void *)stream, src, dst,
						   originalSize);
}
EXPORT_SYMBOL(LZ4_decompress_fast_continue);

int LZ4_decompress_safe_usingDict(const char *src, char *dst, int compressedSize,
				  int dstCapacity, const char *dictStart,
				  int dictSize);
int LZ4_decompress_safe_usingDict(const char *src, char *dst, int compressedSize,
				  int dstCapacity, const char *dictStart,
				  int dictSize)
{
	return lz4_vendor_decompress_with_dict(src, dst, compressedSize,
					      dstCapacity, dictStart, dictSize);
}
EXPORT_SYMBOL(LZ4_decompress_safe_usingDict);

int LZ4_decompress_fast_usingDict(const char *src, char *dst, int originalSize,
				  const char *dictStart, int dictSize);
int LZ4_decompress_fast_usingDict(const char *src, char *dst, int originalSize,
				  const char *dictStart, int dictSize)
{
	return lz4_vendor_decompress_fast_with_dict(src, dst, originalSize,
						   dictStart, dictSize);
}
EXPORT_SYMBOL(LZ4_decompress_fast_usingDict);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_DESCRIPTION("LZ4 decompressor");
