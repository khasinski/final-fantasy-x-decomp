/* One function shared by containers 09528, 09531, 09540, 09571, 09581, 09583: the includer defines SHARED_FN and declares the types and externs. */
float SHARED_FN(float *v)
{
    float len;
    float inv;

    len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    fptodp(len);
    len = dptofp(sqrt(fptodp(len)));
    if (len != 0.0f) {
        inv = 1.0f / len;
        v[0] = v[0] * inv;
        v[1] = v[1] * inv;
        v[2] = v[2] * inv;
    }
    return len;
}
