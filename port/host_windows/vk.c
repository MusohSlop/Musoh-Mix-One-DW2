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
#include <emmintrin.h>
#define VKFN_SURFACE(X)
#define SHOT_SEP "/"
#else
#include "host.h"
#include <stdio.h>
#include <stdlib.h>
#include <emmintrin.h>
#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#define VKFN_SURFACE(X) X(vkCreateWin32SurfaceKHR)
#define SHOT_SEP "\\"
#endif
#include "dw2_scene.h"
#include "pc_aa.h"
#include "aa_vert.h"
#include "aa_frag.h"
#include "render_vert.h"
#include "render_frag.h"
#include "table_frag.h"
#include "skin_vert.h"
#include "pose_comp.h"
#include "visibility.h"
#include "dw2_render.h"                /* (the tests' names, r_test) */

extern volatile LONG video_frames;   /* pictures shown (video.c; the status line) */

#define VKFN(X) \
    X(vkCmdResolveImage) X(vkGetPhysicalDeviceImageFormatProperties) \
    X(vkCreateComputePipelines) X(vkCmdDispatch) X(vkCmdDrawIndirect) \
    X(vkCreateInstance) X(vkEnumeratePhysicalDevices) X(vkGetPhysicalDeviceProperties) \
    X(vkGetPhysicalDeviceQueueFamilyProperties) X(vkGetPhysicalDeviceSurfaceSupportKHR) VKFN_SURFACE(X) \
    X(vkCreateDevice) X(vkGetDeviceQueue) X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR) \
    X(vkGetPhysicalDeviceSurfaceFormatsKHR) X(vkGetPhysicalDeviceSurfacePresentModesKHR) X(vkCreateSwapchainKHR) \
    X(vkDestroySwapchainKHR) X(vkGetSwapchainImagesKHR) X(vkAcquireNextImageKHR) X(vkQueuePresentKHR) \
    X(vkCreateCommandPool) X(vkAllocateCommandBuffers) X(vkBeginCommandBuffer) X(vkEndCommandBuffer) \
    X(vkCreateQueryPool) X(vkCmdResetQueryPool) X(vkCmdWriteTimestamp) X(vkGetQueryPoolResults) \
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
#define POSE_LIMIT 32768u
#define VIS_LIMIT 256u
#define RING_BYTES (96u << 20)
#define CROWD_RING (256u << 20)
static uint32_t ring_bytes = RING_BYTES;
#define NTGT 32
#define NTEX 16384                         /* (textures: their images share large memory blocks, img_create_tex) */
#define NPIPE 1536                         /* independent 1x, 2x and 4x rasterization states */
#define PIPE_AA 0x10000u                  /* aa.vert/frag, no vertex input or GS material */
#define PIPE_2X 0x20000u
#define PIPE_4X 0x40000u
#define COLOR_FMT VK_FORMAT_R8G8B8A8_UNORM
#define PIPE_SKIN 0x4000u                  /* a pipeline's key: skin.vert's (gpu_skin_draw) */
#define PIPE_ATEST 0x80000u                /* render.frag with its alpha test; without it nothing is discarded */
#define PIPE_TABLE 0x8000u                 /* render.frag's array of sampled images at set 2 */
#define SKIN_IMAGES 32u                    /* five bits in the row's unit word, matches render.frag */
#define SKIN_SETS 2048u                    /* persistent sets of SKIN_IMAGES, allocated on demand */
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
    int discrete;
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
    VkCommandBuffer prep[CBN];
    VkPipelineLayout pose_layout;
    VkPipeline pose_pipeline, visibility;
    int multidraw, new_mesh;
    uint32_t vis_count, vis_total;
    struct { uint32_t groups, push[28]; } vis[VIS_LIMIT];
    VkBuffer poses;
    VkDeviceMemory pose_mem;
    uint32_t pose_list, pose_count, pose_total, pose_batches, wrap_draws, stage_total;
    /* A dispatch contains any number of actors and at most one stage camera. */
    int has_stage;
    struct {
        uint32_t list, projected, pad[2];
        float change[4][4], az;
    } view;
    int compute_queue, wrap_tables;
    VkFence fence[CBN];
    VkQueryPool stamps;
    int verbose, timed, plain;
    unsigned scene_recent;
    uint32_t scene_field;
    long long cmd_wait_us;
    uint32_t stamp_bits;
    double stamp_period;
    int stamp_sent[CBN];
    unsigned int stamp_show[CBN];
    int cb_i, cb_busy[CBN], cb_bound;       /* cb_bound: the vertex buffer is bound in the open buffer */
    int cb_sset;                             /* the skinned batches' storage set (set 1) is bound in it */
    uint64_t cb_serial;                      /* a slot's previous command buffer has finished before reuse */
    VkDescriptorSet cb_table;
    VkSemaphore sem_acq[8], sem_done[16];
    int sem_i;
    VkBuffer ring, rbuf;
    VkDeviceMemory ring_mem, rbuf_mem;
    u8 *ring_map, *rbuf_map;
    uint32_t ring_pos, rbuf_size;
    uint64_t input_epoch, packed_epoch;
    uint32_t packed_count;
    uint32_t ring_begin, ring_safe, ring_first[CBN], ring_end[CBN];
    unsigned ring_wraps, ring_fences, mesh_loads, mesh_copies, image_bytes;
    long long ring_wait_us;
    /* Consecutive materials of a model usually share the same bone rows. Compare
       in normal RAM (the mapped transfer buffer can be write-combined). */
    uint32_t unit_at, unit_size;
    uint32_t unit_hits, unit_uploads;
    uint32_t rows_reused, rows_built, groups_reused;
    uint64_t unit_saved;
    u8 unit_copy[16384];
    VkDescriptorSetLayout dsl;
    VkDescriptorPool dpool;
    VkSampler sampler, aa_sampler;
    VkShaderModule aa_vs, aa_fs;
    unsigned int aa_modes, sample_key;
    int aa, want_aa, aa_reported;
    img filtered;                           /* FXAA output, never fed back into GS memory */
    VkPipelineLayout playout;
    VkShaderModule vs, fs, svs;              /* svs: skin.vert, the skinned batches' (gpu_skin_draw) */
    VkDescriptorSetLayout ssl;               /* set 1: the meshes and the ring as storage buffers */
    VkDescriptorPool spool;
    VkDescriptorSet sset;
    int tables;
    VkDescriptorSetLayout tsl;
    VkDescriptorPool tpool;
    VkShaderModule tfs;
    uint32_t table_draws, table_hits, table_writes, table_fallbacks;
    VkBuffer mbuf;                           /* the skinned batches' meshes, in the GPU's own memory */
    VkDeviceMemory mmem;
    struct { uint32_t key; VkPipeline p; } pipe[NPIPE];
    int npipe;
    img soft, rb, up;                        /* software pictures; read and write staging at the game's size */
    int scale, want_scale;                   /* the internal resolution: targets are this many times the GS's */
    int pad, want_pad;                       /* wide pictures: columns of the GS's pixels added on each side */
    volatile LONG shot;                      /* consecutive pictures requested by the capture tool */
    int sharp;
    /* the open render scope and the state set in it */
    int r_on, r_t, r_z;
    VkPipeline r_pipe;
    VkDescriptorSet r_set;
    int r_dynamic, r_test, r_write, r_fixed;
    VkCompareOp r_compare;
    VkRect2D r_scissor;
    int last_pipe;
    unsigned int shows;
    /* With vsync (FIFO) the swapchain queues the pictures it has not shown yet, up to all its images but one, and
       the game's thread runs on ahead of the screen by as many: a press is seen that much later. Where the device
       can say when a picture is on the screen, each picture waits until the one before it is (show). */
    int pwait;                               /* the device has present_id and present_wait */
    int sc_fifo;                             /* the swapchain waits for the refresh */
    int pwait_skip;                          /* pictures not to wait for after a wait timed out (a hidden window) */
    uint64_t present_id, sc_first_id;        /* the last picture's id; the first id of the swapchain */
} V;

#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
/* One reusable readback, submitted separately from the display blit.
   The drawing thread owns the command pool, queue and source image.
   Only the worker reads pixels. Another request can wait for the buffer. */
static volatile LONG shot_requested;
static struct {
    VkImage source;
    VkBuffer buffer;
    VkDeviceMemory memory;
    VkCommandBuffer cb;
    VkFence fence;
    u8 *map;
    uint32_t capacity;
    int w, h;
    HANDLE done;
} shot;
static void shot_submit(const img *src, int x, int y, int w, int h);
#endif

/* pad: columns of the GS's pixels the image has on each side of the target's own w (wide pictures) */
static struct tgt {
    int used, w, h, ymul, pad;
    img i, multi;
    VkDescriptorSet set;
    /* Only readbacks, copies, presentation and uploads need the single-sample colour. */
    int resolve, reload, scene, presented;
} T[NTGT];
static img black;
/* hi: the texture at the internal resolution, while hires (a piece of the screen was copied into it) */
static struct tex { int used, w, h, hires, alpha; img i, hi; VkDescriptorSet set, hset; } *TX;   /* alpha: no texel's is lower */
static VkDescriptorSet set_alloc(void);
static void set_image(VkDescriptorSet s, VkImageView view, VkSampler sampler);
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

