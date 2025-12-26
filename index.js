import createModule from './crypto.js';

const Module = await createModule();

const xor16 = Module.cwrap(
    'xor16_safe',
    null,
    ['number', 'number', 'number']
);

const sbox = Module.cwrap(
    'sbox',
    null,
    ['number']
);

const invSbox = Module.cwrap(
    'inv_sbox',
    null,
    ['number']
);

// out
const a = new Uint8Array(16).fill(0xAA);
const b = new Uint8Array(16).fill(0x0F);
const out = new Uint8Array(16);

// allocation in WASM
const pa = Module._malloc(16);
const pb = Module._malloc(16);
const po = Module._malloc(16);

// copy data
Module.HEAPU8.set(a, pa);
Module.HEAPU8.set(b, pb);

// call
xor16(po, pa, pb);
console.log(sbox(0), invSbox(99));
console.log(sbox(1), invSbox(124));
console.log(sbox(2), invSbox(119));
console.log(sbox(3), invSbox(123));

// reading the result
out.set(Module.HEAPU8.subarray(po, po + 16));

// очистка
Module._free(pa);
Module._free(pb);
Module._free(po);

console.log(out);

// 0 <=> 99
// 1 <=> 124
// 2 <=> 119
// 3 <=> 123