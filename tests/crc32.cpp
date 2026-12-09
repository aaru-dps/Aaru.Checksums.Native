//
// Created by claunia on 5/10/21.
//

#include <climits>
#include <cstdint>
#include <cstring>

#include "../library.h"
#include "../crc32.h"
#include "gtest/gtest.h"

#define EXPECTED_CRC32           0x2B6E6854
#define EXPECTED_CRC32_15BYTES   0xad6da727
#define EXPECTED_CRC32_31BYTES   0xa2ad2faa
#define EXPECTED_CRC32_63BYTES   0xbff6a341
#define EXPECTED_CRC32_2352BYTES 0x08ba93ea

static const uint8_t *buffer;
static const uint8_t *buffer_misaligned;

class crc32Fixture : public ::testing::Test
{
public:
    crc32Fixture()
    {
        // initialization;
        // can also be done in SetUp()
    }

protected:
    void SetUp()
    {
        char path[PATH_MAX];
        char filename[PATH_MAX];

        getcwd(path, PATH_MAX);
        snprintf(filename, PATH_MAX, "%s/data/random", path);

        FILE *file = fopen(filename, "rb");
        buffer     = (const uint8_t *)malloc(1048576);
        fread((void *)buffer, 1, 1048576, file);
        fclose(file);

        buffer_misaligned = (const uint8_t *)malloc(1048577);
        memcpy((void *)(buffer_misaligned + 1), buffer, 1048576);
    }

    void TearDown()
    {
        free((void *)buffer);
        free((void *)buffer_misaligned);
    }

    ~crc32Fixture()
    {
        // resources cleanup, no exceptions allowed
    }

    // shared user data
};

TEST_F(crc32Fixture, crc32_auto)
{
    crc32_ctx *ctx = crc32_init();
    uint32_t   crc;

    EXPECT_NE(ctx, nullptr);

    crc32_update(ctx, buffer, 1048576);
    crc32_final(ctx, &crc);

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_slicing)
{
    uint32_t crc = CRC32_ISO_SEED;

    crc32_slicing(&crc, buffer, 1048576);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_auto_misaligned)
{
    crc32_ctx *ctx = crc32_init();
    uint32_t   crc;

    EXPECT_NE(ctx, nullptr);

    crc32_update(ctx, buffer_misaligned + 1, 1048576);
    crc32_final(ctx, &crc);

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_slicing_misaligned)
{
    uint32_t crc = CRC32_ISO_SEED;

    crc32_slicing(&crc, buffer_misaligned + 1, 1048576);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_auto_15bytes)
{
    crc32_ctx *ctx = crc32_init();
    uint32_t   crc;

    EXPECT_NE(ctx, nullptr);

    crc32_update(ctx, buffer, 15);
    crc32_final(ctx, &crc);

    EXPECT_EQ(crc, EXPECTED_CRC32_15BYTES);
}

TEST_F(crc32Fixture, crc32_slicing_15bytes)
{
    uint32_t crc = CRC32_ISO_SEED;

    crc32_slicing(&crc, buffer, 15);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_15BYTES);
}

TEST_F(crc32Fixture, crc32_auto_31bytes)
{
    crc32_ctx *ctx = crc32_init();
    uint32_t   crc;

    EXPECT_NE(ctx, nullptr);

    crc32_update(ctx, buffer, 31);
    crc32_final(ctx, &crc);

    EXPECT_EQ(crc, EXPECTED_CRC32_31BYTES);
}

TEST_F(crc32Fixture, crc32_slicing_31bytes)
{
    uint32_t crc = CRC32_ISO_SEED;

    crc32_slicing(&crc, buffer, 31);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_31BYTES);
}

TEST_F(crc32Fixture, crc32_auto_63bytes)
{
    crc32_ctx *ctx = crc32_init();
    uint32_t   crc;

    EXPECT_NE(ctx, nullptr);

    crc32_update(ctx, buffer, 63);
    crc32_final(ctx, &crc);

    EXPECT_EQ(crc, EXPECTED_CRC32_63BYTES);
}

