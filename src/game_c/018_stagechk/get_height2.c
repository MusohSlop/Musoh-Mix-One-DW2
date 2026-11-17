typedef struct CollisionObject CollisionObject;
CollisionObject *GetHeightCobj(int, int, float *, float *, float *);
float GetHeightFobj(int, int, float *, float *, int);
void sceVu0FTOI0Vector(int *, float *);
void sceVu0ITOF0Vector(float *, int *);
void sceVu0Normalize(float *, float *);
void sceVu0OuterProduct(float *, float *, float *);
void sceVu0ScaleVector(float *, float *, float);

typedef struct TerrainCell {
    unsigned char prefix[12];
    float height;
    unsigned char pad10[6];
    unsigned short flags;
} TerrainCell;
extern TerrainCell *Stg_basep;

enum {
    TERRAIN_SAMPLE_SPACING = 500,
    TERRAIN_SAMPLE_COUNT = 161,
    TERRAIN_MAX_COORDINATE = (TERRAIN_SAMPLE_COUNT - 1) * TERRAIN_SAMPLE_SPACING,
    COLLISION_CELL_SPACING = 5000,
    TERRAIN_WALK_ATTRIBUTE_MASK = 7
};

typedef TerrainCell TerrainSampleRow[TERRAIN_SAMPLE_COUNT];

typedef float TerrainVector[4] __attribute__((aligned(16)));
typedef int TerrainIntVector[4] __attribute__((aligned(16)));

float get_height2(TerrainVector position, TerrainVector normal, void **ground, int mode)
{
    TerrainVector tile_vector;
    TerrainVector edge;
    TerrainIntVector coordinate;
    TerrainVector hit_position;
    int world_x, world_z, tile_z, cell_x, cell_z;
    int height_mode;
    int tile_x;
    float pos_z;
    float pos_x;
    float normal_y;
    float height;
    float offset_z;
    float offset_x;
    float base_height;
    CollisionObject *hit;
    int tile_origin_x, tile_origin_z;
    const TerrainCell *cell;
    const TerrainCell *next_row;

    normal[0] = 0.0f;
    normal[1] = -1.0f;
    normal[2] = 0.0f;
    height_mode = mode;
    normal[3] = 0.0f;
    height = normal[0];
    pos_x = position[0];
    if (height <= pos_x) {
        pos_z = position[2];
        if (height <= pos_z) {
            if ((pos_x <= (float)TERRAIN_MAX_COORDINATE) && (pos_z <= (float)TERRAIN_MAX_COORDINATE)) {
                sceVu0ScaleVector(tile_vector, position, (1.0f / TERRAIN_SAMPLE_SPACING));
                sceVu0ScaleVector(&edge[0], position, (1.0f / COLLISION_CELL_SPACING));
                sceVu0FTOI0Vector(coordinate, position);
                world_x = coordinate[0];
                world_z = coordinate[2];
                sceVu0FTOI0Vector(&coordinate[0], tile_vector);
                tile_x = coordinate[0];
                tile_z = coordinate[2];
                sceVu0FTOI0Vector(coordinate, edge);
                cell_x = coordinate[0];
                cell_z = coordinate[2];
                cell = Stg_basep;
                cell += tile_x + tile_z * TERRAIN_SAMPLE_COUNT;
                if (ground != 0) {
                    hit = GetHeightCobj(cell_x, cell_z, hit_position, normal, position);
                    if (hit != 0) {
                        *ground = hit;
                        return hit_position[1];
                    }
                    *ground = 0;
                }
                {
                    if (!(cell->flags & TERRAIN_WALK_ATTRIBUTE_MASK)) {
                        height = GetHeightFobj(cell_x, cell_z, position, normal, height_mode);
                    } else {
                        tile_origin_x = tile_x * TERRAIN_SAMPLE_SPACING;
                        next_row = cell + sizeof(TerrainSampleRow) / sizeof(TerrainCell);
                        world_x = world_x - tile_origin_x;
                        coordinate[0] = tile_origin_x;
                        tile_origin_z = tile_z * TERRAIN_SAMPLE_SPACING;
                        world_z = world_z - tile_origin_z;
                        coordinate[2] = tile_origin_z;
                        sceVu0ITOF0Vector(tile_vector, &coordinate[0]);
                        world_x -= TERRAIN_SAMPLE_SPACING;
                        offset_x = tile_vector[0];
                        offset_z = tile_vector[2];
                        edge[3] = tile_vector[3] = 1.0f;
                        if (((-world_z * -TERRAIN_SAMPLE_SPACING) + (world_x * TERRAIN_SAMPLE_SPACING)) <= 0) {
                            tile_vector[0] = (float)TERRAIN_SAMPLE_SPACING;
                            tile_vector[2] = 0.0f;
                            tile_vector[1] = cell[1].height - cell->height;
                            edge[0] = 0.0f;
                            edge[2] = (float)TERRAIN_SAMPLE_SPACING;
                            edge[1] = next_row->height - cell->height;
                            base_height = cell->height;
                        } else {
                            tile_vector[0] = -(float)TERRAIN_SAMPLE_SPACING;
                            offset_z += (float)TERRAIN_SAMPLE_SPACING;
                            offset_x += (float)TERRAIN_SAMPLE_SPACING;
                            tile_vector[2] = 0.0f;
                            tile_vector[1] = next_row->height - next_row[1].height;
                            edge[0] = 0.0f;
                            edge[2] = -(float)TERRAIN_SAMPLE_SPACING;
                            edge[1] = cell[1].height - next_row[1].height;
                            base_height = next_row[1].height;
                        }
                        sceVu0OuterProduct(normal, tile_vector, &edge[0]);
                        sceVu0Normalize(normal, normal);
                        normal_y = normal[1];
                        offset_x = (normal[0] * (offset_x - position[0])) / normal_y;
                        offset_z = (normal[2] * (offset_z - position[2])) / normal_y;
                        height = offset_x + base_height + offset_z;
                    }
                }
            }
        }
    }
    return height;
}
