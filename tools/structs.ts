import { i32, u16, u32 } from './binUtils'

// BMP

export const BitmapHeaderStruct = {
    file_type: u16,
    file_size: u32,
    reserved1: u16,
    reserved2: u16,
    offset_bytes: u32
}

export const DibHeaderStruct = {
    header_size: u32,
    width: i32,
    height: i32,
    planes: u16,
    bpp: u16,
    compression: u32,
    size: u32,
    hres: i32,
    vres: i32,
    colors_used: u32,
    colors_important: u32,
}

// Custom format
export const GfxFileHeaderStruct = {
    magic: u32,
    version: u16,
    chunk_count: u16
}

export const GraphicsFileChunkStruct = {
    id: u32,
    offset: u32,
    size: u32,
}

export const TilesChunkHeaderStruct = {
    tile_width: u16,
    tile_height: u16,
    tile_count: u16,
}

export const SpritesChunkHeaderStruct = {
    sprite_count: u16
}

export const SpriteHeaderStruct = {
    width: u16,
    height: u16,
    data_size: u32,
    id: u16
}