/* Optional AA attachments can fail without taking down the running game. */
static VkResult img_try(img *i, int w, int h, VkFormat fmt, VkImageUsageFlags usage, VkSampleCountFlagBits samples)
{
    VkImageCreateInfo ci = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    VkImageViewCreateInfo vi = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
    VkMemoryRequirements mr;
    VkMemoryAllocateInfo ai = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    VkResult result;
    memset(i, 0, sizeof *i);
    ci.imageType = VK_IMAGE_TYPE_2D;
    ci.format = fmt;
    ci.extent.width = (uint32_t)w; ci.extent.height = (uint32_t)h; ci.extent.depth = 1;
    ci.mipLevels = 1; ci.arrayLayers = 1;
    ci.samples = samples;
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = usage;
    ci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    if ((result = vkCreateImage(V.dev, &ci, 0, &i->im)) != VK_SUCCESS) {
        memset(i, 0, sizeof *i);
        return result;
    }
    vkGetImageMemoryRequirements(V.dev, i->im, &mr);
    ai.allocationSize = mr.size;
    ai.memoryTypeIndex = mem_type(mr.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if ((result = vkAllocateMemory(V.dev, &ai, 0, &i->mem)) != VK_SUCCESS) {
        i->mem = VK_NULL_HANDLE;
        goto failed;
    }
    if ((result = vkBindImageMemory(V.dev, i->im, i->mem, 0)) != VK_SUCCESS) goto failed;
    i->depth = fmt == DEPTH_FMT;
    vi.image = i->im;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = fmt;
    vi.subresourceRange.aspectMask = i->depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    vi.subresourceRange.levelCount = 1; vi.subresourceRange.layerCount = 1;
    if (usage & (VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                 VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT)) {
        if ((result = vkCreateImageView(V.dev, &vi, 0, &i->view)) != VK_SUCCESS) goto failed;
    }
    i->lay = VK_IMAGE_LAYOUT_UNDEFINED;
    i->fmt = fmt; i->w = w; i->h = h;
    return VK_SUCCESS;
failed:
    if (i->im) vkDestroyImage(V.dev, i->im, 0);
    if (i->mem) vkFreeMemory(V.dev, i->mem, 0);
    memset(i, 0, sizeof *i);
    return result;
}

static void img_create(img *i, int w, int h, VkFormat fmt, VkImageUsageFlags usage)
{
    CHECK(img_try(i, w, h, fmt, usage, VK_SAMPLE_COUNT_1_BIT));
}

static void img_destroy(img *i)
{
    if (!i->im)
        return;
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
    /* An immediate resize or screen change can retire the source before
       another draw submission. Only wait for the copy, never PNG encoding. */
    if (shot.source == i->im) {
        CHECK(vkWaitForFences(V.dev, 1, &shot.fence, VK_TRUE, UINT64_MAX));
        shot.source = VK_NULL_HANDLE;
    }
#endif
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

/* A field can use the same terrain and mesh tables five times. Reserve
   two large matching ranges only on discrete adapters where both fit.
   Try the output first so a failed upload mapping can drop both buffers
   before we create the ordinary 96 MiB pair. */
static int pose_buffer(uint32_t bytes)
{
    VkBufferCreateInfo b = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
    VkMemoryRequirements mr;
    VkMemoryAllocateInfo a = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    b.size = bytes;
    b.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT;
#ifdef DW2_POSE_READBACK_TEST
    b.usage |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
#endif
    if (vkCreateBuffer(V.dev, &b, 0, &V.poses) != VK_SUCCESS) {
        V.poses = VK_NULL_HANDLE;
        return 0;
    }
    vkGetBufferMemoryRequirements(V.dev, V.poses, &mr);
    a.allocationSize = mr.size;
    a.memoryTypeIndex = mem_type(mr.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (vkAllocateMemory(V.dev, &a, 0, &V.pose_mem) == VK_SUCCESS) {
        if (vkBindBufferMemory(V.dev, V.poses, V.pose_mem, 0) == VK_SUCCESS) return 1;
        vkFreeMemory(V.dev, V.pose_mem, 0);
    }
    vkDestroyBuffer(V.dev, V.poses, 0);
    V.poses = VK_NULL_HANDLE;
    V.pose_mem = VK_NULL_HANDLE;
    return 0;
}

static int try_buf_create(VkBuffer *b, VkDeviceMemory *m, u8 **map, uint32_t size, VkBufferUsageFlags usage)
{
    VkBufferCreateInfo ci = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
    VkMemoryRequirements mr;
    VkMemoryAllocateInfo ai = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    void *p;
    ci.size = size;
    ci.usage = usage;
    if (b == &V.ring && size == CROWD_RING) {
        if (vkCreateBuffer(V.dev, &ci, 0, b) != VK_SUCCESS) return 0;
    } else CHECK(vkCreateBuffer(V.dev, &ci, 0, b));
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
    /* Vertex and compute shaders revisit the row table and compact inputs
       across views. Prefer a directly writable device heap on discrete
       adapters with a large mapping. Leave small apertures and all CPU
       readbacks alone. Binding follows a successful allocation and map
       so either failure can fall back to ordinary coherent memory. */
    if (b == &V.ring && V.discrete && sizeof(void *) == 8) {
        VkMemoryPropertyFlags need = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT |
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
        VkMemoryAllocateInfo local = ai;
        uint32_t i;
        for (i = 0; i < V.memp.memoryTypeCount; ++i) {
            VkMemoryType type = V.memp.memoryTypes[i];
            if (!(mr.memoryTypeBits & (1u << i)) || (type.propertyFlags & need) != need ||
                V.memp.memoryHeaps[type.heapIndex].size < (size == CROWD_RING ? (8ull << 30) : (1ull << 30))) continue;
            local.memoryTypeIndex = i;
            if (vkAllocateMemory(V.dev, &local, 0, m) != VK_SUCCESS) continue;
            if (vkMapMemory(V.dev, *m, 0, VK_WHOLE_SIZE, 0, &p) == VK_SUCCESS) {
                if (vkBindBufferMemory(V.dev, *b, *m, 0) == VK_SUCCESS) {
                    *map = p;
                    ring_bytes = size;
                    host_log("vulkan: device-local upload ring, type %u, %u MiB", i, size >> 20);
                    return 1;
                }
                /* Freeing the allocation also unmaps it. */
            }
            vkFreeMemory(V.dev, *m, 0);
        }
        if (size == CROWD_RING) {
            vkDestroyBuffer(V.dev, *b, 0);
            return 0;
        }
        host_log("vulkan: standard upload ring, type %u", ai.memoryTypeIndex);
    }
    CHECK(vkAllocateMemory(V.dev, &ai, 0, m));
    CHECK(vkBindBufferMemory(V.dev, *b, *m, 0));
    CHECK(vkMapMemory(V.dev, *m, 0, VK_WHOLE_SIZE, 0, &p));
    *map = p;
    return 1;
}

static void buf_create(VkBuffer *b, VkDeviceMemory *m, u8 **map, uint32_t size, VkBufferUsageFlags usage)
{
    if (try_buf_create(b, m, map, size, usage)) return;
    /* Only the optional large upload allocation can fail softly. */
    vkDestroyBuffer(V.dev, V.poses, 0);
    vkFreeMemory(V.dev, V.pose_mem, 0);
    V.poses = VK_NULL_HANDLE;
    V.pose_mem = VK_NULL_HANDLE;
    try_buf_create(b, m, map, RING_BYTES, usage);
}

/* ---------------------------------------------------------------- the command stream */

static void render_end(void)
{
    if (V.r_on) {
        vkCmdEndRendering(V.cur);
        V.r_on = 0;
    }
}

static VkSampleCountFlagBits samples_for(uint32_t key);
/* What the renderer holds on the GPU, in MB, logged when it changes: the targets (with their multisampled images),
   the textures' copies at the internal resolution (screen pieces copied into textures, gpu_texture_copy) and the
   blocks the decoded textures share. */
static void gpu_memory_log(void)
{
    static unsigned last[5];
    unsigned now[5] = { 0, 0, 0, 0, 0 };
    unsigned long long tb = 0, hb = 0;
    int i;
    for (i = 0; i < NTGT; i++)
        if (T[i].used) {
            tb += (unsigned long long)T[i].i.w * (unsigned)T[i].i.h * 4u;
            if (T[i].multi.im)
                tb += (unsigned long long)T[i].multi.w * (unsigned)T[i].multi.h * 4u * (unsigned)samples_for(V.sample_key);
        }
    for (i = 0; i < ntx; i++)
        if (TX[i].hi.im) {
            hb += (unsigned long long)TX[i].hi.w * (unsigned)TX[i].hi.h * 4u;
            now[2]++;
            if (!TX[i].used || !TX[i].hires)
                now[3]++;
        }
    now[0] = (unsigned)(tb >> 20);
    now[1] = (unsigned)(hb >> 20);
    now[4] = (unsigned)ntex_blocks * (TEX_BLOCK >> 20);
    if (memcmp(now, last, sizeof now)) {
        host_log("vulkan: GPU memory: targets %u MB, textures' screen copies %u MB (%u, %u of them idle), texture blocks %u MB",
                 now[0], now[1], now[2], now[3], now[4]);
        memcpy(last, now, sizeof now);
    }
}

/* Use the normal command-buffer fence, never wait for a query. Buffers are
   recycled in submit order. Sum all submitted work up to each present, even
   when an upload or readback split the image across several submissions. */
static void gpu_measure(int k)
{
    static double frame, sum, peak;
    static int count, late, missing, bad, over240;
    uint64_t pair[2];
    if (!V.stamp_sent[k])
        return;
    V.stamp_sent[k] = 0;
    if (vkGetQueryPoolResults(V.dev, V.stamps, 2 * k, 2, sizeof pair, pair, sizeof pair[0],
                              VK_QUERY_RESULT_64_BIT) == VK_SUCCESS) {
        uint64_t mask = UINT64_MAX >> (64 - V.stamp_bits);
        frame += ((pair[1] - pair[0]) & mask) * V.stamp_period / 1000000.0;
    } else {
        bad = 1;
    }
    if (!V.stamp_show[k])
        return;
    if (bad) {
        missing++;
    } else {
        sum += frame;
        if (frame > peak) peak = frame;
        if (frame > 1000.0 / 60.0) late++;
        if (frame > 1000.0 / 240.0) over240++;
    }
    bad = 0;
    frame = 0;
    if (++count >= (V.verbose ? 60 : V.scene_recent ? 24 : 86)) {   /* (86: every 600 shows of ordinary play) */
        int valid = count - missing;
        host_log("vulkan: GPU timestamps through show %u, %d valid, %d missing, mean %u us, peak %u us, %d over 16.67 ms, %d over 4.17 ms",
                 V.stamp_show[k], valid, missing, valid ? (unsigned)(sum * 1000 / valid) : 0, (unsigned)(peak * 1000), late, over240);
        sum = peak = 0;
        count = late = missing = over240 = 0;
    }
}

static VkCommandBuffer cmd(void)
{
    if (!V.cur) {
        VkCommandBufferBeginInfo bi = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
        int k = V.cb_i = (V.cb_i + 1) % CBN;
        if (V.cb_busy[k]) {
            long long start = V.scene_recent ? host_now_us() : 0;
            CHECK(vkWaitForFences(V.dev, 1, &V.fence[k], VK_TRUE, UINT64_MAX));
            if (V.scene_recent) V.cmd_wait_us += host_now_us() - start;
            V.cb_busy[k] = 0;
        }
        if (V.stamps)
            gpu_measure(k);
        CHECK(vkResetFences(V.dev, 1, &V.fence[k]));
        CHECK(vkResetCommandBuffer(V.cb[k], 0));
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        CHECK(vkBeginCommandBuffer(V.cb[k], &bi));
        if (V.timed && !V.pose_pipeline) {
            vkCmdResetQueryPool(V.cb[k], V.stamps, 2 * k, 2);
            vkCmdWriteTimestamp(V.cb[k], VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, V.stamps, 2 * k);
        }
        V.cur = V.cb[k];
        V.cb_bound = 0;
        V.cb_sset = 0;
        V.cb_serial++;
        V.cb_table = 0;
    }
    return V.cur;
}

/* All inputs are immutable host writes to this recording's ring interval.
   Dispatch once before its graphics commands, under the very same fence.
   The output mirrors the reserved interval and cannot outlive that fence. */
static void pose_prepare(int k)
{
    VkCommandBuffer cb = V.prep[k];
    VkCommandBufferBeginInfo begin = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
    VkMemoryBarrier b = { VK_STRUCTURE_TYPE_MEMORY_BARRIER };
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    CHECK(vkResetCommandBuffer(cb, 0));
    CHECK(vkBeginCommandBuffer(cb, &begin));
    if (V.timed) {
        vkCmdResetQueryPool(cb, V.stamps, 2 * k, 2);
        vkCmdWriteTimestamp(cb, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, V.stamps, 2 * k);
    }
    if (!V.pose_count) {
        CHECK(vkEndCommandBuffer(cb));
        return;
    }
    vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_COMPUTE, V.pose_pipeline);
    vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_COMPUTE, V.pose_layout, 0, 1, &V.sset, 0, 0);
    V.view.list = V.pose_list;
    vkCmdPushConstants(cb, V.pose_layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof V.view, &V.view);
    vkCmdDispatch(cb, V.pose_count, 1, 1);
    if (V.vis_count) {
        uint32_t i;
        /* A pose is also a visibility input. Only meshes uploaded in
           earlier submissions qualify, with no CPU fence or readback. */
        b.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
        b.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
        vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT,
                             VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, 0, 1, &b, 0, 0, 0, 0);
        vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_COMPUTE, V.visibility);
        for (i = 0; i < V.vis_count; i++) {
            vkCmdPushConstants(cb, V.pose_layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof V.vis[i].push, V.vis[i].push);
            vkCmdDispatch(cb, V.vis[i].groups, 1, 1);
        }
        V.vis_total += V.vis_count;
        V.vis_count = 0;
    }
    b.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
    b.dstAccessMask = VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_INDIRECT_COMMAND_READ_BIT;
    vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                         VK_PIPELINE_STAGE_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT,
                         0, 1, &b, 0, 0, 0, 0);
    CHECK(vkEndCommandBuffer(cb));
    V.pose_total += V.pose_count;
    V.pose_batches++;
    V.pose_count = 0;
}

