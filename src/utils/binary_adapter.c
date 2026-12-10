#include <gengine_types.h>
#include <stdio.h>
#include <utils/streambuffer.h>

void FileWriteAdapter(void* ctx, void* data, size_t size)
{
	fwrite(data, 1, size, (FILE*)ctx);
}

void FileReadAdapter(void* ctx, void* data, size_t size)
{
	fread(data, 1, size, (FILE*)ctx);
}

void FileSeekAdapter(void* ctx, size_t pos)
{
	fseek((FILE*)ctx, (long)pos, SEEK_SET);
}

size_t FileTellAdapter(void* ctx)
{
	return ftell((FILE*)ctx);
}

void StreamBufferWriteAdapter(void* ctx, void* data, size_t size)
{
	GEngineStreamBufferWrite((GEngineStreamBuffer*)ctx, data, size);
}

void StreamBufferReadAdapter(void* ctx, void* dest, size_t size)
{
	GEngineStreamBufferRead((GEngineStreamBuffer*)ctx, dest, size);
}

void StreamBufferSeekAdapter(void* ctx, size_t pos)
{
	((GEngineStreamBuffer*)ctx)->cursor = pos;
}

size_t StreamBufferTellAdapter(void* ctx)
{
	return ((GEngineStreamBuffer*)ctx)->cursor;
}
