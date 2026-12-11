/* SDK build tag that precedes the module data (".data" of the first linked object).
 * LOADFILE's RPC server returns the "2340" part as its version (function 255). */
    .data
    .ascii "PsIIloadfile"
    .globl loadfile_build_version
loadfile_build_version:
    .ascii "2340"
