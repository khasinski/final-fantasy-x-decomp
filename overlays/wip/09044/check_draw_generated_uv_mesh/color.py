"""Evaluate per-vertex VU color operations with distinct RGB, alpha, and lighting inputs."""


def verify_colors(code, lit):
    # Begin after the seed colors are uploaded, immediately before vitof0.
    begin = next(i for i, w in enumerate(code) if w == 0x4be1093c)
    end = next(i for i in range(begin, len(code)) if code[i] >> 26 == 62)
    color_ops = [w for w in code[begin:end] if w >> 26 == 18 and w >> 21 & 31 >= 16]
    # The three normal-indexed light vectors enter vf22..24 for the lit path.
    loads = [(w >> 16) & 31 for w in code[:begin] if w >> 26 == 54]
    if lit:
        assert loads[-3:] == [22, 23, 24]
    else:
        assert loads[-3:] == [15, 16, 17]
    for tint,scale in [([-50,2,43,-200],[1,1.5,.75,1]),([80,-90,120,18],[.5,2,.75,.25])]:
        lighting = [[.25,1.75,3,-99],[2,1.125,.125,89],[.75,.125,.25,-3]]
        regs = {1:[128]*4,2:[128]*4,3:[128]*4,9:tint,10:scale,19:[0,0,0,1],20:[255]*4}
        regs.update({22+i:v for i,v in enumerate(lighting)})
        for w in color_ops:
            fs,ft,fd,mask = (w>>11)&31,(w>>16)&31,(w>>6)&31,(w>>21)&15
            op=w&63
            if op==60: # vitof0 / vftoi0 use the ft destination.
                assert fd in (4,5)
                for lane in range(4):
                    if mask & (8>>lane):
                        regs[ft][lane]=(float if fd==4 else int)(regs[fs][lane])
                continue
            operation={42:lambda x,y:x*y,40:lambda x,y:x+y,47:min,43:max}[op]
            for lane in range(4):
                if mask & (8>>lane):
                    regs[fd][lane]=operation(regs[fs][lane],regs[ft][lane])
        for i in range(3):
            expected=[int(max(int(lane==3),min(255,128*(lighting[i][lane] if lit and lane<3 else 1)*scale[lane]+tint[lane]))) for lane in range(4)]
            assert regs[1+i]==expected,(regs[1+i],expected)