/* send what is recorded; wait: until the GPU has done it */
static void submit(int wait, VkSemaphore after, VkSemaphore signal)
{
    VkSubmitInfo si = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    VkCommandBuffer buffers[2];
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
    if (V.timed) {
        vkCmdWriteTimestamp(V.cur, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, V.stamps, 2 * k + 1);
        V.stamp_sent[k] = 1;
        V.stamp_show[k] = signal ? V.shows + 1 : 0;
    }
    CHECK(vkEndCommandBuffer(V.cur));
    if (V.pose_count || (V.timed && V.pose_pipeline)) {
        pose_prepare(k);
        buffers[si.commandBufferCount++] = V.prep[k];
    }
    buffers[si.commandBufferCount++] = V.cur;
    si.pCommandBuffers = buffers;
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
    V.ring_first[k] = V.ring_begin;
    V.ring_end[k] = V.ring_begin = V.ring_pos;
    V.has_stage = V.view.projected = 0;
    V.unit_size = 0;  /* the next recording must own every ring range it reads */
    V.new_mesh = 0;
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

/* Called just after the picture's submission. Leave room for the next picture
   without a mid-pass submit (33.3 MiB on entry, up to 20.8 MiB in the crowd).
   Larger pictures can still wrap in ring_alloc. No storage is retired here. */
static int ring_next_picture(void)
{
    if (V.scene_recent && ring_bytes == CROWD_RING && V.ring_pos < ring_bytes)
        return 0;                     /* the next field chooses the boundary */
    if (V.ring_pos <= ring_bytes - (40u << 20))
        return 0;
    V.ring_pos = V.ring_begin = V.ring_safe = 0;
    V.input_epoch++;
    return 1;
}

/* Each recording owns one contiguous interval. Only submissions from the
   previous lap can be ahead of the cursor, so cache the next live boundary.
   A wrap should not wait for the tail we just sent when we need the head. */
static void ring_reserve(uint32_t end)
{
    uint32_t safe = ring_bytes;
    int j;
    for (j = 0; j < CBN; j++) {
        if (!V.cb_busy[j] || V.ring_end[j] <= V.ring_pos || V.ring_first[j] == V.ring_end[j])
            continue;
        if (V.ring_first[j] < end) {
            long long start = V.verbose || V.scene_recent ? host_now_us() : 0;
            CHECK(vkWaitForFences(V.dev, 1, &V.fence[j], VK_TRUE, UINT64_MAX));
            V.cb_busy[j] = 0;
            V.ring_fences++;
            if (V.verbose || V.scene_recent) V.ring_wait_us += host_now_us() - start;
        } else if (V.ring_first[j] < safe)
            safe = V.ring_first[j];
    }
    V.ring_safe = safe;
}

static uint32_t ring_alloc(uint32_t size, uint32_t align)
{
    uint32_t at = (V.ring_pos + align - 1) / align * align;
    if (size > ring_bytes)
        host_fatal("vulkan: %u bytes do not fit the transfer ring", size);
    if (at + size > ring_bytes) {
        submit(0, 0, 0);
        V.ring_pos = V.ring_begin = V.ring_safe = 0;
        V.input_epoch++;
        V.ring_wraps++;
        at = 0;
    }
    if (at + size > V.ring_safe)
        ring_reserve(at + size);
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
    V.image_bytes += (uint32_t)(w * h) * 4;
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

static void copy_rectangle(VkCommandBuffer cb, const img *i, int x, int y, int w, int h, VkBuffer dst)
{
    VkBufferImageCopy r = { 0 };
    r.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    r.imageSubresource.layerCount = 1;
    r.imageOffset.x = x; r.imageOffset.y = y;
    r.imageExtent.width = (uint32_t)w; r.imageExtent.height = (uint32_t)h; r.imageExtent.depth = 1;
    vkCmdCopyImageToBuffer(cb, i->im, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst, 1, &r);
}

/* an image's rectangle into the read buffer; the caller submits and waits */
static void img_get(img *i, int x, int y, int w, int h)
{
    if ((uint32_t)(w * h * 4) > V.rbuf_size) {
        submit(1, 0, 0);
        vkDestroyBuffer(V.dev, V.rbuf, 0);
        vkFreeMemory(V.dev, V.rbuf_mem, 0);
        V.rbuf_size = (uint32_t)(w * h * 4);
        buf_create(&V.rbuf, &V.rbuf_mem, &V.rbuf_map, V.rbuf_size, VK_BUFFER_USAGE_TRANSFER_DST_BIT);
    }
    img_layout(i, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    copy_rectangle(cmd(), i, x, y, w, h, V.rbuf);
    {   /* (the copy's writes made visible to the host's reads after the fence, as shot_submit does) */
        VkMemoryBarrier b = { VK_STRUCTURE_TYPE_MEMORY_BARRIER };
        b.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        b.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
        vkCmdPipelineBarrier(cmd(), VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_HOST_BIT, 0, 1, &b, 0, 0, 0, 0);
    }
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
            if (old) {                       /* (the refused call retired it: it cannot be handed on again) */
                vkDestroySwapchainKHR(V.dev, old, 0);
                old = 0;
                ci.oldSwapchain = 0;
            }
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

void video_post_shot(void *job);

/* the rectangle of an image into the window: the largest 4:3 shape that fits, black around it */
/* Keep the same limit on pending presents. Wait for picture N-1 before
   submitting picture N+1, so we can record its draws while N is queued.
   A replacement swapchain starts its own sequence. */
static void present_limit(uint64_t id)
{
    if (!V.pwait || !V.sc_fifo || !V.sc || V.sc_stale || id <= V.sc_first_id)
        return;
    if (V.pwait_skip > 0) {
        V.pwait_skip--;
    } else {
        /* This is an optional latency limit. The swapchain still enforces
           FIFO and ownership. A 34 ms timeout here used to block eight
           native views. Give the check at most a quarter slot in battle. */
        uint64_t timeout = 34000000ull;
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
        if (V.scene_recent) timeout = 1000000000ull / (240 * 4);
#endif
        VkResult w = vkWaitForPresentKHR(V.dev, V.sc, id - 1, timeout);
        /* A picture that is merely late (the GPU slower than the display, e.g. x6 with MSAA 4x on a 60 Hz
           4K screen) is still waited for: giving up for 60 pictures let the presents queue up to the
           swapchain's depth, which is what the player feels as input lag. Only a picture that never comes
           (a hidden window) turns the wait off for a while. */
        if (w == VK_TIMEOUT && timeout >= 34000000ull)
            w = vkWaitForPresentKHR(V.dev, V.sc, id - 1, 100000000ull);
        if (w == VK_TIMEOUT)
            V.pwait_skip = timeout < 34000000ull ? 1 : 60;
        else if (w < 0 && w != VK_ERROR_OUT_OF_DATE_KHR && w != VK_ERROR_SURFACE_LOST_KHR &&
                 w != VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT) {
            host_log("vulkan: waiting for a picture to be shown failed (%d); pictures no longer wait", (int)w);
            V.pwait = 0;
        }
    }
}

static VkResult queue_present(VkQueue queue, VkSwapchainKHR chain, VkSemaphore done, uint32_t idx, uint64_t id)
{
    VkPresentInfoKHR pi = { VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
    VkPresentIdKHR pid = { VK_STRUCTURE_TYPE_PRESENT_ID_KHR };
    pi.waitSemaphoreCount = 1;
    pi.pWaitSemaphores = &done;
    pi.swapchainCount = 1;
    pi.pSwapchains = &chain;
    pi.pImageIndices = &idx;
    if (id) {
        pid.swapchainCount = 1;
        pid.pPresentIds = &id;
        pi.pNext = &pid;
    }
    return vkQueuePresentKHR(queue, &pi);
}

static void present_result(VkResult r)
{
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR || r == VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT ||
        r == VK_ERROR_SURFACE_LOST_KHR)
        V.sc_stale = 1;
    else if (r < 0)
        host_fatal("vulkan: present failed (%d)", (int)r);
}

#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
/* The game must supply a new snapshot every field to sustain the
   4.17 ms display clock. Give the producer and both display threads
   one priority step. Only the presentation worker is dedicated to
   this mode, so undo the other changes when capture ends. */
extern HANDLE host_game_thread;
static int scene_priority, game_priority;
static int raise_scene_priority(HANDLE thread)
{
    return thread && GetThreadPriority(thread) == THREAD_PRIORITY_NORMAL &&
           SetThreadPriority(thread, THREAD_PRIORITY_ABOVE_NORMAL);
}

static void restore_scene_priority(HANDLE thread, int *changed)
{
    if (*changed && GetThreadPriority(thread) == THREAD_PRIORITY_ABOVE_NORMAL)
        SetThreadPriority(thread, THREAD_PRIORITY_NORMAL);
    *changed = 0;
}

/* Measure CPU time over the same block as the presentation totals.
   These are coarse counters. Never sample or log inside a draw loop. */
static void scene_cpu_sample(int report)
{
    static uint64_t total0, idle0, game0, draw0;
    static long long start;
    FILETIME idle, kernel, user, c, e, gk, gu, dk, du;
    long long now = host_now_us();
    if (!host_game_thread || !GetSystemTimes(&idle, &kernel, &user) ||
        !GetThreadTimes(host_game_thread, &c, &e, &gk, &gu) ||
        !GetThreadTimes(GetCurrentThread(), &c, &e, &dk, &du)) {
        start = 0;
        return;
    }
    uint64_t total = host_time_count(kernel) + host_time_count(user);
    uint64_t rest = host_time_count(idle);
    uint64_t game = host_time_count(gk) + host_time_count(gu);
    uint64_t draw = host_time_count(dk) + host_time_count(du);
    if (report && start && now > start && total > total0 && rest - idle0 <= total - total0 &&
        game >= game0 && draw >= draw0) {
        uint64_t elapsed = total - total0;
        unsigned busy = (unsigned)((100 * (elapsed - (rest - idle0)) + elapsed / 2) / elapsed);
        host_log("vulkan: CPU through show %u, system %u%% busy, game %llu us, drawing %llu us in %lld us",
                 V.shows, busy, (unsigned long long)((game - game0) / 10),
                 (unsigned long long)((draw - draw0) / 10), now - start);
    }
    total0 = total; idle0 = rest; game0 = game; draw0 = draw; start = now;
}

/* One outstanding present. A second queue in the same family keeps
   vkQueuePresentKHR off the thread recording and submitting the next
   view. Only the drawing thread owns acquisition and swapchain changes.
   The two events transfer this slot and its result back and forth. */
static struct {
    VkQueue queue;
    HANDLE ready, finished;
    int pending;
    VkSwapchainKHR chain;
    VkSemaphore done;
    uint32_t image;
    uint64_t id;
    VkResult result;
    long long start, end;
} presenter;

static DWORD WINAPI present_worker(void *arg)
{
    (void)arg;
    raise_scene_priority(GetCurrentThread());
    for (;;) {
        if (WaitForSingleObject(presenter.ready, INFINITE) != WAIT_OBJECT_0)
            host_fatal("vulkan: presentation worker wait failed");
        presenter.start = host_now_us();
        presenter.result = queue_present(presenter.queue, presenter.chain, presenter.done, presenter.image, presenter.id);
        presenter.end = host_now_us();
        SetEvent(presenter.finished);
    }
    return 0;
}

static void start_presenter(void)
{
    HANDLE thread = 0;
    vkGetDeviceQueue(V.dev, V.qf, 1, &presenter.queue);
    presenter.ready = CreateEventW(0, FALSE, FALSE, 0);
    presenter.finished = CreateEventW(0, FALSE, FALSE, 0);
    if (presenter.ready && presenter.finished)
        thread = CreateThread(0, 0, present_worker, 0, 0, 0);
    if (thread) {
        CloseHandle(thread);
        host_log("vulkan: separate presentation queue, one outstanding call");
    } else {
        if (presenter.ready) CloseHandle(presenter.ready);
        if (presenter.finished) CloseHandle(presenter.finished);
        presenter.queue = 0;
    }
}

static void finish_present(void)
{
    static long long last, elapsed, peak, driver;
    static unsigned shows, count, slow;
    if (!presenter.pending) {
        last = 0;
        return;
    }
    if (WaitForSingleObject(presenter.finished, INFINITE) != WAIT_OBJECT_0)
        host_fatal("vulkan: presentation completion wait failed");
    presenter.pending = 0;
    present_result(presenter.result);
    /* Compare return times separately from the drawing thread's handoff
       times. Neither clock measures scanout. */
    if (last) {
        long long gap = presenter.end - last;
        elapsed += gap;
        ++count;
        if (gap > 5000) ++slow;
        if (gap > peak) peak = gap;
    }
    last = presenter.end;
    driver += last - presenter.start;
    if (++shows == 120) {
        host_log("vulkan: present returns through show %u, %u intervals in %lld us, %u gaps over 5 ms, peak %lld us, mean driver %lld us",
                 V.shows, count, elapsed, slow, peak, driver / shows);
        shows = count = slow = 0;
        elapsed = peak = driver = 0;
    }
}
#endif

/* (aw : ah is the shape the rectangle has on the screen) */
static void show(img *src, int sx, int sy, int sw, int sh, int aw, int ah)
{
    VkImageSubresourceRange all = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
    VkImageMemoryBarrier b = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER };
    VkClearColorValue black = { { 0, 0, 0, 1 } };
    uint64_t id = 0;
    VkSemaphore acq, done;
    VkQueue present_q = V.q;
    uint32_t idx = 0;
    int cw, ch, dw, dh, dx, dy, tries;
    static int overlap = -1;
    static long long last;
    long long start = 0, ready = 0, acquired = 0, submitted = 0, finish = 0;
    VkResult r;
    if (V.shot > 0) {                        /* the picture as drawn, before the window's scaling */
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
            video_post_shot(px);
        }
    }
    if (V.want_excl && V.no_excl && V.excl_fails && V.excl_fails < 4 && host_now_us() > V.excl_again) {
        V.no_excl = 0;
        V.sc_stale = 1;
    }
    if (overlap < 0) {
        char opt[4];
        overlap = sizeof(void *) == 8 &&
                  (GetEnvironmentVariableA("DW2_OVERLAP", opt, sizeof opt) != 1 || opt[0] != '0');
    }
    int profile = V.verbose || V.scene_recent;
    if (profile) start = host_now_us();
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
    /* Before acquire, present_wait, or destruction of the old chain. */
    finish_present();
    if (presenter.queue) present_q = presenter.queue;
#endif
    if (overlap) present_limit(V.present_id);
    if (profile) ready = host_now_us();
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
    if (profile) acquired = host_now_us();
    /* The next acquire of this image retires its previous present
       wait before this semaphore can be signalled again. */
    done = V.sem_done[idx];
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
    if (profile) submitted = host_now_us();
    if (V.pwait) id = ++V.present_id;
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
    if (presenter.queue && overlap && V.scene_recent) {
        presenter.chain = V.sc;
        presenter.done = done;
        presenter.image = idx;
        presenter.id = id;
        presenter.pending = 1;
        SetEvent(presenter.ready);
    } else
#endif
    {
        r = queue_present(present_q, V.sc, done, idx, id);
        present_result(r);
        if (!overlap && r == VK_SUCCESS) present_limit(id);
    }
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
    /* The blit left the full-size source in TRANSFER_SRC. Signal the
       window image first so displaying it never depends on the readback. */
    if (shot_requested) shot_submit(src, sx, sy, sw, sh);
#endif
    V.shows++;
    if (V.shows % 600 == 0)
        gpu_memory_log();
    /* Measure complete show intervals, rotating across the four camera
       phases. Query results are read only on the usual fence retirement.
       Keep per-show logging exclusive to explicit profiling. */
    V.timed = V.stamps && (V.verbose || V.shows % 7 == 0);
    if (ring_next_picture() && V.verbose)
        host_log("vulkan: ring restarted after show %u", V.shows);
    if (profile) finish = host_now_us();
    if (V.scene_recent) {
        static long long prior, acquire, present, send, ring, commands, peak, elapsed, before;
        static unsigned n, slow, gaps, previous;
        int consecutive = last && V.shows == previous + 1;
        long long gap = consecutive ? finish - last : 0;
        previous = V.shows;
        if (consecutive) {
            ++gaps;
            elapsed += gap;
        }
        prior += ready - start;
        acquire += acquired - ready;
        send += submitted - acquired;
        present += finish - submitted;
        ring += V.ring_wait_us;
        commands += V.cmd_wait_us;
        if (gap > peak) {
            peak = gap;
            before = start - last;
        }
        if (gap > 5000) ++slow;
        if (++n == 120) {
            host_log("vulkan: 240 mode through show %u, 120 shows, %u gaps over 5 ms, peak %lld us, mean us prior %lld acquire %lld submit %lld present %lld ring fence %lld command fence %lld, %u intervals in %lld us, before peak %lld us",
                     V.shows, slow, peak, prior/n, acquire/n, send/n, present/n, ring/n, commands/n,
                     gaps, elapsed, before);
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
            scene_cpu_sample(1);
#endif
            n = slow = gaps = 0;
            prior = acquire = present = send = ring = commands = peak = elapsed = before = 0;
        }
        V.scene_recent--;
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
        if (!V.scene_recent) {
            restore_scene_priority(GetCurrentThread(), &scene_priority);
            restore_scene_priority(host_game_thread, &game_priority);
        }
#endif
    }
    if (V.verbose) {
        if (last && finish - last >= 20000)
            host_log("vulkan: slow show %u, gap %lld us, before show %lld, prior present %lld, acquire %lld, submit %lld, present %lld",
                     V.shows, finish - last, start - last, ready - start, acquired - ready,
                     submitted - acquired, finish - submitted);
        if (V.ring_wraps || V.mesh_loads || V.image_bytes >= (1u << 20) || (last && finish - last >= 20000))
            host_log("vulkan: uploads show %u, wraps %u, ring fences %u in %lld us, meshes %u in %u copies, images %u KiB",
                     V.shows, V.ring_wraps, V.ring_fences, V.ring_wait_us, V.mesh_loads, V.mesh_copies, V.image_bytes >> 10);
        V.ring_wraps = V.ring_fences = V.mesh_loads = V.mesh_copies = V.image_bytes = 0;
    }
    V.cmd_wait_us = V.ring_wait_us = 0;
    last = finish;
    if (V.shows % 300 == 0) {
        if (V.rows_built && V.verbose)
            host_log("vulkan: 300 shows, GPU skin rows reused %u in %u draws, built %u",
                     V.rows_reused, V.groups_reused, V.rows_built);
        if (V.verbose && (V.pose_total || V.wrap_draws))
            host_log("vulkan: 300 shows, %u input blocks in %u compute batches, %u mixed-wrap draws, %u indirect spans",
                     V.pose_total, V.pose_batches, V.wrap_draws, V.vis_total);
        if (V.verbose && V.stage_total)
            host_log("vulkan: 300 shows, %u GPU stage batches", V.stage_total);
        V.pose_total = V.pose_batches = V.wrap_draws = V.vis_total = V.stage_total = 0;
        V.rows_reused = V.rows_built = V.groups_reused = 0;
        if (V.unit_hits + V.unit_uploads && V.verbose)
            host_log("vulkan: 300 shows, skin blocks reused %u, uploaded %u, %llu KiB of ring writes avoided",
                     V.unit_hits, V.unit_uploads, (unsigned long long)(V.unit_saved >> 10));
        V.unit_hits = V.unit_uploads = 0;
        V.unit_saved = 0;
        if (V.tables && V.verbose)
            host_log("vulkan: 300 shows, multi-texture draws %u, table hits %u, updates %u, split groups %u",
                     V.table_draws, V.table_hits, V.table_writes, V.table_fallbacks);
        V.table_draws = V.table_hits = V.table_writes = V.table_fallbacks = 0;
    }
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
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
    if (burst == 1) {
        InterlockedExchange(&shot_requested, 1);
        return;
    }
#endif
    V.shot = burst;    /* explicit bursts must capture consecutive pictures */
}
int vk_scale(void) { return V.want_scale; }
void vk_set_pad(int p) { V.want_pad = p < 0 ? 0 : p > 640 ? 640 : p; }
int vk_pad(void) { return V.pad; }
void vk_set_scale(int s) { V.want_scale = s < 1 ? 1 : s > 12 ? 12 : s; }

/* ---------------------------------------------------------------- render targets */

/* Only multisample the colour and depth used by GS drawing. There is one
   single-sample image for every target just as in Off mode. Resolve on demand,
   not when an upload, ring wrap or a change of depth buffer ends a render pass. */
#define AA_COLOR_USAGE (VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT)
#define AA_DEPTH_USAGE (VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT)

static VkSampleCountFlagBits samples_for(uint32_t key)
{
    return key & PIPE_4X ? VK_SAMPLE_COUNT_4_BIT : key & PIPE_2X ? VK_SAMPLE_COUNT_2_BIT : VK_SAMPLE_COUNT_1_BIT;
}

static unsigned int aa_modes(const VkPhysicalDeviceLimits *limits)
{
    VkImageFormatProperties color, depth;
    unsigned int have = (1u << DW2_AA_OFF) | (1u << DW2_AA_FXAA);
    if (vkGetPhysicalDeviceImageFormatProperties(V.pd, COLOR_FMT, VK_IMAGE_TYPE_2D, VK_IMAGE_TILING_OPTIMAL,
                                                AA_COLOR_USAGE, 0, &color) == VK_SUCCESS &&
        vkGetPhysicalDeviceImageFormatProperties(V.pd, DEPTH_FMT, VK_IMAGE_TYPE_2D, VK_IMAGE_TILING_OPTIMAL,
                                                AA_DEPTH_USAGE, 0, &depth) == VK_SUCCESS) {
        VkSampleCountFlags both = color.sampleCounts & depth.sampleCounts &
            limits->framebufferColorSampleCounts & limits->framebufferDepthSampleCounts;
        if (both & VK_SAMPLE_COUNT_2_BIT) have |= 1u << DW2_AA_MSAA2;
        if (both & VK_SAMPLE_COUNT_4_BIT) have |= 1u << DW2_AA_MSAA4;
    }
    return have;
}

/* The multisampled picture into the plain one: the pixels x, y, w x h of the internal resolution. A part leaves the
   target marked, so whatever needs the rest still resolves it. The title's crystals each copy a small piece of the
   screen, some 15 a picture: at 21:9 and x6 every one of them resolved all 17 million pixels. */
static void target_resolve_part(struct tgt *t, int x, int y, int w, int h)
{
    VkImageResolve region = { 0 };
    if (!t->resolve) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (w > t->i.w - x) w = t->i.w - x;
    if (h > t->i.h - y) h = t->i.h - y;
    if (w <= 0 || h <= 0) return;
    render_end();
    img_layout(&t->multi, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    img_layout(&t->i, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    region.srcSubresource.aspectMask = region.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    region.srcSubresource.layerCount = region.dstSubresource.layerCount = 1;
    region.srcOffset.x = region.dstOffset.x = x;
    region.srcOffset.y = region.dstOffset.y = y;
    region.extent.width = (uint32_t)w;
    region.extent.height = (uint32_t)h;
    region.extent.depth = 1;
    vkCmdResolveImage(cmd(), t->multi.im, t->multi.lay, t->i.im, t->i.lay, 1, &region);
    if (w == t->i.w && h == t->i.h) t->resolve = 0;
}

static void target_resolve(struct tgt *t) { target_resolve_part(t, 0, 0, t->i.w, t->i.h); }

/* The wait is only for retiring attachments on a settings change. Never
   introduce a CPU readback or fence wait to apply AA on ordinary frames. */
static void aa_release(void)
{
    int i, retire = V.filtered.im != VK_NULL_HANDLE;
    for (i = 0; i < NTGT; ++i) {
        if (T[i].multi.im) {
            target_resolve(&T[i]);
            retire = 1;
        }
    }
    if (!retire) return;
    submit(1, 0, 0);
    img_destroy(&V.filtered);
    for (i = 0; i < NTGT; ++i) {
        img_destroy(&T[i].multi);
        T[i].reload = 0;
    }
}

static void aa_apply(void)
{
    if (V.aa == V.want_aa) return;
    aa_release();
    V.aa = V.want_aa;
    V.aa_reported = 0;
    V.sample_key = V.aa == DW2_AA_MSAA4 ? PIPE_4X : V.aa == DW2_AA_MSAA2 ? PIPE_2X : 0;
    host_log("vulkan: anti-aliasing %s, %u coverage samples, resolution x%d",
             dw2_aa_name(V.aa), (unsigned)samples_for(V.sample_key), V.scale);
}

int vk_aa_modes(void) { return (int)V.aa_modes; }
int vk_aa_mode(void) { return V.want_aa; }
void vk_set_aa(int mode)
{
    ENTER;
    V.want_aa = dw2_aa_supported(mode, V.aa_modes);
    if (V.want_aa != mode)
        host_log("vulkan: %s not available, using %s", dw2_aa_name(mode), dw2_aa_name(V.want_aa));
    if (!V.shows) aa_apply();
    LEAVE;
}

static void aa_fallback(VkResult failure)
{
    int next = V.sample_key ? DW2_AA_FXAA : DW2_AA_OFF;
    host_log("vulkan: %s image allocation failed (%d), switching to %s",
             dw2_aa_name(V.aa), (int)failure, dw2_aa_name(next));
    V.want_aa = next;
    aa_apply();
}

static void target_make(struct tgt *t, int w, int h, int ymul, int depth, int scale, int pad)
{
    img old;
    int had = t->used;
    target_resolve(t);
    old = t->i;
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
        img_destroy(&t->multi);
    }
    t->resolve = t->reload = t->scene = t->presented = 0;
    if (!depth) {                         /* a colour target can be drawn from (gpu_texture_copy) */
        if (!t->set) t->set = set_alloc();
        /* GS copies use texelFetch. Only the FXAA span search interpolates. */
        set_image(t->set, t->i.view, V.aa_sampler);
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
            img_destroy(&t->multi);
            t->reload = t->resolve = 0;
            t->used = 0;
        }
        target_make(t, w, h, ymul, depth, V.scale, V.pad);
    }
    LEAVE;
}

static void rescale(void)
{
    /* (read once: the window thread sets them (F5/F6, the option screen) while a slow rescale runs, and every
       target and V.scale must agree) */
    int i, scale = *(volatile int *)&V.want_scale, pad = *(volatile int *)&V.want_pad;
    render_end();
    aa_release();
    for (i = 0; i < NTGT; i++)
        if (T[i].used)
            target_make(&T[i], T[i].w, T[i].h, T[i].ymul, T[i].used == 2, scale, pad);
    V.scale = scale;
    V.pad = pad;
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
static void set_image(VkDescriptorSet s, VkImageView view, VkSampler sampler)
{
    VkDescriptorImageInfo ii;
    VkWriteDescriptorSet w = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
    ii.sampler = sampler;
    ii.imageView = view;
    ii.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    w.dstSet = s;
    w.descriptorCount = 1;
    w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    w.pImageInfo = &ii;
    vkUpdateDescriptorSets(V.dev, 1, &w, 0, 0);
}

static void set_point(VkDescriptorSet s, VkImageView view)
{
    set_image(s, view, V.sampler);
}

static VkDescriptorSet set_for(VkImageView view)
{
    VkDescriptorSet s = set_alloc();
    set_point(s, view);
    return s;
}

/* the lowest alpha of n pixels */
static int alpha_low(const unsigned int *rgba, int n)
{
    __m128i low = _mm_set1_epi8(-1);
    unsigned int four[4];
    int i, a = 255;
    for (i = 0; i + 4 <= n; i += 4)
        low = _mm_min_epu8(low, _mm_loadu_si128((const __m128i *)(rgba + i)));
    _mm_storeu_si128((__m128i *)four, low);
    for (; i < n; i++)
        if ((int)(rgba[i] >> 24) < a) a = (int)(rgba[i] >> 24);
    for (i = 0; i < 4; i++)
        if ((int)(four[i] >> 24) < a) a = (int)(four[i] >> 24);
    return a;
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
    t->alpha = alpha_low(rgba, w * h);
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
        int low = alpha_low(rgba, w * h);
        if (low < t->alpha) t->alpha = low;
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

/* key: bits 0-7 A B C D, 8 blending on, 9-12 the channels written, 13 with a depth buffer, and the PIPE_ bits */
static __attribute__((noinline)) VkPipeline pipeline_create(uint32_t key)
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
    /* A shader that can discard keeps the GPU from settling the depth of its pixels before it runs. Most draws have
       no alpha test, so they get a variant without one (render.frag ALPHA_TEST). */
    VkBool32 discards = (key & PIPE_ATEST) != 0;
    VkSpecializationMapEntry entry = { 0, 0, sizeof discards };
    VkSpecializationInfo alpha_test = { 1, &entry, sizeof discards, &discards };
    int pre;
    if (V.npipe >= NPIPE)
        host_fatal("vulkan: more than %d pipelines", NPIPE);
    memset(st, 0, sizeof st);
    st[0].sType = st[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    st[0].stage = VK_SHADER_STAGE_VERTEX_BIT; st[0].module = (key & PIPE_SKIN) ? V.svs : V.vs; st[0].pName = "main";
    st[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT; st[1].module = (key & PIPE_TABLE) ? V.tfs : V.fs; st[1].pName = "main";
    if (key & PIPE_AA) {
        st[0].module = V.aa_vs;
        st[1].module = V.aa_fs;
    } else {
        st[1].pSpecializationInfo = &alpha_test;
    }
    if (!(key & (PIPE_AA | PIPE_SKIN))) {   /* skin.vert fetches its own vertices */
        vi.vertexBindingDescriptionCount = 1; vi.pVertexBindingDescriptions = &vb;
        vi.vertexAttributeDescriptionCount = 4; vi.pVertexAttributeDescriptions = va;
    }
    ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    vp.viewportCount = 1; vp.scissorCount = 1;
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = VK_CULL_MODE_NONE;
    /* Ordinary skinned and stage vertices already clamp Z in skin.vert.
       Wide event actors carry homogeneous depth and need real clipping
       where a weapon or a body crosses the near plane. */
    rs.depthClampEnable = (key & PIPE_SKIN) ? VK_FALSE : VK_TRUE;
    rs.lineWidth = 1.0f;
    ms.rasterizationSamples = samples_for(key);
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
    V.last_pipe = V.npipe;
    return V.pipe[V.npipe++].p;
}

/* Most changes between a model's parts are just a different texture. Keep
   pipeline creation's large stack setup off the lookup path. */
static VkPipeline pipeline_for(uint32_t key)
{
    int i;
    if (V.npipe && V.pipe[V.last_pipe].key == key)
        return V.pipe[V.last_pipe].p;
    for (i = 0; i < V.npipe; i++)
        if (V.pipe[i].key == key) {
            V.last_pipe = i;
            return V.pipe[i].p;
        }
    return pipeline_create(key);
}

/* ---------------------------------------------------------------- drawing */

static void render_image(img *i, int discard);

/* Ending dynamic rendering does not itself make attachment writes visible
   to LOAD in the next scope. For unchanged MSAA layouts no image layout
   transition supplies that dependency, including after a reload pass. */
static void multi_dependency(void)
{
    VkMemoryBarrier b = { VK_STRUCTURE_TYPE_MEMORY_BARRIER };
    VkPipelineStageFlags stages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
        VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    b.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    b.dstAccessMask = b.srcAccessMask | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
    vkCmdPipelineBarrier(cmd(), stages, stages, VK_DEPENDENCY_BY_REGION_BIT, 1, &b, 0, 0, 0, 0);
}

/* Expand a single-sample upload into a multisample image, or filter the
   displayed rectangle into a separate presentation image. No readback. */
static void aa_pass(struct tgt *t, img *out, uint32_t samples, int filter, int x, int y, int w, int h)
{
    int pc[5] = { x, y, x + w - 1, y + h - 1, filter };
    VkRect2D sc = { { x, y }, { (uint32_t)w, (uint32_t)h } };
    VkPipeline pipeline = pipeline_for(PIPE_AA | samples | (15u << 9));
    float zero[4] = { 0, 0, 0, 0 };
    render_end();
    img_layout(&t->i, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    if (samples && out->lay == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL) multi_dependency();
    render_image(out, filter || (x == 0 && y == 0 && w == out->w && h == out->h));
    vkCmdBindPipeline(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    vkCmdBindDescriptorSets(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, V.playout, 0, 1, &t->set, 0, 0);
    vkCmdSetScissor(V.cur, 0, 1, &sc);
    vkCmdSetDepthTestEnable(V.cur, VK_FALSE);
    vkCmdSetDepthWriteEnable(V.cur, VK_FALSE);
    vkCmdSetDepthCompareOp(V.cur, VK_COMPARE_OP_ALWAYS);
    vkCmdSetBlendConstants(V.cur, zero);
    vkCmdPushConstants(V.cur, V.playout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                       0, sizeof pc, pc);
    vkCmdDraw(V.cur, 3, 1, 0, 0);
    render_end();
}

static int multi_image(struct tgt *t)
{
    VkResult result;
    int depth = t->used == 2;
    if (t->multi.im) return 1;
    result = img_try(&t->multi, t->i.w, t->i.h, depth ? DEPTH_FMT : COLOR_FMT,
                     depth ? AA_DEPTH_USAGE : AA_COLOR_USAGE, samples_for(V.sample_key));
    if (result != VK_SUCCESS) {
        aa_fallback(result);
        return 0;
    }
    if (depth) {
        VkClearDepthStencilValue zero = { 0.0f, 0 };
        VkImageSubresourceRange all = { VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1 };
        img_layout(&t->multi, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        vkCmdClearDepthStencilImage(cmd(), t->multi.im, t->multi.lay, &zero, 1, &all);
    } else {
        t->reload = 1;    /* preserve the existing picture when switching modes */
    }
    return 1;
}

static img *present_image(struct tgt *t, int x, int y, int w, int h)
{
    img *out = &V.filtered;
    target_resolve(t);
    t->presented = 1;
    if (V.aa != DW2_AA_FXAA || !t->scene || x < 0 || y < 0 || w <= 0 || h <= 0 ||
        x + w > t->i.w || y + h > t->i.h)
        return &t->i;
    if (out->w < t->i.w || out->h < t->i.h) {
        VkResult result;
        if (out->im) {
            submit(1, 0, 0);
            img_destroy(out);
        }
        result = img_try(out, t->i.w, t->i.h, COLOR_FMT, AA_COLOR_USAGE, VK_SAMPLE_COUNT_1_BIT);
        if (result != VK_SUCCESS) {
            aa_fallback(result);
            return &t->i;
        }
    }
    aa_pass(t, out, 0, 1, x, y, w, h);
    return out;
}

/* what a rendering scope starts from: the pictures as they are (0), or cleared to these values */
typedef struct scope_clear {
    int color, depth;
    float rgba[4], z;
} scope_clear;

static void render_begin(int ti, int zi, const scope_clear *clear)
{
    struct tgt *t = &T[ti], *z = zi >= 0 ? &T[zi] : 0;
    VkRenderingAttachmentInfo ca = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO }, da = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    VkRenderingInfo ri = { VK_STRUCTURE_TYPE_RENDERING_INFO };
    VkViewport vp = { 0, 0, (float)t->i.w, (float)t->i.h, 0.0f, 1.0f };
    VkDeviceSize zero = 0;
    img *color = &t->i, *depth = z ? &z->i : 0;
    render_end();
    if (t->presented) t->scene = t->presented = 0;
    if (V.sample_key && multi_image(t) && (!z || multi_image(z))) {
        color = &t->multi;
        if (z) depth = &z->multi;
        if (t->reload && !(clear && clear->color))
            aa_pass(t, color, V.sample_key, 0, 0, 0, t->i.w, t->i.h);
        t->reload = 0;
        if (color->lay == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL ||
            (depth && depth->lay == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL))
            multi_dependency();
        t->resolve = 1;
    } else if (color->lay == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL ||
               (depth && depth->lay == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL)) {
        /* (the same for single-sample targets: a layout that is already the attachment's adds no barrier, and the
           end of one rendering scope does not make its writes visible to the next one's LOAD) */
        multi_dependency();
    }
    img_layout(color, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    if (depth) img_layout(depth, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
    ca.imageView = color->view;
    ca.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    ca.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    if (clear && clear->color) {
        ca.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        memcpy(ca.clearValue.color.float32, clear->rgba, sizeof clear->rgba);
    }
    ca.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    ri.renderArea.extent.width = (uint32_t)t->i.w;
    ri.renderArea.extent.height = (uint32_t)t->i.h;
    if (z) {
        da.imageView = depth->view;
        da.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        da.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        da.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        if (clear && clear->depth) {
            da.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
            da.clearValue.depthStencil.depth = clear->z;
        }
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
    V.r_dynamic = 0;
}

/* a render scope on an image that is no target (a texture being drawn into) */
static void render_image(img *i, int discard)
{
    VkRenderingAttachmentInfo ca = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    VkRenderingInfo ri = { VK_STRUCTURE_TYPE_RENDERING_INFO };
    VkViewport vp = { 0, 0, (float)i->w, (float)i->h, 0.0f, 1.0f };
    VkDeviceSize zero = 0;
    render_end();
    img_layout(i, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    ca.imageView = i->view;
    ca.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    ca.loadOp = discard ? VK_ATTACHMENT_LOAD_OP_DONT_CARE : VK_ATTACHMENT_LOAD_OP_LOAD;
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
    V.r_dynamic = 0;
}


/* The shader's word of a draw's material (render.frag's F_* and the fields in its bits) */
enum { F_TME = 1, F_FST = 2, F_TFX_SHIFT = 2, F_TCC = 16, F_FGE = 32, F_LINEAR = 64, F_WMS_SHIFT = 7, F_WMT_SHIFT = 9,
       F_ATE = 2048, F_ATST_SHIFT = 12, F_FAILED = 1 << 15, F_FBA = 1 << 17, F_A16 = 1 << 18, F_HIRES = 1 << 25,
       F_FBTEX = 1 << 26, F_RAWA = 1 << 27, F_GRAY = 1 << 29, F_PIXEL_UV = 1 << 30 };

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
        /* With the GPU idle anyway: the copies of textures that were freed or have ordinary pixels again (gpu_texture)
           go too. Kept, every texture that ever held a piece of the screen held its copy for the rest of the session,
           at the internal resolution (a 640 x 448 piece at x6: 3840 x 2688, 39 MB). */
        for (i = 0; i < ntx; i++)
            if (i != handle && TX[i].hi.im && (!TX[i].used || !TX[i].hires)) {
                img_destroy(&TX[i].hi);
                TX[i].hires = 0;
            }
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
    /* (two of the game's pixels more on each side than the copy reads: the shader's filter looks at neighbours) */
    target_resolve_part(s, (s->pad + sx - 2) * V.scale, (sy - 2) * s->ymul * V.scale,
                        (w + 4) * V.scale, (h + 4) * s->ymul * V.scale);
    img_layout(&s->i, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    render_image(&t->hi, 0);
    p = pipeline_for(15u << 9);          /* no blending, all four channels, no depth buffer, no alpha test */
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
    uint32_t wraps, commands, indices;
    float guard_right;
} pcblock;
#define PC_BYTES ((uint32_t)sizeof(pcblock))
_Static_assert(sizeof(pcblock) == sizeof V.vis[0].push, "visibility constants");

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
    /* All draw pipelines declare these states dynamic. Their values survive
       pipeline changes within a render scope. Re-establish all five on entry. */
    int test = z && d->ztest_on, write = z && d->zwrite;
    VkCompareOp compare = d->ztest == R_ALWAYS ? VK_COMPARE_OP_ALWAYS : d->ztest == R_GEQUAL ? VK_COMPARE_OP_GREATER_OR_EQUAL :
                          d->ztest == R_GREATER ? VK_COMPARE_OP_GREATER : VK_COMPARE_OP_NEVER;
    if (!V.r_dynamic || memcmp(&V.r_scissor, &sc, sizeof sc)) {
        vkCmdSetScissor(V.cur, 0, 1, &sc);
        V.r_scissor = sc;
    }
    if (!V.r_dynamic || test != V.r_test) {
        vkCmdSetDepthTestEnable(V.cur, test);
        V.r_test = test;
    }
    if (!V.r_dynamic || write != V.r_write) {
        vkCmdSetDepthWriteEnable(V.cur, write);
        V.r_write = write;
    }
    if (!V.r_dynamic || compare != V.r_compare) {
        vkCmdSetDepthCompareOp(V.cur, compare);
        V.r_compare = compare;
    }
    if (!V.r_dynamic || d->blend_fixed != V.r_fixed) {
        bc[0] = bc[1] = bc[2] = bc[3] = d->blend_fixed > 128 ? 1.0f : (float)d->blend_fixed / 128.0f;
        vkCmdSetBlendConstants(V.cur, bc);
        V.r_fixed = d->blend_fixed;
    }
    V.r_dynamic = 1;
    /* Window coordinate x is at picture column x * scale + 0.5: the columns of one of the GS's pixels sample x,
       x + 1/scale, ..., so the first is the GS's own sample point and a sprite that covers the GS's pixels x0..x1
       covers exactly their columns. A row of the draw buffer is ymul * scale rows of the picture. */
    pc->xf[0] = 2.0f / (float)(t->w + 2 * t->pad);
    pc->xf[1] = 2.0f / (float)t->h;
    /* Keep the GS sample centre in 3D. Flat, screen-aligned graphics
       instead need whole-pixel coverage between adjacent sprite tiles.
       Preserve their original texture origin in the fragment shader. */
    if (V.sample_key && (d->texels || !z || !d->ztest_on || d->ztest == R_ALWAYS)) {
        pc->xf[2] = (float)(2 * t->pad * s) / (float)t->i.w - 1.0f;
        pc->xf[3] = -1.0f;
        flags |= F_PIXEL_UV;
    } else {
        pc->xf[2] = (1.0f + (float)(2 * t->pad * s)) / (float)t->i.w - 1.0f;
        pc->xf[3] = 1.0f / (float)t->i.h - 1.0f;
    }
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
        VkPipelineColorBlendAttachmentState how;
        blend_for(key & 0xff, &how, pre);
        /* Source x 1 + picture x 0 is no blend: every soldier's colour x alpha + 0, multiplied in the shader (pre).
           The GPU need not read the picture back for it. */
        if (!V.plain && how.colorBlendOp == VK_BLEND_OP_ADD && how.srcColorBlendFactor == VK_BLEND_FACTOR_ONE &&
            how.dstColorBlendFactor == VK_BLEND_FACTOR_ZERO)
            key &= ~0x1ffu;
    }
    return key | (d->atest_on ? PIPE_ATEST : 0) | V.sample_key;
}

/* The game clears its picture and its depth with a plain rectangle over all of them. The same values as the scope's
   clear let the GPU keep both compressed and reject hidden pixels early; every pixel ends up as the rectangle would
   have left it (render.frag's output for a draw without texture, fog, test or blend). 0: not such a draw. */
static int draw_clears(const dw2_gpu_draw *d, const struct tgt *t, const struct tgt *z, scope_clear *c)
{
    static const u8 right[6] = { 0, 1, 0, 1, 1, 0 }, low[6] = { 0, 0, 1, 0, 1, 1 };   /* (render_gpu.c g_emit's sprite) */
    const dw2_gpu_vertex *v = d->v;
    unsigned int a = v[0].rgba >> 24;
    int i;
    if (d->nv != 6 || d->textured || d->atest_on || d->failed || d->fog || d->gray || d->blend_on || d->wmask != 15 ||
        a == 64)                            /* (64 / 128 lies between two of the target's alphas) */
        return 0;
    if (z && (z->i.w != t->i.w || z->i.h != t->i.h || (d->ztest_on && d->ztest != R_ALWAYS)))
        return 0;
    if (!(d->wide || !t->pad) || d->sc[0] > 0 || d->sc[1] > 0 || d->sc[2] < t->w - 1 || d->sc[3] < t->h - 1)
        return 0;
    for (i = 0; i < 6; i++)
        if (v[i].rgba != v[0].rgba || v[i].z != v[0].z || v[i].x != v[right[i]].x || v[i].y != v[low[i] * 2].y)
            return 0;
    if (v[0].x > -t->pad || v[1].x < t->w + t->pad || v[0].y > 0 || v[2].y < t->h || (v[0].z != 0.0f && v[0].z != 1.0f))
        return 0;
    c->color = 1;
    c->depth = z && d->ztest_on && d->zwrite;
    c->z = v[0].z;
    for (i = 0; i < 3; i++)
        c->rgba[i] = (float)(v[0].rgba >> 8 * i & 255) / 255.0f;
    c->rgba[3] = d->alpha_bit ? 1.0f : d->one_bit_alpha ? (a >= 128 ? 1.0f : 0.0f) : (float)(a < 128 ? a : 128) / 128.0f;
    return 1;
}

/* The game leaves its alpha test and its blending on for nearly everything it draws, solid or not. Where the lowest
   alphas of the textures and the vertices show that no pixel can fail the test, the draw goes without it (and without
   its second draw, of the pixels that fail); where every pixel's alpha is at least 1.0, the usual blend is the source
   colour itself. The same pixels, and the GPU can reject hidden ones before it shades them. In battle that is half
   of the ground; the soldiers' textures have holes and keep their test. */

/* the lowest alpha of a texture with these coordinates' wrap; 0 when it is not known */
static int texture_low(int handle, int tw, int th, int wrap_u, int wrap_v, const int *clamp)
{
    const struct tex *x;
    if (handle < 0 || handle >= ntx)
        return 0;
    x = &TX[handle];
    if (!x->used || x->hires || tw > x->w || th > x->h)
        return 0;
    /* (a region's texels: they may lie outside the image, where the shader reads zeros) */
    if ((wrap_u == 2 && (clamp[0] >= x->w || clamp[1] >= x->w)) || (wrap_u == 3 && (clamp[0] | clamp[1]) >= x->w) ||
        (wrap_v == 2 && (clamp[2] >= x->h || clamp[3] >= x->h)) || (wrap_v == 3 && (clamp[2] | clamp[3]) >= x->h))
        return 0;
    return x->alpha;
}

/* the draw without the test and the blend that its lowest alphas make needless. Nonzero: every pixel passes the test. */
static int draw_solid(dw2_gpu_draw *d, int texel, int vertex)
{
    int low = vertex, passes;
    if (V.plain)
        return 0;
    if (d->textured && d->texture_alpha)    /* (render.frag) */
        low = d->texfunc == 0 ? texel * vertex / 128 : d->texfunc == 2 ? texel + vertex : texel;
    if (low > 255) low = 255;
    passes = !d->atest_on || d->atest == R_ALWAYS || (d->atest == R_GEQUAL && low >= d->aref) ||
             (d->atest >= R_GREATER && low > d->aref);       /* (or R_NOTEQUAL) */
    if (passes) d->atest_on = 0;
    if (d->blend_on && d->blend_a == 0 && d->blend_b == 1 && d->blend_c == 0 && d->blend_d == 1 && low >= 128)
        d->blend_on = 0;                    /* (source - picture) x alpha + picture */
    return passes;
}

/* the lowest alpha of the vertices; 0 when a pixel's can be lower: a multisampled triangle's edge has pixels whose
   middle is not in it, and an alpha that changes across the triangle goes on changing out there */
static int vertex_low(const dw2_gpu_vertex *v, int n)
{
    int i, low = 255;
    for (i = 0; i < n; i++) {
        int a = (int)(v[i].rgba >> 24);
        if (V.sample_key && a != (int)(v[i - i % 3].rgba >> 24))
            return 0;
        if (a < low) low = a;
    }
    return low;
}

static void gpu_draw(const dw2_gpu_draw *given)
{
    dw2_gpu_draw own = *given, *d = &own;
    scope_clear clear;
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
    if (d->atest_on || d->blend_on) {
        int texel = texture_low(d->texture, d->tw, d->th, d->wrap_u, d->wrap_v, d->clamp);
        if (draw_solid(d, texel, vertex_low(d->v, d->nv)) && d->failed) {
            LEAVE;                          /* (the pixels that fail the test: none) */
            return;
        }
    }
    if (!V.plain && draw_clears(d, t, z, &clear)) {
        render_begin(d->target, zi, &clear);
        LEAVE;
        return;
    }
    /* the vertices first: room for them may end the open command buffer */
    at = ring_alloc((uint32_t)d->nv * 32, 32);
    memcpy(V.ring_map + at, d->v, (size_t)d->nv * 32);
    if (!V.r_on || V.r_t != d->target || V.r_z != zi)
        render_begin(d->target, zi, 0);
    if (z && d->ztest_on && d->ztest >= R_GEQUAL && d->textured && !d->texels) t->scene = 1;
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
   by its triangle, with the units' blocks elsewhere in the same ring. */
/* Keep the actual first and last 64 bytes. Model addresses may be reused
   after loading. Compare the same ranges as the old serial hash, with no
   hash collision and no dependent chain of 32 multiplies per mesh row. */
static struct mesh { const void *p; uint32_t bytes, off; uint64_t checked; u8 sample[128]; } *MC;
static uint64_t mesh_group;
static uint32_t mesh_pos, mesh_count;
#define SROW_MAX 65536
static uint32_t *SROW;                     /* [SROW_MAX][4]: the call's table, before it goes into the ring */

/* Base texture views live as long as their handles. Reusing a handle uploads into
   the same image, in command order. Feedback copies can replace their high-res
   views, so those draws continue to use the existing per-texture descriptors. */
typedef struct skin_set {
    VkDescriptorSet set;
    uint64_t last;
    uint32_t count, handles[SKIN_IMAGES];
} skin_set;
static skin_set skin_sets[SKIN_SETS];

static int skin_texture_limit(void)
{
    return V.tables ? SKIN_IMAGES : 1;
}

/* Eight candidates per key. No descriptor is modified while a command buffer
   might use it. Each new buffer, cmd() cycles through all CBN slots and waits
   on the fence before reusing one. If all candidates are busy, split the draw
   instead of waiting. The draw marks its entry after any transfer-ring wrap. */
static skin_set *skin_table(const dw2_gpu_skin *s)
{
    uint32_t i, hash = 2166136261u, n = s->ntextures;
    skin_set *free_set = 0;
    VkDescriptorImageInfo images[SKIN_IMAGES];
    VkWriteDescriptorSet w = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
    if (!V.tables || n > SKIN_IMAGES)
        return 0;
    for (i = 0; i < n; i++) {
        uint32_t id = s->textures[i];
        if (id >= (uint32_t)ntx || TX[id].hires)
            return 0;
        hash = (hash ^ id) * 16777619u;
    }
    hash ^= hash >> 16;
    for (i = 0; i < 8; i++) {
        skin_set *e = &skin_sets[(hash + i) & (SKIN_SETS - 1)];
        if (!e->set) {
            free_set = e;
            break;
        }
        if (e->count == n && !memcmp(e->handles, s->textures, n * sizeof(uint32_t))) {
            V.table_hits++;
            return e;
        }
        if (V.cb_serial - e->last >= CBN && (!free_set || e->last < free_set->last))
            free_set = e;
    }
    if (!free_set)
        return 0;
    if (!free_set->set) {
        VkDescriptorSetAllocateInfo ai = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
        ai.descriptorPool = V.tpool;
        ai.descriptorSetCount = 1;
        ai.pSetLayouts = &V.tsl;
        if (vkAllocateDescriptorSets(V.dev, &ai, &free_set->set) < 0) {
            free_set->set = 0;
            return 0;
        }
    }
    /* Even unused array entries get a valid descriptor. This path needs neither
       partially-bound descriptors nor updates to sets in flight. */
    for (i = 0; i < SKIN_IMAGES; i++) {
        images[i].sampler = V.sampler;
        images[i].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        images[i].imageView = TX[s->textures[i < n ? i : 0]].i.view;
    }
    w.dstSet = free_set->set;
    w.descriptorCount = SKIN_IMAGES;
    w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    w.pImageInfo = images;
    vkUpdateDescriptorSets(V.dev, 1, &w, 0, 0);
    free_set->count = n;
    memcpy(free_set->handles, s->textures, n * sizeof(uint32_t));
    V.table_writes++;
    return free_set;
}

static int mesh_same(const struct mesh *e, const u8 *src)
{
    if (e->bytes < 128)
        return !memcmp(e->sample, src, e->bytes);
    return !memcmp(e->sample, src, 64) && !memcmp(e->sample + 64, src + e->bytes - 64, 64);
}

static void mesh_forget(void)
{
    submit(1, 0, 0);                         /* (nothing drawn from the old meshes is still to come) */
    memset(MC, 0, MESH_N * sizeof *MC);
    mesh_pos = mesh_count = 0;
    V.input_epoch++;
    V.packed_epoch++;
}

/* Consecutive misses in a group append to both buffers in the same order.
   Make the entire span visible to the vertex shader in one operation. */
static void mesh_upload(VkBufferCopy *span)
{
    VkBufferMemoryBarrier b = { VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER };
    if (!span->size)
        return;
    render_end();
    vkCmdCopyBuffer(cmd(), V.ring, V.mbuf, 1, span);
    V.new_mesh = 1;
    b.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    b.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.buffer = V.mbuf; b.offset = span->dstOffset; b.size = span->size;
    vkCmdPipelineBarrier(V.cur, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_VERTEX_SHADER_BIT, 0, 0, 0, 1, &b, 0, 0);
    span->size = 0;
    V.mesh_copies++;
}

/* the mesh's word offset in mbuf; ~0 when it does not fit (mesh_forget makes room), ~1 when it can never */
static uint32_t mesh_get(const void *p, uint32_t bytes, VkBufferCopy *span)
{
    uint32_t h, at, need = (bytes + 15) & ~15u;
    if (!bytes || need > MESH_BYTES / 4)
        return ~1u;
    h = (uint32_t)(((uintptr_t)p >> 4) * 2654435761u) & (MESH_N - 1);
    for (;;) {
        struct mesh *e = &MC[h];
        if (!e->p)
            break;
        if (e->p == p && e->bytes == bytes) {
            /* A single group can reference the exact same input mesh
               hundreds of times. Validate once per call. At the next
               call the game may have replaced the data at this address. */
            if (e->checked == mesh_group) return e->off / 4;
            if (mesh_same(e, p)) {
                e->checked = mesh_group;
                return e->off / 4;
            }
            break;                           /* the same place, other words: copied again, here */
        }
        h = (h + 1) & (MESH_N - 1);
    }
    if (mesh_pos + need > MESH_BYTES || mesh_count >= MESH_N / 2)
        return ~0u;
    if (span->size && V.ring_pos + need > ring_bytes)
        mesh_upload(span);                   /* before ring_alloc submits the tail */
    at = ring_alloc(need, 16);
    memcpy(V.ring_map + at, p, bytes);
    if (!span->size) {
        span->srcOffset = at;
        span->dstOffset = mesh_pos;
    }
    span->size += need;
    V.mesh_loads++;
    if (!MC[h].p)
        mesh_count++;
    MC[h].p = p; MC[h].bytes = bytes; MC[h].off = mesh_pos; MC[h].checked = mesh_group;
    if (bytes < 128) {
        memcpy(MC[h].sample, p, bytes);
    } else {
        memcpy(MC[h].sample, p, 64);
        memcpy(MC[h].sample + 64, (const u8 *)p + bytes - 64, 64);
    }
    mesh_pos += need;
    return MC[h].off / 4;
}

/* one draw of the table (word offset `table` in the ring, n rows, tri triangles; the units' blocks from word ubase) */
static void skin_rows_draw(const dw2_gpu_draw *d, const dw2_gpu_skin *s, uint32_t table, int n, uint32_t tri, uint32_t ubase,
                           skin_set *materials, int compact, uint32_t wrap_at)
{
    struct tgt *t = &T[d->target], *z = d->ztarget >= 0 ? &T[d->ztarget] : 0;
    pcblock pc;
    VkPipeline p;
    VkDescriptorSet set;
    int pre = 0;
    if (!V.r_on || V.r_t != d->target || V.r_z != d->ztarget)
        render_begin(d->target, d->ztarget, 0);
    t->scene = 1;
    if (!V.cb_sset) {
        vkCmdBindDescriptorSets(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, V.playout, 1, 1, &V.sset, 0, 0);
        V.cb_sset = 1;
    }
    p = pipeline_for(draw_key(d, z != 0, &pre) | PIPE_SKIN | (materials ? PIPE_TABLE : 0));
    if (p != V.r_pipe) {
        vkCmdBindPipeline(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, p);
        V.r_pipe = p;
    }
    if (materials) {
        materials->last = V.cb_serial;
        if (materials->set != V.cb_table) {
            vkCmdBindDescriptorSets(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, V.playout, 2, 1, &materials->set, 0, 0);
            V.cb_table = materials->set;
        }
    } else {
        set = d->texture >= 0 && d->texture < ntx ? (TX[d->texture].hires ? TX[d->texture].hset : TX[d->texture].set) : white_set;
        if (set != V.r_set) {
            vkCmdBindDescriptorSets(V.cur, VK_PIPELINE_BIND_POINT_GRAPHICS, V.playout, 0, 1, &set, 0, 0);
            V.r_set = set;
        }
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
    pc.wraps = wrap_at / 4;
    pc.commands = pc.indices = 0;
    /* The attachment guard is in GS coordinates, before internal scaling.
       Keep the original 20 columns outside the right edge of this draw. */
    pc.guard_right = 2388.0f + (d->wide ? t->pad : 0);
    if (compact) pc.mode |= 256;
    if (compact == 2) {
        pc.mode |= 2048;
        if (s->projection) pc.mode |= 4096;
    }
    if (materials && s->wraps) {
        pc.mode |= 512;
        V.wrap_draws++;
    }
    /* Keep small and newly uploaded spans on the direct path. Do not
       submit or wait for scratch space. Use the same fenced byte range
       in device memory without writing any of it from the host. */
    if (compact == 1 && V.visibility && !V.new_mesh && n >= 128 && V.vis_count < VIS_LIMIT) {
        uint32_t blocks = ((uint32_t)n + 127) / 128;
        uint32_t size = ((tri + blocks * 4) * 4 + 15) & ~15u;
        /* (room from the 16-byte boundary ring_alloc starts at: an image upload can leave ring_pos 4, 8 or 12 past
           one, and a wrap here would submit the recording under this draw, leaving no command buffer to draw in) */
        uint32_t at = (V.ring_pos + 15u) & ~15u;
        if (at <= ring_bytes && size <= ring_bytes - at) {
            uint32_t off = ring_alloc(size, 16);
            pc.commands = off / 4;
            pc.indices = off / 4 + blocks * 4;
            pc.mode |= 1024;
            V.vis[V.vis_count].groups = blocks;
            memcpy(V.vis[V.vis_count++].push, &pc, PC_BYTES);
        }
    }
    vkCmdPushConstants(V.cur, V.playout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, PC_BYTES, &pc);
    if (pc.mode & 1024)
        vkCmdDrawIndirect(V.cur, V.poses, pc.commands * 4u, ((uint32_t)n + 127) / 128, sizeof(VkDrawIndirectCommand));
    else
        vkCmdDraw(V.cur, tri * 3, 1, 0, 0);
    if (materials)
        V.table_draws++;
}

/* The vertex shader reads a table of mesh offsets, bone choices and texture
   indices. Identically dressed units can point at the SAME GPU table with a
   different unit base. The CPU mirror is only for exact comparisons. Never
   read the mapped ring back. The table is valid only in the same recording
   and model generation. A wrap submits the recording before reusing bytes. */
#define ROW_CACHE_SIZE 256
#define ROW_CACHE_MAX 256
typedef struct {
    uint64_t serial;
    uint32_t frame, count, bytes, multi, table, triangles;
    dw2_gpu_skin_row rows[ROW_CACHE_MAX];
    u8 indices[ROW_CACHE_MAX];
} row_entry;
static row_entry *row_cache;

/* A captured span can be drawn several times from different cameras. Its
   packed table stays valid until either the upload ring wraps or mbuf is
   recycled. Terrain has immutable input too. When the camera is unchanged
   its original device output is valid for every sample in this field. */
typedef struct {
    uint64_t id, epoch, packed_epoch;
    uint32_t first, jobs;
    uint32_t count, bytes, compact, multi, table, triangles, input, original_stage;
    int alpha;                             /* the lowest of its vertices' */
} captured_span;
static captured_span captures[16384];

/* Build the first table directly in this bounded CPU buffer. A ring lap
   only invalidates GPU addresses. The packed mesh offsets remain valid
   until this buffer wraps or mesh_forget recycles the mesh store. */
#define PACKED_ROWS ((sizeof(void *) == 8 ? 1024u : 512u) << 10)
static uint32_t *packed_rows;
/* The single drawing thread validates each input cell before indexing it.
   Terrain is immutable throughout a capture. Keep its index with the packed
   rows, so another camera need not walk megabytes of variable-sized cells. */
static uint32_t job_offsets[POSE_LIMIT];
static row_entry *row_slot(const dw2_gpu_skin_row *rows, int n)
{
    uint64_t key = ((uintptr_t)rows[0].mesh >> 2) ^ ((uintptr_t)rows[n - 1].mesh << 11) ^ (unsigned)n;
    return &row_cache[(key * 0x9e3779b97f4a7c15ull) >> 56];
}

/* the lowest alpha of a call's textures: those of its table, or the draw's one */
static int skin_texture_low(const dw2_gpu_draw *d, const dw2_gpu_skin *s, int table)
{
    uint32_t i;
    int low = 255;
    if (!table)
        return texture_low(d->texture, d->tw, d->th, d->wrap_u, d->wrap_v, d->clamp);
    for (i = 0; i < s->ntextures && low; i++) {
        int tw = d->tw, th = d->th, wu = d->wrap_u, wv = d->wrap_v, own[4], one;
        const int *clamp = d->clamp;
        if (s->wraps) {
            uint32_t u = s->wraps[2 * i], v = s->wraps[2 * i + 1];
            wu = u >> 20 & 3; wv = v >> 20 & 3;
            if (u & v & (1u << 26)) { tw = 1 << (u >> 22 & 15); th = 1 << (v >> 22 & 15); }
            own[0] = u & 1023; own[1] = u >> 10 & 1023; own[2] = v & 1023; own[3] = v >> 10 & 1023;
            clamp = own;
        }
        one = texture_low((int)s->textures[i], tw, th, wu, wv, clamp);
        if (one < low) low = one;
    }
    return low;
}

/* a stage cell's vertices all have its fog vector's x as their alpha, limited (pose.comp stage_cell) */
static int stage_alpha(const uint32_t *cell)
{
    float a, most;
    memcpy(&a, &cell[8], 4);
    memcpy(&most, &cell[4], 4);
    if (!(a < most)) a = most;
    if (!(a > -2147483648.0f)) return 0;
    return a >= 2147483648.0f ? 255 : (int)a & 255;
}

static void skin_group(const dw2_gpu_draw *given, const dw2_gpu_draw *failed, const dw2_gpu_skin *s, const dw2_gpu_skin_row *rows,
                       int n, const void *units, unsigned int unit_bytes, skin_set *materials)
{
    dw2_gpu_draw own = *given, *d = &own;
    int vertex = 255;                       /* the lowest alpha of the units and cells */
    uint32_t tri = 0, at, ub = (unit_bytes + 15) & ~15u;
    uint32_t wb = materials && s->wraps ? (s->ntextures * 8 + 15) & ~15u : 0;
    const uint32_t *input = units;
    int compact = unit_bytes < 32 ? 0 : input[6] == DW2_RAW_STAGE ? 2 : input[6] == DW2_RAW_POSE;
    uint32_t header = compact == 2 ? 72 : 56;
    uint32_t pos, jobs = 0, list_bytes = 0;
    const uint32_t *offsets = job_offsets;
    int i, k = 0, forgot = 0;
    int reuse = 0;
    VkBufferCopy span = { 0 };
    row_entry *entry = 0;
    captured_span *saved = 0;
    uint32_t *table = SROW;
    int stage_hit = 0, packed_hit = 0, match = 0;
    if (s->capture_id && (materials || s->ntextures <= 1)) {
        saved = &captures[s->capture_id % (sizeof captures / sizeof *captures)];
        match = saved->id == s->capture_id && saved->count == (uint32_t)n &&
                saved->bytes == unit_bytes && saved->compact == (uint32_t)compact &&
                saved->multi == !!materials;
    }
    /* The capture id names immutable terrain, including its wrap table.
       With no camera delta, reuse both the row table and projected vertices
       in place. Extend this submission's fence over the borrowed interval,
       just as for a fresh projection. No transfer or dispatch is necessary. */
    if (compact == 2 && !s->projection && match) {
        const captured_span *original = saved;
        if (original->epoch == V.input_epoch && original->original_stage) {
            uint32_t wrap = original->table + original->count * 16;
            if (original->table < V.ring_begin) V.ring_begin = original->table;
            if (original->input < V.ring_begin) V.ring_begin = original->input;
            V.rows_reused += n;
            V.groups_reused++;
            V.unit_hits++;
            V.unit_saved += unit_bytes;
            if (draw_solid(d, skin_texture_low(d, s, materials != 0), original->alpha)) failed = 0;
            skin_rows_draw(d, s, original->table / 4, n, original->triangles, original->input / 4, materials, compact, wrap);
            if (failed)
                skin_rows_draw(failed, s, original->table / 4, n, original->triangles, original->input / 4, materials, compact, wrap);
            return;
        }
    }
    if (compact) {
        if (!V.pose_pipeline || (unit_bytes & 15)) return;
        if (compact == 2 && match && packed_rows && saved->packed_epoch == V.packed_epoch) {
            jobs = saved->jobs;
            offsets = packed_rows + (saved->first + n) * 4;
            vertex = saved->alpha;
        } else {
            for (pos = 0; pos < unit_bytes / 4;) {
                uint32_t bones;
                if (unit_bytes / 4 - pos < header || input[pos + 6] != input[6]) return;
                bones = input[pos + 3];
                if (!bones || bones > 64 || header + bones * 16 > unit_bytes / 4 - pos || jobs == POSE_LIMIT) return;
                job_offsets[jobs++] = pos / 4;
                int alpha = compact == 2 ? stage_alpha(input + pos) : (int)(input[pos + 1] & 255);
                if (alpha < vertex) vertex = alpha;
                pos += header + bones * 16;
            }
        }
        if (V.pose_count + jobs > POSE_LIMIT) submit(0, 0, 0);
        if (compact == 2 && V.has_stage) {
            const dw2_scene_projection *p = s->projection;
            if (!!p != V.view.projected || (p &&
                (memcmp(V.view.change, p->change, sizeof p->change) ||
                 V.view.az != p->az)))
                submit(0, 0, 0);
        }
        /* Reserve a mirrored interval big enough for both output matrices.
           Only the compact half is written over the host bus. */
        if (compact == 1) ub *= 2;
        if (!V.pose_count) list_bytes = POSE_LIMIT * 8;
    }
    if (!compact)
        for (i = 0; i < n; i++)
            if (rows[i].unit + 16 <= unit_bytes) {
                int alpha = (int)(input[rows[i].unit / 4 + 1] & 255);
                if (alpha < vertex) vertex = alpha;
            }
    if (draw_solid(d, skin_texture_low(d, s, materials != 0), vertex)) failed = 0;
    /* Split material fallbacks pass subsets of the same span. Only the
       complete call owns the id. Check capacity before borrowing addresses
       so ring_alloc cannot change the epoch under a hit. */
    if (saved) {
        if (match) {
            /* A terrain cell has 18 header vectors and four per input
               vertex. Its output uses two per vertex. Only the first
               upload needs room for the full input. Further projections
               can reserve half, including nine spare vectors per cell. */
            uint32_t need = compact == 2 ? ub / 2 : ub;
            if (saved->epoch == V.input_epoch &&
                V.ring_pos <= ring_bytes - need - wb - list_bytes - 15) {
                reuse = 1;
                stage_hit = compact == 2;
                ub = need;
            } else if (packed_rows && saved->packed_epoch == V.packed_epoch) {
                table = packed_rows + saved->first * 4;
                packed_hit = 1;
            }
            if (reuse || packed_hit) {
                k = n;
                tri = saved->triangles;
            }
        }
        if (!k && packed_rows) {
            uint32_t reserve = n + (compact == 2 ? (jobs + 3) / 4 : 0);
            if (V.packed_count + reserve > PACKED_ROWS) {
                V.packed_count = 0;
                V.packed_epoch++;
            }
            table = packed_rows + V.packed_count * 4;
            V.packed_count += reserve;
            if (compact == 2) memcpy(table + n * 4, offsets, jobs * sizeof *offsets);
        }
    } else if (row_cache && s->model_frame && n >= 4 && n <= ROW_CACHE_MAX && (materials || s->ntextures <= 1)) {
        entry = row_slot(rows, n);
        if (V.cur && entry->serial == V.cb_serial && entry->frame == s->model_frame &&
            entry->count == (uint32_t)n && entry->bytes == unit_bytes && entry->multi == !!materials &&
            V.ring_pos <= ring_bytes - ub - wb - list_bytes && !memcmp(entry->rows, rows, n * sizeof *rows) &&
            (!materials || !memcmp(entry->indices, s->texture_indices, n))) {
            k = n;
            tri = entry->triangles;
            reuse = 1;
        }
    }
    if (k < n && compact != 2) ++mesh_group;
    for (i = k; i < n; i++) {
        const dw2_gpu_skin_row *r = &rows[i];
        uint32_t ntri = r->prim == 3 ? r->count / 3 : r->count > 2 ? r->count - 2 : 0, mesh;
        if (!ntri || r->count > 256 || r->unit + 16 > unit_bytes)
            continue;
        if (compact == 2) {
            if (r->kind != 2 || r->bone + r->count > input[r->unit / 4 + 3]) continue;
            mesh = 0;                         /* stage vertices live in the unit block */
        } else mesh = mesh_get(r->mesh, r->mesh_bytes, &span);
        if (mesh == ~0u && !forgot) {        /* mbuf full: let everything go, and this call's meshes come again */
            mesh_upload(&span);
            mesh_forget();
            forgot = 1;
            i = -1; k = 0; tri = 0;
            continue;
        }
        if (mesh >= ~1u)
            continue;
        table[k * 4] = tri;
        table[k * 4 + 1] = mesh;
        /* The stage row addresses the packed output, even on the first
           upload. The dispatch list still reads unmodified input offsets. */
        table[k * 4 + 2] = r->unit / (compact == 2 ? 8u : 4u);
        if (materials)
            table[k * 4 + 2] |= (uint32_t)s->texture_indices[i] << 27;
        table[k * 4 + 3] = r->count | (r->kind & 1) << 9 | (r->prim & 7) << 10 | r->bone << 16;
        k++;
        tri += ntri;
    }
    mesh_upload(&span);
    if (k) {
        uint32_t row_bytes = reuse ? 0 : (uint32_t)k * 16, unit_at, wrap_at;
        /* If even the table would wrap, reserve both ranges together in the new ring.
           The input address alone is not an identity: the caller compacts its blocks. */
        if (!stage_hit && V.unit_size && V.unit_size == unit_bytes && V.ring_pos <= ring_bytes - row_bytes - wb &&
            !memcmp(V.unit_copy, units, unit_bytes)) {
            at = ring_alloc(row_bytes + wb, 16);
            unit_at = V.unit_at;
            V.unit_hits++;
            V.unit_saved += unit_bytes;
        } else {
            if (stage_hit) {
                V.unit_hits++;
                V.unit_saved += unit_bytes;
            } else V.unit_uploads++;
            /* A mesh copy or the allocation itself can open a new recording.
               Its job list has to be reserved in that same interval. */
            if (compact && (!V.pose_count || V.ring_pos > ring_bytes - row_bytes - wb - ub))
                list_bytes = POSE_LIMIT * 8;
            at = ring_alloc(row_bytes + wb + ub + list_bytes, 16);
            unit_at = at + row_bytes + wb;
            if (!stage_hit) memcpy(V.ring_map + unit_at, units, unit_bytes);
            if (compact) {
                uint32_t *list;
                if (!V.pose_count) V.pose_list = (unit_at + ub) / 16;
                list = (uint32_t *)(V.ring_map + 16 * V.pose_list);
                if (compact == 2) {
                    if (!V.has_stage && s->projection) {
                        const dw2_scene_projection *p = s->projection;
                        memcpy(V.view.change, p->change, sizeof p->change);
                        V.view.az = p->az;
                        V.view.projected = 1;
                    }
                    V.has_stage = 1;
                    V.stage_total += jobs;
                }
                uint32_t src = (stage_hit ? saved->input : unit_at) / 16;
                list += 2 * V.pose_count;
                for (pos = 0; pos < jobs; pos++) {
                    uint32_t v = offsets[pos];
                    list[2 * pos] = src + v;
                    list[2 * pos + 1] = unit_at / 16 + (compact == 2 ? v / 2 : v * 2);
                }
                V.pose_count += jobs;
            }
            if (!stage_hit && unit_bytes <= sizeof V.unit_copy) {
                V.unit_size = unit_bytes;
                V.unit_at = unit_at;
                memcpy(V.unit_copy, units, unit_bytes);
            }
        }
        wrap_at = at + row_bytes;
        if (wb) memcpy(V.ring_map + wrap_at, s->wraps, s->ntextures * 8);
        if (reuse) {
            at = saved ? saved->table : entry->table;
            /* The new submission fence protects the borrowed bytes even
               after the submit that uploaded them has completed. All
               addresses belong to this lap, so one interval suffices. */
            if (at < V.ring_begin) V.ring_begin = at;
            if (stage_hit && saved->input < V.ring_begin) V.ring_begin = saved->input;
            V.rows_reused += k;
            V.groups_reused++;
        } else {
            memcpy(V.ring_map + at, table, row_bytes);
            if (packed_hit) {
                V.rows_reused += k;
                V.groups_reused++;
            } else V.rows_built += k;
            if (saved && k == n) {
                saved->id = s->capture_id;
                saved->epoch = V.input_epoch;
                if (packed_rows) {
                    saved->packed_epoch = V.packed_epoch;
                    saved->first = (uint32_t)(table - packed_rows) / 4;
                    saved->jobs = jobs;
                }
                saved->count = k; saved->bytes = unit_bytes;
                saved->compact = compact; saved->multi = !!materials;
                saved->table = at; saved->triangles = tri;
                saved->input = unit_at;
                saved->alpha = vertex;
                saved->original_stage = compact == 2 && !s->projection;
            }
            if (entry && k == n && V.cur) {
                entry->serial = V.cb_serial;
                entry->frame = s->model_frame;
                entry->count = k; entry->bytes = unit_bytes; entry->multi = !!materials;
                entry->table = at; entry->triangles = tri;
                memcpy(entry->rows, rows, n * sizeof *rows);
                if (materials) memcpy(entry->indices, s->texture_indices, n);
            }
        }
        skin_rows_draw(d, s, at / 4, k, tri, unit_at / 4, materials, compact, wrap_at);
        if (failed)
            skin_rows_draw(failed, s, at / 4, k, tri, unit_at / 4, materials, compact, wrap_at);
    }
}

static void ring_field(uint32_t field)
{
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
    /* Only the independent 240 Hz path supplies capture IDs. */
    if (!V.scene_recent) {
        scene_priority = raise_scene_priority(GetCurrentThread());
        game_priority = raise_scene_priority(host_game_thread);
        scene_cpu_sample(0);
        static int logged;
        if (!logged) {
            host_log("vulkan: 240 Hz drawing thread priority %s, game thread %s",
                     scene_priority ? "above normal" : "unchanged", game_priority ? "above normal" : "unchanged");
            logged = 1;
        }
    }
#endif
    V.scene_recent = 6;
    if (ring_bytes != CROWD_RING || !field || field == V.scene_field) return;
    V.scene_field = field;
    /* Wrap before recording the field's first skin row. A presentation
       between its samples can keep borrowing the same input tables.
       Oversize fields still wrap through ring_alloc and its fences. */
    if (V.ring_pos > ring_bytes - (112u << 20)) {
        submit(0, 0, 0);
        V.ring_pos = V.ring_begin = V.ring_safe = 0;
        ++V.input_epoch;
    }
}

static void gpu_skin_draw(const dw2_gpu_draw *d, const dw2_gpu_draw *failed, const dw2_gpu_skin *s, const dw2_gpu_skin_row *rows,
                          int n, const void *units, unsigned int unit_bytes)
{
    struct tgt *t, *z;
    skin_set *materials = 0;
    ENTER;
    t = &T[d->target];
    z = d->ztarget >= 0 ? &T[d->ztarget] : 0;
    if (!t->used || (z && z->used != 2) || n <= 0 || n > SROW_MAX || !V.mbuf || !SROW || unit_bytes > RING_BYTES / 4) {
        LEAVE;
        return;
    }
    if (s->capture_id) ring_field((uint32_t)(s->capture_id >> 32));
    if (s->ntextures > 1 && !failed)
        materials = skin_table(s);
    if (s->ntextures <= 1 || materials) {
        skin_group(d, failed, s, rows, n, units, unit_bytes, materials);
    } else {
        /* Restore the original order, including pass/fail pairs, without
           touching the row offsets into the full unit buffer. */
        int first, next;
        dw2_gpu_draw part = *d, second;
        V.table_fallbacks++;
        for (first = 0; first < n; first = next) {
            unsigned int id = s->texture_indices[first];
            for (next = first + 1; next < n && s->texture_indices[next] == id; next++) {}
            part.texture = (int)s->textures[id];
            if (s->wraps) {
                uint32_t u = s->wraps[2 * id], v = s->wraps[2 * id + 1];
                part.wrap_u = (u >> 20) & 3; part.wrap_v = (v >> 20) & 3;
                part.tw = u & v & (1u << 26) ? 1 << ((u >> 22) & 15) : d->tw;
                part.th = u & v & (1u << 26) ? 1 << ((v >> 22) & 15) : d->th;
                part.clamp[0] = u & 1023; part.clamp[1] = (u >> 10) & 1023;
                part.clamp[2] = v & 1023; part.clamp[3] = (v >> 10) & 1023;
            }
            if (failed) {
                second = *failed;
                second.texture = part.texture;
                second.tw = part.tw; second.th = part.th;
                second.wrap_u = part.wrap_u; second.wrap_v = part.wrap_v;
                memcpy(second.clamp, part.clamp, sizeof part.clamp);
            }
            skin_group(&part, failed ? &second : 0, s, rows + first, next - first, units, unit_bytes, 0);
        }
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
    x += t->pad;
    /* (a pixel more on each side: the scaling's filter) */
    target_resolve_part(t, x * V.scale - 1, y * t->ymul * V.scale - 1, w * V.scale + 2, h * t->ymul * V.scale + 2);
    img_layout(&V.rb, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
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
        int row = x <= 0 && x + w >= t->w;
        int whole = row && y <= 0 && h >= t->h;
        int patch = t->multi.im && !t->reload && !whole;
        render_end();
        if (whole) {
            t->resolve = t->scene = 0;
            t->reload = t->multi.im != VK_NULL_HANDLE;
        }
        img_put(&V.up, 0, 0, w, h, rgba);
        img_layout(&t->i, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        if (t->pad && row) {     /* a picture for the whole screen: black beside it */
            blit(&black, 0, 0, 1, 1, t->i.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0, y * t->ymul * V.scale,
                 t->pad * V.scale, (y + h) * t->ymul * V.scale, VK_FILTER_NEAREST);
            blit(&black, 0, 0, 1, 1, t->i.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, (t->pad + t->w) * V.scale,
                 y * t->ymul * V.scale, t->i.w, (y + h) * t->ymul * V.scale, VK_FILTER_NEAREST);
        }
        x += t->pad;
        blit(&V.up, 0, 0, w, h, t->i.im, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, x * V.scale, y * t->ymul * V.scale,
             (x + w) * V.scale, (y + h) * t->ymul * V.scale, VK_FILTER_LINEAR);
        if (patch) {
            /* Expand only the written pixels. Resolving then reloading the
               whole image would lose per-sample colour outside the patch. */
            aa_pass(t, &t->multi, V.sample_key, 0, row ? 0 : x * V.scale, y * t->ymul * V.scale,
                    row ? t->i.w : w * V.scale, h * t->ymul * V.scale);
            t->resolve = 1;
        }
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
        int wide = x <= 0 && x + w >= t->w;
        int sx = wide ? 0 : (x + t->pad) * V.scale, sy = y * t->ymul * V.scale;
        int sw = wide ? t->i.w : w * V.scale, sh = h * t->ymul * V.scale;
        img *source = present_image(t, sx, sy, sw, sh);
        if (V.aa && t->scene && (t->multi.im || source == &V.filtered)) {
            int bit = V.scene_recent ? 2 : 1;
            if (!(V.aa_reported & bit)) {
                host_log("vulkan: %s on %s image %dx%d", dw2_aa_name(V.aa),
                         V.scene_recent ? "native 240" : "3D", sw, sh);
                V.aa_reported |= bit;
            }
        }
        show(source, sx, sy, sw, sh, wide ? 4 * (t->w + 2 * t->pad) : 4, wide ? 3 * t->w : 3);
    }
    if (V.want_scale != V.scale || V.want_pad != V.pad)
        rescale();
    aa_apply();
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
static int gpu_option(int which)
{
    if (which == DW2_OPT_GPU_POSE) return V.pose_pipeline != VK_NULL_HANDLE;
    if (which == DW2_OPT_GPU_WRAP) return V.tables && V.wrap_tables;
    return video_option(which);
}
static const dw2_gpu_api api = { gpu_target, gpu_texture, gpu_texture_part, gpu_texture_free, gpu_draw, gpu_read, gpu_write, gpu_show,
                                 gpu_flush, gpu_option, gpu_texture_copy, gpu_skin_draw, skin_texture_limit };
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

static void save_png(const char *path, const u8 *pixels, int w, int h, int channels)
{
    u32 row = (u32)w * 3 + 1, rawn = row * (u32)h, zn = 2 + rawn + 5 * (rawn / 65535 + 1) + 4, p = 0, a1 = 1, a2 = 0, i;
    u8 *raw = (u8 *)VirtualAlloc(0, rawn, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    u8 *z = (u8 *)VirtualAlloc(0, zn, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE), ihdr[13];
    HANDLE f;
    int y;
    if (raw && z) {
        for (y = 0; y < h; y++) {
            const u8 *src = pixels + (size_t)y * w * channels;
            u8 *dst = raw + (u32)y * row;
            *dst++ = 0;
            if (channels == 3) memcpy(dst, src, (size_t)w * 3);
            else for (int x = 0; x < w; ++x, src += 4, dst += 3) memcpy(dst, src, 3);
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
    save_png(path, (const u8 *)job + 16, dim[0], dim[1], 3);
    VirtualFree(job, 0, MEM_RELEASE);
}

#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
static DWORD WINAPI shot_encode(void *arg)
{
    char path[MAX_PATH + 80];
    (void)arg;
    if (vkWaitForFences(V.dev, 1, &shot.fence, VK_TRUE, UINT64_MAX) == VK_SUCCESS) {
        shot_path(path, sizeof path);
        save_png(path, shot.map, shot.w, shot.h, 4);
    } else host_log("screenshot readback failed");
    SetEvent(shot.done);
    return 0;
}

static void shot_submit(const img *src, int x, int y, int w, int h)
{
    VkCommandBufferBeginInfo bi = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
    VkMemoryBarrier barrier = { VK_STRUCTURE_TYPE_MEMORY_BARRIER };
    VkSubmitInfo si = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    uint32_t bytes = (uint32_t)w * h * 4;
    if (shot.done && WaitForSingleObject(shot.done, 0) != WAIT_OBJECT_0) return;
    if (!InterlockedExchange(&shot_requested, 0)) return;
    if (!shot.done) {
        VkCommandBufferAllocateInfo ai = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
        VkFenceCreateInfo fi = { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
        shot.done = CreateEventA(0, TRUE, TRUE, 0);
        if (!shot.done) {
            host_log("screenshot event unavailable");
            return;
        }
        ai.commandPool = V.pool;
        ai.commandBufferCount = 1;
        ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        CHECK(vkAllocateCommandBuffers(V.dev, &ai, &shot.cb));
        CHECK(vkCreateFence(V.dev, &fi, 0, &shot.fence));
    }
    ResetEvent(shot.done);
    if (bytes > shot.capacity) {
        if (shot.buffer) {
            vkDestroyBuffer(V.dev, shot.buffer, 0);
            vkFreeMemory(V.dev, shot.memory, 0);
        }
        buf_create(&shot.buffer, &shot.memory, &shot.map, bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT);
        shot.capacity = bytes;
    }
    shot.w = w; shot.h = h;
    CHECK(vkResetFences(V.dev, 1, &shot.fence));
    CHECK(vkResetCommandBuffer(shot.cb, 0));
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    CHECK(vkBeginCommandBuffer(shot.cb, &bi));
    copy_rectangle(shot.cb, src, x, y, w, h, shot.buffer);
    barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
    vkCmdPipelineBarrier(shot.cb, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_HOST_BIT,
                         0, 1, &barrier, 0, 0, 0, 0);
    CHECK(vkEndCommandBuffer(shot.cb));
    si.commandBufferCount = 1;
    si.pCommandBuffers = &shot.cb;
    CHECK(vkQueueSubmit(V.q, 1, &si, shot.fence));
    shot.source = src->im;
    if (!QueueUserWorkItem(shot_encode, 0, WT_EXECUTEDEFAULT)) shot_encode(0);
}

void vk_finish_screenshot(void)
{
    if (shot.done) WaitForSingleObject(shot.done, 1500);
}
#endif

/* ---------------------------------------------------------------- start */

/* Optional on x64. A graphics-only queue or a failed allocation leaves
   the old CPU transform path in place. No device feature is forced on. */
static int pose_init(void)
{
    VkShaderModuleCreateInfo m = { VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO };
    VkPipelineLayoutCreateInfo l = { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
    VkComputePipelineCreateInfo c = { VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO };
    VkCommandBufferAllocateInfo ai = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
    _Static_assert(sizeof V.view <= PC_BYTES, "sample camera fits in the compute push range");
    VkPushConstantRange range = { VK_SHADER_STAGE_COMPUTE_BIT, 0, PC_BYTES };
    char opt[8];
    V.wrap_tables = sizeof(void *) == 8 && !(GetEnvironmentVariableA("DW2_GPUWRAP", opt, sizeof opt) && opt[0] == '0');
    if (sizeof(void *) != 8 || !V.compute_queue ||
        (GetEnvironmentVariableA("DW2_GPUPOSE", opt, sizeof opt) && opt[0] == '0')) return 0;
    ai.commandPool = V.pool;
    ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    ai.commandBufferCount = CBN;
    l.setLayoutCount = 1;
    l.pSetLayouts = &V.ssl;
    l.pushConstantRangeCount = 1;
    l.pPushConstantRanges = &range;
    m.codeSize = sizeof pose_comp_spv;
    m.pCode = pose_comp_spv;
    c.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    c.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    c.stage.pName = "main";
    if (vkAllocateCommandBuffers(V.dev, &ai, V.prep) != VK_SUCCESS ||
        vkCreatePipelineLayout(V.dev, &l, 0, &V.pose_layout) != VK_SUCCESS ||
        vkCreateShaderModule(V.dev, &m, 0, &c.stage.module) != VK_SUCCESS) return 0;
    c.layout = V.pose_layout;
    if ((!V.poses && !pose_buffer(ring_bytes)) ||
        vkCreateComputePipelines(V.dev, VK_NULL_HANDLE, 1, &c, 0, &V.pose_pipeline) != VK_SUCCESS) return 0;
    if (V.multidraw && !(GetEnvironmentVariableA("DW2_GPUCULL", opt, sizeof opt) && opt[0] == '0')) {
        m.codeSize = sizeof visibility_spv;
        m.pCode = visibility_spv;
        if (vkCreateShaderModule(V.dev, &m, 0, &c.stage.module) != VK_SUCCESS ||
            vkCreateComputePipelines(V.dev, VK_NULL_HANDLE, 1, &c, 0, &V.visibility) != VK_SUCCESS)
            V.visibility = VK_NULL_HANDLE;
    }
    return 1;
}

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
    float prio[2] = { 1.0f, 1.0f };
    VkDeviceQueueCreateInfo qci = { VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
    VkPhysicalDeviceVulkan13Features f13 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
    VkPhysicalDeviceFeatures2 f2 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
    VkPhysicalDeviceVulkan13Features h13 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
    VkPhysicalDeviceFeatures2 h2 = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
    VkPhysicalDeviceDescriptorIndexingFeatures indexing = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES };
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
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
            qci.queueCount = qf[k].queueCount;
#endif
            V.compute_queue = (qf[k].queueFlags & VK_QUEUE_COMPUTE_BIT) != 0;
            V.multidraw = sizeof(void *) == 8 && h2.features.multiDrawIndirect && props.limits.maxDrawIndirectCount >= 512;
            V.stamp_bits = qf[k].timestampValidBits;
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
    qci.pQueuePriorities = prio;
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
    {
        int video_setting(int which);
        char opt[8];
        qci.queueCount = best == 3 && qci.queueCount >= 2 && video_setting(DW2_OPT_FPS) == 240 &&
            !(GetEnvironmentVariableA("DW2_ASYNC_PRESENT", opt, sizeof opt) && opt[0] == '0') ? 2 : 1;
    }
#else
    qci.queueCount = 1;
#endif
    f13.dynamicRendering = VK_TRUE;
    f2.features.dualSrcBlend = VK_TRUE;
    f2.features.multiDrawIndirect = V.multidraw;
    f2.features.depthClamp = VK_TRUE;
    f2.pNext = &f13;
    {
        char option[16] = { 0 };
        const VkPhysicalDeviceLimits *l = &props.limits;
        VkPhysicalDeviceDescriptorIndexingFeatures available = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES };
        h2.pNext = &available;
        vkGetPhysicalDeviceFeatures2(V.pd, &h2);
        h2.pNext = &h13;
        /* Set 0 still serves the ordinary draws. Set 2 is optional, with all
           sampled images bound at once and nonuniform indexing in render.frag. */
        if (available.shaderSampledImageArrayNonUniformIndexing &&
            l->maxBoundDescriptorSets >= 3 && l->maxPerStageResources >= SKIN_IMAGES + 2 &&
            l->maxDescriptorSetSamplers > SKIN_IMAGES && l->maxDescriptorSetSampledImages > SKIN_IMAGES &&
            l->maxPerStageDescriptorSamplers > SKIN_IMAGES && l->maxPerStageDescriptorSampledImages > SKIN_IMAGES &&
            !(GetEnvironmentVariableA("DW2_SKINTABLE", option, sizeof option) && option[0] == '0')) {
            indexing.shaderSampledImageArrayNonUniformIndexing = VK_TRUE;
            indexing.pNext = &f13;
            f2.pNext = &indexing;
            V.tables = 1;
        }
    }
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
    if (qci.queueCount == 2 && vkCreateDevice(V.pd, &dci, 0, &V.dev) < 0) {
        V.dev = 0;
        qci.queueCount = 1;
    }
    if (!V.dev && V.tables && vkCreateDevice(V.pd, &dci, 0, &V.dev) < 0) {
        V.tables = 0;
        f2.pNext = &f13;
        V.dev = 0;
    }
    if (!V.dev && V.pwait && vkCreateDevice(V.pd, &dci, 0, &V.dev) < 0) {   /* not with them: as before, then */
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
    V.verbose = GetEnvironmentVariableA("DW2_GPUSTATS", 0, 0) != 0;
    V.plain = GetEnvironmentVariableA("DW2_PLAINDRAWS", 0, 0) != 0;     /* (to compare: draw_solid, draw_clears) */
    if (V.stamp_bits && V.stamp_bits <= 64 && (V.verbose || sizeof(void *) == 8)) {
        VkQueryPoolCreateInfo qi = { VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO };
        qi.queryType = VK_QUERY_TYPE_TIMESTAMP;
        qi.queryCount = 2 * CBN;
        V.stamp_period = props.limits.timestampPeriod;
        if (vkCreateQueryPool(V.dev, &qi, 0, &V.stamps) != VK_SUCCESS) {
            V.stamps = VK_NULL_HANDLE;
            host_log("vulkan: GPU timestamps unavailable");
        }
    }
    V.timed = V.verbose && V.stamps;
    vkGetPhysicalDeviceMemoryProperties(V.pd, &V.memp);
    V.discrete = props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;
    InitializeCriticalSection(&V.lock);
    V.wnd = wnd;
    V.scale = V.want_scale = scale;
    V.aa_modes = aa_modes(&props.limits);
    host_log("vulkan: anti-aliasing support: FXAA, MSAA 2x %s, MSAA 4x %s",
             V.aa_modes & (1u << DW2_AA_MSAA2) ? "yes" : "no", V.aa_modes & (1u << DW2_AA_MSAA4) ? "yes" : "no");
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
    for (i = 0; i < 16; i++) {
        VkSemaphoreCreateInfo sci2 = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
        if (i < 8) CHECK(vkCreateSemaphore(V.dev, &sci2, 0, &V.sem_acq[i]));
        CHECK(vkCreateSemaphore(V.dev, &sci2, 0, &V.sem_done[i]));
    }
    {
        uint32_t bytes = RING_BYTES;
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
        int video_setting(int which);
        char opt[8];
        if (V.discrete && V.compute_queue && props.limits.maxStorageBufferRange >= CROWD_RING &&
            video_setting(DW2_OPT_FPS) == 240 &&
            !(GetEnvironmentVariableA("DW2_GPUPOSE", opt, sizeof opt) && opt[0] == '0')) {
            VkMemoryPropertyFlags need = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT |
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
            for (i = 0; i < V.memp.memoryTypeCount; ++i) {
                VkMemoryType type = V.memp.memoryTypes[i];
                if ((type.propertyFlags & need) == need && V.memp.memoryHeaps[type.heapIndex].size >= (8ull << 30)) {
                    if (pose_buffer(CROWD_RING)) bytes = CROWD_RING;
                    break;
                }
            }
        }
#endif
        buf_create(&V.ring, &V.ring_mem, &V.ring_map, bytes, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT |
                   VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
    }
    V.rbuf_size = 8u << 20;
    buf_create(&V.rbuf, &V.rbuf_mem, &V.rbuf_map, V.rbuf_size, VK_BUFFER_USAGE_TRANSFER_DST_BIT);
    {
        VkDescriptorSetLayoutBinding b = { 0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0 };
        VkDescriptorSetLayoutCreateInfo lci = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
        VkDescriptorPoolSize ps = { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 2 * NTEX + NTGT + 8 };
        VkDescriptorPoolCreateInfo dpci = { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
        VkSamplerCreateInfo smp = { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };
        VkPushConstantRange pr = { VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, PC_BYTES };
        VkDescriptorSetLayout sets[3];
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
        smp.magFilter = smp.minFilter = VK_FILTER_LINEAR;
        CHECK(vkCreateSampler(V.dev, &smp, 0, &V.aa_sampler));
        {   /* set 1 (skin.vert): the meshes and the ring, as storage buffers */
            VkShaderStageFlags stages = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_COMPUTE_BIT;
            VkDescriptorSetLayoutBinding sb[3] = { { 0, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, stages, 0 },
                                                   { 1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, stages, 0 },
                                                   { 2, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, stages, 0 } };
            VkDescriptorPoolSize sps = { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 3 };
            VkDescriptorSetAllocateInfo sai = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
            VkDescriptorBufferInfo bi[3];
            VkWriteDescriptorSet wr = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
            VkBufferCreateInfo bci = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
            VkMemoryRequirements mr;
            VkMemoryAllocateInfo mai = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
            lci.bindingCount = 3; lci.pBindings = sb;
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
            if (!pose_init()) V.pose_pipeline = VK_NULL_HANDLE;
            bi[2] = bi[1];
            if (V.pose_pipeline) bi[2].buffer = V.poses;
            host_log("vulkan: bone transforms on %s", V.pose_pipeline ? "GPU" : "CPU");
            wr.dstSet = V.sset; wr.dstBinding = 0; wr.descriptorCount = 3;
            wr.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER; wr.pBufferInfo = bi;
            vkUpdateDescriptorSets(V.dev, 1, &wr, 0, 0);
            MC = (struct mesh *)VirtualAlloc(0, MESH_N * sizeof *MC, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
#ifdef _WIN64
            {
                char opt[4];
                if (GetEnvironmentVariableA("DW2_ROWCACHE", opt, sizeof opt) != 1 || opt[0] != '0')
                    row_cache = VirtualAlloc(0, ROW_CACHE_SIZE * sizeof *row_cache, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            }
#endif
            SROW = (uint32_t *)VirtualAlloc(0, SROW_MAX * 16, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            if (sizeof(void *) == 8)
                packed_rows = VirtualAlloc(0, PACKED_ROWS * 16, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        }
        sets[0] = V.dsl; sets[1] = V.ssl;
        plci.setLayoutCount = 2; plci.pSetLayouts = sets;
        plci.pushConstantRangeCount = 1; plci.pPushConstantRanges = &pr;
        if (V.tables) {
            b.descriptorCount = SKIN_IMAGES;
            lci.bindingCount = 1; lci.pBindings = &b;
            ps.descriptorCount = SKIN_SETS * SKIN_IMAGES;
            dpci.maxSets = SKIN_SETS; dpci.poolSizeCount = 1; dpci.pPoolSizes = &ps;
            smi.codeSize = sizeof table_frag_spv; smi.pCode = table_frag_spv;
            if (vkCreateDescriptorSetLayout(V.dev, &lci, 0, &V.tsl) < 0 ||
                vkCreateDescriptorPool(V.dev, &dpci, 0, &V.tpool) < 0 ||
                vkCreateShaderModule(V.dev, &smi, 0, &V.tfs) < 0) {
                V.tables = 0;
            } else {
                sets[2] = V.tsl;
                plci.setLayoutCount = 3;
                if (vkCreatePipelineLayout(V.dev, &plci, 0, &V.playout) < 0)
                    V.tables = 0;
            }
        }
        if (!V.tables) {
            plci.setLayoutCount = 2;
            CHECK(vkCreatePipelineLayout(V.dev, &plci, 0, &V.playout));
        }
        host_log("vulkan: up to %d textures per skinned draw", skin_texture_limit());
        smi.codeSize = sizeof aa_vert_spv; smi.pCode = aa_vert_spv;
        CHECK(vkCreateShaderModule(V.dev, &smi, 0, &V.aa_vs));
        smi.codeSize = sizeof aa_frag_spv; smi.pCode = aa_frag_spv;
        CHECK(vkCreateShaderModule(V.dev, &smi, 0, &V.aa_fs));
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
#if defined(_WIN64) && !defined(DW2_HOST_LINUX)
    if (qci.queueCount == 2) start_presenter();
#endif
    V.ok = 1;
    fp_leave(&fp);
    return 1;
fail:
    fp_leave(&fp);
    return 0;
}
