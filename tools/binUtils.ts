export const u8 = 'u8';
export const i8 = 'i8';
export const u16 = 'u16';
export const i16 = 'i16';
export const u32 = 'u32';
export const i32 = 'i32';

type TYPE_SIZE = keyof typeof TYPE_SIZE;
const TYPE_SIZE = {
    u8: 1,
    i8: 1,
    u16: 2,
    i16: 2,
    u32: 4,
    i32: 4,
}

type ByteSize = keyof typeof TYPE_SIZE;
type Struct = Record<string, ByteSize>

export function sizeOf(input: Struct | TYPE_SIZE) {
    if (typeof input === 'string') {
        return TYPE_SIZE[input];
    }

    return Object.values(input).reduce((sum, v) => sum + TYPE_SIZE[v], 0)
}

export function writeStruct<T extends Struct>(struct: T, values: Record<keyof T, number>) {
    const size = sizeOf(struct);
    const buffer = new ArrayBuffer(size);
    const view = new DataView(buffer);

    let nextByte = 0;

    for (const [name, type] of Object.entries(struct)) {
        const value = values[name];

        switch (type) {
            case u8:
                view.setUint8(nextByte, value);
                nextByte += TYPE_SIZE[u8];
                break;
            case i8:
                view.setInt8(nextByte, value);
                nextByte += TYPE_SIZE[i8];
                break;
            case u16:
                view.setUint16(nextByte, value, true);
                nextByte += TYPE_SIZE[u16];
                break;
            case i16:
                view.setInt16(nextByte, value, true);
                nextByte += TYPE_SIZE[i16];
                break;
            case u32:
                view.setUint32(nextByte, value, true);
                nextByte += TYPE_SIZE[u32];
                break;
            case i32:
                view.setInt32(nextByte, value, true);
                nextByte += TYPE_SIZE[i32];
                break;
        }
    }

    return new Uint8Array(buffer);
}

export function readStruct<T extends Struct>(struct: T, data: ArrayBuffer, offset: number = 0) {
    const view = new DataView(data, offset);
    const res: Record<string, number> = {}
    let nextByte = 0;

    Object.entries(struct).forEach(([key, type]) => {
        switch (type) {
            case u8:
                res[key] = view.getUint8(nextByte);
                nextByte += TYPE_SIZE[u8];
                break;
            case i8:
                res[key] = view.getInt8(nextByte);
                nextByte += TYPE_SIZE[i8];
                break;
            case u16:
                res[key] = view.getUint16(nextByte, true);
                nextByte += TYPE_SIZE[u16];
                break;
            case i16:
                res[key] = view.getInt16(nextByte, true);
                nextByte += TYPE_SIZE[i16];
                break;
            case u32:
                res[key] = view.getUint32(nextByte, true);
                nextByte += TYPE_SIZE[u32];
                break;
            case i32:
                res[key] = view.getInt32(nextByte, true);
                nextByte += TYPE_SIZE[i32];
                break;
        }
    })

    return res as Record<keyof T, number>
}


export function bytesFromAscii(str: string) {
    if (str.length > 4) throw new Error("ASCII can use 4 bytes max")
    if (!str.match(/^[\u0000-\u007f]+$/)) throw new Error('Non ASCII Characters or empty strings are not supported')

    const bytes = str.split('').map(c => c.charCodeAt(0))

    let num = 0;
    for (let i = bytes.length - 1; i >= 0; i--) {
        num += bytes[i] << i * 8
    }
    return num
}

export function asciiFromBytes(data: number, byteCount: number) {
    let str = ''
    for (let i = 0; i < byteCount; i++) {
        str += String.fromCharCode((data >> (i * 8)) & 0xFF)
    }

    return str
}