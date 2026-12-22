/* One function shared by containers 09351, 09649: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(MeshModel *mesh, float *matrix)
{
    float result[4][4];
    float left[4][4];
    float right[4][4];
    OpMdDrawReq *draw;

    SHARED_S1(left, right);
    sceVu0MulMatrix(result, right, matrix);
    sceVu0MulMatrix(result, left, result);
    draw = mdcRequest(&SHARED_S2->draw);
    draw->packet = SHARED_S3;
    draw->matrix = result;
    draw->secondMatrix = 0;
    SHARED_S3 = op1_md_draw((struct OmdH *)mesh, draw);
}
