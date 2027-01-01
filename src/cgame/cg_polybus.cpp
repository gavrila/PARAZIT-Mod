#include <bgame/impl.h>
#include <new>

#define MAX_PB_BUFFERS	128

static polyBuffer_t* cg_polyBuffers[MAX_PB_BUFFERS];
qboolean		cg_polyBuffersInuse[MAX_PB_BUFFERS];

polyBuffer_t* CG_PB_FindFreePolyBuffer(qhandle_t shader, int numVerts, int numIndicies) {
    if (numVerts <= 0 || numIndicies <= 0 ||
        numVerts >= MAX_PB_VERTS || numIndicies >= MAX_PB_INDICIES) return nullptr;

    for (int i = 0; i < MAX_PB_BUFFERS; ++i) {
        auto* buffer = cg_polyBuffers[i];
        if (!cg_polyBuffersInuse[i] || !buffer || buffer->shader != shader) continue;
        if (buffer->numIndicies >= MAX_PB_INDICIES - numIndicies ||
            buffer->numVerts >= MAX_PB_VERTS - numVerts) continue;
        return buffer;
    }
    for (int i = 0; i < MAX_PB_BUFFERS; ++i) {
        if (cg_polyBuffersInuse[i]) continue;
        auto*& buffer = cg_polyBuffers[i];
        if (!buffer) buffer = new (std::nothrow) polyBuffer_t{};
        if (!buffer) return nullptr;
        cg_polyBuffersInuse[i] = qtrue;
        buffer->shader = shader;
        buffer->numIndicies = buffer->numVerts = 0;
        return buffer;
    }
    return nullptr;
}

void CG_FreeParazitPolyBuffers() {
    for (auto*& buffer : cg_polyBuffers) {
        delete buffer;
        buffer = nullptr;
    }
    memset(cg_polyBuffersInuse, 0, sizeof(cg_polyBuffersInuse));
}

void CG_PB_ClearPolyBuffers( void ) {
	// Gordon: changed numIndicies and numVerts to be reset in CG_PB_FindFreePolyBuffer, not here (should save the cache misses we were prolly getting)
	memset( cg_polyBuffersInuse, 0, sizeof(cg_polyBuffersInuse) );
}

void CG_PB_RenderPolyBuffers( void ) {
	int i;

	for( i = 0; i < MAX_PB_BUFFERS; i++ ) {
		if(cg_polyBuffersInuse[i]) {
			trap_R_AddPolyBufferToScene(cg_polyBuffers[i]);
		}
	}
}
