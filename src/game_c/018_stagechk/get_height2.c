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

float get_height2(float *position, float *normal, void **ground, int mode)
{
    float tile_vector[4] __attribute__((aligned(16)));
    float edge[4] __attribute__((aligned(16)));
    int coordinate[4] __attribute__((aligned(16)));
    float hit_position[4] __attribute__((aligned(16)));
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
    int tile_origin_x;
    TerrainCell *cell;
    TerrainCell *next_row;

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
            if ((pos_x <= 80000.0f) && (pos_z <= 80000.0f)) {
                sceVu0ScaleVector(tile_vector, position, 0.002f);
                sceVu0ScaleVector(&edge[0], position, 0.0002f);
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
                cell += tile_x + tile_z * 161;
                if (ground != 0) {
                    hit = GetHeightCobj(cell_x, cell_z, hit_position, normal, position);
                    if (hit != 0) {
                        *ground = hit;
                        return hit_position[1];
                    }
                    *ground = 0;
                }
                {
                    if (!(cell->flags & 7)) {
                        height = GetHeightFobj(cell_x, cell_z, position, normal, height_mode);
                    } else {
                        tile_origin_x = tile_x * 0x1F4;
                        next_row = cell + 161;
                        world_x = world_x - tile_origin_x;
                        coordinate[0] = tile_origin_x;
                        world_z = world_z - tile_z * 0x1F4;
                        coordinate[2] = tile_z * 0x1F4;
                        sceVu0ITOF0Vector(tile_vector, &coordinate[0]);
                        world_x -= 500;
                        offset_x = tile_vector[0];
                        tile_vector[3] = 1.0f;
                        offset_z = tile_vector[2];
                        edge[3] = 1.0f;
                        if (((-world_z * -0x1F4) + (world_x * 0x1F4)) <= 0) {
                            tile_vector[0] = 500.0f;
                            tile_vector[2] = 0.0f;
                            edge[0] = 0.0f;
                            tile_vector[1] = cell[1].height - cell->height;
                            edge[2] = 500.0f;
                            edge[1] = next_row->height - cell->height;
                            base_height = cell->height;
                        } else {
                            tile_vector[0] = -500.0f;
                            offset_z += 500.0f;
                            offset_x += 500.0f;
                            tile_vector[2] = 0.0f;
                            edge[0] = 0.0f;
                            tile_vector[1] = next_row->height - next_row[1].height;
                            edge[2] = -500.0f;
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
