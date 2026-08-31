#include "heap_plugin.h"
#include <stdlib.h>

static int32_t *heap_blocks[256] = {0};
static size_t heap_sizes[256] = {0};

static void ffi_heap_alloc(lvl_vm_t *vm) {
    int32_t size;
    if (lvl_pop(vm, &size)) {
        if (size <= 0) {
            lvl_push(vm, 0);
            return;
        }
        int id = -1;
        for (int i = 1; i < 256; i++) {
            if (heap_blocks[i] == NULL) {
                id = i;
                break;
            }
        }
        if (id == -1) {
            lvl_push(vm, 0);
            return;
        }
        heap_blocks[id] = (int32_t*)malloc(size * sizeof(int32_t));
        if (heap_blocks[id]) {
            heap_sizes[id] = size;
            lvl_push(vm, id);
        } else {
            lvl_push(vm, 0);
        }
    }
}

static void ffi_heap_free(lvl_vm_t *vm) {
    int32_t ptr;
    if (lvl_pop(vm, &ptr)) {
        if (ptr > 0 && ptr < 256 && heap_blocks[ptr]) {
            free(heap_blocks[ptr]);
            heap_blocks[ptr] = NULL;
            heap_sizes[ptr] = 0;
        }
    }
}

static void ffi_heap_read(lvl_vm_t *vm) {
    int32_t idx, ptr;
    if (lvl_pop(vm, &idx) && lvl_pop(vm, &ptr)) {
        if (ptr > 0 && ptr < 256 && heap_blocks[ptr] && idx >= 0 && (size_t)idx < heap_sizes[ptr]) {
            lvl_push(vm, heap_blocks[ptr][idx]);
        } else {
            lvl_push(vm, 0);
        }
    }
}

static void ffi_heap_write(lvl_vm_t *vm) {
    int32_t idx, ptr, val;
    if (lvl_pop(vm, &idx) && lvl_pop(vm, &ptr) && lvl_pop(vm, &val)) {
        if (ptr > 0 && ptr < 256 && heap_blocks[ptr] && idx >= 0 && (size_t)idx < heap_sizes[ptr]) {
            heap_blocks[ptr][idx] = val;
        }
    }
}

static void ffi_heap_size(lvl_vm_t *vm) {
    int32_t ptr;
    if (lvl_pop(vm, &ptr)) {
        if (ptr > 0 && ptr < 256 && heap_blocks[ptr]) {
            lvl_push(vm, (int32_t)heap_sizes[ptr]);
        } else {
            lvl_push(vm, 0);
        }
    }
}

static void ffi_heap_realloc(lvl_vm_t *vm) {
    int32_t ptr, new_size;
    if (lvl_pop(vm, &ptr) && lvl_pop(vm, &new_size)) {
        if (ptr > 0 && ptr < 256 && heap_blocks[ptr] && new_size > 0) {
            int32_t *new_block = (int32_t*)realloc(heap_blocks[ptr], new_size * sizeof(int32_t));
            if (new_block) {
                heap_blocks[ptr] = new_block;
                heap_sizes[ptr] = new_size;
                lvl_push(vm, ptr);
            } else {
                lvl_push(vm, 0);
            }
        } else {
            lvl_push(vm, 0);
        }
    }
}

void lvl_plugin_heap_init(lvl_vm_t *vm) {
    lvl_register_ffi(vm, 0x09, 0x01, ffi_heap_alloc);
    lvl_register_ffi(vm, 0x09, 0x02, ffi_heap_free);
    lvl_register_ffi(vm, 0x09, 0x03, ffi_heap_read);
    lvl_register_ffi(vm, 0x09, 0x04, ffi_heap_write);
    lvl_register_ffi(vm, 0x09, 0x05, ffi_heap_size);
    lvl_register_ffi(vm, 0x09, 0x06, ffi_heap_realloc);
}
