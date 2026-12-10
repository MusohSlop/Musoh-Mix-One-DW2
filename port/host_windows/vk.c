/* port/host_windows/vk.c: Vulkan (the Windows program, and the Linux one): the pictures and the drawing.

   Two users:
   * the movie player hands over finished RGB pictures (vk_present_rgb), which are scaled into the window;
   * the port's renderer (port/src/render_gpu.c) draws through dw2_gpu_api: render targets that stand for the
     game's frame and depth buffers at a whole multiple of their size (the internal resolution), textures, batches
     of triangles with a material by name (dw2_gpu_draw), reads and writes of a target's pixels at the game's own
     resolution, and showing a target's rectangle in the window.

   Everything is recorded into one command stream in call order, so a copy into a texture between two draws
   happens between them. Calls come from the renderer's drawing thread and, for movies, the game
   thread; one lock serialises them. Vulkan 1.3 (dynamic rendering, dynamic depth state) with dual-source blending;
   vulkan-1.dll is loaded at run time, and the game needs it: there is no other renderer (video.c). */
#ifdef DW2_HOST_LINUX
/* the Linux host builds this same file: what it takes from Windows is given by port/host_linux/linux_shim.h */
#include "linux_shim.h"
#include <xmmintrin.h>
#define VKFN_SURFACE(X)
#define SHOT_SEP "/"
#else
#include "host.h"
#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>
#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#define VKFN_SURFACE(X) X(vkCreateWin32SurfaceKHR)
#define SHOT_SEP "\\"
#endif
#include "render_vert.h"
#include "render_frag.h"
#include "skin_vert.h"
#include "dw2_render.h"                /* (the tests' names, r_test) */

extern volatile LONG video_frames;   /* pictures shown (video.c; the status line) */

#define VKFN(X) \
    X(vkCreateInstance) X(vkEnumeratePhysicalDevices) X(vkGetPhysicalDeviceProperties) \
    X(vkGetPhysicalDeviceQueueFamilyProperties) X(vkGetPhysicalDeviceSurfaceSupportKHR) VKFN_SURFACE(X) \
    X(vkCreateDevice) X(vkGetDeviceQueue) X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR) \
    X(vkGetPhysicalDeviceSurfaceFormatsKHR) X(vkGetPhysicalDeviceSurfacePresentModesKHR) X(vkCreateSwapchainKHR) \
    X(vkDestroySwapchainKHR) X(vkGetSwapchainImagesKHR) X(vkAcquireNextImageKHR) X(vkQueuePresentKHR) \
    X(vkCreateCommandPool) X(vkAllocateCommandBuffers) X(vkBeginCommandBuffer) X(vkEndCommandBuffer) \
    X(vkQueueSubmit) X(vkCreateFence) X(vkWaitForFences) X(vkResetFences) X(vkCreateSemaphore) X(vkCreateImage) \
    X(vkDestroyImage) X(vkGetImageMemoryRequirements) X(vkAllocateMemory) X(vkFreeMemory) X(vkBindImageMemory) \
    X(vkCreateImageView) X(vkDestroyImageView) X(vkCreateBuffer) X(vkDestroyBuffer) X(vkGetBufferMemoryRequirements) \
    X(vkBindBufferMemory) X(vkMapMemory) X(vkGetPhysicalDeviceMemoryProperties) X(vkCreateShaderModule) \
    X(vkCreatePipelineLayout) X(vkCreateGraphicsPipelines) X(vkCreateDescriptorSetLayout) X(vkCreateDescriptorPool) \
    X(vkAllocateDescriptorSets) X(vkUpdateDescriptorSets) X(vkCreateSampler) X(vkCmdPipelineBarrier) \
    X(vkCmdBeginRendering) X(vkCmdEndRendering) X(vkCmdBindPipeline) X(vkCmdBindVertexBuffers) \
    X(vkCmdBindDescriptorSets) X(vkCmdPushConstants) X(vkCmdSetViewport) X(vkCmdSetScissor) \
    X(vkCmdSetDepthTestEnable) X(vkCmdSetDepthWriteEnable) X(vkCmdSetDepthCompareOp) X(vkCmdSetBlendConstants) \
    X(vkCmdDraw) X(vkCmdBlitImage) X(vkCmdCopyBuffer) X(vkCmdCopyBufferToImage) X(vkCmdCopyImageToBuffer) X(vkCmdClearColorImage) \
    X(vkCmdClearDepthStencilImage) X(vkDeviceWaitIdle) X(vkResetCommandBuffer) X(vkGetPhysicalDeviceFeatures2) \
    X(vkEnumerateInstanceExtensionProperties) X(vkEnumerateDeviceExtensionProperties) X(vkGetDeviceProcAddr)
#define X(n) static PFN_##n n;
VKFN(X)
#undef X
/* VK_EXT_full_screen_exclusive, when the device has it (the "full screen" window mode) */
static PFN_vkAcquireFullScreenExclusiveModeEXT vkAcquireFullScreenExclusiveModeEXT;
static PFN_vkReleaseFullScreenExclusiveModeEXT vkReleaseFullScreenExclusiveModeEXT;
static PFN_vkGetPhysicalDeviceSurfaceCapabilities2KHR vkGetPhysicalDeviceSurfaceCapabilities2KHR;
/* VK_KHR_present_id and VK_KHR_present_wait, when the device has them (show: at most one picture waits to be shown) */
static PFN_vkWaitForPresentKHR vkWaitForPresentKHR;

typedef struct img {
    VkImage im;
    VkDeviceMemory mem;
    VkImageView view;
    VkImageLayout lay;
    VkFormat fmt;
    int w, h, depth;
} img;

#define CBN 16
#define RING_BYTES (96u << 20)
#define NTGT 32
#define NTEX 16384                         /* (textures: their images share large memory blocks, img_create_tex) */
#define NPIPE 256
#define COLOR_FMT VK_FORMAT_R8G8B8A8_UNORM
#define PIPE_SKIN 0x4000u                  /* a pipeline's key: skin.vert's (gpu_skin_draw) */
#define MESH_BYTES (128u << 20)            /* the skinned batches' meshes (within every device's storage range) */
#define MESH_N 65536                       /* ... their table */
#define DEPTH_FMT VK_FORMAT_D32_SFLOAT

static struct {
    int ok;
    HWND wnd;
    CRITICAL_SECTION lock;
    VkInstance inst;
    VkPhysicalDevice pd;
    VkDevice dev;
    VkQueue q;
    uint32_t qf;
    VkPhysicalDeviceMemoryProperties memp;
    VkSurfaceKHR surf;
    VkSwapchainKHR sc;
    VkImage sc_img[16];
    uint32_t sc_n;
    VkExtent2D sc_ext;
    int sc_stale, vsync;
    int fse, want_excl, excl, no_excl;       /* exclusive full screen: the device can, asked for, held, refused */
    int win_mode;                            /* video.c's window: 0 a window, 1 full screen, 2 borderless */
    int excl_fails;                          /* refusals in a row (it is asked again a few times: the window may */
    long long excl_again;                    /* still be on its way to the front), and when to ask next */
    VkCommandPool pool;
    VkCommandBuffer cb[CBN], cur;
    VkFence fence[CBN];
    int cb_i, cb_busy[CBN], cb_bound;       /* cb_bound: the vertex buffer is bound in the open buffer */
    int cb_sset;                             /* the skinned batches' storage set (set 1) is bound in it */
    VkSemaphore sem_acq[8], sem_done[8];
    int sem_i;
    VkBuffer ring, rbuf;
    VkDeviceMemory ring_mem, rbuf_mem;
    u8 *ring_map, *rbuf_map;
    uint32_t ring_pos, rbuf_size;
    VkDescriptorSetLayout dsl;
    VkDescriptorPool dpool;
    VkSampler sampler;
    VkPipelineLayout playout;
    VkShaderModule vs, fs, svs;              /* svs: skin.vert, the skinned batches' (gpu_skin_draw) */
    VkDescriptorSetLayout ssl;               /* set 1: the meshes and the ring as storage buffers */
    VkDescriptorPool spool;
    VkDescriptorSet sset;
    VkBuffer mbuf;                           /* the skinned batches' meshes, in the GPU's own memory */
    VkDeviceMemory mmem;
    struct { uint32_t key; VkPipeline p; } pipe[NPIPE];
    int npipe;
    img soft, rb, up;                        /* software pictures; read and write staging at the game's size */
    int scale, want_scale;                   /* the internal resolution: targets are this many times the GS's */
    int pad, want_pad;                       /* wide pictures: columns of the GS's pixels added on each side */
    int shot;                                /* a screenshot of the next picture shown was asked for */
    int sharp;
    /* the open render scope and the state set in it */
    int r_on, r_t, r_z;
    VkPipeline r_pipe;
    VkDescriptorSet r_set;
    unsigned int shows;
    /* With vsync (FIFO) the swapchain queues the pictures it has not shown yet, up to all its images but one, and
       the game's thread runs on ahead of the screen by as many: a press is seen that much later. Where the device
       can say when a picture is on the screen, each picture waits until the one before it is (show). */
    int pwait;                               /* the device has present_id and present_wait */
    int sc_fifo;                             /* the swapchain waits for the refresh */
    int pwait_skip;                          /* pictures not to wait for after a wait timed out (a hidden window) */
    uint64_t present_id, sc_first_id;        /* the last picture's id; the first id of the swapchain */
} V;

/* pad: columns of the GS's pixels the image has on each side of the target's own w (wide pictures) */
static struct tgt { int used, w, h, ymul, pad; img i; VkDescriptorSet set; } T[NTGT];
static img black;
/* hi: the texture at the internal resolution, while hires (a piece of the screen was copied into it) */
static struct tex { int used, w, h, hires; img i, hi; VkDescriptorSet set, hset; } *TX;
static VkDescriptorSet set_alloc(void);
static void set_point(VkDescriptorSet s, VkImageView view);
static int ntx;
static VkDescriptorSet white_set;
static img white;

/* the callers' threads run with the EE's floating-point modes; the driver gets the default ones */
typedef struct fpst { unsigned int mx; unsigned short cw; } fpst;
static void fp_enter(fpst *s)
{
    unsigned short d = 0x27f;
    s->mx = _mm_getcsr();
    __asm__ volatile("fnstcw %0" : "=m"(s->cw));
    _mm_setcsr(0x1f80);
    __asm__ volatile("fldcw %0" : : "m"(d));
}
static void fp_leave(const fpst *s)
{
    _mm_setcsr(s->mx);
    __asm__ volatile("fldcw %0" : : "m"(s->cw));
}
#define ENTER fpst fp_; EnterCriticalSection(&V.lock); fp_enter(&fp_)
#define LEAVE fp_leave(&fp_); LeaveCriticalSection(&V.lock)

#define CHECK(call) do { VkResult r_ = (call); if (r_ < 0) host_fatal("vulkan: %s failed (%d)", #call, (int)r_); } while (0)

/* ---------------------------------------------------------------- memory, images */

static uint32_t mem_type(uint32_t bits, VkMemoryPropertyFlags want)
{
    uint32_t i;
    for (i = 0; i < V.memp.memoryTypeCount; i++)
        if ((bits & (1u << i)) && (V.memp.memoryTypes[i].propertyFlags & want) == want)
            return i;
    host_fatal("vulkan: no memory type for %x", (unsigned)want);
}

