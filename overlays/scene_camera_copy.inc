/* Both camera updates copy the two aligned vectors in the same order. */
MMI_COPY_LQ_A3_SRC(s->eye);
MMI_COPY_SQ_A3(eye);
rp = ref;
MMI_COPY_LQ_A3_SRC(s->ref);
MMI_COPY_SQ_A3(rp);
