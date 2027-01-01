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
    std::span<const Point> chunks() const
    {
        return m_chunks;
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

/* The game has room for this many chunks. */
constexpr std::size_t MAX_CHUNKS = 300;

/* Track files list only the nearest chunks visible from each chunk. Copies
 * that list, then adds all other chunks, nearest first. Unused entries are -1. */
void listAllChunks(std::span<std::int16_t> list, std::span<const std::int16_t> visible, std::int32_t chunk, std::span<const Point> chunks);

/* Density of the thinnest fog of a track. The original made it to hide where the track used to
 * end, so it is thinner where the whole track is drawn. */
float thinnestFogDensity(float original, std::int32_t track, std::int32_t playMode);

/* Number of the fog table (0 thinnest, 19 densest) for a foggy stretch that the original does not
 * have, 0 outside of one. */
std::int32_t extraFogDensity(std::int32_t track, std::int32_t trackPoint, std::int32_t playMode);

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

/* Returns 1 when the whole track is to be drawn, 0 for Monolithic Studios or without a track. */
extern "C" std::int32_t terrain_load_wrap(std::int32_t track, void* file, std::int32_t size, void* modelsAddress, void* instancesAddress);
extern "C" void fog_density_wrap(float* thinnest, std::int32_t track, std::int32_t playMode);
extern "C" std::int32_t extra_fog_wrap(std::int32_t track, std::int32_t trackPoint, std::int32_t playMode);
extern "C" std::int32_t view_chunk_list_wrap(void* list, void* visible, std::int32_t chunk, std::int32_t limit);
