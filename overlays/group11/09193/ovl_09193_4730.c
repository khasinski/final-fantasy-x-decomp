/* Shared 09193-family spline interpolation (336 B, 159 containers). */

float float_table_sample_smooth(float t, float *arr, int count, int stride)
{
    int idx = (int)t;
    float a = arr[idx * stride];
    float b;
    float c;
    int neighbor;

    if (idx == count - 1) {
        b = a;
    } else {
        b = arr[(idx + 1) * stride];
    }
    t -= (float)idx;
    if (t < 0.5f) {
        if (idx != 0) {
            neighbor = idx - 1;
            c = (b + arr[neighbor * stride]) * 0.5f;
            a += (c - a) / (1.51f / (0.5f - t));
        }
    } else {
        neighbor = idx >= count - 2 ? count - 1 : idx + 2;
        c = (a + arr[neighbor * stride]) * 0.5f;
        b += (c - b) / (1.51f / (t - 0.499999f));
    }
    c = 0.0f;
    if (t != 0.0f) {
        c = (b - a) / (1.0f / t);
    }
    return a + c;
}