static void img_create(img *i, int w, int h, VkFormat fmt, VkImageUsageFlags usage)
{
    VkImageCreateInfo ci = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    VkImageViewCreateInfo vi = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
    VkMemoryRequirements mr;
    VkMemoryAllocateInfo ai = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    memset(i, 0, sizeof *i);
    ci.imageType = VK_IMAGE_TYPE_2D;
    ci.format = fmt;
    ci.extent.width = (uint32_t)w; ci.extent.height = (uint32_t)h; ci.extent.depth = 1;
    ci.mipLevels = 1; ci.arrayLayers = 1;
    ci.samples = VK_SAMPLE_COUNT_1_BIT;
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = usage;
    ci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    CHECK(vkCreateImage(V.dev, &ci, 0, &i->im));
    vkGetImageMemoryRequirements(V.dev, i->im, &mr);
    ai.allocationSize = mr.size;
    ai.memoryTypeIndex = mem_type(mr.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    CHECK(vkAllocateMemory(V.dev, &ai, 0, &i->mem));
    CHECK(vkBindImageMemory(V.dev, i->im, i->mem, 0));
    i->depth = fmt == DEPTH_FMT;
    vi.image = i->im;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = fmt;
    vi.subresourceRange.aspectMask = i->depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    vi.subresourceRange.levelCount = 1; vi.subresourceRange.layerCount = 1;
    CHECK(vkCreateImageView(V.dev, &vi, 0, &i->view));
    i->lay = VK_IMAGE_LAYOUT_UNDEFINED;
    i->fmt = fmt; i->w = w; i->h = h;
}

static void img_destroy(img *i)
{
    if (!i->im)
        return;
    vkDestroyImageView(V.dev, i->view, 0);
    vkDestroyImage(V.dev, i->im, 0);
    if (i->mem)
        vkFreeMemory(V.dev, i->mem, 0);
    memset(i, 0, sizeof *i);
}

/* A texture's image in memory taken from large blocks. Drivers allow a few thousand allocations in all (4096 is
   common on Windows), and the game can need more textures than that at once: the Japanese release draws its text a
   letter at a time, each loaded where the last one was, and the letters of one tick are each a texture of their own
   until the tick's pictures are done (more than 4096 on the stage select, 2026-12-01). Textures are never
   destroyed (a free one is used again for the next of its size), so the blocks are only ever filled. */
#define TEX_BLOCK (64u << 20)
static struct { VkDeviceMemory mem; VkDeviceSize used; uint32_t type; } tex_blocks[64];
static int ntex_blocks;
static void img_create_tex(img *i, int w, int h, VkFormat fmt, VkImageUsageFlags usage)
{
    VkImageCreateInfo ci = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    VkImageViewCreateInfo vi = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
    VkMemoryRequirements mr;
    uint32_t type;
    int b;
    memset(i, 0, sizeof *i);
    ci.imageType = VK_IMAGE_TYPE_2D;
    ci.format = fmt;
    ci.extent.width = (uint32_t)w; ci.extent.height = (uint32_t)h; ci.extent.depth = 1;
    ci.mipLevels = 1; ci.arrayLayers = 1;
    ci.samples = VK_SAMPLE_COUNT_1_BIT;
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = usage;
    ci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    CHECK(vkCreateImage(V.dev, &ci, 0, &i->im));
    vkGetImageMemoryRequirements(V.dev, i->im, &mr);
    type = mem_type(mr.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (mr.size > TEX_BLOCK / 4) {                  /* a large one: memory of its own */
        vkDestroyImage(V.dev, i->im, 0);
        img_create(i, w, h, fmt, usage);
        return;
    }
    for (b = 0; b < ntex_blocks; b++) {
        VkDeviceSize at = (tex_blocks[b].used + mr.alignment - 1) / mr.alignment * mr.alignment;
        if (tex_blocks[b].type == type && at + mr.size <= TEX_BLOCK)
            break;
    }
    if (b == ntex_blocks) {
        VkMemoryAllocateInfo ai = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
        if (ntex_blocks == (int)(sizeof tex_blocks / sizeof tex_blocks[0]))
            host_fatal("vulkan: texture memory used up (%d blocks of %u MB)", ntex_blocks, TEX_BLOCK >> 20);
        ai.allocationSize = TEX_BLOCK;
        ai.memoryTypeIndex = type;
        CHECK(vkAllocateMemory(V.dev, &ai, 0, &tex_blocks[b].mem));
        tex_blocks[b].used = 0;
        tex_blocks[b].type = type;
        ntex_blocks++;
    }
    {
        VkDeviceSize at = (tex_blocks[b].used + mr.alignment - 1) / mr.alignment * mr.alignment;
        CHECK(vkBindImageMemory(V.dev, i->im, tex_blocks[b].mem, at));
        tex_blocks[b].used = at + mr.size;
    }
    i->mem = VK_NULL_HANDLE;                        /* (the block's, not freed with the image) */
    i->depth = 0;
    vi.image = i->im;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = fmt;
    vi.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    vi.subresourceRange.levelCount = 1; vi.subresourceRange.layerCount = 1;
    CHECK(vkCreateImageView(V.dev, &vi, 0, &i->view));
    i->lay = VK_IMAGE_LAYOUT_UNDEFINED;
    i->fmt = fmt; i->w = w; i->h = h;
}

static void buf_create(VkBuffer *b, VkDeviceMemory *m, u8 **map, uint32_t size, VkBufferUsageFlags usage)
{
    VkBufferCreateInfo ci = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
    VkMemoryRequirements mr;
    VkMemoryAllocateInfo ai = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    void *p;
    ci.size = size;
    ci.usage = usage;
    CHECK(vkCreateBuffer(V.dev, &ci, 0, b));
    vkGetBufferMemoryRequirements(V.dev, *b, &mr);
    ai.allocationSize = mr.size;
    ai.memoryTypeIndex = mem_type(mr.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (usage == VK_BUFFER_USAGE_TRANSFER_DST_BIT) {    /* read here: cached memory (write-combined memory reads at a crawl) */
        uint32_t i;
        for (i = 0; i < V.memp.memoryTypeCount; i++)
            if ((mr.memoryTypeBits & (1u << i)) &&
                (V.memp.memoryTypes[i].propertyFlags & (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT)) ==
                    (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT)) {
                ai.memoryTypeIndex = i;
                break;
            }
    }
    CHECK(vkAllocateMemory(V.dev, &ai, 0, m));
    CHECK(vkBindBufferMemory(V.dev, *b, *m, 0));
    CHECK(vkMapMemory(V.dev, *m, 0, VK_WHOLE_SIZE, 0, &p));
    *map = p;
}

/* ---------------------------------------------------------------- the command stream */

static void render_end(void)
{
    if (V.r_on) {
        vkCmdEndRendering(V.cur);
        V.r_on = 0;
    }
}

static VkCommandBuffer cmd(void)
{
    if (!V.cur) {
        VkCommandBufferBeginInfo bi = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
        int k = V.cb_i = (V.cb_i + 1) % CBN;
        if (V.cb_busy[k]) {
            CHECK(vkWaitForFences(V.dev, 1, &V.fence[k], VK_TRUE, UINT64_MAX));
            V.cb_busy[k] = 0;
        }
        CHECK(vkResetFences(V.dev, 1, &V.fence[k]));
        CHECK(vkResetCommandBuffer(V.cb[k], 0));
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        CHECK(vkBeginCommandBuffer(V.cb[k], &bi));
        V.cur = V.cb[k];
        V.cb_bound = 0;
        V.cb_sset = 0;
    }
    return V.cur;
}

/* send what is recorded; wait: until the GPU has done it */
static void submit(int wait, VkSemaphore after, VkSemaphore signal)
{
    VkSubmitInfo si = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    VkPipelineStageFlags stage = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
    int k = V.cb_i;
    if (!V.cur) {
        if (wait) {
            int j;
            for (j = 0; j < CBN; j++)
                if (V.cb_busy[j]) {
                    CHECK(vkWaitForFences(V.dev, 1, &V.fence[j], VK_TRUE, UINT64_MAX));
                    V.cb_busy[j] = 0;
                }
        }
        if (!after && !signal)
            return;
        cmd();
        k = V.cb_i;
    }
    render_end();
    CHECK(vkEndCommandBuffer(V.cur));
    si.commandBufferCount = 1;
    si.pCommandBuffers = &V.cur;
    if (after) {
        si.waitSemaphoreCount = 1;
        si.pWaitSemaphores = &after;
        si.pWaitDstStageMask = &stage;
    }
    if (signal) {
        si.signalSemaphoreCount = 1;
        si.pSignalSemaphores = &signal;
    }
    CHECK(vkQueueSubmit(V.q, 1, &si, V.fence[k]));
    V.cb_busy[k] = 1;
    V.cur = 0;
    if (wait) {
        int j;
        for (j = 0; j < CBN; j++)
            if (V.cb_busy[j]) {
                CHECK(vkWaitForFences(V.dev, 1, &V.fence[j], VK_TRUE, UINT64_MAX));
                V.cb_busy[j] = 0;
            }
    }
}

/* room in the ring for vertices and for data on its way into images; it wraps when the GPU has caught up */
static uint32_t ring_alloc(uint32_t size, uint32_t align)
{
    uint32_t at = (V.ring_pos + align - 1) / align * align;
    if (size > RING_BYTES)
        host_fatal("vulkan: %u bytes do not fit the transfer ring", size);
    if (at + size > RING_BYTES) {
        submit(1, 0, 0);
        at = 0;
    }
    V.ring_pos = at + size;
    return at;
}

static void img_layout(img *i, VkImageLayout to)
{
    VkImageMemoryBarrier b = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER };
    if (i->lay == to)
        return;
    render_end();
    b.srcAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    b.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    b.oldLayout = i->lay;
    b.newLayout = to;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = i->im;
    b.subresourceRange.aspectMask = i->depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    b.subresourceRange.levelCount = 1; b.subresourceRange.layerCount = 1;
    vkCmdPipelineBarrier(cmd(), VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, 0, 0, 0, 1, &b);
    i->lay = to;
}

static void blit(img *src, int sx0, int sy0, int sx1, int sy1, VkImage dst, VkImageLayout dlay, int dx0, int dy0,
                 int dx1, int dy1, VkFilter f)
{
    VkImageBlit r;
    memset(&r, 0, sizeof r);
    r.srcSubresource.aspectMask = r.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    r.srcSubresource.layerCount = r.dstSubresource.layerCount = 1;
    r.srcOffsets[0].x = sx0; r.srcOffsets[0].y = sy0; r.srcOffsets[1].x = sx1; r.srcOffsets[1].y = sy1; r.srcOffsets[1].z = 1;
    r.dstOffsets[0].x = dx0; r.dstOffsets[0].y = dy0; r.dstOffsets[1].x = dx1; r.dstOffsets[1].y = dy1; r.dstOffsets[1].z = 1;
    img_layout(src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    vkCmdBlitImage(cmd(), src->im, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst, dlay, 1, &r, f);
}

/* pixels (RGBA bytes) into an image's rectangle */
static void img_put(img *i, int x, int y, int w, int h, const void *rgba)
{
    VkBufferImageCopy r;
    uint32_t at = ring_alloc((uint32_t)(w * h * 4), 16);
    memcpy(V.ring_map + at, rgba, (size_t)(w * h * 4));
    memset(&r, 0, sizeof r);
    r.bufferOffset = at;
    r.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    r.imageSubresource.layerCount = 1;
    r.imageOffset.x = x; r.imageOffset.y = y;
    r.imageExtent.width = (uint32_t)w; r.imageExtent.height = (uint32_t)h; r.imageExtent.depth = 1;
    img_layout(i, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    vkCmdCopyBufferToImage(cmd(), V.ring, i->im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
}

/* an image's rectangle into the read buffer; the caller submits and waits */
static void img_get(img *i, int x, int y, int w, int h)
{
    VkBufferImageCopy r;
    if ((uint32_t)(w * h * 4) > V.rbuf_size) {
        submit(1, 0, 0);
        vkDestroyBuffer(V.dev, V.rbuf, 0);
        vkFreeMemory(V.dev, V.rbuf_mem, 0);
        V.rbuf_size = (uint32_t)(w * h * 4);
        buf_create(&V.rbuf, &V.rbuf_mem, &V.rbuf_map, V.rbuf_size, VK_BUFFER_USAGE_TRANSFER_DST_BIT);
    }
    memset(&r, 0, sizeof r);
    r.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    r.imageSubresource.layerCount = 1;
    r.imageOffset.x = x; r.imageOffset.y = y;
    r.imageExtent.width = (uint32_t)w; r.imageExtent.height = (uint32_t)h; r.imageExtent.depth = 1;
    img_layout(i, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    vkCmdCopyImageToBuffer(cmd(), i->im, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, V.rbuf, 1, &r);
}

/* ---------------------------------------------------------------- swapchain and showing a picture */

static void swapchain_make(void)
{
    VkSurfaceCapabilitiesKHR caps;
    VkSwapchainCreateInfoKHR ci = { VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR };
    VkPresentModeKHR modes[16], mode = VK_PRESENT_MODE_FIFO_KHR, quick = VK_PRESENT_MODE_FIFO_KHR;
    VkSurfaceFormatKHR fmts[64];
    uint32_t n = 16, nf = 64, i;
    VkSwapchainKHR old = V.sc;
    int step;
    VkSurfaceFullScreenExclusiveInfoEXT fsi = { VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_INFO_EXT };
    VkSurfaceFullScreenExclusiveWin32InfoEXT fsw = { VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_WIN32_INFO_EXT };
    int excl = V.fse && V.want_excl && !V.no_excl && GetForegroundWindow() == V.wnd;
    RECT rc;
    submit(1, 0, 0);
    vkDeviceWaitIdle(V.dev);
    if (V.excl && old) {
        vkReleaseFullScreenExclusiveModeEXT(V.dev, old);
        V.excl = 0;
    }
    CHECK(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(V.pd, V.surf, &caps));
    vkGetPhysicalDeviceSurfacePresentModesKHR(V.pd, V.surf, &n, modes);
    vkGetPhysicalDeviceSurfaceFormatsKHR(V.pd, V.surf, &nf, fmts);
    /* without vsync: the newest picture at each refresh, no waiting and no tearing; else whatever does not wait */
    for (i = 0; i < n; i++)
        if (modes[i] == VK_PRESENT_MODE_IMMEDIATE_KHR) quick = modes[i];
    for (i = 0; i < n; i++)
        if (modes[i] == VK_PRESENT_MODE_MAILBOX_KHR) quick = modes[i];
    if (!V.vsync)
        mode = quick;
    /* A swapchain that waits for the refresh is never the first on the window. Seen with the NVIDIA driver
       (32-bit program, Windows 11): when the window's first swapchain is such a one, every swapchain asked for
       after it is refused (VK_ERROR_OUT_OF_DEVICE_MEMORY, whatever its size or mode, with or without the old one,
       even on a new surface), so the window could never be resized or maximised with vsync on. Made in place of
       one that does not wait, it is accepted, and so is every one after it. So with nothing to take over from,
       a swapchain that does not wait is made first and this one in its place at the next picture. */
    step = mode == VK_PRESENT_MODE_FIFO_KHR && quick != VK_PRESENT_MODE_FIFO_KHR && !old;
    GetClientRect(V.wnd, &rc);
    ci.surface = V.surf;
    ci.minImageCount = caps.minImageCount + 1 < 3 ? 3 : caps.minImageCount + 1;
    if (caps.maxImageCount && ci.minImageCount > caps.maxImageCount) ci.minImageCount = caps.maxImageCount;
    ci.imageFormat = VK_FORMAT_B8G8R8A8_UNORM;
    ci.imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
    for (i = 0; i < nf; i++)
        if (fmts[i].format == VK_FORMAT_B8G8R8A8_UNORM) ci.imageColorSpace = fmts[i].colorSpace;
    ci.imageExtent = caps.currentExtent;
    if (ci.imageExtent.width == 0xffffffffu) {
        ci.imageExtent.width = (uint32_t)(rc.right - rc.left);
        ci.imageExtent.height = (uint32_t)(rc.bottom - rc.top);
    }
    V.sc_ext = ci.imageExtent;
    V.sc_stale = 0;
    if (!ci.imageExtent.width || !ci.imageExtent.height) {       /* minimised: nothing to show on */
        if (old) vkDestroySwapchainKHR(V.dev, old, 0);
        V.sc = 0;
        return;
    }
    ci.imageArrayLayers = 1;
    ci.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    ci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ci.preTransform = caps.currentTransform;
    ci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    ci.presentMode = step ? quick : mode;
    V.sc_fifo = ci.presentMode == VK_PRESENT_MODE_FIFO_KHR;
    V.sc_first_id = V.present_id + 1;
    ci.clipped = VK_TRUE;
    ci.oldSwapchain = old;
    if (excl) {                              /* the window covers its monitor (video.c): take the screen for it */
        VkPhysicalDeviceSurfaceInfo2KHR si = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR };
        VkSurfaceCapabilities2KHR c2 = { VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR };
        VkSurfaceCapabilitiesFullScreenExclusiveEXT cf = { VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_FULL_SCREEN_EXCLUSIVE_EXT };
        fsi.fullScreenExclusive = VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT;
        fsi.pNext = &fsw;
        fsw.hmonitor = MonitorFromWindow(V.wnd, MONITOR_DEFAULTTONEAREST);
        si.surface = V.surf;
        si.pNext = &fsi;
        c2.pNext = &cf;
        if (vkGetPhysicalDeviceSurfaceCapabilities2KHR(V.pd, &si, &c2) < 0 || !cf.fullScreenExclusiveSupported) {
            host_log("vulkan: the driver gives no exclusive full screen here; it decides how the screen is shown");
            V.no_excl = 1;
            excl = 0;
        } else {
            ci.pNext = &fsi;
        }
    }
    if (!excl && V.fse && V.win_mode) {
        /* full screen without the screen to itself: the driver may still show it past the desktop's compositor;
           borderless: always through the compositor, like any window */
        fsi.fullScreenExclusive = V.win_mode == 1 ? VK_FULL_SCREEN_EXCLUSIVE_ALLOWED_EXT : VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT;
        fsi.pNext = 0;
        ci.pNext = &fsi;
    }
    {
        VkResult made = vkCreateSwapchainKHR(V.dev, &ci, 0, &V.sc);
        if (made < 0 && ci.pNext) {          /* not this way: as an ordinary window's, then */
            excl = 0;
            ci.pNext = 0;
            made = vkCreateSwapchainKHR(V.dev, &ci, 0, &V.sc);
        }
        if (made < 0) {
            /* Refused. The old swapchain is retired whether or not the new one was made: away with it, and once
               more for the surface as it is now (not waiting for the refresh at first: see above). */
            static int said;
            if (!said++)
                host_log("vulkan: swapchain %ux%u refused (%d); made again without the old one", ci.imageExtent.width,
                         ci.imageExtent.height, (int)made);
            if (old) {
                vkDestroySwapchainKHR(V.dev, old, 0);
                old = 0;
            }
            ci.oldSwapchain = 0;
            V.sc = 0;
            step = mode == VK_PRESENT_MODE_FIFO_KHR && quick != VK_PRESENT_MODE_FIFO_KHR;
            if (step)
                ci.presentMode = quick;
            V.sc_fifo = ci.presentMode == VK_PRESENT_MODE_FIFO_KHR;
            if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(V.pd, V.surf, &caps) >= 0 && caps.currentExtent.width != 0xffffffffu)
                ci.imageExtent = caps.currentExtent;
            V.sc_ext = ci.imageExtent;
            made = ci.imageExtent.width && ci.imageExtent.height ? vkCreateSwapchainKHR(V.dev, &ci, 0, &V.sc) : VK_NOT_READY;
        }
        if (made != VK_SUCCESS && made != VK_SUBOPTIMAL_KHR) {
            /* still none: nothing is shown for now, and the next picture tries again (as when minimised) */
            static int told;
            if (made < 0 && !told++)
                host_log("vulkan: no swapchain yet (%d); trying again at each picture", (int)made);
            V.sc = 0;
            V.sc_stale = 1;
            return;
        }
    }
    if (old) vkDestroySwapchainKHR(V.dev, old, 0);
    V.sc_n = 16;
    CHECK(vkGetSwapchainImagesKHR(V.dev, V.sc, &V.sc_n, V.sc_img));
    if (excl) {
        VkResult got = vkAcquireFullScreenExclusiveModeEXT(V.dev, V.sc);
        V.excl = got == VK_SUCCESS;
        if (!V.excl) {                       /* a swapchain made for it cannot show without it: make a plain one */
            if (++V.excl_fails == 4)
                host_log("vulkan: exclusive full screen refused (%d); the driver decides how the screen is shown", (int)got);
            V.excl_again = host_now_us() + 400000;
            V.no_excl = 1;
            V.sc_stale = 1;
        } else {
            V.excl_fails = 0;
        }
    }
    if (step)
        V.sc_stale = 1;                      /* the one that waits for the refresh takes over at the next picture */
    else if (!(excl && !V.excl))             /* (a refused one is made again at once) */
        host_log("vulkan: swapchain %ux%u, %u images, present mode %d%s", V.sc_ext.width, V.sc_ext.height, V.sc_n, (int)mode,
                 V.excl ? ", exclusive full screen" : V.win_mode == 1 ? ", full screen" : V.win_mode == 2 ? ", borderless" : "");
}

static void save_png(const char *path, const u8 *rgba, int w, int h);
static void shot_path(char *path, int size);
void video_post_shot(void *job);

/* the rectangle of an image into the window: the largest 4:3 shape that fits, black around it */
/* (aw : ah is the shape the rectangle has on the screen) */
static void show(img *src, int sx, int sy, int sw, int sh, int aw, int ah)
{
    VkImageSubresourceRange all = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
    VkImageMemoryBarrier b = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER };
    VkClearColorValue black = { { 0, 0, 0, 1 } };
    VkPresentInfoKHR pi = { VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
    VkPresentIdKHR pid = { VK_STRUCTURE_TYPE_PRESENT_ID_KHR };
    uint64_t id = 0;
    VkSemaphore acq, done;
    uint32_t idx = 0;
    int cw, ch, dw, dh, dx, dy, tries;
    VkResult r;
    if (V.shot > 0) {                        /* the picture as drawn, before the window's scaling */
        char path[MAX_PATH + 80];
        u8 *px;
        int i, n = sw * sh;
        V.shot--;
        img_get(src, sx, sy, sw, sh);
        submit(1, 0, 0);
        px = (u8 *)VirtualAlloc(0, (SIZE_T)n * 3 + 16, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        if (px) {
            int *dim = (int *)px;          /* the window thread writes the file: this one draws */
            dim[0] = sw; dim[1] = sh;
            for (i = 0; i < n; i++) {
                px[16 + i * 3] = V.rbuf_map[i * 4]; px[16 + i * 3 + 1] = V.rbuf_map[i * 4 + 1]; px[16 + i * 3 + 2] = V.rbuf_map[i * 4 + 2];
            }
            (void)path;
            video_post_shot(px);
        }
    }
    if (V.want_excl && V.no_excl && V.excl_fails && V.excl_fails < 4 && host_now_us() > V.excl_again) {
        V.no_excl = 0;
        V.sc_stale = 1;
    }
    for (tries = 0; tries < 3; tries++) {
        if (V.sc_stale || !V.sc)
            swapchain_make();
        if (!V.sc)
            return;
        acq = V.sem_acq[V.sem_i];
        r = vkAcquireNextImageKHR(V.dev, V.sc, UINT64_MAX, acq, 0, &idx);
        if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT ||
            r == VK_ERROR_SURFACE_LOST_KHR) {
            V.sc_stale = 1;                  /* resized, or another program took the screen: make it again */
            continue;
        }
        if (r < 0)
            host_fatal("vulkan: acquire failed (%d)", (int)r);
        if (r == VK_SUBOPTIMAL_KHR)
            V.sc_stale = 1;                  /* shown once more as it is, remade next time */
        break;
    }
    if (tries == 3)
        return;
    done = V.sem_done[V.sem_i];
    V.sem_i = (V.sem_i + 1) % 8;
    cw = (int)V.sc_ext.width; ch = (int)V.sc_ext.height;
    if (cw * ah > ch * aw) { dh = ch; dw = ch * aw / ah; }
    else { dw = cw; dh = cw * ah / aw; }
    dx = (cw - dw) / 2;
    dy = (ch - dh) / 2;
    render_end();
    b.srcAccessMask = 0;
    b.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    b.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    b.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = V.sc_img[idx];
    b.subresourceRange = all;
    vkCmdPipelineBarrier(cmd(), VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, 0, 0, 0, 1, &b);
    vkCmdClearColorImage(cmd(), V.sc_img[idx], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &black, 1, &all);
    blit(src, sx, sy, sx + sw, sy + sh, V.sc_img[idx], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, dx, dy, dx + dw, dy + dh,
         V.sharp ? VK_FILTER_NEAREST : VK_FILTER_LINEAR);
    b.srcAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
    b.dstAccessMask = 0;
    b.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    b.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
    vkCmdPipelineBarrier(cmd(), VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, 0, 0, 0, 1, &b);
    submit(0, acq, done);
    pi.waitSemaphoreCount = 1;
    pi.pWaitSemaphores = &done;
    pi.swapchainCount = 1;
    pi.pSwapchains = &V.sc;
    pi.pImageIndices = &idx;
    if (V.pwait) {
        id = ++V.present_id;
        pid.swapchainCount = 1;
        pid.pPresentIds = &id;
        pi.pNext = &pid;
    }
    r = vkQueuePresentKHR(V.q, &pi);
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR || r == VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT ||
        r == VK_ERROR_SURFACE_LOST_KHR)
        V.sc_stale = 1;
    else if (r < 0)
        host_fatal("vulkan: present failed (%d)", (int)r);
    if (V.pwait && V.sc_fifo && r == VK_SUCCESS && id > V.sc_first_id) {
        /* the picture before this one on the screen: then at most this one waits in the queue. Not longer than
           two fields: a window nobody sees may never show it, and then a second of pictures does not wait. */
        if (V.pwait_skip > 0)
            V.pwait_skip--;
        else {
            VkResult w = vkWaitForPresentKHR(V.dev, V.sc, id - 1, 34000000ull);
            if (w == VK_TIMEOUT)
                V.pwait_skip = 60;
            else if (w < 0 && w != VK_ERROR_OUT_OF_DATE_KHR && w != VK_ERROR_SURFACE_LOST_KHR &&
                     w != VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT) {
                host_log("vulkan: waiting for a picture to be shown failed (%d); pictures no longer wait", (int)w);
                V.pwait = 0;
            }
        }
    }
    V.shows++;
    InterlockedIncrement(&video_frames);
    {   /* DW2_SHOWLOG=1: every 300 pictures, the time between them (average, shortest, longest, in microseconds) */
        static int on = -1;
        static long long last, sum, lo, hi;
        static int count, late;
        long long now = host_now_us(), d = now - last;
        if (on < 0) on = GetEnvironmentVariableA("DW2_SHOWLOG", 0, 0) != 0;
        if (on) {
            if (last) {
                sum += d;
                if (!count || d < lo) lo = d;
                if (!count || d > hi) hi = d;
                if (count && d * count > sum * 3 / 2) late++;
                if (++count == 300) {
                    host_log("vulkan: 300 pictures, %lld us apart on average (%.1f a second), shortest %lld, longest %lld, %d late",
                             sum / count, 1e6 * count / (double)sum, lo, hi, late);
                    count = late = 0;
                    sum = 0;
                }
            }
            last = now;
        }
    }
}

/* a finished RGB picture (the software GS, a movie) */
void vk_present_rgb(const unsigned char *rgb, int w, int h)
{
    static u8 *rgba;
    static int cap;
    int i, n = w * h;
    ENTER;
    if (n > cap) {
        if (rgba) VirtualFree(rgba, 0, MEM_RELEASE);
        rgba = (u8 *)VirtualAlloc(0, (SIZE_T)n * 4, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        cap = rgba ? n : 0;
    }
    if (rgba) {
        for (i = 0; i < n; i++) {
            rgba[i * 4] = rgb[i * 3]; rgba[i * 4 + 1] = rgb[i * 3 + 1]; rgba[i * 4 + 2] = rgb[i * 3 + 2]; rgba[i * 4 + 3] = 255;
        }
        if (V.soft.w != w || V.soft.h != h) {
            submit(1, 0, 0);
            img_destroy(&V.soft);
            img_create(&V.soft, w, h, COLOR_FMT, VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT);
        }
        img_put(&V.soft, 0, 0, w, h, rgba);
        show(&V.soft, 0, 0, w, h, 4, 3);
    }
    LEAVE;
}

void vk_resized(void) { V.sc_stale = 1; }
/* the settings video.c changes while the game runs (any thread; the next picture shown takes them up) */
void vk_set_vsync(int on) { if (V.vsync != (on != 0)) { V.vsync = on != 0; V.sc_stale = 1; } }
void vk_set_window(int mode)
{
    if (V.win_mode != mode) {
        V.win_mode = mode;
        V.want_excl = mode == 1;
        V.no_excl = V.excl_fails = 0;
        V.sc_stale = 1;
    }
}
void vk_focus(void) { V.no_excl = V.excl_fails = 0; V.sc_stale = 1; }   /* the window came to the front or left it */
/* DW2_SHOTBURST=N: a screenshot is N pictures in a row (to look at the pictures between two ticks) */
void vk_screenshot(void)
{
    static int burst;
    if (!burst) {
        char v[16];
        burst = GetEnvironmentVariableA("DW2_SHOTBURST", v, sizeof v) ? atoi(v) : 1;
        if (burst < 1) burst = 1;
    }
    V.shot = burst;
}
int vk_scale(void) { return V.want_scale; }
void vk_set_pad(int p) { V.want_pad = p < 0 ? 0 : p > 640 ? 640 : p; }
int vk_pad(void) { return V.pad; }
void vk_set_scale(int s) { V.want_scale = s < 1 ? 1 : s > 12 ? 12 : s; }

/* ---------------------------------------------------------------- render targets */

static void target_make(struct tgt *t, int w, int h, int ymul, int depth, int scale, int pad)
{
    img old = t->i;
    int had = t->used;
    img_create(&t->i, (w + 2 * pad) * scale, h * ymul * scale, depth ? DEPTH_FMT : COLOR_FMT,
               depth ? VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT
                     : VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                       VK_IMAGE_USAGE_SAMPLED_BIT);
    if (depth) {
        VkClearDepthStencilValue zero = { 0.0f, 0 };
        VkImageSubresourceRange all = { VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1 };
        img_layout(&t->i, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        vkCmdClearDepthStencilImage(cmd(), t->i.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &zero, 1, &all);
    } else {
        VkClearColorValue black = { { 0, 0, 0, 0 } };
        VkImageSubresourceRange all = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
        img_layout(&t->i, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        vkCmdClearColorImage(cmd(), t->i.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &black, 1, &all);
        if (had && old.im) {             /* the picture so far, at the new size */
            int cw = t->w < w ? t->w : w, ch = t->h < h ? t->h : h, os = old.w / (t->w + 2 * t->pad);
            blit(&old, t->pad * os, 0, (t->pad + cw) * os, old.h * ch / t->h, t->i.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                 pad * scale, 0, (pad + cw) * scale, ch * ymul * scale, VK_FILTER_LINEAR);
        }
    }
    if (had && old.im) {
        submit(1, 0, 0);
        img_destroy(&old);
    }
    if (!depth) {                         /* a colour target can be drawn from (gpu_texture_copy) */
        if (!t->set) t->set = set_alloc();
        set_point(t->set, t->i.view);
    }
    t->used = 1 + depth;
    t->w = w; t->h = h; t->ymul = ymul; t->pad = pad;
}

static void gpu_target(int id, int w, int h, int ymul, int depth)
{
    struct tgt *t;
    ENTER;
    t = &T[id];
    if (!(t->used == 1 + depth && t->w == w && t->h == h && t->ymul == ymul)) {
        render_end();
        if (t->used && t->used != 1 + depth) {
            submit(1, 0, 0);
            img_destroy(&t->i);
            t->used = 0;
        }
        target_make(t, w, h, ymul, depth, V.scale, V.pad);
    }
    LEAVE;
}

static void rescale(void)
{
    int i;
    render_end();
    for (i = 0; i < NTGT; i++)
        if (T[i].used)
            target_make(&T[i], T[i].w, T[i].h, T[i].ymul, T[i].used == 2, V.want_scale, V.want_pad);
    V.scale = V.want_scale;
    V.pad = V.want_pad;
    host_log("vulkan: internal resolution x%d, %d columns wider on each side", V.scale, V.pad);
}

/* ---------------------------------------------------------------- textures */

static VkDescriptorSet set_alloc(void)
{
    VkDescriptorSetAllocateInfo ai = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
    VkDescriptorSet s;
    ai.descriptorPool = V.dpool;
    ai.descriptorSetCount = 1;
    ai.pSetLayouts = &V.dsl;
    CHECK(vkAllocateDescriptorSets(V.dev, &ai, &s));
    return s;
}

/* (no command buffer that uses the set may be pending) */
static void set_point(VkDescriptorSet s, VkImageView view)
{
    VkDescriptorImageInfo ii;
    VkWriteDescriptorSet w = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
    ii.sampler = V.sampler;
    ii.imageView = view;
    ii.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    w.dstSet = s;
    w.descriptorCount = 1;
    w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    w.pImageInfo = &ii;
    vkUpdateDescriptorSets(V.dev, 1, &w, 0, 0);
}

static VkDescriptorSet set_for(VkImageView view)
{
    VkDescriptorSet s = set_alloc();
    set_point(s, view);
    return s;
}

/* a decoded texture's pixels into a texture: `handle`, or a free one of that size when it is negative */
static int gpu_texture(int handle, int w, int h, const unsigned int *rgba)
{
    struct tex *t;
    int i;
    ENTER;
    if (handle < 0 || handle >= ntx || TX[handle].w != w || TX[handle].h != h) {
        handle = -1;
        for (i = 0; i < ntx; i++)
            if (!TX[i].used && TX[i].w == w && TX[i].h == h) {
                handle = i;
                break;
            }
        if (handle < 0) {
            if (ntx >= NTEX)
                host_fatal("vulkan: more than %d textures", NTEX);
            handle = ntx++;
            t = &TX[handle];
            img_create_tex(&t->i, w, h, COLOR_FMT, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                                               VK_IMAGE_USAGE_TRANSFER_SRC_BIT);
            t->set = set_for(t->i.view);
            t->w = w; t->h = h;
        }
    }
    t = &TX[handle];
    t->used = 1;
    t->hires = 0;
    render_end();
    img_put(&t->i, 0, 0, w, h, rgba);
    img_layout(&t->i, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    LEAVE;
    return handle;
}

static void gpu_texture_part(int handle, int x, int y, int w, int h, const unsigned int *rgba)
{
    ENTER;
    if (handle >= 0 && handle < ntx && w > 0 && h > 0 && x >= 0 && y >= 0 && x + w <= TX[handle].w && y + h <= TX[handle].h) {
        struct tex *t = &TX[handle];
        render_end();
        img_put(&t->i, x, y, w, h, rgba);
        if (t->hires) {                  /* the same texels of the large one */
            int kx = t->hi.w / t->w, ky = t->hi.h / t->h;
            img_layout(&t->hi, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            blit(&t->i, x, y, x + w, y + h, t->hi.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, x * kx, y * ky, (x + w) * kx,
                 (y + h) * ky, VK_FILTER_NEAREST);
            img_layout(&t->hi, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        }
        img_layout(&t->i, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    }
    LEAVE;
}

static void gpu_texture_free(int handle)
{
    if (handle >= 0 && handle < ntx)
        TX[handle].used = 0;
}

/* ---------------------------------------------------------------- pipelines

   The GS blends Cv = (A - B) x C / 0x80 + D with A, B, D each the source colour, the destination colour or 0, and
   C the source alpha, the destination alpha or a constant. Each of the 81 equations becomes a blend state here,
   with the coefficient as the second colour output's alpha (source alpha; it may exceed 1 only where the shader
   multiplies it in itself), the destination alpha, or the blend constant. `pre` tells the shader what the equation
   needs done to the source colour first (render.frag). */
static void blend_for(unsigned int abcd, VkPipelineColorBlendAttachmentState *s, int *pre)
{
    int a = abcd & 3, b = (abcd >> 2) & 3, c = (abcd >> 4) & 3, d = (abcd >> 6) & 3;
    VkBlendFactor C = c == 0 ? VK_BLEND_FACTOR_SRC1_ALPHA : c == 1 ? VK_BLEND_FACTOR_DST_ALPHA : VK_BLEND_FACTOR_CONSTANT_ALPHA;
    VkBlendFactor IC = c == 0 ? VK_BLEND_FACTOR_ONE_MINUS_SRC1_ALPHA : c == 1 ? VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA
                                                                            : VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA;
    VkBlendFactor one = VK_BLEND_FACTOR_ONE, zero = VK_BLEND_FACTOR_ZERO, sf = one, df = zero;
    VkBlendOp op = VK_BLEND_OP_ADD;
    int shader_c = c != 1;                   /* the shader knows the coefficient (not the destination's alpha) */
    if (a > 2) a = 2;
    if (b > 2) b = 2;
    if (d > 2) d = 2;
    *pre = 0;
    if (a == b) {                            /* D alone */
        if (d == 1) { sf = zero; df = one; }
        else if (d == 2) { sf = zero; df = zero; }
    } else if (a == 0 && b == 1) {           /* (Cs - Cd) C + D */
        if (d == 0) { op = VK_BLEND_OP_SUBTRACT; df = C; if (shader_c) *pre = 2; }
        else if (d == 1) { sf = C; df = IC; }
        else { op = VK_BLEND_OP_SUBTRACT; sf = C; df = C; }
    } else if (a == 0 && b == 2) {           /* Cs C + D */
        if (shader_c) *pre = d == 0 ? 2 : 1; else sf = C;
        df = d == 1 ? one : zero;
    } else if (a == 1 && b == 0) {           /* (Cd - Cs) C + D */
        if (d == 0) { sf = IC; df = C; }
        else if (d == 1) { op = VK_BLEND_OP_REVERSE_SUBTRACT; sf = C; df = one; }   /* Cd (1 + C) - Cs C: without Cd C */
        else { op = VK_BLEND_OP_REVERSE_SUBTRACT; sf = C; df = C; }
    } else if (a == 1 && b == 2) {           /* Cd C + D */
        if (d == 0) { sf = one; df = C; }
        else if (d == 1) { if (shader_c) { *pre = 3; sf = VK_BLEND_FACTOR_DST_COLOR; df = one; } else { sf = zero; df = one; } }
        else { sf = zero; df = C; }
    } else if (a == 2 && b == 0) {           /* -Cs C + D */
        if (d == 0) { sf = IC; df = zero; }
        else if (d == 1) { op = VK_BLEND_OP_REVERSE_SUBTRACT; df = one; if (shader_c) *pre = 1; else sf = C; }
        else { sf = zero; df = zero; }
    } else {                                 /* -Cd C + D */
        if (d == 0) { op = VK_BLEND_OP_SUBTRACT; sf = one; df = C; }
        else if (d == 1) { sf = zero; df = IC; }
        else { sf = zero; df = zero; }
    }
    memset(s, 0, sizeof *s);
    s->blendEnable = VK_TRUE;
    s->srcColorBlendFactor = sf;
    s->dstColorBlendFactor = df;
    s->colorBlendOp = op;
    s->srcAlphaBlendFactor = one;            /* the GS writes the source's alpha, never a blend */
    s->dstAlphaBlendFactor = zero;
    s->alphaBlendOp = VK_BLEND_OP_ADD;
}

/* key: bits 0-7 A B C D, 8 blending on, 9-12 the channels written, 13 with a depth buffer */
static VkPipeline pipeline_for(uint32_t key)
{
    VkPipelineShaderStageCreateInfo st[2];
    VkVertexInputBindingDescription vb = { 0, 32, VK_VERTEX_INPUT_RATE_VERTEX };
    VkVertexInputAttributeDescription va[4] = { { 0, 0, VK_FORMAT_R32G32B32_SFLOAT, 0 }, { 1, 0, VK_FORMAT_R8G8B8A8_UNORM, 12 },
                                                { 2, 0, VK_FORMAT_R32G32B32_SFLOAT, 16 }, { 3, 0, VK_FORMAT_R32_SFLOAT, 28 } };
    VkPipelineVertexInputStateCreateInfo vi = { VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO };
    VkPipelineInputAssemblyStateCreateInfo ia = { VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO };
    VkPipelineViewportStateCreateInfo vp = { VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO };
    VkPipelineRasterizationStateCreateInfo rs = { VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO };
    VkPipelineMultisampleStateCreateInfo ms = { VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO };
    VkPipelineDepthStencilStateCreateInfo ds = { VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO };
    VkPipelineColorBlendAttachmentState att;
    VkPipelineColorBlendStateCreateInfo cb = { VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO };
    VkDynamicState dyn[6] = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE,
                              VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP,
                              VK_DYNAMIC_STATE_BLEND_CONSTANTS };
    VkPipelineDynamicStateCreateInfo dy = { VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO };
    VkPipelineRenderingCreateInfo ri = { VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO };
    VkGraphicsPipelineCreateInfo ci = { VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO };
    VkFormat cf = COLOR_FMT;
    int i, pre;
    for (i = 0; i < V.npipe; i++)
        if (V.pipe[i].key == key)
            return V.pipe[i].p;
    if (V.npipe >= NPIPE)
        host_fatal("vulkan: more than %d pipelines", NPIPE);
    memset(st, 0, sizeof st);
    st[0].sType = st[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    st[0].stage = VK_SHADER_STAGE_VERTEX_BIT; st[0].module = (key & PIPE_SKIN) ? V.svs : V.vs; st[0].pName = "main";
    st[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT; st[1].module = V.fs; st[1].pName = "main";
    if (!(key & PIPE_SKIN)) {                /* (skin.vert reads its vertices from the storage buffers) */
        vi.vertexBindingDescriptionCount = 1; vi.pVertexBindingDescriptions = &vb;
        vi.vertexAttributeDescriptionCount = 4; vi.pVertexAttributeDescriptions = va;
    }
    ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    vp.viewportCount = 1; vp.scissorCount = 1;
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = VK_CULL_MODE_NONE;
    rs.depthClampEnable = VK_TRUE;
    rs.lineWidth = 1.0f;
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    if (key & 0x100) {
        blend_for(key & 0xff, &att, &pre);
    } else {
        memset(&att, 0, sizeof att);
    }
    att.colorWriteMask = (key >> 9) & 15;
    cb.attachmentCount = 1; cb.pAttachments = &att;
    dy.dynamicStateCount = 6; dy.pDynamicStates = dyn;
    ri.colorAttachmentCount = 1; ri.pColorAttachmentFormats = &cf;
    ri.depthAttachmentFormat = (key & 0x2000) ? DEPTH_FMT : VK_FORMAT_UNDEFINED;
    ci.pNext = &ri;
    ci.stageCount = 2; ci.pStages = st;
    ci.pVertexInputState = &vi; ci.pInputAssemblyState = &ia; ci.pViewportState = &vp; ci.pRasterizationState = &rs;
    ci.pMultisampleState = &ms; ci.pDepthStencilState = &ds; ci.pColorBlendState = &cb; ci.pDynamicState = &dy;
    ci.layout = V.playout;
    CHECK(vkCreateGraphicsPipelines(V.dev, 0, 1, &ci, 0, &V.pipe[V.npipe].p));
    V.pipe[V.npipe].key = key;
    return V.pipe[V.npipe++].p;
}

/* ---------------------------------------------------------------- drawing */

static void render_begin(int ti, int zi)
{
    struct tgt *t = &T[ti], *z = zi >= 0 ? &T[zi] : 0;
    VkRenderingAttachmentInfo ca = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO }, da = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    VkRenderingInfo ri = { VK_STRUCTURE_TYPE_RENDERING_INFO };
    VkViewport vp = { 0, 0, (float)t->i.w, (float)t->i.h, 0.0f, 1.0f };
    VkDeviceSize zero = 0;
    render_end();
    img_layout(&t->i, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    if (z)
        img_layout(&z->i, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
    ca.imageView = t->i.view;
    ca.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    ca.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    ca.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    ri.renderArea.extent.width = (uint32_t)t->i.w;
    ri.renderArea.extent.height = (uint32_t)t->i.h;
    if (z) {
        da.imageView = z->i.view;
        da.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        da.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        da.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        ri.pDepthAttachment = &da;
        if ((uint32_t)z->i.w < ri.renderArea.extent.width) ri.renderArea.extent.width = (uint32_t)z->i.w;
        if ((uint32_t)z->i.h < ri.renderArea.extent.height) ri.renderArea.extent.height = (uint32_t)z->i.h;
    }
    ri.layerCount = 1;
    ri.colorAttachmentCount = 1;
    ri.pColorAttachments = &ca;
    vkCmdBeginRendering(cmd(), &ri);
    vkCmdSetViewport(V.cur, 0, 1, &vp);
    if (!V.cb_bound) {
        vkCmdBindVertexBuffers(V.cur, 0, 1, &V.ring, &zero);
        V.cb_bound = 1;
    }
    V.r_on = 1; V.r_t = ti; V.r_z = zi;
    V.r_pipe = 0;
    V.r_set = 0;
}

/* a render scope on an image that is no target (a texture being drawn into) */
static void render_image(img *i)
{
    VkRenderingAttachmentInfo ca = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    VkRenderingInfo ri = { VK_STRUCTURE_TYPE_RENDERING_INFO };
    VkViewport vp = { 0, 0, (float)i->w, (float)i->h, 0.0f, 1.0f };
    VkDeviceSize zero = 0;
    render_end();
    img_layout(i, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    ca.imageView = i->view;
    ca.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    ca.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    ca.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    ri.renderArea.extent.width = (uint32_t)i->w;
    ri.renderArea.extent.height = (uint32_t)i->h;
    ri.layerCount = 1;
    ri.colorAttachmentCount = 1;
    ri.pColorAttachments = &ca;
    vkCmdBeginRendering(cmd(), &ri);
    vkCmdSetViewport(V.cur, 0, 1, &vp);
    if (!V.cb_bound) {
        vkCmdBindVertexBuffers(V.cur, 0, 1, &V.ring, &zero);
        V.cb_bound = 1;
    }
    V.r_on = 1; V.r_t = -100; V.r_z = -1;
    V.r_pipe = 0;
    V.r_set = 0;
}

static VkPipeline pipeline_for(uint32_t key);

/* The shader's word of a draw's material (render.frag's F_* and the fields in its bits) */
enum { F_TME = 1, F_FST = 2, F_TFX_SHIFT = 2, F_TCC = 16, F_FGE = 32, F_LINEAR = 64, F_WMS_SHIFT = 7, F_WMT_SHIFT = 9,
       F_ATE = 2048, F_ATST_SHIFT = 12, F_FAILED = 1 << 15, F_FBA = 1 << 17, F_A16 = 1 << 18, F_HIRES = 1 << 25,
       F_FBTEX = 1 << 26, F_RAWA = 1 << 27, F_GRAY = 1 << 29 };

/* dw2_gpu_api.texture_copy: a rectangle of a colour target into a texture's texels, as the game's copy puts
   a piece of the screen into a texture, but at the internal resolution: the texture becomes one with scale
   (x ymul) pixels a texel, and the rectangle is drawn into it with the renderer's shader, which turns the
   target's alpha into the texture format's (`alpha`: the texture's bits, its two alphas, black clear). */
static void gpu_texture_copy(int handle, int x, int y, int w, int h, int target, int sx, int sy, const dw2_gpu_texalpha *alpha)
{
    struct tex *t;
    struct tgt *s;
    struct { float xf[4], fogcol[4]; int clampv[4], tsize[2], flags, aref; } pc;
    dw2_gpu_vertex *v;
    VkRect2D sc;
    VkPipeline p;
    uint32_t at;
    float bc[4] = { 0, 0, 0, 0 };
    int kx, ky, i;
    ENTER;
    if (handle < 0 || handle >= ntx || target < 0 || target >= NTGT || T[target].used != 1 || w <= 0 || h <= 0 || x < 0 || y < 0 ||
        x + w > TX[handle].w || y + h > TX[handle].h) {
        LEAVE;
        return;
    }
    t = &TX[handle];
    s = &T[target];
    kx = V.scale; ky = V.scale * s->ymul;
    while (kx > 1 && t->w * kx > 8192) kx--;
    while (ky > 1 && t->h * ky > 8192) ky--;
    render_end();
    if (!t->hires || t->hi.w != t->w * kx || t->hi.h != t->h * ky) {
        img old = t->hi, *from = t->hires && old.im ? &old : &t->i;
        img_create(&t->hi, t->w * kx, t->h * ky, COLOR_FMT, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                   VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
        img_layout(&t->hi, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);      /* what the texture holds, at this size */
        blit(from, 0, 0, from->w, from->h, t->hi.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0, 0, t->hi.w, t->hi.h, VK_FILTER_NEAREST);
        img_layout(&t->i, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        submit(1, 0, 0);                  /* nothing pending draws with the old one or its set */
        if (old.im)
            img_destroy(&old);
        if (!t->hset) t->hset = set_alloc();
        set_point(t->hset, t->hi.view);
        t->hires = 1;
    }
    at = ring_alloc(6 * 32, 32);
    v = (dw2_gpu_vertex *)(V.ring_map + at);
    for (i = 0; i < 6; i++) {
        int cx = i == 1 || i == 3 || i == 4, cy = i == 2 || i == 4 || i == 5;   /* two triangles */
        v[i].x = (float)(x + cx * w); v[i].y = (float)(y + cy * h); v[i].z = 0.0f;
        v[i].rgba = 0x80808080u;
        v[i].s = (float)(s->pad + sx + cx * w) + 0.5f; v[i].t = (float)(sy + cy * h) + 0.5f; v[i].q = 1.0f;
        v[i].f = 0.0f;
    }
    img_layout(&s->i, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    render_image(&t->hi);
    p = pipeline_for(15u << 9);          /* no blending, all four channels, no depth buffer */
    vkCmdBindPipeline(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, p);
    vkCmdBindDescriptorSets(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, V.playout, 0, 1, &s->set, 0, 0);
    sc.offset.x = x * kx; sc.offset.y = y * ky;
    sc.extent.width = (uint32_t)(w * kx); sc.extent.height = (uint32_t)(h * ky);
    vkCmdSetScissor(V.cur, 0, 1, &sc);
    vkCmdSetDepthTestEnable(V.cur, VK_FALSE);
    vkCmdSetDepthWriteEnable(V.cur, VK_FALSE);
    vkCmdSetDepthCompareOp(V.cur, VK_COMPARE_OP_ALWAYS);
    vkCmdSetBlendConstants(V.cur, bc);
    pc.xf[0] = 2.0f / (float)t->w; pc.xf[1] = 2.0f / (float)t->h;
    pc.xf[2] = 1.0f / (float)t->hi.w - 1.0f; pc.xf[3] = 1.0f / (float)t->hi.h - 1.0f;
    /* the shader's word for it: the format (0 32 bits, 1 24, 2 16), the two alphas, black clear */
    pc.fogcol[0] = (float)(alpha->bits == 32 ? 0 : alpha->bits == 24 ? 1 : 2);
    pc.fogcol[1] = (float)(alpha->alpha0 & 255); pc.fogcol[2] = (float)(alpha->alpha1 & 255);
    pc.fogcol[3] = (float)(alpha->black_clear & 1);
    pc.clampv[0] = pc.clampv[2] = 0; pc.clampv[1] = s->w + 2 * s->pad - 1; pc.clampv[3] = s->h - 1;
    pc.tsize[0] = s->w + 2 * s->pad; pc.tsize[1] = s->h;
    /* textured, U and V given, decal with the texture's alpha, clamped; from a target, to a texture */
    pc.flags = F_TME | F_FST | (1 << F_TFX_SHIFT) | F_TCC | (1 << F_WMS_SHIFT) | (1 << F_WMT_SHIFT) | F_HIRES | F_FBTEX | F_RAWA;
    pc.aref = 0;
    vkCmdPushConstants(V.cur, V.playout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof pc, &pc);
    vkCmdDraw(V.cur, 6, 1, at / 32, 0);
    render_end();
    img_layout(&t->hi, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    LEAVE;
}

static int draw_flags(const dw2_gpu_draw *d)
{
    int f = 0;
    if (d->textured)
        f |= F_TME | (d->texels ? F_FST : 0) | (d->texfunc & 3) << F_TFX_SHIFT | (d->texture_alpha ? F_TCC : 0) |
             (d->linear ? F_LINEAR : 0) | (d->wrap_u & 3) << F_WMS_SHIFT | (d->wrap_v & 3) << F_WMT_SHIFT;
    if (d->atest_on)
        f |= F_ATE | (d->atest & 7) << F_ATST_SHIFT;
    if (d->failed) f |= F_FAILED;
    if (d->fog) f |= F_FGE;
    if (d->alpha_bit) f |= F_FBA;
    if (d->one_bit_alpha) f |= F_A16;
    if (d->gray) f |= F_GRAY;
    return f;
}

/* the push constants: render.vert and render.frag read the first 64 bytes, skin.vert all of them */
typedef struct pcblock {
    float xf[4], fogcol[4];
    int clampv[4], tsize[2], flags, aref;
    uint32_t table;                          /* (skin.vert) the table's word offset in the ring, */
    int ubase;                               /* the word where a row's unit offset counts from, */
    int nrows, mode, ofx, ofy;               /* its rows; fst 32, iip 64, thalf 128; the drawing area's origin */
    uint32_t zmax;
    float zscale;
    int spare[4];
} pcblock;
#define PC_BYTES ((uint32_t)sizeof(pcblock))

/* what a draw of either kind sets before it draws: the scissor, the depth test, the blend constants and the push
   constants' first 64 bytes; 0 when its scissor leaves nothing of the target */
static int draw_state(const dw2_gpu_draw *d, struct tgt *t, struct tgt *z, int pre, pcblock *pc)
{
    VkRect2D sc;
    int flags = draw_flags(d), s = V.scale, x0, y0, x1, y1, lim_w, lim_h;
    float bc[4];
    lim_w = t->i.w; lim_h = t->i.h;
    if (z && z->i.w < lim_w) lim_w = z->i.w;
    if (z && z->i.h < lim_h) lim_h = z->i.h;
    /* a scissor that ends at the target's own edge ends at the wide picture's */
    x0 = d->sc[0] <= 0 && d->wide ? 0 : ((d->sc[0] < 0 ? 0 : d->sc[0]) + t->pad) * s;
    x1 = d->sc[2] >= t->w - 1 && d->wide ? t->i.w : ((d->sc[2] >= t->w ? t->w - 1 : d->sc[2]) + 1 + t->pad) * s;
    y0 = d->sc[1] * t->ymul * s; y1 = (d->sc[3] + 1) * t->ymul * s;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > lim_w) x1 = lim_w;
    if (y1 > lim_h) y1 = lim_h;
    if (x1 <= x0 || y1 <= y0)
        return 0;
    sc.offset.x = x0; sc.offset.y = y0;
    sc.extent.width = (uint32_t)(x1 - x0); sc.extent.height = (uint32_t)(y1 - y0);
    vkCmdSetScissor(V.cur, 0, 1, &sc);
    vkCmdSetDepthTestEnable(V.cur, z && d->ztest_on ? VK_TRUE : VK_FALSE);
    vkCmdSetDepthWriteEnable(V.cur, z && d->zwrite ? VK_TRUE : VK_FALSE);
    vkCmdSetDepthCompareOp(V.cur, d->ztest == R_ALWAYS ? VK_COMPARE_OP_ALWAYS : d->ztest == R_GEQUAL ? VK_COMPARE_OP_GREATER_OR_EQUAL :
                                  d->ztest == R_GREATER ? VK_COMPARE_OP_GREATER : VK_COMPARE_OP_NEVER);
    bc[0] = bc[1] = bc[2] = bc[3] = (float)d->blend_fixed / 128.0f;
    if (bc[3] > 1.0f) bc[0] = bc[1] = bc[2] = bc[3] = 1.0f;
    vkCmdSetBlendConstants(V.cur, bc);
    /* Window coordinate x is at picture column x * scale + 0.5: the columns of one of the GS's pixels sample x,
       x + 1/scale, ..., so the first is the GS's own sample point and a sprite that covers the GS's pixels x0..x1
       covers exactly their columns. A row of the draw buffer is ymul * scale rows of the picture. */
    pc->xf[0] = 2.0f / (float)(t->w + 2 * t->pad);
    pc->xf[1] = 2.0f / (float)t->h;
    pc->xf[2] = (1.0f + (float)(2 * t->pad * s)) / (float)t->i.w - 1.0f;
    pc->xf[3] = 1.0f / (float)t->i.h - 1.0f;
    pc->fogcol[0] = (float)(d->fogcol & 255); pc->fogcol[1] = (float)((d->fogcol >> 8) & 255);
    pc->fogcol[2] = (float)((d->fogcol >> 16) & 255); pc->fogcol[3] = (float)d->blend_fixed;
    memcpy(pc->clampv, d->clamp, sizeof pc->clampv);
    pc->tsize[0] = d->tw; pc->tsize[1] = d->th;
    flags |= pre << 20;
    if (d->blend_c >= 2) flags |= 1 << 22;
    if (d->texture >= 0 && d->texture < ntx && TX[d->texture].hires) flags |= 1 << 25;
    pc->flags = flags;
    pc->aref = d->aref;
    return 1;
}

/* a draw's pipeline key (blend, write mask, depth buffer) and what the shader does before the blender (pre) */
static uint32_t draw_key(const dw2_gpu_draw *d, int has_z, int *pre)
{
    unsigned int abcd = (unsigned int)(d->blend_a & 3) | (d->blend_b & 3) << 2 | (d->blend_c & 3) << 4 | (d->blend_d & 3) << 6;
    uint32_t key = abcd | (unsigned int)(d->blend_on != 0) << 8 | (d->wmask & 15) << 9 | (has_z ? 0x2000u : 0);
    *pre = 0;
    if (!(key & 0x100))
        key &= ~0xffu;
    else {
        VkPipelineColorBlendAttachmentState unused;
        blend_for(key & 0xff, &unused, pre);
    }
    return key;
}

static void gpu_draw(const dw2_gpu_draw *d)
{
    struct tgt *t, *z;
    pcblock pc;
    VkPipeline p;
    VkDescriptorSet set;
    uint32_t key, at;
    int pre = 0, zi = d->ztarget;
    ENTER;
    t = &T[d->target];
    z = zi >= 0 ? &T[zi] : 0;
    if (!t->used || (z && z->used != 2) || d->nv <= 0) {
        LEAVE;
        return;
    }
    /* the vertices first: room for them may end the open command buffer */
    at = ring_alloc((uint32_t)d->nv * 32, 32);
    memcpy(V.ring_map + at, d->v, (size_t)d->nv * 32);
    if (!V.r_on || V.r_t != d->target || V.r_z != zi)
        render_begin(d->target, zi);
    key = draw_key(d, z != 0, &pre);
    p = pipeline_for(key);
    if (p != V.r_pipe) {
        vkCmdBindPipeline(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, p);
        V.r_pipe = p;
    }
    set = d->texture >= 0 && d->texture < ntx ? (TX[d->texture].hires ? TX[d->texture].hset : TX[d->texture].set) : white_set;
    if (set != V.r_set) {
        vkCmdBindDescriptorSets(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, V.playout, 0, 1, &set, 0, 0);
        V.r_set = set;
    }
    if (!draw_state(d, t, z, pre, &pc)) {
        LEAVE;
        return;
    }
    vkCmdPushConstants(V.cur, V.playout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, 64, &pc);
    vkCmdDraw(V.cur, (uint32_t)d->nv, 1, at / 32, 0);
    LEAVE;
}

/* ---------------------------------------------------------------- skinned batches (dw2_gpu_skin; skin.vert)

   The meshes are the model files' batches as they lie in the game's memory: each is copied once into mbuf (through
   the ring) and found again by its address, size and a look at its words; a batch whose words changed at the same
   address (another stage's model) is copied again. When mbuf or the table is full, everything is let go once the GPU
   is done with it, and the meshes come back as they are drawn. A call's batches are one draw: a table in the ring,
   a row a batch {first triangle, mesh, unit, count | kind << 9 | prim << 10 | bone << 16}, which skin.vert searches
   by its triangle, with the units' blocks after it. */
static struct mesh { const void *p; uint32_t bytes, look, off; } *MC;
static uint32_t mesh_pos, mesh_count;
#define SROW_MAX 65536
static uint32_t *SROW;                     /* [SROW_MAX][4]: the call's table, before it goes into the ring */

static uint32_t mesh_look(const uint32_t *w, uint32_t bytes)
{
    uint32_t n = bytes / 4, h = 2166136261u, i;
    for (i = 0; i < 16 && i < n; i++)
        h = (h ^ w[i]) * 16777619u;
    for (i = n > 16 ? n - 16 : 0; i < n; i++)
        h = (h ^ w[i]) * 16777619u;
    return h;
}

static void mesh_forget(void)
{
    submit(1, 0, 0);                         /* (nothing drawn from the old meshes is still to come) */
    memset(MC, 0, MESH_N * sizeof *MC);
    mesh_pos = mesh_count = 0;
}

/* the mesh's word offset in mbuf; ~0 when it does not fit (mesh_forget makes room), ~1 when it can never */
static uint32_t mesh_get(const void *p, uint32_t bytes)
{
    uint32_t look, h, at, need = (bytes + 15) & ~15u;
    VkBufferCopy cp;
    VkBufferMemoryBarrier b = { VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER };
    if (!bytes || need > MESH_BYTES / 4)
        return ~1u;
    look = mesh_look((const uint32_t *)p, bytes);
    h = (uint32_t)(((uintptr_t)p >> 4) * 2654435761u) & (MESH_N - 1);
    for (;;) {
        struct mesh *e = &MC[h];
        if (!e->p)
            break;
        if (e->p == p && e->bytes == bytes) {
            if (e->look == look)
                return e->off / 4;
            break;                           /* the same place, other words: copied again, here */
        }
        h = (h + 1) & (MESH_N - 1);
    }
    if (mesh_pos + need > MESH_BYTES || mesh_count >= MESH_N / 2)
        return ~0u;
    render_end();
    at = ring_alloc(need, 16);
    memcpy(V.ring_map + at, p, bytes);
    cp.srcOffset = at; cp.dstOffset = mesh_pos; cp.size = need;
    vkCmdCopyBuffer(cmd(), V.ring, V.mbuf, 1, &cp);
    b.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    b.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.buffer = V.mbuf; b.offset = mesh_pos; b.size = need;
    vkCmdPipelineBarrier(V.cur, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_VERTEX_SHADER_BIT, 0, 0, 0, 1, &b, 0, 0);
    if (!MC[h].p)
        mesh_count++;
    MC[h].p = p; MC[h].bytes = bytes; MC[h].look = look; MC[h].off = mesh_pos;
    mesh_pos += need;
    return MC[h].off / 4;
}

/* one draw of the table (word offset `table` in the ring, n rows, tri triangles; the units' blocks from word ubase) */
static void skin_rows_draw(const dw2_gpu_draw *d, const dw2_gpu_skin *s, uint32_t table, int n, uint32_t tri, uint32_t ubase)
{
    struct tgt *t = &T[d->target], *z = d->ztarget >= 0 ? &T[d->ztarget] : 0;
    pcblock pc;
    VkPipeline p;
    VkDescriptorSet set;
    int pre = 0;
    if (!V.r_on || V.r_t != d->target || V.r_z != d->ztarget)
        render_begin(d->target, d->ztarget);
    if (!V.cb_sset) {
        vkCmdBindDescriptorSets(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, V.playout, 1, 1, &V.sset, 0, 0);
        V.cb_sset = 1;
    }
    p = pipeline_for(draw_key(d, z != 0, &pre) | PIPE_SKIN);
    if (p != V.r_pipe) {
        vkCmdBindPipeline(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, p);
        V.r_pipe = p;
    }
    set = d->texture >= 0 && d->texture < ntx ? (TX[d->texture].hires ? TX[d->texture].hset : TX[d->texture].set) : white_set;
    if (set != V.r_set) {
        vkCmdBindDescriptorSets(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, V.playout, 0, 1, &set, 0, 0);
        V.r_set = set;
    }
    if (!draw_state(d, t, z, pre, &pc))
        return;
    pc.table = table;
    pc.ubase = (int)ubase;
    pc.nrows = n;
    pc.mode = (s->fst ? 32 : 0) | (s->iip ? 64 : 0) | (s->thalf ? 128 : 0);
    pc.ofx = s->ofx; pc.ofy = s->ofy;
    pc.zmax = s->zmax;
    pc.zscale = s->zscale;
    pc.spare[0] = pc.spare[1] = pc.spare[2] = pc.spare[3] = 0;
    vkCmdPushConstants(V.cur, V.playout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, PC_BYTES, &pc);
    vkCmdDraw(V.cur, tri * 3, 1, 0, 0);
}

static void gpu_skin_draw(const dw2_gpu_draw *d, const dw2_gpu_draw *failed, const dw2_gpu_skin *s, const dw2_gpu_skin_row *rows,
                          int n, const void *units, unsigned int unit_bytes)
{
    struct tgt *t, *z;
    uint32_t tri = 0, at, ub = (unit_bytes + 15) & ~15u;
    int i, k = 0, forgot = 0;
    ENTER;
    t = &T[d->target];
    z = d->ztarget >= 0 ? &T[d->ztarget] : 0;
    if (!t->used || (z && z->used != 2) || n <= 0 || n > SROW_MAX || !V.mbuf || !SROW || ub > RING_BYTES / 4) {
        LEAVE;
        return;
    }
    for (i = 0; i < n; i++) {
        const dw2_gpu_skin_row *r = &rows[i];
        uint32_t ntri = r->prim == 3 ? r->count / 3 : r->count > 2 ? r->count - 2 : 0, mesh;
        if (!ntri || r->count > 256 || r->unit + 16 > unit_bytes)
            continue;
        mesh = mesh_get(r->mesh, r->mesh_bytes);
        if (mesh == ~0u && !forgot) {        /* mbuf full: let everything go, and this call's meshes come again */
            mesh_forget();
            forgot = 1;
            i = -1; k = 0; tri = 0;
            continue;
        }
        if (mesh >= ~1u)
            continue;
        SROW[k * 4] = tri;
        SROW[k * 4 + 1] = mesh;
        SROW[k * 4 + 2] = r->unit / 4;
        SROW[k * 4 + 3] = r->count | (r->kind & 1) << 9 | (r->prim & 7) << 10 | r->bone << 16;
        k++;
        tri += ntri;
    }
    if (k) {
        at = ring_alloc((uint32_t)k * 16 + ub, 16);
        memcpy(V.ring_map + at, SROW, (size_t)k * 16);
        memcpy(V.ring_map + at + (uint32_t)k * 16, units, unit_bytes);
        skin_rows_draw(d, s, at / 4, k, tri, (at + (uint32_t)k * 16) / 4);
        if (failed)
            skin_rows_draw(failed, s, at / 4, k, tri, (at + (uint32_t)k * 16) / 4);
    }
    LEAVE;
}

static void gpu_read(int id, int x, int y, int w, int h, unsigned int *rgba)
{
    struct tgt *t;
    ENTER;
    t = &T[id];
    if (t->used != 1 || w <= 0 || h <= 0 || w > V.rb.w || h > V.rb.h) {
        memset(rgba, 0, (size_t)(w > 0 && h > 0 ? w * h * 4 : 0));
        LEAVE;
        return;
    }
    render_end();
    img_layout(&V.rb, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    x += t->pad;
    blit(&t->i, x * V.scale, y * t->ymul * V.scale, (x + w) * V.scale, (y + h) * t->ymul * V.scale, V.rb.im,
         VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0, 0, w, h, VK_FILTER_LINEAR);
    img_get(&V.rb, 0, 0, w, h);
    submit(1, 0, 0);
    memcpy(rgba, V.rbuf_map, (size_t)(w * h * 4));
    LEAVE;
}

static void gpu_write(int id, int x, int y, int w, int h, const unsigned int *rgba)
{
    struct tgt *t;
    ENTER;
    t = &T[id];
    if (t->used == 1 && w > 0 && h > 0 && w <= V.up.w && h <= V.up.h) {
        render_end();
        img_put(&V.up, 0, 0, w, h, rgba);
        img_layout(&t->i, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        if (t->pad && x <= 0 && x + w >= t->w) {     /* a picture for the whole screen: black beside it */
            blit(&black, 0, 0, 1, 1, t->i.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0, y * t->ymul * V.scale,
                 t->pad * V.scale, (y + h) * t->ymul * V.scale, VK_FILTER_NEAREST);
            blit(&black, 0, 0, 1, 1, t->i.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, (t->pad + t->w) * V.scale,
                 y * t->ymul * V.scale, t->i.w, (y + h) * t->ymul * V.scale, VK_FILTER_NEAREST);
        }
        x += t->pad;
        blit(&V.up, 0, 0, w, h, t->i.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, x * V.scale, y * t->ymul * V.scale,
             (x + w) * V.scale, (y + h) * t->ymul * V.scale, VK_FILTER_LINEAR);
    }
    LEAVE;
}

void video_gpu_shown(void);

static void gpu_show(int id, int x, int y, int w, int h)
{
    struct tgt *t;
    ENTER;
    t = &T[id];
    if (t->used == 1) {
        if (x <= 0 && x + w >= t->w)     /* the whole width: the wide picture's */
            show(&t->i, 0, y * t->ymul * V.scale, t->i.w, h * t->ymul * V.scale, 4 * (t->w + 2 * t->pad), 3 * t->w);
        else
            show(&t->i, (x + t->pad) * V.scale, y * t->ymul * V.scale, w * V.scale, h * t->ymul * V.scale, 4, 3);
    }
    if (V.want_scale != V.scale || V.want_pad != V.pad)
        rescale();
    LEAVE;
    video_gpu_shown();
}

static void gpu_flush(void)
{
    ENTER;
    submit(0, 0, 0);
    LEAVE;
}

int video_option(int which);
static const dw2_gpu_api api = { gpu_target, gpu_texture, gpu_texture_part, gpu_texture_free, gpu_draw, gpu_read, gpu_write, gpu_show,
                                 gpu_flush, video_option, gpu_texture_copy, gpu_skin_draw };
const dw2_gpu_api *vk_gpu_api(void) { return V.ok ? &api : 0; }

/* ---------------------------------------------------------------- screenshots (PNG, stored blocks) */

static u32 crc_tab[256];
static u32 crc(u32 c, const u8 *p, u32 n)
{
    u32 i;
    if (!crc_tab[1])
        for (i = 0; i < 256; i++) {
            u32 k, r = i;
            for (k = 0; k < 8; k++) r = (r & 1) ? 0xedb88320u ^ (r >> 1) : r >> 1;
            crc_tab[i] = r;
        }
    c = ~c;
    for (i = 0; i < n; i++) c = crc_tab[(c ^ p[i]) & 255] ^ (c >> 8);
    return ~c;
}
static void be32(u8 *p, u32 v) { p[0] = (u8)(v >> 24); p[1] = (u8)(v >> 16); p[2] = (u8)(v >> 8); p[3] = (u8)v; }
static void png_chunk(HANDLE f, const char *type, const u8 *data, u32 n)
{
    u8 h[8], t[4];
    DWORD wr;
    be32(h, n);
    memcpy(h + 4, type, 4);
    WriteFile(f, h, 8, &wr, 0);
    if (n) WriteFile(f, data, n, &wr, 0);
    be32(t, crc(crc(0, (const u8 *)type, 4), data, n));
    WriteFile(f, t, 4, &wr, 0);
}

static void shot_path(char *path, int size)
{
    char dir[MAX_PATH + 16];
    SYSTEMTIME st;
    snprintf(dir, sizeof dir, "%sscreenshots", host_dir);
    CreateDirectoryA(dir, 0);
    GetLocalTime(&st);
    snprintf(path, (size_t)size, "%s" SHOT_SEP "dw2-%04d%02d%02d-%02d%02d%02d-%03d.png", dir, st.wYear, st.wMonth, st.wDay, st.wHour,
             st.wMinute, st.wSecond, st.wMilliseconds);
}

static void save_png(const char *path, const u8 *rgb, int w, int h)
{
    u32 row = (u32)w * 3 + 1, rawn = row * (u32)h, zn = 2 + rawn + 5 * (rawn / 65535 + 1) + 4, p = 0, a1 = 1, a2 = 0, i;
    u8 *raw = (u8 *)VirtualAlloc(0, rawn, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    u8 *z = (u8 *)VirtualAlloc(0, zn, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE), ihdr[13];
    HANDLE f;
    int y;
    if (raw && z) {
        for (y = 0; y < h; y++) {
            raw[(u32)y * row] = 0;
            memcpy(raw + (u32)y * row + 1, rgb + (size_t)y * (size_t)w * 3, (size_t)w * 3);
        }
        z[p++] = 0x78; z[p++] = 0x01;
        for (i = 0; i < rawn; i += 65535) {
            u32 n = rawn - i > 65535 ? 65535 : rawn - i;
            z[p++] = (u8)(i + 65535 >= rawn);
            z[p++] = (u8)n; z[p++] = (u8)(n >> 8); z[p++] = (u8)~n; z[p++] = (u8)(~n >> 8);
            memcpy(z + p, raw + i, n);
            p += n;
        }
        for (i = 0; i < rawn; i++) {
            a1 += raw[i];
            a2 += a1;
            if ((i & 4095) == 4095) { a1 %= 65521; a2 %= 65521; }
        }
        a1 %= 65521; a2 %= 65521;
        be32(z + p, (a2 << 16) | a1);
        p += 4;
        f = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        if (f != INVALID_HANDLE_VALUE) {
            static const u8 sig[8] = { 0x89, 'P', 'N', 'G', 13, 10, 26, 10 };
            DWORD wr;
            WriteFile(f, sig, 8, &wr, 0);
            be32(ihdr, (u32)w); be32(ihdr + 4, (u32)h);
            ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;
            png_chunk(f, "IHDR", ihdr, 13);
            png_chunk(f, "IDAT", z, p);
            png_chunk(f, "IEND", 0, 0);
            CloseHandle(f);
            host_log("screenshot: %s (%dx%d)", path, w, h);
        }
    }
    if (raw) VirtualFree(raw, 0, MEM_RELEASE);
    if (z) VirtualFree(z, 0, MEM_RELEASE);
}

/* a screenshot's pixels (show), on the window thread */
void vk_shot_write(void *job)
{
    char path[MAX_PATH + 80];
    int *dim = (int *)job;
    shot_path(path, sizeof path);
    save_png(path, (const u8 *)job + 16, dim[0], dim[1]);
    VirtualFree(job, 0, MEM_RELEASE);
}

/* ---------------------------------------------------------------- start */

int vk_init(HWND wnd, int scale, int vsync, int sharp)
{
    HMODULE dll = LoadLibraryA("vulkan-1.dll");
    VkApplicationInfo app = { VK_STRUCTURE_TYPE_APPLICATION_INFO };
    VkInstanceCreateInfo ici = { VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
#ifdef DW2_HOST_LINUX
    static const char *iext[10];             /* what the window's system needs (SDL says), then the same third one */
    int niext = linux_vk_extensions(iext, 8);
#else
    static const char *iext[3] = { "VK_KHR_surface", "VK_KHR_win32_surface", "VK_KHR_get_surface_capabilities2" };
    int niext = 2;
#endif
    static const char *dext[4] = { "VK_KHR_swapchain" };
    int ndext = 1, has_pid = 0, has_pwait = 0;
    VkPhysicalDevicePresentIdFeaturesKHR fpid = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_ID_FEATURES_KHR };
    VkPhysicalDevicePresentWaitFeaturesKHR fpw = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_WAIT_FEATURES_KHR };
    static VkExtensionProperties ext[512];
    uint32_t next = 512;
    int caps2 = 0;
    VkPhysicalDevice pds[8];
    uint32_t npd = 8, i, best = 0;
#ifndef DW2_HOST_LINUX
    VkWin32SurfaceCreateInfoKHR sci = { VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR };
#endif
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qci = { VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
    VkPhysicalDeviceVulkan13Features f13 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
    VkPhysicalDeviceFeatures2 f2 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
    VkPhysicalDeviceVulkan13Features h13 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
    VkPhysicalDeviceFeatures2 h2 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
    VkDeviceCreateInfo dci = { VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };
    VkCommandPoolCreateInfo pci = { VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
    VkCommandBufferAllocateInfo cai = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
    VkPhysicalDeviceProperties props;
    fpst fp;
    int found = 0;
    if (!dll) {
        host_log("vulkan: no vulkan-1.dll");
        return 0;
    }
#define X(n) n = (PFN_##n)(void *)GetProcAddress(dll, #n); if (!n) { host_log("vulkan: the loader has no %s", #n); return 0; }
    VKFN(X)
#undef X
    fp_enter(&fp);
    app.pApplicationName = "dw2";
    app.apiVersion = VK_API_VERSION_1_3;
    ici.pApplicationInfo = &app;
    if (vkEnumerateInstanceExtensionProperties(0, &next, ext) >= 0)
        for (i = 0; i < next; i++)
            if (!strcmp(ext[i].extensionName, "VK_KHR_get_surface_capabilities2")) caps2 = 1;
    iext[niext] = "VK_KHR_get_surface_capabilities2";
    ici.enabledExtensionCount = (uint32_t)(caps2 ? niext + 1 : niext);
    ici.ppEnabledExtensionNames = iext;
    if (vkCreateInstance(&ici, 0, &V.inst) < 0) {
        host_log("vulkan: no instance");
        goto fail;
    }
#ifdef DW2_HOST_LINUX
    if (!linux_vk_surface(V.inst, &V.surf)) {
#else
    sci.hinstance = host_module;
    sci.hwnd = wnd;
    if (vkCreateWin32SurfaceKHR(V.inst, &sci, 0, &V.surf) < 0) {
#endif
        host_log("vulkan: no surface for the window");
        goto fail;
    }
    if (vkEnumeratePhysicalDevices(V.inst, &npd, pds) < 0 && !npd) {
        host_log("vulkan: no devices");
        goto fail;
    }
    for (i = 0; i < npd; i++) {              /* a discrete GPU before an integrated one */
        VkQueueFamilyProperties qf[16];
        uint32_t nq = 16, k, score;
        vkGetPhysicalDeviceProperties(pds[i], &props);
        if (props.apiVersion < VK_API_VERSION_1_3)
            continue;
        h2.pNext = &h13;
        vkGetPhysicalDeviceFeatures2(pds[i], &h2);
        if (!h13.dynamicRendering || !h2.features.dualSrcBlend || !h2.features.depthClamp)
            continue;
        vkGetPhysicalDeviceQueueFamilyProperties(pds[i], &nq, qf);
        for (k = 0; k < nq; k++) {
            VkBool32 can = 0;
            vkGetPhysicalDeviceSurfaceSupportKHR(pds[i], k, V.surf, &can);
            if ((qf[k].queueFlags & VK_QUEUE_GRAPHICS_BIT) && can)
                break;
        }
        if (k == nq)
            continue;
        score = props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 3 : props.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 2 : 1;
        if (score > best) {
            best = score;
            V.pd = pds[i];
            V.qf = k;
            found = 1;
        }
    }
    if (!found) {
        host_log("vulkan: no device with Vulkan 1.3, dual-source blending and a queue for this window");
        goto fail;
    }
    vkGetPhysicalDeviceProperties(V.pd, &props);
    host_log("vulkan: %s, API %u.%u.%u", props.deviceName, VK_API_VERSION_MAJOR(props.apiVersion),
             VK_API_VERSION_MINOR(props.apiVersion), VK_API_VERSION_PATCH(props.apiVersion));
    qci.queueFamilyIndex = V.qf;
    qci.queueCount = 1;
    qci.pQueuePriorities = &prio;
    f13.dynamicRendering = VK_TRUE;
    f2.features.dualSrcBlend = VK_TRUE;
    f2.features.depthClamp = VK_TRUE;
    f2.pNext = &f13;
    dci.pNext = &f2;
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    next = 512;
    if (vkEnumerateDeviceExtensionProperties(V.pd, 0, &next, ext) >= 0)
        for (i = 0; i < next; i++) {
            if (caps2 && !strcmp(ext[i].extensionName, "VK_EXT_full_screen_exclusive")) V.fse = 1;
            if (!strcmp(ext[i].extensionName, "VK_KHR_present_id")) has_pid = 1;
            if (!strcmp(ext[i].extensionName, "VK_KHR_present_wait")) has_pwait = 1;
        }
    if (V.fse)
        dext[ndext++] = "VK_EXT_full_screen_exclusive";
    if (has_pid && has_pwait) {              /* (show: a picture waits for the one before it to be on the screen) */
        h13.pNext = &fpid;
        fpid.pNext = &fpw;
        vkGetPhysicalDeviceFeatures2(V.pd, &h2);
        h13.pNext = 0;
        if (fpid.presentId && fpw.presentWait) {
            dext[ndext++] = "VK_KHR_present_id";
            dext[ndext++] = "VK_KHR_present_wait";
            fpid.pNext = &fpw;
            fpw.pNext = 0;
            f13.pNext = &fpid;
            V.pwait = 1;
        }
    }
    dci.enabledExtensionCount = (uint32_t)ndext;
    dci.ppEnabledExtensionNames = dext;
    if (V.pwait && vkCreateDevice(V.pd, &dci, 0, &V.dev) < 0) {   /* not with them: as before, then */
        V.pwait = 0;
        f13.pNext = 0;
        dci.enabledExtensionCount = (uint32_t)(ndext - 2);
        V.dev = 0;
    }
    if (!V.dev && vkCreateDevice(V.pd, &dci, 0, &V.dev) < 0) {
        host_log("vulkan: no device");
        goto fail;
    }
    if (V.fse) {
        vkAcquireFullScreenExclusiveModeEXT = (PFN_vkAcquireFullScreenExclusiveModeEXT)vkGetDeviceProcAddr(V.dev, "vkAcquireFullScreenExclusiveModeEXT");
        vkReleaseFullScreenExclusiveModeEXT = (PFN_vkReleaseFullScreenExclusiveModeEXT)vkGetDeviceProcAddr(V.dev, "vkReleaseFullScreenExclusiveModeEXT");
        vkGetPhysicalDeviceSurfaceCapabilities2KHR = (PFN_vkGetPhysicalDeviceSurfaceCapabilities2KHR)(void *)GetProcAddress(dll, "vkGetPhysicalDeviceSurfaceCapabilities2KHR");
        if (!vkAcquireFullScreenExclusiveModeEXT || !vkReleaseFullScreenExclusiveModeEXT || !vkGetPhysicalDeviceSurfaceCapabilities2KHR)
            V.fse = 0;
    }
    if (V.pwait) {
        vkWaitForPresentKHR = (PFN_vkWaitForPresentKHR)vkGetDeviceProcAddr(V.dev, "vkWaitForPresentKHR");
        V.pwait = vkWaitForPresentKHR != 0;
    }
    host_log("vulkan: pictures %s for the one before them to be shown", V.pwait ? "wait" : "cannot wait");
    vkGetDeviceQueue(V.dev, V.qf, 0, &V.q);
    vkGetPhysicalDeviceMemoryProperties(V.pd, &V.memp);
    InitializeCriticalSection(&V.lock);
    V.wnd = wnd;
    V.scale = V.want_scale = scale;
    V.vsync = vsync;
    V.sharp = sharp;
    pci.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    pci.queueFamilyIndex = V.qf;
    CHECK(vkCreateCommandPool(V.dev, &pci, 0, &V.pool));
    cai.commandPool = V.pool;
    cai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cai.commandBufferCount = CBN;
    CHECK(vkAllocateCommandBuffers(V.dev, &cai, V.cb));
    for (i = 0; i < CBN; i++) {
        VkFenceCreateInfo fci = { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
        CHECK(vkCreateFence(V.dev, &fci, 0, &V.fence[i]));
    }
    for (i = 0; i < 8; i++) {
        VkSemaphoreCreateInfo sci2 = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
        CHECK(vkCreateSemaphore(V.dev, &sci2, 0, &V.sem_acq[i]));
        CHECK(vkCreateSemaphore(V.dev, &sci2, 0, &V.sem_done[i]));
    }
    buf_create(&V.ring, &V.ring_mem, &V.ring_map, RING_BYTES, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT |
               VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
    V.rbuf_size = 8u << 20;
    buf_create(&V.rbuf, &V.rbuf_mem, &V.rbuf_map, V.rbuf_size, VK_BUFFER_USAGE_TRANSFER_DST_BIT);
    {
        VkDescriptorSetLayoutBinding b = { 0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0 };
        VkDescriptorSetLayoutCreateInfo lci = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
        VkDescriptorPoolSize ps = { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 2 * NTEX + NTGT + 8 };
        VkDescriptorPoolCreateInfo dpci = { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
        VkSamplerCreateInfo smp = { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };
        VkPushConstantRange pr = { VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, PC_BYTES };
        VkDescriptorSetLayout sets[2];
        VkPipelineLayoutCreateInfo plci = { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
        VkShaderModuleCreateInfo smi = { VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO };
        static const unsigned int white_px = 0xffffffffu;
        lci.bindingCount = 1; lci.pBindings = &b;
        CHECK(vkCreateDescriptorSetLayout(V.dev, &lci, 0, &V.dsl));
        dpci.maxSets = 2 * NTEX + NTGT + 8; dpci.poolSizeCount = 1; dpci.pPoolSizes = &ps;
        CHECK(vkCreateDescriptorPool(V.dev, &dpci, 0, &V.dpool));
        smp.magFilter = smp.minFilter = VK_FILTER_NEAREST;
        smp.addressModeU = smp.addressModeV = smp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        CHECK(vkCreateSampler(V.dev, &smp, 0, &V.sampler));
        {   /* set 1 (skin.vert): the meshes and the ring, as storage buffers */
            VkDescriptorSetLayoutBinding sb[2] = { { 0, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_VERTEX_BIT, 0 },
                                                   { 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_VERTEX_BIT, 0 } };
            VkDescriptorPoolSize sps = { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 2 };
            VkDescriptorSetAllocateInfo sai = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
            VkDescriptorBufferInfo bi[2];
            VkWriteDescriptorSet wr = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
            VkBufferCreateInfo bci = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
            VkMemoryRequirements mr;
            VkMemoryAllocateInfo mai = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
            lci.bindingCount = 2; lci.pBindings = sb;
            CHECK(vkCreateDescriptorSetLayout(V.dev, &lci, 0, &V.ssl));
            lci.bindingCount = 1; lci.pBindings = &b;
            dpci.maxSets = 1; dpci.poolSizeCount = 1; dpci.pPoolSizes = &sps;
            CHECK(vkCreateDescriptorPool(V.dev, &dpci, 0, &V.spool));
            sai.descriptorPool = V.spool; sai.descriptorSetCount = 1; sai.pSetLayouts = &V.ssl;
            CHECK(vkAllocateDescriptorSets(V.dev, &sai, &V.sset));
            bci.size = MESH_BYTES;
            bci.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
            CHECK(vkCreateBuffer(V.dev, &bci, 0, &V.mbuf));
            vkGetBufferMemoryRequirements(V.dev, V.mbuf, &mr);
            mai.allocationSize = mr.size;
            mai.memoryTypeIndex = mem_type(mr.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
            CHECK(vkAllocateMemory(V.dev, &mai, 0, &V.mmem));
            CHECK(vkBindBufferMemory(V.dev, V.mbuf, V.mmem, 0));
            bi[0].buffer = V.mbuf; bi[0].offset = 0; bi[0].range = VK_WHOLE_SIZE;
            bi[1].buffer = V.ring; bi[1].offset = 0; bi[1].range = VK_WHOLE_SIZE;
            wr.dstSet = V.sset; wr.dstBinding = 0; wr.descriptorCount = 2;
            wr.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER; wr.pBufferInfo = bi;
            vkUpdateDescriptorSets(V.dev, 1, &wr, 0, 0);
            MC = (struct mesh *)VirtualAlloc(0, MESH_N * sizeof *MC, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            SROW = (uint32_t *)VirtualAlloc(0, SROW_MAX * 16, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        }
        sets[0] = V.dsl; sets[1] = V.ssl;
        plci.setLayoutCount = 2; plci.pSetLayouts = sets;
        plci.pushConstantRangeCount = 1; plci.pPushConstantRanges = &pr;
        CHECK(vkCreatePipelineLayout(V.dev, &plci, 0, &V.playout));
        smi.codeSize = sizeof render_vert_spv; smi.pCode = render_vert_spv;
        CHECK(vkCreateShaderModule(V.dev, &smi, 0, &V.vs));
        smi.codeSize = sizeof render_frag_spv; smi.pCode = render_frag_spv;
        CHECK(vkCreateShaderModule(V.dev, &smi, 0, &V.fs));
        smi.codeSize = sizeof skin_vert_spv; smi.pCode = skin_vert_spv;
        CHECK(vkCreateShaderModule(V.dev, &smi, 0, &V.svs));
        TX = (struct tex *)VirtualAlloc(0, NTEX * sizeof *TX, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        {
            static const unsigned int black_px = 0xff000000u;
            img_create(&black, 1, 1, COLOR_FMT, VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT);
            img_put(&black, 0, 0, 1, 1, &black_px);
        }
        img_create(&white, 1, 1, COLOR_FMT, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT);
        white_set = set_for(white.view);
        img_put(&white, 0, 0, 1, 1, &white_px);
        img_layout(&white, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        img_create(&V.rb, 1024, 1024, COLOR_FMT, VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT);
        img_create(&V.up, 1024, 1024, COLOR_FMT, VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT);
    }
    swapchain_make();
    submit(1, 0, 0);
    V.ok = 1;
    fp_leave(&fp);
    return 1;
fail:
    fp_leave(&fp);
    return 0;
}
