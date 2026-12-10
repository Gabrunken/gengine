#ifndef GENGINE_BINARY_ADAPTER_H_
#define GENGINE_BINARY_ADAPTER_H_

void FileWriteAdapter(void* ctx, void* data, size_t size);
void FileReadAdapter(void* ctx, void* data, size_t size);
void FileSeekAdapter(void* ctx, size_t pos);
size_t FileTellAdapter(void* ctx);

void StreamBufferWriteAdapter(void* ctx, void* data, size_t size);
void StreamBufferReadAdapter(void* ctx, void* dest, size_t size);
void StreamBufferSeekAdapter(void* ctx, size_t pos);
size_t StreamBufferTellAdapter(void* ctx);

#endif