TEST_F(crc32Fixture, crc32_slicing_63bytes)
{
    uint32_t crc = CRC32_ISO_SEED;

    crc32_slicing(&crc, buffer, 63);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_63BYTES);
}

TEST_F(crc32Fixture, crc32_auto_2352bytes)
{
    crc32_ctx *ctx = crc32_init();
    uint32_t   crc;

    EXPECT_NE(ctx, nullptr);

    crc32_update(ctx, buffer, 2352);
    crc32_final(ctx, &crc);

    EXPECT_EQ(crc, EXPECTED_CRC32_2352BYTES);
}

TEST_F(crc32Fixture, crc32_slicing_2352bytes)
{
    uint32_t crc = CRC32_ISO_SEED;

    crc32_slicing(&crc, buffer, 2352);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_2352BYTES);
}

#if defined(__x86_64__) || defined(__amd64) || defined(_M_AMD64) || defined(_M_X64) || defined(__I386__) || \
    defined(__i386__) || defined(__THW_INTEL) || defined(_M_IX86)
TEST_F(crc32Fixture, crc32_clmul)
{
    if(!have_clmul()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_clmul(~crc, buffer, 1048576);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_clmul_misaligned)
{
    if(!have_clmul()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_clmul(~crc, buffer_misaligned + 1, 1048576);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_clmul_15bytes)
{
    if(!have_clmul()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_clmul(~crc, buffer, 15);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_15BYTES);
}

TEST_F(crc32Fixture, crc32_clmul_31bytes)
{
    if(!have_clmul()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_clmul(~crc, buffer, 31);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_31BYTES);
}

TEST_F(crc32Fixture, crc32_clmul_63bytes)
{
    if(!have_clmul()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_clmul(~crc, buffer, 63);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_63BYTES);
}

TEST_F(crc32Fixture, crc32_clmul_2352bytes)
{
    if(!have_clmul()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_clmul(~crc, buffer, 2352);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_2352BYTES);
}

#endif

#if defined(__aarch64__) || defined(_M_ARM64) || defined(__arm__) || defined(_M_ARM)
#if __ARM_ARCH >= 7
TEST_F(crc32Fixture, crc32_arm_crc32)
{
    if(!have_arm_crc32()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = armv8_crc32_little(crc, buffer, 1048576);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_arm_crc32_misaligned)
{
    if(!have_arm_crc32()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = armv8_crc32_little(crc, buffer_misaligned + 1, 1048576);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_arm_crc32_15bytes)
{
    if(!have_arm_crc32()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = armv8_crc32_little(crc, buffer, 15);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_15BYTES);
}

TEST_F(crc32Fixture, crc32_arm_crc32_31bytes)
{
    if(!have_arm_crc32()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = armv8_crc32_little(crc, buffer, 31);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_31BYTES);
}

TEST_F(crc32Fixture, crc32_arm_crc32_63bytes)
{
    if(!have_arm_crc32()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = armv8_crc32_little(crc, buffer, 63);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_63BYTES);
}

TEST_F(crc32Fixture, crc32_arm_crc32_2352bytes)
{
    if(!have_arm_crc32()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = armv8_crc32_little(crc, buffer, 2352);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_2352BYTES);
}

#endif

TEST_F(crc32Fixture, crc32_vmull)
{
    if(!have_neon()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_vmull(~crc, buffer, 1048576);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_vmull_misaligned)
{
    if(!have_neon()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_vmull(~crc, buffer_misaligned + 1, 1048576);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32);
}

TEST_F(crc32Fixture, crc32_vmull_15bytes)
{
    if(!have_neon()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_vmull(~crc, buffer, 15);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_15BYTES);
}

TEST_F(crc32Fixture, crc32_vmull_31bytes)
{
    if(!have_neon()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_vmull(~crc, buffer, 31);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_31BYTES);
}

TEST_F(crc32Fixture, crc32_vmull_63bytes)
{
    if(!have_neon()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_vmull(~crc, buffer, 63);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_63BYTES);
}

TEST_F(crc32Fixture, crc32_vmull_2352bytes)
{
    if(!have_neon()) return;

    uint32_t crc = CRC32_ISO_SEED;

    crc = ~crc32_vmull(~crc, buffer, 2352);

    crc ^= CRC32_ISO_SEED;

    EXPECT_EQ(crc, EXPECTED_CRC32_2352BYTES);
}

#endif

// A second update whose data starts at every possible alignment must give the same CRC as a single pass.
// The folding implementations used to lose part of the previous CRC when 1 to 3 bytes preceded a 16-byte boundary.
static const uint32_t split_lengths[] = {1, 3, 4, 15, 16, 17, 31, 64, 100, 1000};

TEST_F(crc32Fixture, crc32_auto_split_alignments)
{
    for(uint32_t offset = 0; offset < 16; offset++)
        for(uint32_t second : split_lengths)
        {
            const uint32_t first    = 32 + offset;
            uint32_t       expected = CRC32_ISO_SEED;
            uint32_t       crc;

            crc32_slicing(&expected, buffer, first + second);
            expected ^= CRC32_ISO_SEED;

            crc32_ctx *ctx = crc32_init();
            EXPECT_NE(ctx, nullptr);
            crc32_update(ctx, buffer, first);
            crc32_update(ctx, buffer + first, second);
            crc32_final(ctx, &crc);
            crc32_free(ctx);

            EXPECT_EQ(crc, expected) << "offset " << offset << ", second length " << second;
        }
}

// Short inputs placed at the very end of an allocation, so reading past them is visible to memory checkers
TEST_F(crc32Fixture, crc32_auto_short_lengths)
{
    for(uint32_t len = 0; len < 16; len++)
    {
        uint8_t *tail     = (uint8_t *)malloc(len ? len : 1);
        uint32_t expected = CRC32_ISO_SEED;
        uint32_t crc;

        memcpy(tail, buffer, len);
        crc32_slicing(&expected, tail, len);
        expected ^= CRC32_ISO_SEED;

        crc32_ctx *ctx = crc32_init();
        EXPECT_NE(ctx, nullptr);
        crc32_update(ctx, tail, len);
        crc32_final(ctx, &crc);
        crc32_free(ctx);
        free(tail);

        EXPECT_EQ(crc, expected) << "length " << len;
    }
}

#if defined(__x86_64__) || defined(__amd64) || defined(_M_AMD64) || defined(_M_X64) || defined(__I386__) || \
    defined(__i386__) || defined(__THW_INTEL) || defined(_M_IX86)
TEST_F(crc32Fixture, crc32_clmul_split_alignments)
{
    if(!have_clmul()) return;

    for(uint32_t offset = 0; offset < 16; offset++)
        for(uint32_t second : split_lengths)
        {
            const uint32_t first    = 32 + offset;
            uint32_t       expected = CRC32_ISO_SEED;
            uint32_t       crc      = CRC32_ISO_SEED;

            crc32_slicing(&expected, buffer, first + second);

            crc = ~crc32_clmul(~crc, buffer, first);
            crc = ~crc32_clmul(~crc, buffer + first, second);

            EXPECT_EQ(crc, expected) << "offset " << offset << ", second length " << second;
        }
}
#endif

#if defined(__aarch64__) || defined(_M_ARM64) || defined(__arm__) || defined(_M_ARM)
TEST_F(crc32Fixture, crc32_vmull_split_alignments)
{
    if(!have_neon()) return;

    for(uint32_t offset = 0; offset < 16; offset++)
        for(uint32_t second : split_lengths)
        {
            const uint32_t first    = 32 + offset;
            uint32_t       expected = CRC32_ISO_SEED;
            uint32_t       crc      = CRC32_ISO_SEED;

            crc32_slicing(&expected, buffer, first + second);

            crc = ~crc32_vmull(~crc, buffer, first);
            crc = ~crc32_vmull(~crc, buffer + first, second);

            EXPECT_EQ(crc, expected) << "offset " << offset << ", second length " << second;
        }
}
#endif
