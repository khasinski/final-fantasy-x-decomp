#ifndef OVL_VEC_HELPERS_H
#define OVL_VEC_HELPERS_H

/* Body for normalizing a 3D float vector in place and returning its original length. */
#define OVL_VEC3_NORMALIZE_LEN_BODY(v) \
    float len; \
    float inv; \
    len = (v)[0] * (v)[0] + (v)[1] * (v)[1] + (v)[2] * (v)[2]; \
    func_002ED038(len); \
    len = func_002EC440(func_002E9290(func_002ED038(len))); \
    if (len != 0.0f) { \
        inv = 1.0f / len; \
        (v)[0] = (v)[0] * inv; \
        (v)[1] = (v)[1] * inv; \
        (v)[2] = (v)[2] * inv; \
    } \
    return len

/* Body for filling v[0..2] with a random unit vector and setting v[3] = 1.0f. */
#define OVL_VEC3_RANDOM_UNIT_BODY(v) \
    float divisor = 32767.0f; \
    float half = 0.5f; \
    (v)[0] = ((float)(func_002EFD78() & 0x7FFF) / divisor - half) * 2.0f; \
    (v)[1] = ((float)(func_002EFD78() & 0x7FFF) / divisor - half) * 2.0f; \
    (v)[2] = ((float)(func_002EFD78() & 0x7FFF) / divisor - half) * 2.0f; \
    (v)[3] = 1.0f; \
    sceVu0Normalize((v), (v))

#endif /* OVL_VEC_HELPERS_H */
