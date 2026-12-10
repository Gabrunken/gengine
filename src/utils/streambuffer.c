#include <string.h>
#include <utils/streambuffer.h>
#include <stdlib.h>

void GEngineCreateStreamBuffer(GEngineStreamBuffer* stream, size_t initialCapacity)
{
	if (!stream) {
		printf("GEngineCreateStreamBuffer ERROR: stream is NULL.\n");
		return;
	}

	stream->buf = malloc(initialCapacity);
	if (!stream->buf) {
		printf("GEngineCreateStreamBuffer ERROR: malloc failed.\n");
		return;
	}

	stream->capacity = initialCapacity;
	stream->cursor = 0;
}

void GEngineFreeStreamBuffer(GEngineStreamBuffer* stream)
{
	if (!stream) {
		printf("GEngineFreeStreamBuffer ERROR: stream is NULL.\n");
		return;
	}

	if (!stream->buf) {
		printf("GEngineFreeStreamBuffer ERROR: stream->buf is NULL.\n");
		return;
	}

	free(stream->buf);
	stream->buf = NULL;

	stream->capacity = 0;
	stream->cursor = 0;
}

void GEngineStreamBufferWrite(GEngineStreamBuffer* stream, void* data, size_t size)
{
	if (!stream) {
		printf("GEngineStreamBufferWrite ERROR: stream is NULL.\n");
		return;
	}

	if (!stream->buf) {
		printf("GEngineStreamBufferWrite ERROR: stream->buf is NULL.\n");
		return;
	}

	if (!data) {
		printf("GEngineStreamBufferWrite ERROR: data is NULL.\n");
		return;
	}

	if (size == 0) {
		printf("GEngineStreamBufferWrite ERROR: size is 0.\n");
		return;
	}

	//Capacity check
	if (stream->capacity <= stream->cursor + size) {
		do
			stream->capacity *= 2;
		while (stream->capacity <= stream->cursor + size);

		stream->buf = realloc(stream->buf, stream->capacity);
	}

	memcpy((unsigned char*)stream->buf + stream->cursor, data, size);
	stream->cursor += size;
}

void GEngineStreamBufferRead(GEngineStreamBuffer* stream, void* dest, size_t size)
{
	if (!stream) {
		printf("GEngineStreamBufferRead ERROR: stream is NULL.\n");
		return;
	}

	if (!stream->buf) {
		printf("GEngineStreamBufferRead ERROR: stream->buf is NULL.\n");
		return;
	}

	if (!dest) {
		printf("GEngineStreamBufferRead ERROR: dest is NULL.\n");
		return;
	}

	if (size == 0) {
		printf("GEngineStreamBufferRead ERROR: size is 0.\n");
		return;
	}

	//Capacity check
	if (stream->capacity < stream->cursor + size) {
		printf("GEngineStreamBufferRead ERROR: read overflows.\n");
		return;
	}

	memcpy(dest, (unsigned char*)stream->buf + stream->cursor, size);
	stream->cursor += size;
}
