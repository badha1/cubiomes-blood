// Measures common operations of the C library. `speed.blood` does the same work in the same order,
// and `speed.sh` checks that the checksums agree and prints the table of the README.
#include "generator.h"
#include "finders.h"
#include "quadbase.h"
#include "terrainnoise.h"
#include "loot/loot_tables.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PRIME 1099511628211ULL
#define HASH 1469598103934665603ULL

static double now(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e9 + t.tv_nsec;
}

/// Prints the best time per run of five rounds in nanoseconds, and a checksum of the results.
static void measure(const char *name, int count, uint64_t (*run)(int))
{
    double best = 1e300;
    uint64_t h = 0;
    for (int round = 0; round < 5; round++)
    {
        h = HASH;
        double start = now();
        for (int i = 0; i < count; i++)
            h = (h ^ run(i)) * PRIME;
        double elapsed = now() - start;
        if (elapsed < best)
            best = elapsed;
    }
    printf("%s %.1f %llu\n", name, best / count, (unsigned long long)h);
}

/// A checksum of every 61st cell, which takes next to no time.
static uint64_t sample(const int *cells, int n)
{
    uint64_t h = HASH;
    for (int i = 0; i < n; i += 61)
        h = (h ^ (uint32_t)cells[i]) * PRIME;
    return h;
}

static Generator g;
static TerrainNoise terrain;
static int cells[512 * 512 * 4];
static float heights[512 * 512];
static int surfaces[64 * 64];
static uint8_t blocks[64 * 64][384];
static Range range;
static BiomeFilter filter;
static StructureConfig hut;
static const LootTableContext *table;
static LootTableState loot;

static void setup(int mc, int dim)
{
    setupGenerator(&g, mc, 0);
    applySeed(&g, dim, 7);
}

static uint64_t run_seed(int i)
{
    applySeed(&g, DIM_OVERWORLD, i);
    return getBiomeAt(&g, 4, 0, 15, 0);
}
static uint64_t run_find_point(int i)
{
    applySeed(&g, DIM_OVERWORLD, i);
    return getBiomeAt(&g, 4, 0, 15, 0) == cherry_grove;
}
static uint64_t run_find_area(int i)
{
    return checkForBiomes(&g, cells, range, DIM_OVERWORLD, i, &filter, 0) != 0;
}
static uint64_t run_map(int i)
{
    range.x = i * 700 + 100;
    range.z = i * -300;
    genBiomes(&g, cells, range);
    return sample(cells, range.sx * range.sz);
}
static uint64_t run_heights(int i)
{
    mapApproxHeight(heights, cells, &g, 0, i * 700, 300, 128, 128);
    return sample(cells, 128 * 128);
}
static uint64_t run_terrain(int i)
{
    generateRegion(&terrain, 70 + i * 9, 0, 4, 4, blocks, 0, 48, surfaces, 0);
    uint64_t h = HASH;
    for (int n = 0; n < 64 * 64 * 384; n += 61)
        h = (h ^ blocks[n / 384][n % 384]) * PRIME;
    return h;
}
static uint64_t run_strongholds(int i)
{
    StrongholdIter it;
    applySeed(&g, DIM_OVERWORLD, i);
    initFirstStronghold(&it, g.mc, i);
    uint64_t h = HASH;
    for (int n = 0; n < 3; n++)
    {
        nextStronghold(&it, &g);
        h = (h ^ (uint32_t)it.pos.x) * PRIME;
    }
    return h;
}
static uint64_t run_spawn(int i)
{
    applySeed(&g, DIM_OVERWORLD, i);
    return (uint32_t)getSpawn(&g).x;
}
static uint64_t run_centers(int i)
{
    static Pos centers[200];
    static int sizes[200];
    range.x = i * 900;
    range.z = 0;
    return getBiomeCenters(centers, sizes, 200, &g, range, forest, 10, 1, 0);
}
static uint64_t run_villages(int i)
{
    Pos p;
    if (!getStructurePos(Village, g.mc, 7, i % 40 - 20, i / 40 - 20, &p))
        return 2;
    return isViableStructurePos(Village, &g, p.x, p.z, 0) != 0;
}
static uint64_t run_quads(int i)
{
    static Pos found[100];
    return scanForQuads(hut, 128, i, low20QuadIdeal, 20, hut.salt, -1000, -1000, 2000, 2000, found, 100);
}
static uint64_t run_loot(int i)
{
    set_loot_seed(&loot, i);
    generate_loot(table, &loot);
    return loot.generated_item_count;
}

static void measure_map(const char *name, int mc, int dim, int scale, int size, int count)
{
    setup(mc, dim);
    range = (Range){scale, 0, 0, size, size, 15, 1};
    measure(name, count, run_map);
}

int main(void)
{
    setup(MC_26_4, DIM_OVERWORLD);
    measure("seed", 2000, run_seed);
    measure("find.point", 5000, run_find_point);
    int grove[] = {cherry_grove}, bamboo[] = {bamboo_jungle};
    range = (Range){4, -25, -25, 51, 51, 15, 1};
    setupBiomeFilter(&filter, MC_26_4, 0, grove, 1, 0, 0, 0, 0);
    measure("find.area", 200, run_find_area);
    setup(MC_1_17, DIM_OVERWORLD);
    setupBiomeFilter(&filter, MC_1_17, 0, bamboo, 1, 0, 0, 0, 0);
    measure("find.area.17", 2000, run_find_area);

    measure_map("map.26", MC_26_4, DIM_OVERWORLD, 4, 256, 4);
    measure_map("map.26.block", MC_26_4, DIM_OVERWORLD, 1, 512, 4);
    measure_map("map.17", MC_1_17, DIM_OVERWORLD, 4, 256, 10);
    measure_map("map.17.block", MC_1_17, DIM_OVERWORLD, 1, 512, 5);
    measure_map("map.nether", MC_26_4, DIM_NETHER, 4, 256, 10);
    measure_map("map.end", MC_26_4, DIM_END, 4, 256, 10);

    setup(MC_26_4, DIM_OVERWORLD);
    measure("heights", 4, run_heights);
    setupTerrainNoise(&terrain, MC_26_4, 0);
    initTerrainNoise(&terrain, 5, DIM_OVERWORLD);
    measure("terrain", 3, run_terrain);
    measure("spawn", 20, run_spawn);
    measure("strongholds", 5, run_strongholds);
    setup(MC_26_4, DIM_OVERWORLD);
    range = (Range){4, 0, 0, 150, 150, 15, 1};
    measure("patches", 4, run_centers);
    measure("villages", 1600, run_villages);
    getStructureConfig(Swamp_Hut, MC_26_4, &hut);
    measure("quads", 20, run_quads);
    if (!init_loot_table_name(&table, "chests/buried_treasure", MC_26_4))
        return 1;
    set_loot_prng_type(&loot, JAVA_RANDOM);
    measure("loot", 50000, run_loot);
    return 0;
}
