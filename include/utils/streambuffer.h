#ifndef GENGINE_STREAM_BUFFER_H_
#define GENGINE_STREAM_BUFFER_H_

#include <stdio.h>
typedef struct GEngineStreamBuffer
{
	void* buf;
	size_t capacity;
	size_t cursor;
} GEngineStreamBuffer;

void GEngineCreateStreamBuffer(GEngineStreamBuffer* stream, size_t initialCapacity);
void GEngineFreeStreamBuffer(GEngineStreamBuffer* stream);

void GEngineStreamBufferWrite(GEngineStreamBuffer* stream, void* data, size_t size);
void GEngineStreamBufferRead(GEngineStreamBuffer* stream, void* dest, size_t size);

#endif
