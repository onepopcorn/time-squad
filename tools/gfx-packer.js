#!/usr/bin/env bun

import { Glob } from "bun";
import path from "path";
import { asciiFromBytes, bytesFromAscii, readStruct, sizeOf, u16, writeStruct } from './binUtils'
import { BitmapHeaderStruct, DibHeaderStruct, GfxFileHeaderStruct, GraphicsFileChunkStruct, SpriteHeaderStruct, SpritesChunkHeaderStruct, TilesChunkHeaderStruct } from "./structs";


async function main() {
    const [, , originDir, destDir] = process.argv;

    if (!originDir || !destDir) {
        console.error("Usage: bun script.ts <originDir> <destDir>");
        process.exit(1);
    }

    const destPath = path.join(destDir, "sprites.gpx")
    const dest = Bun.file(destPath);
    const writer = dest.writer();

    // Create custom file header
    const headerData = writeStruct(GfxFileHeaderStruct, { magic: 0x21584647, version: 1, chunk_count: 2 })
    await writer.write(headerData)

    const chunksTable = [
        { id: bytesFromAscii('TILE'), offset: 0, size: 0 },
        { id: bytesFromAscii('SPRT'), offset: 0, size: 0 },
    ];

    const chunksData = [

    ]


    /* TILESET DATA */
    const tilesetHeader = writeStruct(TilesChunkHeaderStruct, { tile_width: 16, tile_height: 16, tile_count: 0 });
    chunksData.push([tilesetHeader])

    // Process tileset
    // const tilesetChunk = writeStruct(GraphicsFileChunkStruct, { id: bytesFromAscii('TILE'), offset: 0, size: 0 })
    // await writer.write(tilesetChunk)
    // bytesOffset += tilesetChunk

    /* SPRITES DATA */
    const spritesGlob = new Glob(`sprites/*.bmp`)
    const sprites = await Array.fromAsync(spritesGlob.scan(originDir));

    const spritesHeader = writeStruct(SpritesChunkHeaderStruct, { sprite_count: sprites.length })

    process.stdout.write(`SPRITES FOUND: ${sprites.length}\n`)

    let idx = 0;
    for await (const relPath of sprites) {
        process.stdout.write(`PROCESSING SPRITE ${idx + 1} OF ${sprites.length}\r`)
        const pixelData = await processSprites(idx, relPath, originDir)
        // await writer.write(pixelData)
        idx++
    }

    process.stdout.write('\n')

    // Process sprites
    // const spritesChunk = writeStruct(GraphicsFileChunkStruct, { id: bytesFromAscii('SPRT'), offset: 0, size: 0 })
    // await writer.write(spritesChunk)
    // bytesOffset += sizeOf(spritesChunk)



    // const spritesChunkHeader = writeStruct(SpritesChunkHeader, { sprite_count: sprites.length })
    // await writer.write(spritesChunkHeader)


    writer.flush()
    writer.end()
}

async function processSprites(id, relPath, originDir) {
    const fullPath = path.join(originDir, relPath);

    const file = Bun.file(fullPath);
    const buffer = await file.arrayBuffer();

    const fileHeader = readStruct(BitmapHeaderStruct, buffer);
    const dibHeader = readStruct(DibHeaderStruct, buffer, sizeOf(BitmapHeaderStruct))

    if (asciiFromBytes(fileHeader.file_type, sizeOf(u16)) !== 'BM') { console.error("File seems not the be a BMP"); process.exit(1) }
    if (dibHeader.bpp > 8) { console.error("Bitmap must be indexed."); process.exit(1) }

    const spriteHeaderSize = 10;

    const bytesPerPixel = dibHeader.bpp >> 3;
    // BMP rows are always padded to to 4 bytes
    const rowSize = Math.ceil((dibHeader.width * bytesPerPixel) / 4) * 4;
    const pixels = new Uint8Array(dibHeader.width * dibHeader.height * bytesPerPixel + spriteHeaderSize);

    const { width, height } = dibHeader
    const data_size = buffer.byteLength;
    const header = writeStruct(SpriteHeaderStruct, { width, height, data_size, id });

    pixels.set(header);

    const buf = new Uint8Array(buffer, fileHeader.dataOffset);

    for (let y = 0; y < dibHeader.height; y++) {
        const dest = y * rowSize;
        const src = (dibHeader.height - 1 - y) * rowSize
        for (let x = 0; x < dibHeader.width; x++) {
            pixels[spriteHeaderSize + dest + x] = buf[src + x]
        }
    }

    return pixels
}


main()