#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <vector>

/* Track files contain only a strip of ground along the road. This fills the
 * gaps between nearby parts of the road, so more of the track can be shown
 * without pieces of it hanging in the air. */
namespace nfs::game {

struct Point
{
    float x = 0.0F;
    float z = 0.0F; /* Height */
    float y = 0.0F;
};

struct GroundPolygon
{
    std::array<Point, 4> points{};
    std::int16_t texture = 0;
    bool opaque = true;
};

struct Track
{
    std::vector<Point> chunks; /* Reference position of each chunk */
    std::vector<GroundPolygon> ground;
};

/* Returns an empty track when the file is malformed. */
Track parseTrack(std::span<const std::uint8_t> file);

struct TerrainModel
{
    Point origin;
    std::vector<Point> vertices; /* Relative to the origin */
    std::vector<GroundPolygon> polygons; /* Relative to the origin */
    std::vector<std::array<std::uint8_t, 4>> indices; /* One entry per polygon */
};

class Terrain
{
public:
    static constexpr float CELL = 8.0F;

    Terrain() = default;
    explicit Terrain(const Track& track);

    /* Whether there is original or added ground at the position. */
    bool covered(float x, float y) const;
    /* Whether ground continues all the way between two chunks. */
    bool connected(std::int32_t from, std::int32_t to) const;
    std::int32_t chunkCount() const
    {
        return static_cast<std::int32_t>(m_chunks.size());
    }
    /* Added ground only, split into models with at most 256 vertices. */
    std::vector<TerrainModel> models() const;

private:
    enum class Cover : std::uint8_t
    {
        None,
        Ground,
        Added,
    };

    void rasterize(const std::vector<GroundPolygon>& ground);
    void selectGaps();
    void lowerEdges();
    void solveHeights();
    void pushBelowGround(const std::vector<GroundPolygon>& ground);
    bool isAdded(const std::array<std::size_t, 4>& corners) const;
    void spreadTextures();
    std::size_t at(std::int32_t column, std::int32_t row) const
    {
        return static_cast<std::size_t>(row) * static_cast<std::size_t>(m_columns) + static_cast<std::size_t>(column);
    }

    std::vector<Point> m_chunks;
    std::int32_t m_columns = 0;
    std::int32_t m_rows = 0;
    float m_left = 0.0F;
    float m_bottom = 0.0F;
    std::vector<Cover> m_cover;
    std::vector<float> m_heights;
    std::vector<std::int16_t> m_textures;
};

/* Track chunks drawn from one position. The game caches 100 chunks and loads
 * them in groups of 8, so leave room for partly used groups. */
constexpr std::size_t VIEW_CHUNK_COUNT = 72;

/* Track files list only the nearest chunks visible from each chunk, ending
 * with -1. Appends further chunks which are connected by ground. */
void extendChunkList(std::span<std::int16_t> list, std::int32_t chunk, const Terrain& terrain);

/* Whole-track objects are stored as a list of models and a list of placed
 * objects. Both start with an 8-byte header: size, type, record count. */
struct TrackObjects
{
    std::vector<std::uint8_t> models;
    std::vector<std::uint8_t> instances;
};

/* Existing blocks may be empty; malformed blocks are kept without additions. */
TrackObjects appendTerrain(std::span<const std::uint8_t> models, std::span<const std::uint8_t> instances, std::span<const TerrainModel> terrain);

}

extern "C" std::int32_t terrain_load_wrap(std::int32_t track, void* file, std::int32_t size, void* modelsAddress, void* instancesAddress);
extern "C" std::int32_t extend_chunk_list_wrap(void* list, std::int32_t chunk);
