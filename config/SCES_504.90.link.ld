/* Hand-written: splat's generated script groups by section type, but this ELF
   interleaves text/data/rodata/vutext/lit4 at fixed addresses. */
INCLUDE build/pal_externals.ld
__fixdfdi = func_00300350;
SECTIONS
{
    . = 0x100000;
    .text : {
        build/src/sdk/crt0.S.o(.text)
        build/src/game/main/sg_1000C8.c.o(.text)
        build/src/game/chr/chr_model.c.o(.text)
        build/src/game/chr/chr.c.o(.text)
        build/src/game/chr/chr_103C28.c.o(.text)
        build/src/game/main/sg_1041C8.c.o(.text)
        build/src/game/chr/ch_104528.c.o(.text)
        build/src/game/chr/ch_104718.c.o(.text)
        build/src/game/chr/chr_106380.c.o(.text)
        build/src/game/main/sg_106440.c.o(.text)
        build/src/game/chr/ch_106DC8.c.o(.text)
        build/src/game/chr/ch_1074A8.c.o(.text)
        build/src/game/chr/ch_neck.c.o(.text)
        build/src/game/chr/ch_10AD70.c.o(.text)
        build/src/game/chr/ch_10D0A0.c.o(.text)
        build/src/game/main/sg_10D6D0.c.o(.text)
        build/src/game/main/sg_10DE98.c.o(.text)
        build/src/game/chr/chr_10EA50.c.o(.text)
        build/src/game/chr/ch_110158.c.o(.text)
        build/src/game/chr/ch_1106A8.c.o(.text)
        build/src/game/chr/ch_110910.c.o(.text)
        build/src/game/chr/cache.c.o(.text)
        build/src/game/chr/ch_111B50.c.o(.text)
        build/src/game/chr/ch_1132B8.c.o(.text)
        build/src/game/chr/ch_113938.c.o(.text)
        build/src/game/chr/ch_113FF8.c.o(.text)
        build/src/game/main/sg_115E70.c.o(.text)
        build/src/game/chr/ch_116CB8.c.o(.text)
        build/src/game/chr/ch_117D38.c.o(.text)
        build/src/game/main/sg_117D78.c.o(.text)
        build/src/game/main/sg_1194E0.c.o(.text)
        build/src/game/chr/chr_119F30.c.o(.text)
        build/src/game/main/sg_11A428.c.o(.text)
        build/src/game/main/sg_11A538.c.o(.text)
        build/src/game/main/mem.c.o(.text)
        build/src/game/main/mem2.c.o(.text)
        build/src/game/main/sg_11D750.c.o(.text)
        build/src/game/main/sg_11E2C8.c.o(.text)
        build/src/game/chr/chr_11EDA0.c.o(.text)
        build/src/game/main/sg_11EE40.c.o(.text)
        build/src/game/main/sg_11F8D0.c.o(.text)
        build/src/game/main/sg_11FC58.c.o(.text)
        build/src/game/main/sg_1201B0.c.o(.text)
        build/src/game/chr/ch_120CF8.c.o(.text)
        build/src/game/main/sg_1229D0.c.o(.text)
        build/src/game/main/sg_123844.c.o(.text)
        build/src/game/main/sg_123890.c.o(.text)
        build/src/game/main/sg_1238B0.c.o(.text)
        build/src/game/chr/chr_124058.c.o(.text)
        build/src/game/tk/tklib.c.o(.text)
        build/src/game/tk/tk_126108.c.o(.text)
        build/src/game/tk/tk_126768.c.o(.text)
        build/src/game/atel/atel_126D68.c.o(.text)
        build/src/game/atel/atel_127970.c.o(.text)
        build/src/game/atel/atel_128A58.c.o(.text)
        build/src/game/atel/atel_12A0B8.c.o(.text)
        build/src/game/atel/atel_12AF80.c.o(.text)
        build/src/game/atel/atel_12B4F0.c.o(.text)
        build/src/game/atel/atel_12BC40.c.o(.text)
        build/src/game/atel/atel_12BEC0.c.o(.text)
        build/src/game/atel/atel_12C2D0.c.o(.text)
        build/src/game/atel/atel_12C788.c.o(.text)
        build/src/game/atel/atel_12CE80.c.o(.text)
        build/src/game/atel/atel_12D498.c.o(.text)
        build/src/game/atel/atel_12DD60.c.o(.text)
        build/src/game/atel/atel_12F2F8.c.o(.text)
        build/src/game/atel/atel_12F740.c.o(.text)
        build/src/game/atel/atel_135510.c.o(.text)
        build/src/game/atel/atel_135B90.c.o(.text)
        build/src/game/atel/atel_135E88.c.o(.text)
        build/src/game/atel/atel_1365D0.c.o(.text)
        build/src/game/atel/atel_137250.c.o(.text)
        build/src/game/atel/atel_137A00.c.o(.text)
        build/src/game/atel/tk_138220.c.o(.text)
        build/src/game/atel/atel_1382E0.c.o(.text)
        build/src/game/atel/atel_138588.c.o(.text)
        build/src/game/atel/atel_13A5D8.c.o(.text)
        build/src/game/atel/atel_13A7E0.c.o(.text)
        build/src/game/atel/atel_13A940.c.o(.text)
        build/src/game/atel/atel_13CA30.c.o(.text)
        build/src/game/atel/atel_13CA80.c.o(.text)
        build/src/game/atel/atel_141FF0.c.o(.text)
        build/src/game/atel/atel_143910.c.o(.text)
        build/src/game/atel/atel_143BD0.c.o(.text)
        build/src/game/atel/atel_145938.c.o(.text)
        build/src/game/atel/atel_148660.c.o(.text)
        build/src/game/atel/atel_148F40.c.o(.text)
        build/src/game/atel/atel_14B260.c.o(.text)
        build/src/game/atel/atel_14C3A8.c.o(.text)
        build/src/game/atel/tk_14CE18.c.o(.text)
        build/src/game/atel/atel_14D610.c.o(.text)
        build/src/game/atel/atel_14D940.c.o(.text)
        build/src/game/chr/chr_14F3E0.c.o(.text)
        build/src/game/main/sg_14F708.c.o(.text)
        build/src/game/chr/chr_150200.c.o(.text)
        build/src/game/chr/chr_150550.c.o(.text)
        build/src/game/chr/chr_1508A0.c.o(.text)
        build/src/game/chr/ch_150D70.c.o(.text)
        build/src/game/chr/chr_152308.c.o(.text)
        build/src/game/chr/ch_152420.c.o(.text)
        build/src/game/chr/chr_1530D8.c.o(.text)
        build/src/game/chr/chr_1531C8.c.o(.text)
        build/src/game/battle/ms_153EA0.c.o(.text)
        build/src/game/battle/battle_1543E0.c.o(.text)
        build/src/game/battle/battle_155930.c.o(.text)
        build/src/game/battle/battle_1561A0.c.o(.text)
        build/src/game/battle/ms_1570A0.c.o(.text)
        build/src/game/movie/movie_157798.c.o(.text)
        build/src/game/movie/audio_15A560.c.o(.text)
        build/src/game/movie/movie_cd.c.o(.text)
        build/src/game/movie/movie_15BBF8.c.o(.text)
        build/src/game/movie/movie_str.c.o(.text)
        build/src/game/chr/tex_anim.c.o(.text)
        build/src/game/chr/tex_anim_161968.c.o(.text)
        build/src/game/chr/tex_anim_old.c.o(.text)
        build/src/game/libmscd.c.o(.text)
        build/src/game/hddcopy.c.o(.text)
        build/src/game/menu/to/to_1691C8.c.o(.text)
        build/src/game/menu/menu_16CD98.c.o(.text)
        build/src/game/menu/menu_16DC58.c.o(.text)
        build/src/game/menu/menu_16E078.c.o(.text)
        build/src/game/menu/menu_16E478.c.o(.text)
        build/src/game/menu/menu_16E8C8.c.o(.text)
        build/src/game/menu/menu_16EA68.c.o(.text)
        build/src/game/menu/menu_16F108.c.o(.text)
        build/src/game/menu/menu_170398.c.o(.text)
        build/src/game/menu/menu_1709E0.c.o(.text)
        build/src/game/sa/sa_170BC4.c.o(.text)
        build/src/game/sa/sa_task.c.o(.text)
        build/src/game/sa/sa_171CE8.c.o(.text)
        build/src/game/yi/yi_171EF0.c.o(.text)
        build/src/game/yi/yirender_174FF8.c.o(.text)
        build/src/game/yi/yi_178648.c.o(.text)
        build/src/game/yi/yi_1787E8.c.o(.text)
        build/src/game/yi/yi_17A1B8.c.o(.text)
        build/src/game/yi/yi_17A600.c.o(.text)
        build/src/game/yi/yi_17A9C0.c.o(.text)
        build/src/game/yi/yiMemory.c.o(.text)
        build/src/game/yi/yiimage_17DC98.c.o(.text)
        build/src/game/yi/yi_180618.c.o(.text)
        build/src/game/yi/yi_180B70.c.o(.text)
        build/src/game/yi/yi_184EA0.c.o(.text)
        build/src/game/yi/yi_187260.c.o(.text)
        build/src/game/yi/yi_188D98.c.o(.text)
        build/src/game/yi/yi_18AA10.c.o(.text)
        build/src/game/yi/yi_18B680.c.o(.text)
        build/src/game/yi/yi_18D0F8.c.o(.text)
        build/src/game/yi/yi_18D7F8.c.o(.text)
        build/src/game/yi/yi_18DBB0.c.o(.text)
        build/src/game/yi/yi_18DF18.c.o(.text)
        build/src/game/yi/yi_18E228.c.o(.text)
        build/src/game/yi/yi_18E788.c.o(.text)
        build/src/game/yi/yi_18E9C8.c.o(.text)
        build/src/game/rc/rcBBox.c.o(.text)
        build/src/game/rc/rcPacket.c.o(.text)
        build/src/game/rc/bg/rcbgAnime.c.o(.text)
        build/src/game/rc/bg/rcbgDebug.c.o(.text)
        build/src/game/rc/bg/rcbgLoad.c.o(.text)
        build/src/game/rc/bg/rcbgMain.c.o(.text)
        build/src/game/rc/bg/rcbgModel.c.o(.text)
        build/src/game/rc/bg/rcbgGuide.c.o(.text)
        build/src/game/rc/rc_197CD8.c.o(.text)
        build/src/game/rc/bg/rcbgPSim.c.o(.text)
        build/src/game/rc/rc_198860.c.o(.text)
        build/src/game/rc/bg/rcbgPre.c.o(.text)
        build/src/game/rc/bg/rcbgScene.c.o(.text)
        build/src/game/rc/bg/rcbgTrx.c.o(.text)
        build/src/game/rc/bg/rcbgTrxTex.c.o(.text)
        build/src/game/rc/bg/rcbgFP.c.o(.text)
        build/src/game/rc/yn_19BAD8.c.o(.text)
        build/src/game/rc/rc_19CFE0.c.o(.text)
        build/src/game/rc/yn_19D040.c.o(.text)
        build/src/game/rc/rc_19D3C0.c.o(.text)
        build/src/game/rc/dt/rcdtChunk.c.o(.text)
        build/src/game/rc/dt/rcdtParse.c.o(.text)
        build/src/game/rc/dt/rcdtRsd2.c.o(.text)
        build/src/game/rc/dt/rcdtTm2.c.o(.text)
        build/src/game/rc/rcef_19FC00.c.o(.text)
        build/src/game/rc/rcef_1A21E0.c.o(.text)
        build/src/game/rc/fx/rcfxParticle.c.o(.text)
        build/src/game/rc/fx/rcfxSpring.c.o(.text)
        build/src/game/rc/fx/rcfxNail.c.o(.text)
        build/src/game/rc/fx/rcfxWind.c.o(.text)
        build/src/game/rc/fx/rcfxGravity.c.o(.text)
        build/src/game/rc/fx/rcfxDamp.c.o(.text)
        build/src/game/battle/ms_1A56F8.c.o(.text)
        build/src/game/battle/ms_1AC0B8.c.o(.text)
        build/src/game/battle/ms_1ACFD8.c.o(.text)
        build/src/game/battle/ms_1AF9E8.c.o(.text)
        build/src/game/battle/ms_1B15C8.c.o(.text)
        build/src/game/battle/ms_1B3388.c.o(.text)
        build/src/game/battle/ms_1B4100.c.o(.text)
        build/src/game/battle/ms_1B5298.c.o(.text)
        build/src/game/battle/ms_1B63B8.c.o(.text)
        build/src/game/battle/ms_1B72F0.c.o(.text)
        build/src/game/battle/ms_1B89D8.c.o(.text)
        build/src/game/battle/ms_1BA7D0.c.o(.text)
        build/src/game/battle/ms_1BB380.c.o(.text)
        build/src/game/battle/ms_1BC440.c.o(.text)
        build/src/game/battle/ms_1BF978.c.o(.text)
        build/src/game/battle/ms_1C0720.c.o(.text)
        build/src/game/battle/ms_1C0C98.c.o(.text)
        build/src/game/battle/ms_1C5E90.c.o(.text)
        build/src/game/battle/ms_1C8C80.c.o(.text)
        build/src/game/battle/ms_1CCC10.c.o(.text)
        build/src/game/battle/ms_1CE8E0.c.o(.text)
        build/src/game/battle/ms_1D00D8.c.o(.text)
        build/src/game/battle/ms_1D2170.c.o(.text)
        build/src/game/battle/ms_1D27C0.c.o(.text)
        build/src/game/battle/ms_1D48D0.c.o(.text)
        build/src/game/battle/ms_1D8078.c.o(.text)
        build/src/game/battle/ms_1D8C28.c.o(.text)
        build/src/game/battle/ms_1DBB50.c.o(.text)
        build/src/game/battle/ms_1DC7A0.c.o(.text)
        build/src/game/battle/ms_1DD7B8.c.o(.text)
        build/src/game/battle/ms_1DF1C0.c.o(.text)
        build/src/game/battle/ms_1DFC50.c.o(.text)
        build/src/game/battle/ms_1E08F0.c.o(.text)
        build/src/game/battle/ms_1E1F40.c.o(.text)
        build/src/game/battle/ms_1E2360.c.o(.text)
        build/src/game/battle/battle_1E4C30.c.o(.text)
        build/src/game/battle/ms_1E4CD0.c.o(.text)
        build/src/game/battle/ms_1E7AF0.c.o(.text)
        build/src/game/battle/battle_1EA000.c.o(.text)
        build/src/game/battle/battle_1EED50.c.o(.text)
        build/src/game/battle/battle_1EED60.c.o(.text)
        build/src/game/battle/battle_1EF4E8.c.o(.text)
        build/src/game/menu/to/to_1EF910.c.o(.text)
        build/src/game/menu/to/to_1F1EB8.c.o(.text)
        build/src/game/menu/to/to_1F3280.c.o(.text)
        build/src/game/menu/menu_1F4818.c.o(.text)
        build/src/game/menu/to/to_1F5060.c.o(.text)
        build/src/game/menu/to/to_1F8418.c.o(.text)
        build/src/game/menu/to/to_1FA0E8.c.o(.text)
        build/src/game/menu/menu_2004D0.c.o(.text)
        build/src/game/menu/menu_200C58.c.o(.text)
        build/src/game/menu/menu_201760.c.o(.text)
        build/src/game/menu/to/to_2021E8.c.o(.text)
        build/src/game/menu/to/to_203FC0.c.o(.text)
        build/src/game/menu/to/to_204080.c.o(.text)
        build/src/game/menu/to/to_207648.c.o(.text)
        build/src/game/menu/to/to_207F50.c.o(.text)
        build/src/game/menu/to/to_208448.c.o(.text)
        build/src/game/menu/to/to_209460.c.o(.text)
        build/src/game/menu/to/to_20C040.c.o(.text)
        build/src/game/menu/to/to_20C188.c.o(.text)
        build/src/game/menu/to/meswin.c.o(.text)
        build/src/game/menu/to/to_20D058.c.o(.text)
        build/src/game/menu/to/to_20DFC8.c.o(.text)
        build/src/game/menu/menu_20E248.c.o(.text)
        build/src/game/menu/to/to_20E8A0.c.o(.text)
        build/src/game/menu/tk/tk_20EC90.c.o(.text)
        build/src/game/menu/to/to_210340.c.o(.text)
        build/src/game/menu/to/to_212EA8.c.o(.text)
        build/src/game/menu/to/to_214650.c.o(.text)
        build/src/game/menu/to/to_216FA0.c.o(.text)
        build/src/game/menu/to/to_2180A0.c.o(.text)
        build/src/game/menu/to/to_218A78.c.o(.text)
        build/src/game/menu/to/to_21D048.c.o(.text)
        build/src/game/menu/to/to_21F9A8.c.o(.text)
        build/src/game/menu/to/to_21FDD8.c.o(.text)
        build/src/game/menu/to/to_2207E8.c.o(.text)
        build/src/game/menu/tk/tk_220F30.c.o(.text)
        build/src/game/menu/to/to_224430.c.o(.text)
        build/src/game/menu/tk/tk_224930.c.o(.text)
        build/src/game/menu/tk/tk_226BF0.c.o(.text)
        build/src/game/menu/tk/tk_227C88.c.o(.text)
        build/src/game/menu/tk/tk_228B08.c.o(.text)
        build/src/game/menu/tk/tk_22B9F8.c.o(.text)
        build/src/game/menu/tk/tk_22CE70.c.o(.text)
        build/src/game/menu/tk/tk_22FB30.c.o(.text)
        build/src/game/menu/tk/tk_2315E8.c.o(.text)
        build/src/game/menu/tk/tk_232C88.c.o(.text)
        build/src/game/menu/menu_234910.c.o(.text)
        build/src/game/menu/tk/tk_234A30.c.o(.text)
        build/src/game/menu/menu_235C38.c.o(.text)
        build/src/game/menu/to/to_2362B8.c.o(.text)
        build/src/game/menu/tk/tk_237888.c.o(.text)
        build/src/game/menu/tk/tk_23A450.c.o(.text)
        build/src/game/menu/tk/tk_23C658.c.o(.text)
        build/src/game/menu/tk/tk_23CBD0.c.o(.text)
        build/src/game/menu/tk/tk_2414F0.c.o(.text)
        build/src/game/menu/tk/tk_2416C0.c.o(.text)
        build/src/game/menu/tk/tk_242040.c.o(.text)
        build/src/game/menu/tk/tk_2454C0.c.o(.text)
        build/src/game/menu/tk/tk_249328.c.o(.text)
        build/src/game/menu/tk/tk_249928.c.o(.text)
        build/src/game/menu/tk/tk_24B828.c.o(.text)
        build/src/game/menu/menu_250D00.c.o(.text)
        build/src/game/menu/tk/tk_250F68.c.o(.text)
        build/src/game/sqs/sqs_251178.c.o(.text)
        build/src/game/sqs/decode.c.o(.text)
        build/src/game/sqs/read_debug.c.o(.text)
        build/src/game/sqs/sqs_255A08.c.o(.text)
        build/src/game/sqs/sqs_255EA4.c.o(.text)
        build/src/game/abm/abmap_256098.c.o(.text)
        build/src/game/abm/ei_258140.c.o(.text)
        build/src/game/abm/abm_25AEB0.c.o(.text)
        build/src/game/abm/ei_260A70.c.o(.text)
        build/src/game/abm/abm_265F78.c.o(.text)
        build/src/game/particle/particle_266A48.c.o(.text)
        build/src/game/particle/eiProg/ppp_266F10.c.o(.text)
        build/src/game/particle/eiProg/ppp_268680.c.o(.text)
        build/src/game/particle/eiProg/ppp_26A9A8.c.o(.text)
        build/src/game/particle/particle_26AC38.c.o(.text)
        build/src/game/particle/particle_26B218.c.o(.text)
        build/src/game/particle/eiProg/ppp_26BDE0.c.o(.text)
        build/src/game/particle/particle_26CCE0.c.o(.text)
        build/src/game/particle/particle_26DAD8.c.o(.text)
        build/src/game/particle/particle_26F218.c.o(.text)
        build/src/game/particle/particle_26FBF8.c.o(.text)
        build/src/game/particle/particle_270220.c.o(.text)
        build/src/game/particle/eiProg/pppYanagi.c.o(.text)
        build/src/game/particle/particle_276E00.c.o(.text)
        build/src/game/particle/particle_2781C8.c.o(.text)
        build/src/game/particle/particle_278C40.c.o(.text)
        build/src/game/particle/particle_279F40.c.o(.text)
        build/src/game/particle/particle_27BC40.c.o(.text)
        build/src/game/particle/particle_27ED88.c.o(.text)
        build/src/game/particle/ke_27F2E8.c.o(.text)
        build/src/game/particle/ke_2803C0.c.o(.text)
        build/src/game/particle/eiProg/ppp_2856F0.c.o(.text)
        build/src/game/particle/particle_288570.c.o(.text)
        build/src/game/particle/eiProg/ppp_289808.c.o(.text)
        build/src/game/particle/eiProg/ppp_28B480.c.o(.text)
        build/src/game/particle/particle_28D740.c.o(.text)
        build/src/game/particle/particle_28FDD8.c.o(.text)
        build/src/game/particle/eiProg/ppp_291120.c.o(.text)
        build/src/game/op/op_2931B0.c.o(.text)
        build/src/game/op/opus_294CD8.c.o(.text)
        build/src/game/op/op_2967E8.c.o(.text)
        build/src/game/op/opu/opu_29A8A8.c.o(.text)
        build/src/game/op/opu/opu_29DC40.c.o(.text)
        build/src/game/op/opu/opu_29DC40_2A0618.c.o(.text)
        build/src/game/op/opu/opu_2A0820.c.o(.text)
        build/src/game/op/op_2A2220.c.o(.text)
        build/src/game/op/opu/opu_2A43D8.c.o(.text)
        build/src/game/op/opu/opu_2A6FE8.c.o(.text)
        build/src/game/op/opp_2AC750.c.o(.text)
        build/src/game/op/opp_2AE320.c.o(.text)
        build/src/game/op/opp_2AE5F0.c.o(.text)
        build/src/game/op/opp_2AF1D0.c.o(.text)
        build/src/game/op/opf_2B0FC0.c.o(.text)
        build/src/game/op/op_2B1720.c.o(.text)
        build/src/game/op/op_2B1E08.c.o(.text)
        build/src/game/op/op_2B2E70.c.o(.text)
        build/src/game/op/op_2B33F8.c.o(.text)
        build/src/game/op/op_2B4630.c.o(.text)
        build/src/game/op/op_2B4FF8.c.o(.text)
        build/src/game/op/op_2B6B50.c.o(.text)
        build/src/game/op/op_2CEC08.c.o(.text)
        build/src/game/op/op_2CEFF0.c.o(.text)
        build/src/game/op/op_2D0AF0.c.o(.text)
        build/src/game/tk/tk_2D1D68.c.o(.text)
        build/src/game/tk/tk_2D25C8.c.o(.text)
        build/src/game/tk/tk_2D3D68.c.o(.text)
        build/src/game/tk/tk_2D41A8.c.o(.text)
        build/src/game/snd/snd_2D5B90.c.o(.text)
        build/src/game/snd/snd_2D6808.c.o(.text)
        build/src/game/snd/snd_2D7090.c.o(.text)
        build/src/game/snd/snd_2D7C20.c.o(.text)
        build/src/game/snd/snd_2D81E8.c.o(.text)
        build/src/game/snd/snd_2D8780.c.o(.text)
        build/src/game/tk/tk_2D89C8.c.o(.text)
        build/src/game/tk/tk_2D9188.c.o(.text)
        build/src/game/platform/ffx_2D9730.c.o(.text)
        build/src/sdk/libgraph/libgraph.c.o(.text)
        build/src/sdk/libdma/libdma.c.o(.text)
        build/src/game/platform/platform_2DC110.c.o(.text)
        build/src/game/platform/platform_2DC188.c.o(.text)
        build/src/game/platform/platform_2DC1A0.c.o(.text)
        build/src/game/platform/platform_2DC250.c.o(.text)
        build/src/game/platform/platform_2DC2B0.c.o(.text)
        build/src/game/platform/ffx_2DC580.c.o(.text)
        build/src/game/platform/ffx_2DC638.c.o(.text)
        build/src/game/platform/ffx_2DC650.c.o(.text)
        build/src/game/platform/ffx_2DC700.c.o(.text)
        build/src/game/platform/ffx_2DC7D8.c.o(.text)
        build/src/game/platform/ffx_2DCE38.c.o(.text)
        build/src/sdk/libpad/libpad.c.o(.text)
        build/src/sdk/libmc/libmc.c.o(.text)
        build/src/sdk/libcdvd/libcdvd.c.o(.text)
        build/src/sdk/libipu/libipu_2E2220.c.o(.text)
        build/src/sdk/newlib/libm/math/e_acos.c.o(.text)
        build/src/sdk/newlib/libm/math/e_atan2.c.o(.text)
        build/src/sdk/newlib/libm/math/e_fmod.c.o(.text)
        build/src/sdk/newlib/libm/math/e_pow.c.o(.text)
        build/src/sdk/newlib/libm/math/e_rem_pio2.c.o(.text)
        build/src/sdk/newlib/libm/math/e_sqrt.c.o(.text)
        build/src/sdk/newlib/libm/math/ef_acos.c.o(.text)
        build/src/sdk/newlib/libm/math/ef_atan2.c.o(.text)
        build/src/sdk/newlib/libm/math/ef_fmod.c.o(.text)
        build/src/sdk/newlib/libm/math/ef_rem_pio2.c.o(.text)
        build/src/sdk/newlib/libm/math/ef_sqrt.c.o(.text)
        build/src/sdk/newlib/libm/math/k_cos.c.o(.text)
        build/src/sdk/newlib/libm/math/k_rem_pio2.c.o(.text)
        build/src/sdk/newlib/libm/math/k_sin.c.o(.text)
        build/src/sdk/newlib/libm/math/kf_cos.c.o(.text)
        build/src/sdk/newlib/libm/math/kf_rem_pio2.c.o(.text)
        build/src/sdk/newlib/libm/math/kf_sin.c.o(.text)
        build/src/sdk/newlib/libm/math/kf_tan.c.o(.text)
        build/src/sdk/newlib/libm/math/s_atan.c.o(.text)
        build/src/sdk/newlib/libm/common/s_copysign.c.o(.text)
        build/src/sdk/newlib/libm/math/s_cos.c.o(.text)
        build/src/sdk/newlib/libm/math/s_fabs.c.o(.text)
        build/src/sdk/newlib/libm/common/s_finite.c.o(.text)
        build/src/sdk/newlib/libm/math/s_floor.c.o(.text)
        build/src/sdk/newlib/libm/math/s_infconst.c.o(.text)
        build/src/sdk/newlib/libm/math/s_isnan.c.o(.text)
        build/src/sdk/newlib/libm/common/s_lib_ver.c.o(.text)
        build/src/sdk/newlib/libm/common/s_matherr.c.o(.text)
        build/src/sdk/newlib/libm/common/s_rint.c.o(.text)
        build/src/sdk/newlib/libm/common/s_scalbn.c.o(.text)
        build/src/sdk/newlib/libm/math/s_sin.c.o(.text)
        build/src/sdk/newlib/libm/math/sf_atan.c.o(.text)
        build/src/sdk/newlib/libm/common/sf_copysign.c.o(.text)
        build/src/sdk/newlib/libm/math/sf_cos.c.o(.text)
        build/src/sdk/newlib/libm/math/sf_fabs.c.o(.text)
        build/src/sdk/newlib/libm/math/sf_floor.c.o(.text)
        build/src/sdk/newlib/libm/math/sf_isnan.c.o(.text)
        build/src/sdk/newlib/libm/common/sf_scalbn.c.o(.text)
        build/src/sdk/newlib/libm/math/sf_sin.c.o(.text)
        build/src/sdk/newlib/libm/math/sf_tan.c.o(.text)
        build/src/sdk/newlib/libm/math/w_acos.c.o(.text)
        build/src/sdk/newlib/libm/math/w_atan2.c.o(.text)
        build/src/sdk/newlib/libm/math/w_fmod.c.o(.text)
        build/src/sdk/newlib/libm/math/w_pow.c.o(.text)
        build/src/sdk/newlib/libm/math/w_sqrt.c.o(.text)
        build/src/sdk/newlib/libm/math/wf_acos.c.o(.text)
        build/src/sdk/newlib/libm/math/wf_atan2.c.o(.text)
        build/src/sdk/newlib/libm/math/wf_fmod.c.o(.text)
        build/src/sdk/newlib/libm/math/wf_sqrt.c.o(.text)
        . = 0x2e9828 - 0x100000;
        build/src/sdk/libgraph/libgraph_2E9828.c.o(.text)
        build/src/sdk/newlib/libm/common/s_modf.c.o(.text)
        build/src/sdk/libgcc/libgcc2.c.o(.text)
        build/src/sdk/libgcc/fp_bit.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/atof.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/atoi.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/atol.c.o(.text)
        build/src/sdk/newlib/libc/string/bzero.c.o(.text)
        build/src/sdk/newlib/libc/ctype/ctype_.c.o(.text)
        build/src/sdk/newlib/libc/errno/errno.c.o(.text)
        build/src/sdk/newlib/libc/stdio/fclose.c.o(.text)
        build/src/sdk/newlib/libc/stdio/fflush.c.o(.text)
        build/src/sdk/newlib/libc/stdio/findfp.c.o(.text)
        build/src/sdk/newlib/libc/stdio/fopen.c.o(.text)
        build/src/sdk/newlib/libc/stdio/fprintf.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/freer.c.o(.text)
        build/src/sdk/newlib/libc/stdio/fseek.c.o(.text)
        build/src/sdk/newlib/libc/reent/fstatr.c.o(.text)
        build/src/sdk/newlib/libc/stdio/fwalk.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/getenv.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/getenv_r.c.o(.text)
        build/src/sdk/newlib/libc/reent/impure.c.o(.text)
        build/src/sdk/newlib/libc/stdio/makebuf.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/mallocr.c.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/memchr.S.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/memcmp.S.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/memcpy.S.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/memmove.S.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/memset.S.o(.text)
        build/src/sdk/newlib/libc/stdlib/mlock.c.o(.text)
        build/src/sdk/newlib/libc/reent/openr.c.o(.text)
        build/src/sdk/newlib/libc/stdio/printf.c.o(.text)
        build/src/sdk/newlib/libc/stdio/puts.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/qsort.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/rand.c.o(.text)
        build/src/sdk/newlib/libc/stdio/refill.c.o(.text)
        build/src/sdk/newlib/libc/reent/sbrkr.c.o(.text)
        build/src/sdk/newlib/libc/stdio/sprintf.c.o(.text)
        build/src/sdk/newlib/libc/stdio/sscanf.c.o(.text)
        build/src/sdk/newlib/libc/stdio/stdio.c.o(.text)
        build/src/sdk/newlib/libc/string/strcasecmp.c.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/strcat.S.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/strchr.S.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/strcmp.S.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/strcpy.S.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/strlen.S.o(.text)
        build/src/sdk/newlib/libc/string/strncasecmp.c.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/strncmp.S.o(.text)
        build/src/sdk/newlib/libc/machine/r5900/strncpy.S.o(.text)
        build/src/sdk/newlib/libc/string/strrchr.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/strtod.c.o(.text)
        build/src/sdk/newlib/libc/string/strtok.c.o(.text)
        build/src/sdk/newlib/libc/string/strtok_r.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/strtol.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/system.c.o(.text)
        build/src/sdk/newlib/libc/ctype/tolower.c.o(.text)
        build/src/sdk/newlib/libc/ctype/toupper.c.o(.text)
        build/src/sdk/newlib/libc/stdio/vfprintf.c.o(.text)
        build/src/sdk/newlib/libc/stdio/vfscanf.c.o(.text)
        build/src/sdk/newlib/libc/stdio/vprintf.c.o(.text)
        build/src/sdk/newlib/libc/stdio/vsprintf.c.o(.text)
        build/src/sdk/newlib/libc/reent/writer.c.o(.text)
        build/src/sdk/newlib/libc/stdio/wsetup.c.o(.text)
        build/src/sdk/newlib/libc/reent/closer.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/dtoa.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/environ.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/envlock.c.o(.text)
        build/src/sdk/newlib/libc/stdio/flags.c.o(.text)
        build/src/sdk/newlib/libc/stdio/fread.c.o(.text)
        build/src/sdk/newlib/libc/stdio/fvwrite.c.o(.text)
        build/src/sdk/newlib/libc/locale/locale.c.o(.text)
        build/src/sdk/newlib/libc/reent/lseekr.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/mbtowc_r.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/mprec.c.o(.text)
        build/src/sdk/newlib/libc/reent/readr.c.o(.text)
        build/src/sdk/newlib/libm/math/s_isinf.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/strtoul.c.o(.text)
        build/src/sdk/newlib/libc/stdio/ungetc.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/callocr.c.o(.text)
        build/src/sdk/newlib/libc/stdlib/reallocr.c.o(.text)
        build/src/sdk/libkernl/tty.c.o(.text)
        build/src/sdk/libkernl/tty_2F9090.c.o(.text)
        build/src/sdk/libkernl/tty_2F9168.c.o(.text)
        build/src/sdk/libkernl/tty_2F9318.c.o(.text)
        build/src/sdk/libkernl/libkernl_2FAC84.c.o(.text)
        build/src/sdk/libkernl/libkernl_2FAC88.c.o(.text)
        build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.text)
        build/src/sdk/libkernl/libkernl_2FF270.c.o(.text)
        build/src/sdk/libkernl/iopreset.c.o(.text)
        /* Splat's interior code labels and the gap following yiPrintf. */
        func_00123D60 = Sg_EnvelopeVtexWeight8 + 0x88;
        func_00123E04 = Sg_EnvelopeVtexWeight8 + 0x12c;
        func_001240F4 = Sg_EnvelopeNormWeight8 + 0x9c;
        func_0012419C = Sg_EnvelopeNormWeight8 + 0x144;
        func_00170C2C = SaMovAddMotionPrediction + 0x68;
        func_0017103C = task_create_asm + 0x38;
        func_00171228 = task_run_asm + 0x154;
        func_0017142C = task_wait + 0xd0;
        func_00255A18 = sa_meth01dec + 0x10;
        func_00255B90 = sa_meth02dec + 0x10;
        func_00255D10 = sa_meth01dec_split + 0x18;
        func_00255EE0 = sa_meth02dec_split + 0x18;
        func_00286E64 = pppRefract_BuildPackets + 0x524;
        func_00286EF8 = pppRefract_BuildPackets + 0x5b8;
        func_00286F8C = pppRefract_BuildPackets + 0x64c;
        func_002DD1F8 = sceVu0RotMatrixZ + 0x30;
        func_002DD2A0 = sceVu0RotMatrixX + 0x30;
        func_002DD348 = sceVu0RotMatrixY + 0x30;
        func_0017A540 = yiPrintf + 0x38;
    }
    . = 0x300500;
    .data : SUBALIGN(1) {
        . = 0x300500 - 0x300500;
        D_00300500 = . + 0x0;
        build/src/game/chr/chr.c.o(.data.chr_flag2_ids)
        ASSERT(. == ADDR(.data) + 0xc4, "Wrong size: build/src/game/chr/chr.c.o(.data.chr_flag2_ids)");
        . = 0x3005c4 - 0x300500;
        build/build/cut/data.data_003005C4.s.o(.data)
        . = 0x3005c8 - 0x300500;
        build/src/game/chr/chr.c.o(.data.chr_id_floats)
        ASSERT(. == ADDR(.data) + 0x164, "Wrong size: build/src/game/chr/chr.c.o(.data.chr_id_floats)");
        . = 0x300664 - 0x300500;
        build/src/game/chr/chr.c.o(.data.chr_pool)
        ASSERT(. == ADDR(.data) + 0x168, "Wrong size: build/src/game/chr/chr.c.o(.data.chr_pool)");
        . = 0x300668 - 0x300500;
        build/src/game/chr/chr.c.o(.data.chr_pool_count)
        ASSERT(. == ADDR(.data) + 0x16c, "Wrong size: build/src/game/chr/chr.c.o(.data.chr_pool_count)");
        . = 0x30066c - 0x300500;
        build/build/cut/data.data_0030066C.s.o(.data)
        . = 0x300670 - 0x300500;
        build/src/game/chr/chr.c.o(.data.chr_blocks)
        ASSERT(. == ADDR(.data) + 0x3050, "Wrong size: build/src/game/chr/chr.c.o(.data.chr_blocks)");
        . = 0x303550 - 0x300500;
        build/src/game/chr/chr.c.o(.data.sg_packet_ptr)
        ASSERT(. == ADDR(.data) + 0x3054, "Wrong size: build/src/game/chr/chr.c.o(.data.sg_packet_ptr)");
        . = 0x303554 - 0x300500;
        build/build/cut/data.data_00303554.s.o(.data)
        . = 0x303558 - 0x300500;
        build/src/game/main/sg_1041C8.c.o(.data.sg_registers)
        ASSERT(. == ADDR(.data) + 0x30a8, "Wrong size: build/src/game/main/sg_1041C8.c.o(.data.sg_registers)");
        . = 0x3035a8 - 0x300500;
        build/src/game/chr/ch_104718.c.o(.data.chr_motion_groups)
        ASSERT(. == ADDR(.data) + 0x30b1, "Wrong size: build/src/game/chr/ch_104718.c.o(.data.chr_motion_groups)");
        . = 0x3035b1 - 0x300500;
        build/build/cut/data.data_003035B1.s.o(.data)
        . = 0x3035c0 - 0x300500;
        build/src/game/main/sg_106440.c.o(.data.sg_light_dir0)
        ASSERT(. == ADDR(.data) + 0x30d0, "Wrong size: build/src/game/main/sg_106440.c.o(.data.sg_light_dir0)");
        . = 0x3035d0 - 0x300500;
        build/src/game/main/sg_106440.c.o(.data.sg_light_dir1)
        ASSERT(. == ADDR(.data) + 0x30e0, "Wrong size: build/src/game/main/sg_106440.c.o(.data.sg_light_dir1)");
        . = 0x3035e0 - 0x300500;
        build/src/game/main/sg_106440.c.o(.data.sg_light_dir2)
        ASSERT(. == ADDR(.data) + 0x30f0, "Wrong size: build/src/game/main/sg_106440.c.o(.data.sg_light_dir2)");
        . = 0x3035f0 - 0x300500;
        build/src/game/main/sg_106440.c.o(.data.sg_light_color0)
        ASSERT(. == ADDR(.data) + 0x3100, "Wrong size: build/src/game/main/sg_106440.c.o(.data.sg_light_color0)");
        . = 0x303600 - 0x300500;
        build/src/game/main/sg_106440.c.o(.data.sg_light_color1)
        ASSERT(. == ADDR(.data) + 0x3110, "Wrong size: build/src/game/main/sg_106440.c.o(.data.sg_light_color1)");
        . = 0x303610 - 0x300500;
        build/src/game/main/sg_106440.c.o(.data.sg_light_color2)
        ASSERT(. == ADDR(.data) + 0x3120, "Wrong size: build/src/game/main/sg_106440.c.o(.data.sg_light_color2)");
        . = 0x303620 - 0x300500;
        build/src/game/main/sg_106440.c.o(.data.sg_light_ambient)
        ASSERT(. == ADDR(.data) + 0x3130, "Wrong size: build/src/game/main/sg_106440.c.o(.data.sg_light_ambient)");
        . = 0x303630 - 0x300500;
        build/build/cut/data.data_00303630.s.o(.data)
        . = 0x303638 - 0x300500;
        build/src/game/chr/ch_1074A8.c.o(.data.chr_mouth_threshold)
        ASSERT(. == ADDR(.data) + 0x313a, "Wrong size: build/src/game/chr/ch_1074A8.c.o(.data.chr_mouth_threshold)");
        . = 0x30363a - 0x300500;
        build/build/cut/data.data_0030363A.s.o(.data)
        . = 0x303640 - 0x300500;
        build/src/game/chr/ch_1074A8.c.o(.data.chr_mouth_talk)
        ASSERT(. == ADDR(.data) + 0x3144, "Wrong size: build/src/game/chr/ch_1074A8.c.o(.data.chr_mouth_talk)");
        . = 0x303644 - 0x300500;
        build/build/cut/data.data_00303644.s.o(.data)
        . = 0x303650 - 0x300500;
        build/src/game/main/sg_106440.c.o(.data.sg_light_color_matrix)
        ASSERT(. == ADDR(.data) + 0x3190, "Wrong size: build/src/game/main/sg_106440.c.o(.data.sg_light_color_matrix)");
        . = 0x303690 - 0x300500;
        build/build/cut/data.data_00303690.s.o(.data)
        . = 0x303698 - 0x300500;
        build/src/game/chr/ch_10AD70.c.o(.data.chr_bound_positions)
        ASSERT(. == ADDR(.data) + 0x319e, "Wrong size: build/src/game/chr/ch_10AD70.c.o(.data.chr_bound_positions)");
        . = 0x30369e - 0x300500;
        build/build/cut/data.data_0030369E.s.o(.data)
        . = 0x3036a4 - 0x300500;
        build/src/game/chr/ch_10AD70.c.o(.data.chr_cloth_enabled)
        ASSERT(. == ADDR(.data) + 0x31a5, "Wrong size: build/src/game/chr/ch_10AD70.c.o(.data.chr_cloth_enabled)");
        . = 0x3036a5 - 0x300500;
        build/build/cut/data.data_003036A5.s.o(.data)
        . = 0x3036a8 - 0x300500;
        D_003036A8 = . + 0x0;
        build/src/game/chr/ch_10AD70.c.o(.data.chr_texture_links)
        ASSERT(. == ADDR(.data) + 0x31ac, "Wrong size: build/src/game/chr/ch_10AD70.c.o(.data.chr_texture_links)");
        . = 0x3036ac - 0x300500;
        build/build/cut/data.data_003036AC.s.o(.data)
        . = 0x3036b0 - 0x300500;
        build/src/game/chr/ch_10AD70.c.o(.data.chr_local_light)
        ASSERT(. == ADDR(.data) + 0x31f0, "Wrong size: build/src/game/chr/ch_10AD70.c.o(.data.chr_local_light)");
        . = 0x3036f0 - 0x300500;
        build/build/cut/data.data_003036F0.s.o(.data)
        . = 0x303714 - 0x300500;
        build/src/game/chr/chr_10EA50.c.o(.data.chr_effect_linear)
        ASSERT(. == ADDR(.data) + 0x3218, "Wrong size: build/src/game/chr/chr_10EA50.c.o(.data.chr_effect_linear)");
        . = 0x303718 - 0x300500;
        build/build/cut/data.data_00303718.s.o(.data)
        . = 0x303720 - 0x300500;
        build/src/game/chr/ch_10AD70.c.o(.data.chr_local_screen)
        ASSERT(. == ADDR(.data) + 0x3260, "Wrong size: build/src/game/chr/ch_10AD70.c.o(.data.chr_local_screen)");
        . = 0x303760 - 0x300500;
        build/src/game/chr/ch_10AD70.c.o(.data.chr_local_world)
        ASSERT(. == ADDR(.data) + 0x32a0, "Wrong size: build/src/game/chr/ch_10AD70.c.o(.data.chr_local_world)");
        . = 0x3037a0 - 0x300500;
        build/src/game/chr/ch_10AD70.c.o(.data.chr_local_clip)
        ASSERT(. == ADDR(.data) + 0x32e0, "Wrong size: build/src/game/chr/ch_10AD70.c.o(.data.chr_local_clip)");
        . = 0x3037e0 - 0x300500;
        build/src/game/chr/ch_10AD70.c.o(.data.chr_shadow_clip)
        ASSERT(. == ADDR(.data) + 0x3320, "Wrong size: build/src/game/chr/ch_10AD70.c.o(.data.chr_shadow_clip)");
        . = 0x303820 - 0x300500;
        build/src/game/chr/ch_10AD70.c.o(.data.chr_shadow_screen)
        ASSERT(. == ADDR(.data) + 0x3360, "Wrong size: build/src/game/chr/ch_10AD70.c.o(.data.chr_shadow_screen)");
        . = 0x303860 - 0x300500;
        build/build/cut/data.data_00303860.s.o(.data)
        . = 0x303868 - 0x300500;
        build/src/game/chr/ch_1106A8.c.o(.data.chr_default_moves)
        ASSERT(. == ADDR(.data) + 0x33b8, "Wrong size: build/src/game/chr/ch_1106A8.c.o(.data.chr_default_moves)");
        . = 0x3038b8 - 0x300500;
        build/build/cut/data.data_003038B8.s.o(.data)
        . = 0x3038c0 - 0x300500;
        build/src/game/chr/ch_1132B8.c.o(.data.chr_rom_modules)
        ASSERT(. == ADDR(.data) + 0x33d0, "Wrong size: build/src/game/chr/ch_1132B8.c.o(.data.chr_rom_modules)");
        . = 0x3038d0 - 0x300500;
        build/src/game/chr/ch_1132B8.c.o(.data.chr_rom_file_counts)
        ASSERT(. == ADDR(.data) + 0x33e0, "Wrong size: build/src/game/chr/ch_1132B8.c.o(.data.chr_rom_file_counts)");
        . = 0x3038e0 - 0x300500;
        build/src/game/main/sg_115E70.c.o(.data.sg_toggle)
        ASSERT(. == ADDR(.data) + 0x33e4, "Wrong size: build/src/game/main/sg_115E70.c.o(.data.sg_toggle)");
        . = 0x3038e4 - 0x300500;
        build/src/game/main/sg_115E70.c.o(.data.sg_camera_follow)
        ASSERT(. == ADDR(.data) + 0x33e5, "Wrong size: build/src/game/main/sg_115E70.c.o(.data.sg_camera_follow)");
        . = 0x3038e5 - 0x300500;
        build/build/cut/data.data_003038E5.s.o(.data)
        . = 0x3038ec - 0x300500;
        build/src/game/main/sg_115E70.c.o(.data.sg_exec_frames)
        ASSERT(. == ADDR(.data) + 0x33ed, "Wrong size: build/src/game/main/sg_115E70.c.o(.data.sg_exec_frames)");
        . = 0x3038ed - 0x300500;
        build/build/cut/data.data_003038ED.s.o(.data)
        . = 0x307ea8 - 0x300500;
        build/src/game/chr/ch_116CB8.c.o(.data.chr_specular_texture)
        ASSERT(. == ADDR(.data) + 0x79ac, "Wrong size: build/src/game/chr/ch_116CB8.c.o(.data.chr_specular_texture)");
        . = 0x307eac - 0x300500;
        build/build/cut/data.data_00307EAC.s.o(.data)
        . = 0x307ec0 - 0x300500;
        build/src/game/main/sg_1194E0.c.o(.data.sg_camera_pos)
        ASSERT(. == ADDR(.data) + 0x79d0, "Wrong size: build/src/game/main/sg_1194E0.c.o(.data.sg_camera_pos)");
        . = 0x307ed0 - 0x300500;
        build/src/game/main/sg_1194E0.c.o(.data.sg_camera_ref)
        ASSERT(. == ADDR(.data) + 0x79e0, "Wrong size: build/src/game/main/sg_1194E0.c.o(.data.sg_camera_ref)");
        . = 0x307ee0 - 0x300500;
        build/src/game/main/sg_1194E0.c.o(.data.sg_camera_offset)
        ASSERT(. == ADDR(.data) + 0x79f0, "Wrong size: build/src/game/main/sg_1194E0.c.o(.data.sg_camera_offset)");
        . = 0x307ef0 - 0x300500;
        build/src/game/main/sg_1194E0.c.o(.data.sg_camera_angle)
        ASSERT(. == ADDR(.data) + 0x79f8, "Wrong size: build/src/game/main/sg_1194E0.c.o(.data.sg_camera_angle)");
        . = 0x307ef8 - 0x300500;
        build/build/cut/data.data_00307EF8.s.o(.data)
        . = 0x307f04 - 0x300500;
        build/src/game/main/sg_1194E0.c.o(.data.sg_mouse_pitch)
        ASSERT(. == ADDR(.data) + 0x7a08, "Wrong size: build/src/game/main/sg_1194E0.c.o(.data.sg_mouse_pitch)");
        . = 0x307f08 - 0x300500;
        D_00307F08 = . + 0x0;
        build/src/game/main/sg_11A428.c.o(.data.sg_user_name)
        ASSERT(. == ADDR(.data) + 0x7a0c, "Wrong size: build/src/game/main/sg_11A428.c.o(.data.sg_user_name)");
        . = 0x307f0c - 0x300500;
        build/build/cut/data.data_00307F0C.s.o(.data)
        . = 0x307f10 - 0x300500;
        build/src/game/main/sg_11A538.c.o(.data.sg_screen_sizes)
        ASSERT(. == ADDR(.data) + 0x7a2c, "Wrong size: build/src/game/main/sg_11A538.c.o(.data.sg_screen_sizes)");
        . = 0x307f2c - 0x300500;
        D_00307F2C = . + 0x0;
        build/src/game/main/sg_11A538.c.o(.data.sg_frame_count)
        ASSERT(. == ADDR(.data) + 0x7a30, "Wrong size: build/src/game/main/sg_11A538.c.o(.data.sg_frame_count)");
        . = 0x307f30 - 0x300500;
        build/build/cut/data.data_00307F30.s.o(.data)
        . = 0x307f58 - 0x300500;
        build/src/game/main/mem.c.o(.data.sg_mem_ignore)
        ASSERT(. == ADDR(.data) + 0x7a5c, "Wrong size: build/src/game/main/mem.c.o(.data.sg_mem_ignore)");
        . = 0x307f5c - 0x300500;
        build/build/cut/data.data_00307F5C.s.o(.data)
        . = 0x307f60 - 0x300500;
        build/src/game/main/mem.c.o(.data.sg_mem_owners)
        ASSERT(. == ADDR(.data) + 0x7aa0, "Wrong size: build/src/game/main/mem.c.o(.data.sg_mem_owners)");
        . = 0x307fa0 - 0x300500;
        build/src/game/main/sg_11EE40.c.o(.data.sg_pc_ignore)
        ASSERT(. == ADDR(.data) + 0x7aa4, "Wrong size: build/src/game/main/sg_11EE40.c.o(.data.sg_pc_ignore)");
        . = 0x307fa4 - 0x300500;
        build/build/cut/data.data_00307FA4.s.o(.data)
        . = 0x307fa8 - 0x300500;
        build/src/game/main/sg_11EE40.c.o(.data.sg_capture_bmp)
        ASSERT(. == ADDR(.data) + 0x7ade, "Wrong size: build/src/game/main/sg_11EE40.c.o(.data.sg_capture_bmp)");
        . = 0x307fde - 0x300500;
        build/src/game/main/sg_11EE40.c.o(.data.sg_capture_mode)
        ASSERT(. == ADDR(.data) + 0x7adf, "Wrong size: build/src/game/main/sg_11EE40.c.o(.data.sg_capture_mode)");
        . = 0x307fdf - 0x300500;
        build/src/game/main/sg_11EE40.c.o(.data.sg_capture_filter)
        ASSERT(. == ADDR(.data) + 0x7ae0, "Wrong size: build/src/game/main/sg_11EE40.c.o(.data.sg_capture_filter)");
        . = 0x307fe0 - 0x300500;
        D_00307FE0 = . + 0x0;
        build/src/game/main/sg_11F8D0.c.o(.data.sg_capture_frames)
        ASSERT(. == ADDR(.data) + 0x7ae4, "Wrong size: build/src/game/main/sg_11F8D0.c.o(.data.sg_capture_frames)");
        . = 0x307fe4 - 0x300500;
        build/build/cut/data.data_00307FE4.s.o(.data)
        . = 0x307ff4 - 0x300500;
        build/src/game/main/sg_11F8D0.c.o(.data.sg_capture_mkdir)
        ASSERT(. == ADDR(.data) + 0x7af8, "Wrong size: build/src/game/main/sg_11F8D0.c.o(.data.sg_capture_mkdir)");
        . = 0x307ff8 - 0x300500;
        build/build/cut/data.data_00307FF8.s.o(.data)
        . = 0x307ff9 - 0x300500;
        build/src/game/main/sg_11FC58.c.o(.data.sg_sjis_classes)
        ASSERT(. == ADDR(.data) + 0x7bf9, "Wrong size: build/src/game/main/sg_11FC58.c.o(.data.sg_sjis_classes)");
        . = 0x3080f9 - 0x300500;
        build/build/cut/data.data_003080F9.s.o(.data)
        . = 0x308904 - 0x300500;
        build/src/game/chr/ch_120CF8.c.o(.data.sg_step_height)
        ASSERT(. == ADDR(.data) + 0x8408, "Wrong size: build/src/game/chr/ch_120CF8.c.o(.data.sg_step_height)");
        . = 0x308908 - 0x300500;
        build/src/game/chr/ch_120CF8.c.o(.data.sg_id_308908)
        ASSERT(. == ADDR(.data) + 0x8409, "Wrong size: build/src/game/chr/ch_120CF8.c.o(.data.sg_id_308908)");
        . = 0x308909 - 0x300500;
        build/build/cut/data.data_00308909.s.o(.data)
        . = 0x308910 - 0x300500;
        build/src/game/main/sg_1229D0.c.o(.data.sg_map_dir)
        ASSERT(. == ADDR(.data) + 0x8414, "Wrong size: build/src/game/main/sg_1229D0.c.o(.data.sg_map_dir)");
        . = 0x308914 - 0x300500;
        build/build/cut/data.data_00308914.s.o(.data)
        . = 0x308918 - 0x300500;
        build/src/game/tk/tklib.c.o(.data.tk_start_map)
        ASSERT(. == ADDR(.data) + 0x8435, "Wrong size: build/src/game/tk/tklib.c.o(.data.tk_start_map)");
        . = 0x308935 - 0x300500;
        build/src/game/tk/tklib.c.o(.data.tk_first_call)
        ASSERT(. == ADDR(.data) + 0x8436, "Wrong size: build/src/game/tk/tklib.c.o(.data.tk_first_call)");
        . = 0x308936 - 0x300500;
        build/build/cut/data.data_00308936.s.o(.data)
        . = 0x3089c8 - 0x300500;
        build/src/game/tk/tk_126108.c.o(.data.atel1)
        ASSERT(. == ADDR(.data) + 0x86a8, "Wrong size: build/src/game/tk/tk_126108.c.o(.data.atel1)");
        . = 0x308ba8 - 0x300500;
        build/build/cut/data.data_00308BA8.s.o(.data)
        . = 0x308bc0 - 0x300500;
        build/src/game/atel/atel_126D68.c.o(.data.atel0)
        ASSERT(. == ADDR(.data) + 0xac70, "Wrong size: build/src/game/atel/atel_126D68.c.o(.data.atel0)");
        . = 0x30b170 - 0x300500;
        build/src/game/atel/atel_12F740.c.o(.data.atel_card_used)
        ASSERT(. == ADDR(.data) + 0xac80, "Wrong size: build/src/game/atel/atel_12F740.c.o(.data.atel_card_used)");
        . = 0x30b180 - 0x300500;
        build/build/cut/data.data_0030B180.s.o(.data)
        . = 0x30b280 - 0x300500;
        build/src/game/atel/atel_12F740.c.o(.data.atel_card_entry)
        ASSERT(. == ADDR(.data) + 0xadc0, "Wrong size: build/src/game/atel/atel_12F740.c.o(.data.atel_card_entry)");
        . = 0x30b2c0 - 0x300500;
        build/src/game/atel/atel_1365D0.c.o(.data.atel_save_path)
        ASSERT(. == ADDR(.data) + 0xadd6, "Wrong size: build/src/game/atel/atel_1365D0.c.o(.data.atel_save_path)");
        . = 0x30b2d6 - 0x300500;
        build/build/cut/data.data_0030B2D6.s.o(.data)
        . = 0x30b2d8 - 0x300500;
        build/src/game/atel/atel_1365D0.c.o(.data.atel12)
        ASSERT(. == ADDR(.data) + 0xb3b8, "Wrong size: build/src/game/atel/atel_1365D0.c.o(.data.atel12)");
        . = 0x30b8b8 - 0x300500;
        D_0030B8B8 = . + 0x0;
        build/src/game/atel/atel_148F40.c.o(.data.atel_forced_battle_map)
        ASSERT(. == ADDR(.data) + 0xb3bc, "Wrong size: build/src/game/atel/atel_148F40.c.o(.data.atel_forced_battle_map)");
        . = 0x30b8bc - 0x300500;
        build/build/cut/data.data_0030B8BC.s.o(.data)
        . = 0x30b8c8 - 0x300500;
        build/src/game/atel/atel_13CA80.c.o(.data.atel_op75)
        ASSERT(. == ADDR(.data) + 0xb400, "Wrong size: build/src/game/atel/atel_13CA80.c.o(.data.atel_op75)");
        . = 0x30b900 - 0x300500;
        build/build/cut/data.data_0030B900.s.o(.data)
        . = 0x30b908 - 0x300500;
        build/src/game/atel/atel_138588.c.o(.data.atel_default_camera)
        ASSERT(. == ADDR(.data) + 0xb428, "Wrong size: build/src/game/atel/atel_138588.c.o(.data.atel_default_camera)");
        . = 0x30b928 - 0x300500;
        build/src/game/atel/atel_13A940.c.o(.data.atel_errors)
        ASSERT(. == ADDR(.data) + 0xb454, "Wrong size: build/src/game/atel/atel_13A940.c.o(.data.atel_errors)");
        . = 0x30b954 - 0x300500;
        build/build/cut/data.data_0030B954.s.o(.data)
        . = 0x30b968 - 0x300500;
        build/src/game/atel/atel_14B260.c.o(.data.atel_levels_1)
        ASSERT(. == ADDR(.data) + 0xb470, "Wrong size: build/src/game/atel/atel_14B260.c.o(.data.atel_levels_1)");
        . = 0x30b970 - 0x300500;
        build/src/game/atel/atel_14B260.c.o(.data.atel_levels_2)
        ASSERT(. == ADDR(.data) + 0xb478, "Wrong size: build/src/game/atel/atel_14B260.c.o(.data.atel_levels_2)");
        . = 0x30b978 - 0x300500;
        build/src/game/atel/atel_14B260.c.o(.data.atel_levels_5)
        ASSERT(. == ADDR(.data) + 0xb480, "Wrong size: build/src/game/atel/atel_14B260.c.o(.data.atel_levels_5)");
        . = 0x30b980 - 0x300500;
        build/src/game/atel/atel_14B260.c.o(.data.atel_events_default)
        ASSERT(. == ADDR(.data) + 0xb490, "Wrong size: build/src/game/atel/atel_14B260.c.o(.data.atel_events_default)");
        . = 0x30b990 - 0x300500;
        build/src/game/atel/atel_14B260.c.o(.data.atel_events_2)
        ASSERT(. == ADDR(.data) + 0xb4a0, "Wrong size: build/src/game/atel/atel_14B260.c.o(.data.atel_events_2)");
        . = 0x30b9a0 - 0x300500;
        build/src/game/atel/atel_14B260.c.o(.data.atel_events_5)
        ASSERT(. == ADDR(.data) + 0xb4b0, "Wrong size: build/src/game/atel/atel_14B260.c.o(.data.atel_events_5)");
        . = 0x30b9b0 - 0x300500;
        build/src/game/atel/atel_14B260.c.o(.data.atel_events_6)
        ASSERT(. == ADDR(.data) + 0xb4c0, "Wrong size: build/src/game/atel/atel_14B260.c.o(.data.atel_events_6)");
        . = 0x30b9c0 - 0x300500;
        build/src/game/atel/atel_14B260.c.o(.data.atel_empty)
        ASSERT(. == ADDR(.data) + 0xb540, "Wrong size: build/src/game/atel/atel_14B260.c.o(.data.atel_empty)");
        . = 0x30ba40 - 0x300500;
        build/src/game/atel/atel_14C3A8.c.o(.data.atel_shape_matrix)
        ASSERT(. == ADDR(.data) + 0xb580, "Wrong size: build/src/game/atel/atel_14C3A8.c.o(.data.atel_shape_matrix)");
        . = 0x30ba80 - 0x300500;
        build/build/cut/data.data_0030BA80.s.o(.data)
        . = 0x30ba90 - 0x300500;
        build/src/game/atel/atel_14C3A8.c.o(.data.atel_digits)
        ASSERT(. == ADDR(.data) + 0xb5bc, "Wrong size: build/src/game/atel/atel_14C3A8.c.o(.data.atel_digits)");
        . = 0x30babc - 0x300500;
        build/build/cut/data.data_0030BABC.s.o(.data)
        . = 0x30bac0 - 0x300500;
        build/src/game/atel/atel_14C3A8.c.o(.data.atel_digits64)
        ASSERT(. == ADDR(.data) + 0xb5d8, "Wrong size: build/src/game/atel/atel_14C3A8.c.o(.data.atel_digits64)");
        . = 0x30bad8 - 0x300500;
        build/src/game/atel/atel_14D610.c.o(.data.atel_names_wide)
        ASSERT(. == ADDR(.data) + 0xb6ac, "Wrong size: build/src/game/atel/atel_14D610.c.o(.data.atel_names_wide)");
        . = 0x30bbac - 0x300500;
        build/build/cut/data.data_0030BBAC.s.o(.data)
        . = 0x30bbb0 - 0x300500;
        build/src/game/atel/atel_14D610.c.o(.data.atel_names_inverse)
        ASSERT(. == ADDR(.data) + 0xb8b0, "Wrong size: build/src/game/atel/atel_14D610.c.o(.data.atel_names_inverse)");
        . = 0x30bdb0 - 0x300500;
        build/src/game/atel/atel_14D940.c.o(.data.atel_party)
        ASSERT(. == ADDR(.data) + 0xb8cc, "Wrong size: build/src/game/atel/atel_14D940.c.o(.data.atel_party)");
        . = 0x30bdcc - 0x300500;
        build/src/game/atel/atel_14D940.c.o(.data.tk_cd_size_kb)
        ASSERT(. == ADDR(.data) + 0xb8d0, "Wrong size: build/src/game/atel/atel_14D940.c.o(.data.tk_cd_size_kb)");
        . = 0x30bdd0 - 0x300500;
        build/src/game/atel/atel_14D940.c.o(.data.atel_actor_buffers)
        ASSERT(. == ADDR(.data) + 0xb8d8, "Wrong size: build/src/game/atel/atel_14D940.c.o(.data.atel_actor_buffers)");
        . = 0x30bdd8 - 0x300500;
        build/src/game/atel/atel_14D940.c.o(.data.atel_header_buffers)
        ASSERT(. == ADDR(.data) + 0xb8e0, "Wrong size: build/src/game/atel/atel_14D940.c.o(.data.atel_header_buffers)");
        . = 0x30bde0 - 0x300500;
        build/src/game/atel/atel_14D940.c.o(.data.atel_slot_words)
        ASSERT(. == ADDR(.data) + 0xb8e8, "Wrong size: build/src/game/atel/atel_14D940.c.o(.data.atel_slot_words)");
        . = 0x30bde8 - 0x300500;
        build/src/game/chr/chr_14F3E0.c.o(.data.atel4)
        ASSERT(. == ADDR(.data) + 0xbd58, "Wrong size: build/src/game/chr/chr_14F3E0.c.o(.data.atel4)");
        . = 0x30c258 - 0x300500;
        build/src/game/chr/chr_150550.c.o(.data.atel5)
        ASSERT(. == ADDR(.data) + 0xc648, "Wrong size: build/src/game/chr/chr_150550.c.o(.data.atel5)");
        . = 0x30cb48 - 0x300500;
        build/src/game/battle/battle_1543E0.c.o(.data.atel6)
        ASSERT(. == ADDR(.data) + 0xcee8, "Wrong size: build/src/game/battle/battle_1543E0.c.o(.data.atel6)");
        . = 0x30d3e8 - 0x300500;
        build/build/cut/data.data_0030D3E8.s.o(.data)
        . = 0x30d3f0 - 0x300500;
        build/src/game/movie/movie_157798.c.o(.data.movie_dolby)
        ASSERT(. == ADDR(.data) + 0xcef4, "Wrong size: build/src/game/movie/movie_157798.c.o(.data.movie_dolby)");
        . = 0x30d3f4 - 0x300500;
        build/src/game/movie/movie_157798.c.o(.data.movie_debug_arg1)
        ASSERT(. == ADDR(.data) + 0xcef8, "Wrong size: build/src/game/movie/movie_157798.c.o(.data.movie_debug_arg1)");
        . = 0x30d3f8 - 0x300500;
        build/src/game/movie/movie_157798.c.o(.data.movie_debug_arg0)
        ASSERT(. == ADDR(.data) + 0xcefc, "Wrong size: build/src/game/movie/movie_157798.c.o(.data.movie_debug_arg0)");
        . = 0x30d3fc - 0x300500;
        build/build/cut/data.data_0030D3FC.s.o(.data)
        . = 0x30d420 - 0x300500;
        build/src/game/movie/movie_157798.c.o(.data.movie_debug_alpha)
        ASSERT(. == ADDR(.data) + 0xcf24, "Wrong size: build/src/game/movie/movie_157798.c.o(.data.movie_debug_alpha)");
        . = 0x30d424 - 0x300500;
        build/src/game/movie/movie_157798.c.o(.data.movie_debug_zoom)
        ASSERT(. == ADDR(.data) + 0xcf28, "Wrong size: build/src/game/movie/movie_157798.c.o(.data.movie_debug_zoom)");
        . = 0x30d428 - 0x300500;
        build/build/cut/data.data_0030D428.s.o(.data)
        . = 0x30d438 - 0x300500;
        build/src/game/movie/movie_157798.c.o(.data.movie_cd_files)
        ASSERT(. == ADDR(.data) + 0xcfb3, "Wrong size: build/src/game/movie/movie_157798.c.o(.data.movie_cd_files)");
        . = 0x30d4b3 - 0x300500;
        build/build/cut/data.data_0030D4B3.s.o(.data)
        . = 0x30d4b8 - 0x300500;
        build/src/game/movie/movie_157798.c.o(.data.atel11)
        ASSERT(. == ADDR(.data) + 0xd0b8, "Wrong size: build/src/game/movie/movie_157798.c.o(.data.atel11)");
        . = 0x30d5b8 - 0x300500;
        build/src/game/movie/audio_15A560.c.o(.data.adpcm_filters)
        ASSERT(. == ADDR(.data) + 0xd0e0, "Wrong size: build/src/game/movie/audio_15A560.c.o(.data.adpcm_filters)");
        . = 0x30d5e0 - 0x300500;
        build/build/cut/data.data_0030D5E0.s.o(.data)
        . = 0x30dce0 - 0x300500;
        build/src/game/movie/movie_cd.c.o(.data.movie_cd_mode)
        ASSERT(. == ADDR(.data) + 0xd7e3, "Wrong size: build/src/game/movie/movie_cd.c.o(.data.movie_cd_mode)");
        . = 0x30dce3 - 0x300500;
        build/build/cut/data.data_0030DCE3.s.o(.data)
        . = 0x30dcf0 - 0x300500;
        build/src/game/movie/movie_str.c.o(.data.movie_quant_intra)
        ASSERT(. == ADDR(.data) + 0xd830, "Wrong size: build/src/game/movie/movie_str.c.o(.data.movie_quant_intra)");
        . = 0x30dd30 - 0x300500;
        build/src/game/movie/movie_str.c.o(.data.movie_quant_non_intra)
        ASSERT(. == ADDR(.data) + 0xd870, "Wrong size: build/src/game/movie/movie_str.c.o(.data.movie_quant_non_intra)");
        . = 0x30dd70 - 0x300500;
        build/src/game/movie/movie_str.c.o(.data.movie_zigzag)
        ASSERT(. == ADDR(.data) + 0xd8b0, "Wrong size: build/src/game/movie/movie_str.c.o(.data.movie_zigzag)");
        . = 0x30ddb0 - 0x300500;
        build/src/game/movie/movie_str.c.o(.data.movie_alternate_scan)
        ASSERT(. == ADDR(.data) + 0xd8f0, "Wrong size: build/src/game/movie/movie_str.c.o(.data.movie_alternate_scan)");
        . = 0x30ddf0 - 0x300500;
        build/build/cut/data.data_0030DDF0.s.o(.data)
        . = 0x30de18 - 0x300500;
        g_CdDefaultReadModeSpindle = . + 0x1;
        build/src/game/libmscd.c.o(.data.cd_default_mode)
        ASSERT(. == ADDR(.data) + 0xd91b, "Wrong size: build/src/game/libmscd.c.o(.data.cd_default_mode)");
        . = 0x30de1b - 0x300500;
        build/build/cut/data.data_0030DE1B.s.o(.data)
        . = 0x30de38 - 0x300500;
        build/src/game/libmscd.c.o(.data.cd_dvd_name)
        ASSERT(. == ADDR(.data) + 0xd941, "Wrong size: build/src/game/libmscd.c.o(.data.cd_dvd_name)");
        . = 0x30de41 - 0x300500;
        build/build/cut/data.data_0030DE41.s.o(.data)
        . = 0x30de60 - 0x300500;
        build/src/game/hddcopy.c.o(.data.hdd_sub_size)
        ASSERT(. == ADDR(.data) + 0xd965, "Wrong size: build/src/game/hddcopy.c.o(.data.hdd_sub_size)");
        . = 0x30de65 - 0x300500;
        build/build/cut/data.data_0030DE65.s.o(.data)
        . = 0x30de68 - 0x300500;
        build/src/game/hddcopy.c.o(.data.hdd_pass_f)
        ASSERT(. == ADDR(.data) + 0xd970, "Wrong size: build/src/game/hddcopy.c.o(.data.hdd_pass_f)");
        . = 0x30de70 - 0x300500;
        build/build/cut/data.data_0030DE70.s.o(.data)
        . = 0x30de78 - 0x300500;
        build/src/game/hddcopy.c.o(.data.hdd_pass_r)
        ASSERT(. == ADDR(.data) + 0xd980, "Wrong size: build/src/game/hddcopy.c.o(.data.hdd_pass_r)");
        . = 0x30de80 - 0x300500;
        build/build/cut/data.data_0030DE80.s.o(.data)
        . = 0x30de98 - 0x300500;
        build/src/game/hddcopy.c.o(.data.hdd_title)
        ASSERT(. == ADDR(.data) + 0xd9b7, "Wrong size: build/src/game/hddcopy.c.o(.data.hdd_title)");
        . = 0x30deb7 - 0x300500;
        build/build/cut/data.data_0030DEB7.s.o(.data)
        . = 0x30deb8 - 0x300500;
        build/src/game/hddcopy.c.o(.data.hdd_icon_text)
        ASSERT(. == ADDR(.data) + 0xdb32, "Wrong size: build/src/game/hddcopy.c.o(.data.hdd_icon_text)");
        . = 0x30e032 - 0x300500;
        build/build/cut/data.data_0030E032.s.o(.data)
        . = 0x30e038 - 0x300500;
        build/src/game/hddcopy.c.o(.data.hdd_frame_w)
        ASSERT(. == ADDR(.data) + 0xdb42, "Wrong size: build/src/game/hddcopy.c.o(.data.hdd_frame_w)");
        . = 0x30e042 - 0x300500;
        build/build/cut/data.data_0030E042.s.o(.data)
        . = 0x30e048 - 0x300500;
        build/src/game/hddcopy.c.o(.data.hdd_frame_h)
        ASSERT(. == ADDR(.data) + 0xdb52, "Wrong size: build/src/game/hddcopy.c.o(.data.hdd_frame_h)");
        . = 0x30e052 - 0x300500;
        build/build/cut/data.data_0030E052.s.o(.data)
        . = 0x30e070 - 0x300500;
        g_MenuHelpStepFunc = . + 0x4;
        g_MenuHelpDrawFunc = . + 0x8;
        g_HddMenuFunc = . + 0xc;
        g_MenuHelpStartFunc = . + 0x10;
        g_SaMenuVramBase = . + 0x20;
        g_HddMenuTexVramBase = . + 0x24;
        g_SaMenuCondFuncs = . + 0x28;
        g_MsgSetCodeHandlers = . + 0x2c;
        g_MsgCallCodeHandlers = . + 0x34;
        build/src/game/menu/to/to_1691C8.c.o(.data.sa_setup)
        ASSERT(. == ADDR(.data) + 0xdba8, "Wrong size: build/src/game/menu/to/to_1691C8.c.o(.data.sa_setup)");
        . = 0x30e0a8 - 0x300500;
        build/build/cut/data.data_0030E0A8.s.o(.data)
        . = 0x30e0e8 - 0x300500;
        build/src/game/menu/to/to_1691C8.c.o(.data.sa_cond)
        ASSERT(. == ADDR(.data) + 0xe360, "Wrong size: build/src/game/menu/to/to_1691C8.c.o(.data.sa_cond)");
        . = 0x30e860 - 0x300500;
        build/src/game/menu/to/to_1691C8.c.o(.data.sa_set)
        ASSERT(. == ADDR(.data) + 0xe3a0, "Wrong size: build/src/game/menu/to/to_1691C8.c.o(.data.sa_set)");
        . = 0x30e8a0 - 0x300500;
        build/src/game/menu/to/to_1691C8.c.o(.data.sa_action)
        ASSERT(. == ADDR(.data) + 0xe3c8, "Wrong size: build/src/game/menu/to/to_1691C8.c.o(.data.sa_action)");
        . = 0x30e8c8 - 0x300500;
        build/src/game/sa/sa_task.c.o(.data.sa_start)
        ASSERT(. == ADDR(.data) + 0xe3e8, "Wrong size: build/src/game/sa/sa_task.c.o(.data.sa_start)");
        . = 0x30e8e8 - 0x300500;
        build/src/game/sa/sa_task.c.o(.data.sa_enter)
        ASSERT(. == ADDR(.data) + 0xe408, "Wrong size: build/src/game/sa/sa_task.c.o(.data.sa_enter)");
        . = 0x30e908 - 0x300500;
        build/src/game/sa/sa_task.c.o(.data.sa_leave)
        ASSERT(. == ADDR(.data) + 0xe428, "Wrong size: build/src/game/sa/sa_task.c.o(.data.sa_leave)");
        . = 0x30e928 - 0x300500;
        build/build/cut/data.data_0030E928.s.o(.data)
        . = 0x30e930 - 0x300500;
        build/src/game/yi/yirender_174FF8.c.o(.data.yi_vif_base)
        ASSERT(. == ADDR(.data) + 0xe450, "Wrong size: build/src/game/yi/yirender_174FF8.c.o(.data.yi_vif_base)");
        . = 0x30e950 - 0x300500;
        build/src/game/yi/yirender_174FF8.c.o(.data.yi_vif_flush)
        ASSERT(. == ADDR(.data) + 0xe470, "Wrong size: build/src/game/yi/yirender_174FF8.c.o(.data.yi_vif_flush)");
        . = 0x30e970 - 0x300500;
        build/src/game/yi/yirender_174FF8.c.o(.data.yi_vif_flush_end)
        ASSERT(. == ADDR(.data) + 0xe490, "Wrong size: build/src/game/yi/yirender_174FF8.c.o(.data.yi_vif_flush_end)");
        . = 0x30e990 - 0x300500;
        build/build/cut/data.data_0030E990.s.o(.data)
        . = 0x30e9d0 - 0x300500;
        D_0030E9D0 = . + 0x0;
        build/src/game/yi/yirender_174FF8.c.o(.data.yi_empty_gif)
        ASSERT(. == ADDR(.data) + 0xe4e0, "Wrong size: build/src/game/yi/yirender_174FF8.c.o(.data.yi_empty_gif)");
        . = 0x30e9e0 - 0x300500;
        build/build/cut/data.data_0030E9E0.s.o(.data)
        . = 0x30e9e8 - 0x300500;
        build/src/game/yi/yi_17A9C0.c.o(.data.yi_columns4)
        ASSERT(. == ADDR(.data) + 0xe5e8, "Wrong size: build/src/game/yi/yi_17A9C0.c.o(.data.yi_columns4)");
        . = 0x30eae8 - 0x300500;
        build/src/game/yi/yi_17A9C0.c.o(.data.yi_columns8)
        ASSERT(. == ADDR(.data) + 0xe668, "Wrong size: build/src/game/yi/yi_17A9C0.c.o(.data.yi_columns8)");
        . = 0x30eb68 - 0x300500;
        build/src/game/yi/yi_17A9C0.c.o(.data.yi_page4_blocks)
        ASSERT(. == ADDR(.data) + 0xe688, "Wrong size: build/src/game/yi/yi_17A9C0.c.o(.data.yi_page4_blocks)");
        . = 0x30eb88 - 0x300500;
        build/src/game/yi/yi_17A9C0.c.o(.data.yi_page4_index)
        ASSERT(. == ADDR(.data) + 0xe6a8, "Wrong size: build/src/game/yi/yi_17A9C0.c.o(.data.yi_page4_index)");
        . = 0x30eba8 - 0x300500;
        build/src/game/yi/yi_17A9C0.c.o(.data.yi_page8_blocks)
        ASSERT(. == ADDR(.data) + 0xe6c8, "Wrong size: build/src/game/yi/yi_17A9C0.c.o(.data.yi_page8_blocks)");
        . = 0x30ebc8 - 0x300500;
        build/src/game/yi/yi_17A9C0.c.o(.data.yi_page8_index)
        ASSERT(. == ADDR(.data) + 0xe6e8, "Wrong size: build/src/game/yi/yi_17A9C0.c.o(.data.yi_page8_index)");
        . = 0x30ebe8 - 0x300500;
        build/build/cut/data.data_0030EBE8.s.o(.data)
        . = 0x30ebf0 - 0x300500;
        build/src/game/yi/yiimage_17DC98.c.o(.data.yi_tim2_clut)
        ASSERT(. == ADDR(.data) + 0xe700, "Wrong size: build/src/game/yi/yiimage_17DC98.c.o(.data.yi_tim2_clut)");
        . = 0x30ec00 - 0x300500;
        build/build/cut/data.data_0030EC00.s.o(.data)
        . = 0x30ec08 - 0x300500;
        build/src/game/yi/yiimage_17DC98.c.o(.data.yi_tim2_image)
        ASSERT(. == ADDR(.data) + 0xe720, "Wrong size: build/src/game/yi/yiimage_17DC98.c.o(.data.yi_tim2_image)");
        . = 0x30ec20 - 0x300500;
        build/build/cut/data.data_0030EC20.s.o(.data)
        . = 0x30ec28 - 0x300500;
        build/src/game/yi/yiimage_17DC98.c.o(.data.yi_psm_names)
        ASSERT(. == ADDR(.data) + 0xe798, "Wrong size: build/src/game/yi/yiimage_17DC98.c.o(.data.yi_psm_names)");
        . = 0x30ec98 - 0x300500;
        build/build/cut/data.data_0030EC98.s.o(.data)
        . = 0x30ecf8 - 0x300500;
        build/src/game/yi/yi_180618.c.o(.data.yi_packed_names)
        ASSERT(. == ADDR(.data) + 0xe8f8, "Wrong size: build/src/game/yi/yi_180618.c.o(.data.yi_packed_names)");
        . = 0x30edf8 - 0x300500;
        build/build/cut/data.data_0030EDF8.s.o(.data)
        . = 0x30ee00 - 0x300500;
        build/src/game/yi/yi_180B70.c.o(.data.yi_vif_init)
        ASSERT(. == ADDR(.data) + 0xe910, "Wrong size: build/src/game/yi/yi_180B70.c.o(.data.yi_vif_init)");
        . = 0x30ee10 - 0x300500;
        build/src/game/yi/yi_180B70.c.o(.data.yi_split_ctx)
        ASSERT(. == ADDR(.data) + 0x129a0, "Wrong size: build/src/game/yi/yi_180B70.c.o(.data.yi_split_ctx)");
        . = 0x312ea0 - 0x300500;
        build/src/game/yi/yi_18AA10.c.o(.data.yi_clut_mode2)
        ASSERT(. == ADDR(.data) + 0x129b0, "Wrong size: build/src/game/yi/yi_18AA10.c.o(.data.yi_clut_mode2)");
        . = 0x312eb0 - 0x300500;
        build/src/game/yi/yi_18AA10.c.o(.data.yi_clut_mode34)
        ASSERT(. == ADDR(.data) + 0x129c0, "Wrong size: build/src/game/yi/yi_18AA10.c.o(.data.yi_clut_mode34)");
        . = 0x312ec0 - 0x300500;
        build/src/game/yi/yi_18B680.c.o(.data.yi_hsl_vf1)
        ASSERT(. == ADDR(.data) + 0x129d0, "Wrong size: build/src/game/yi/yi_18B680.c.o(.data.yi_hsl_vf1)");
        . = 0x312ed0 - 0x300500;
        build/src/game/yi/yi_18B680.c.o(.data.yi_hsl_i)
        ASSERT(. == ADDR(.data) + 0x129d8, "Wrong size: build/src/game/yi/yi_18B680.c.o(.data.yi_hsl_i)");
        . = 0x312ed8 - 0x300500;
        build/build/cut/data.data_00312ED8.s.o(.data)
        . = 0x312ee0 - 0x300500;
        build/src/game/yi/yi_18B680.c.o(.data.yi_hsv_vf1)
        ASSERT(. == ADDR(.data) + 0x129f0, "Wrong size: build/src/game/yi/yi_18B680.c.o(.data.yi_hsv_vf1)");
        . = 0x312ef0 - 0x300500;
        build/src/game/yi/yi_18B680.c.o(.data.yi_hsv_i)
        ASSERT(. == ADDR(.data) + 0x129f8, "Wrong size: build/src/game/yi/yi_18B680.c.o(.data.yi_hsv_i)");
        . = 0x312ef8 - 0x300500;
        build/build/cut/data.data_00312EF8.s.o(.data)
        . = 0x312f00 - 0x300500;
        build/src/game/yi/yi_18D0F8.c.o(.data.atel8)
        ASSERT(. == ADDR(.data) + 0x130b0, "Wrong size: build/src/game/yi/yi_18D0F8.c.o(.data.atel8)");
        . = 0x3135b0 - 0x300500;
        build/build/cut/data.data_003135B0.s.o(.data)
        . = 0x3135c0 - 0x300500;
        g_RcbgGuideAxisColors = . + 0x10;
        build/src/game/rc/bg/rcbgDebug.c.o(.data.rcbg_debug_colors)
        ASSERT(. == ADDR(.data) + 0x13140, "Wrong size: build/src/game/rc/bg/rcbgDebug.c.o(.data.rcbg_debug_colors)");
        . = 0x313640 - 0x300500;
        build/src/game/rc/bg/rcbgDebug.c.o(.data.rcbg_axis_x)
        ASSERT(. == ADDR(.data) + 0x13170, "Wrong size: build/src/game/rc/bg/rcbgDebug.c.o(.data.rcbg_axis_x)");
        . = 0x313670 - 0x300500;
        build/src/game/rc/bg/rcbgDebug.c.o(.data.rcbg_axis_y)
        ASSERT(. == ADDR(.data) + 0x131a0, "Wrong size: build/src/game/rc/bg/rcbgDebug.c.o(.data.rcbg_axis_y)");
        . = 0x3136a0 - 0x300500;
        build/src/game/rc/bg/rcbgDebug.c.o(.data.rcbg_axis_z)
        ASSERT(. == ADDR(.data) + 0x131d0, "Wrong size: build/src/game/rc/bg/rcbgDebug.c.o(.data.rcbg_axis_z)");
        . = 0x3136d0 - 0x300500;
        build/build/cut/data.data_003136D0.s.o(.data)
        . = 0x3136d8 - 0x300500;
        build/src/game/rc/bg/rcbgMain.c.o(.data.rcbg_chunk_tags)
        ASSERT(. == ADDR(.data) + 0x13210, "Wrong size: build/src/game/rc/bg/rcbgMain.c.o(.data.rcbg_chunk_tags)");
        . = 0x313710 - 0x300500;
        build/src/game/rc/bg/rcbgModel.c.o(.data.rcbg_prim_sizes)
        ASSERT(. == ADDR(.data) + 0x13218, "Wrong size: build/src/game/rc/bg/rcbgModel.c.o(.data.rcbg_prim_sizes)");
        . = 0x313718 - 0x300500;
        build/build/cut/data.data_00313718.s.o(.data)
        . = 0x313720 - 0x300500;
        build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_flags)
        ASSERT(. == ADDR(.data) + 0x13224, "Wrong size: build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_flags)");
        . = 0x313724 - 0x300500;
        build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_target)
        ASSERT(. == ADDR(.data) + 0x13228, "Wrong size: build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_target)");
        . = 0x313728 - 0x300500;
        build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_size)
        ASSERT(. == ADDR(.data) + 0x1322c, "Wrong size: build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_size)");
        . = 0x31372c - 0x300500;
        build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_x)
        ASSERT(. == ADDR(.data) + 0x13230, "Wrong size: build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_x)");
        . = 0x313730 - 0x300500;
        build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_y)
        ASSERT(. == ADDR(.data) + 0x13234, "Wrong size: build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_y)");
        . = 0x313734 - 0x300500;
        build/build/cut/data.data_00313734.s.o(.data)
        . = 0x313738 - 0x300500;
        build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_hold)
        ASSERT(. == ADDR(.data) + 0x1323c, "Wrong size: build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_hold)");
        . = 0x31373c - 0x300500;
        build/build/cut/data.data_0031373C.s.o(.data)
        . = 0x313740 - 0x300500;
        build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_fade)
        ASSERT(. == ADDR(.data) + 0x13244, "Wrong size: build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_fade)");
        . = 0x313744 - 0x300500;
        build/build/cut/data.data_00313744.s.o(.data)
        . = 0x313750 - 0x300500;
        g_RcbgGuideMarkerColors = . + 0x30;
        build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_colors)
        ASSERT(. == ADDR(.data) + 0x13350, "Wrong size: build/src/game/rc/bg/rcbgGuide.c.o(.data.rcbg_guide_colors)");
        . = 0x313850 - 0x300500;
        build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_world)
        ASSERT(. == ADDR(.data) + 0x13390, "Wrong size: build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_world)");
        . = 0x313890 - 0x300500;
        build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_view_world)
        ASSERT(. == ADDR(.data) + 0x133d0, "Wrong size: build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_view_world)");
        . = 0x3138d0 - 0x300500;
        build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_screen_world)
        ASSERT(. == ADDR(.data) + 0x13410, "Wrong size: build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_screen_world)");
        . = 0x313910 - 0x300500;
        D_00313910 = . + 0x0;
        build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_clip)
        ASSERT(. == ADDR(.data) + 0x13450, "Wrong size: build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_clip)");
        . = 0x313950 - 0x300500;
        build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_clip_world)
        ASSERT(. == ADDR(.data) + 0x13490, "Wrong size: build/src/game/rc/bg/rcbgFP.c.o(.data.rcbg_clip_world)");
        . = 0x313990 - 0x300500;
        build/src/game/rc/bg/rcbgFP.c.o(.data.map097)
        ASSERT(. == ADDR(.data) + 0x136d0, "Wrong size: build/src/game/rc/bg/rcbgFP.c.o(.data.map097)");
        . = 0x313bd0 - 0x300500;
        build/src/game/rc/bg/rcbgFP.c.o(.data.map565)
        ASSERT(. == ADDR(.data) + 0x13790, "Wrong size: build/src/game/rc/bg/rcbgFP.c.o(.data.map565)");
        . = 0x313c90 - 0x300500;
        build/src/game/rc/dt/rcdtTm2.c.o(.data.rcdt_tm2_psm)
        ASSERT(. == ADDR(.data) + 0x137a4, "Wrong size: build/src/game/rc/dt/rcdtTm2.c.o(.data.rcdt_tm2_psm)");
        . = 0x313ca4 - 0x300500;
        build/build/cut/data.data_00313CA4.s.o(.data)
        . = 0x313cb0 - 0x300500;
        D_00313CB0 = . + 0x0;
        g_RcefMainEffId = . + 0x4;
        g_RcefMainEffResource = . + 0x8;
        g_RcefTaskSched = . + 0x1c;
        g_RcefMainCaster = . + 0x198;
        g_RcefMainTargetCount = . + 0x19c;
        g_RcefMainFirstTarget = . + 0x1a0;
        g_RcefMainColorActive = . + 0x1fc;
        g_RcefMainShakeActive = . + 0x220;
        g_RcefMainBlurActive = . + 0x234;
        build/src/game/rc/rcef_19FC00.c.o(.data.rcef_main_ctx)
        ASSERT(. == ADDR(.data) + 0x139f0, "Wrong size: build/src/game/rc/rcef_19FC00.c.o(.data.rcef_main_ctx)");
        . = 0x313ef0 - 0x300500;
        D_00313EF0 = . + 0x0;
        build/src/game/rc/rcef_19FC00.c.o(.data.rcef_inv_camera_rot)
        ASSERT(. == ADDR(.data) + 0x13a30, "Wrong size: build/src/game/rc/rcef_19FC00.c.o(.data.rcef_inv_camera_rot)");
        . = 0x313f30 - 0x300500;
        g_RcefTargetCount = . + 0x300;
        g_RcefTargetDelay = . + 0x302;
        g_RcefTargetOriginAngle = . + 0x304;
        g_RcefTargetCenter = . + 0x310;
        build/src/game/rc/rcef_1A21E0.c.o(.data.rcef_target_group)
        ASSERT(. == ADDR(.data) + 0x13d50, "Wrong size: build/src/game/rc/rcef_1A21E0.c.o(.data.rcef_target_group)");
        . = 0x314250 - 0x300500;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_screen_width)
        ASSERT(. == ADDR(.data) + 0x13d54, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_screen_width)");
        . = 0x314254 - 0x300500;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_screen_height)
        ASSERT(. == ADDR(.data) + 0x13d58, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_screen_height)");
        . = 0x314258 - 0x300500;
        build/build/cut/data.data_00314258.s.o(.data)
        . = 0x314260 - 0x300500;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_screen_matrix)
        ASSERT(. == ADDR(.data) + 0x13da0, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_screen_matrix)");
        . = 0x3142a0 - 0x300500;
        D_003142A0 = . + 0x0;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_camera_matrix)
        ASSERT(. == ADDR(.data) + 0x13de0, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_camera_matrix)");
        . = 0x3142e0 - 0x300500;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_matrix_override)
        ASSERT(. == ADDR(.data) + 0x13de4, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_matrix_override)");
        . = 0x3142e4 - 0x300500;
        build/build/cut/data.data_003142E4.s.o(.data)
        . = 0x3142f0 - 0x300500;
        g_MovieCameraScreenDepth = . + 0x1c;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_screens)
        ASSERT(. == ADDR(.data) + 0x14330, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_screens)");
        . = 0x314830 - 0x300500;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_current_screen)
        ASSERT(. == ADDR(.data) + 0x14334, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_current_screen)");
        . = 0x314834 - 0x300500;
        build/build/cut/data.data_00314834.s.o(.data)
        . = 0x314840 - 0x300500;
        g_MsCameraTracks = . + 0x30;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_cameras)
        ASSERT(. == ADDR(.data) + 0x16c20, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_cameras)");
        . = 0x317120 - 0x300500;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_current_camera)
        ASSERT(. == ADDR(.data) + 0x16c24, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_current_camera)");
        . = 0x317124 - 0x300500;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_effect_camera_flag)
        ASSERT(. == ADDR(.data) + 0x16c28, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_effect_camera_flag)");
        . = 0x317128 - 0x300500;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_effect_camera_depth)
        ASSERT(. == ADDR(.data) + 0x16c2c, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_effect_camera_depth)");
        . = 0x31712c - 0x300500;
        build/src/game/battle/ms_1A56F8.c.o(.data.ms_camera_priority)
        ASSERT(. == ADDR(.data) + 0x16c30, "Wrong size: build/src/game/battle/ms_1A56F8.c.o(.data.ms_camera_priority)");
        . = 0x317130 - 0x300500;
        build/src/game/battle/ms_1AC0B8.c.o(.data.ms_rnd_seed)
        ASSERT(. == ADDR(.data) + 0x16c34, "Wrong size: build/src/game/battle/ms_1AC0B8.c.o(.data.ms_rnd_seed)");
        . = 0x317134 - 0x300500;
        build/src/game/battle/ms_1AC0B8.c.o(.data.ms_rnd_seed_clock)
        ASSERT(. == ADDR(.data) + 0x16c38, "Wrong size: build/src/game/battle/ms_1AC0B8.c.o(.data.ms_rnd_seed_clock)");
        . = 0x317138 - 0x300500;
        build/src/game/battle/ms_1AC0B8.c.o(.data.brnd_multipliers)
        ASSERT(. == ADDR(.data) + 0x16d48, "Wrong size: build/src/game/battle/ms_1AC0B8.c.o(.data.brnd_multipliers)");
        . = 0x317248 - 0x300500;
        build/src/game/battle/ms_1AC0B8.c.o(.data.brnd_xor_masks)
        ASSERT(. == ADDR(.data) + 0x16dd0, "Wrong size: build/src/game/battle/ms_1AC0B8.c.o(.data.brnd_xor_masks)");
        . = 0x3172d0 - 0x300500;
        build/src/game/battle/ms_1ACFD8.c.o(.data.ms_btl_env_filename)
        ASSERT(. == ADDR(.data) + 0x16ddb, "Wrong size: build/src/game/battle/ms_1ACFD8.c.o(.data.ms_btl_env_filename)");
        . = 0x3172db - 0x300500;
        build/build/cut/data.data_003172DB.s.o(.data)
        . = 0x3172e0 - 0x300500;
        build/src/game/battle/ms_1ACFD8.c.o(.data.ms_menu_preload)
        ASSERT(. == ADDR(.data) + 0x16dea, "Wrong size: build/src/game/battle/ms_1ACFD8.c.o(.data.ms_menu_preload)");
        . = 0x3172ea - 0x300500;
        build/build/cut/data.data_003172EA.s.o(.data)
        . = 0x3172f0 - 0x300500;
        D_003172F0 = . + 0x0;
        g_BtlStatus = . + 0x10;
        g_BtlEncountRequest = . + 0x12;
        g_BtlCameraState = . + 0x14;
        g_BtlSystemRequestIsVoice = . + 0x15;
        g_BtlSpecialKind = . + 0x16;
        g_BtlDebugPcFileTblSelect = . + 0x26;
        g_BtlEncountFade = . + 0x27;
        g_BtlDebugNoDamageMonster = . + 0x28;
        g_BtlDebugNoDamageParty = . + 0x29;
        g_BtlAutoOff = . + 0x2a;
        g_BtlDebugCameraSleepOn = . + 0x2c;
        g_BtlNoEffectLoad = . + 0x30;
        g_BtlDebugFreeMp = . + 0x31;
        g_BtlDebugFull = . + 0x35;
        g_BtlStatInvert1B = . + 0x37;
        g_BtlDebugNoVariance = . + 0x38;
        g_BtlDebugNoCrit = . + 0x39;
        g_BtlDebugAlwaysHit = . + 0x3a;
        g_BtlDebugTrace = . + 0x3b;
        g_BtlDebugNoCost = . + 0x3c;
        g_BtlDebugAlwaysCrit = . + 0x3d;
        g_BtlDebugDamage1 = . + 0x3e;
        g_BtlDebugDamage10000 = . + 0x3f;
        g_BtlDebugDamage100000 = . + 0x40;
        g_BtlDebugRareSteal = . + 0x41;
        g_BtlDebugApX100 = . + 0x42;
        g_BtlDebugGilX100 = . + 0x43;
        g_BtlNoOverkill = . + 0x44;
        g_BtlDebugLookAll = . + 0x45;
        g_BtlLimitFrozen = . + 0x46;
        g_BtlNoChrEffectResource = . + 0x47;
        g_BtlMapCircleOn = . + 0x4b;
        g_BtlMenuSkipAll = . + 0x52;
        g_BtlFirstAttackSet = . + 0x53;
        g_BtlNoHeadTarget = . + 0x56;
        g_MsRomPlyCommandTable = . + 0x5c;
        g_MsRomMonCommand1Table = . + 0x60;
        g_KernelMonMagic2 = . + 0x64;
        g_MsPlayerDataTable = . + 0x68;
        g_MsRomItemTable = . + 0x70;
        g_MsRomAbilityTable = . + 0x74;
        g_KernelCtbBase = . + 0x7c;
        g_BtlEffectFiles = . + 0x80;
        g_BtlMotBin = . + 0x84;
        g_StatusRom = . + 0x88;
        g_BtlEffectData = . + 0x8c;
        D_003173C4 = . + 0xd4;
        g_MsBtlFormationTable = . + 0xe0;
        g_BtlFileText = . + 0xe8;
        g_BtlVoiceEvent = . + 0xf0;
        g_MsBtlEncounterFile = . + 0xfc;
        g_BtlStartedByScript = . + 0x104;
        g_BtlEncountOn = . + 0x107;
        g_BtlCtbList = . + 0x130;
        g_BtlInputCue = . + 0x1b0;
        g_BtlCommandCue = . + 0x3a0;
        g_BtlInputCueCount = . + 0x1510;
        g_BtlCommandCueCount = . + 0x1511;
        g_MsBtlCenterScale = . + 0x1514;
        g_BtlGround = . + 0x1518;
        D_0031880D = . + 0x151d;
        g_BtlRandPosFlag = . + 0x151d;
        g_MsBtlPreviewCommand = . + 0x1520;
        g_BtlMimic = . + 0x1568;
        g_BtlReelEntries = . + 0x15b0;
        g_BtlGilAmount = . + 0x15c0;
        g_BtlReadCueCount = . + 0x1751;
        g_BtlMainPhaseStarted = . + 0x1752;
        D_00318A4C = . + 0x175c;
        g_BtlStreamStandbyId = . + 0x197c;
        g_BtlMessageLast = . + 0x1980;
        D_00318C88 = . + 0x1998;
        D_00318C9C = . + 0x19ac;
        D_00318CDA = . + 0x19ea;
        D_00318D18 = . + 0x1a28;
        D_00318D56 = . + 0x1a66;
        D_00318D94 = . + 0x1aa4;
        D_00318D96 = . + 0x1aa6;
        g_BtlWeaponList = . + 0x1c56;
        D_003190D6 = . + 0x1de6;
        D_003191B6 = . + 0x1ec6;
        g_BtlBattleList = . + 0x1fa6;
        g_BtlParty = . + 0x1fc5;
        D_003192B6 = . + 0x1fc6;
        D_003192B7 = . + 0x1fc7;
        g_BtlPartySaved = . + 0x1fcc;
        g_MsPartyReserveList = . + 0x1fd3;
        g_BtlScriptTargets = . + 0x2000;
        g_BtlParsedCommand = . + 0x2008;
        g_BtlLastMagic2 = . + 0x2018;
        g_BtlVoiceStreamId = . + 0x2020;
        g_MsVoiceSystemMessage = . + 0x2024;
        g_BtlDebugFrameCounter = . + 0x202c;
        g_BtlFramesSinceAction = . + 0x2030;
        g_BtlPendingUseItem = . + 0x2078;
        g_BtlGameOverEffect = . + 0x207e;
        g_BtlStartReady = . + 0x20fc;
        g_MsBattleCursorType = . + 0x20fd;
        g_BtlUnderwater = . + 0x20fe;
        g_BtlRegMotionFlag = . + 0x20ff;
        g_BtlPause = . + 0x2100;
        g_BtlEffectWaitFlag = . + 0x2106;
        g_BtlEffectOverlayBusy = . + 0x2108;
        g_BtlPlaceChrsOnRead = . + 0x210a;
        g_BtlChrScriptsReady = . + 0x210b;
        g_BtlFirstAttack = . + 0x210c;
        g_BtlRetargetDuringCommand = . + 0x210e;
        g_BtlCommandActor = . + 0x2110;
        g_MsTurnActor = . + 0x2112;
        g_MsDyingChr = . + 0x2113;
        g_BtlTurnEndActor = . + 0x2114;
        g_BtlBattleType = . + 0x2115;
        g_BtlSummonExchanged = . + 0x2117;
        g_BtlSummoner = . + 0x2118;
        g_BtlEndForced = . + 0x2121;
        g_BtlCheckPartyPos = . + 0x2125;
        g_BtlSetCommandFlag = . + 0x2127;
        g_BtlKeepFps = . + 0x2129;
        g_BtlReflected = . + 0x212a;
        g_BtlSpCameraOn = . + 0x212c;
        g_BtlCameraVisibleChanged = . + 0x212e;
        g_BtlEscapeRule = . + 0x212f;
        g_BtlMenuSkipOn = . + 0x2130;
        g_BtlSep3dOff = . + 0x2132;
        g_BtlSummonLimit = . + 0x2133;
        g_BtlAnimaChainOff = . + 0x2136;
        g_BtlLimitFade = . + 0x2137;
        g_BtlRandomTargetCount = . + 0x213e;
        D_0031942F = . + 0x213f;
        g_BtlChrMotionOutStarted = . + 0x2140;
        g_BtlNoSummonReturn = . + 0x2141;
        g_BtlCounterOn = . + 0x2142;
        g_BtlForceActionEndCamera = . + 0x2143;
        g_BtlDoublecastActions = . + 0x2145;
        g_BtlMessageOff = . + 0x2147;
        build/src/game/battle/ms_1ACFD8.c.o(.data.ms_battle_state)
        ASSERT(. == ADDR(.data) + 0x18f38, "Wrong size: build/src/game/battle/ms_1ACFD8.c.o(.data.ms_battle_state)");
        . = 0x319438 - 0x300500;
        build/build/cut/data.data_00319438.s.o(.data)
        . = 0x319460 - 0x300500;
        build/src/game/battle/ms_1ACFD8.c.o(.data.ms_video_mode)
        ASSERT(. == ADDR(.data) + 0x18f64, "Wrong size: build/src/game/battle/ms_1ACFD8.c.o(.data.ms_video_mode)");
        . = 0x319464 - 0x300500;
        build/src/game/battle/ms_1AF9E8.c.o(.data.ms_debug_fill_color)
        ASSERT(. == ADDR(.data) + 0x18f68, "Wrong size: build/src/game/battle/ms_1AF9E8.c.o(.data.ms_debug_fill_color)");
        . = 0x319468 - 0x300500;
        build/src/game/battle/ms_1AF9E8.c.o(.data.ms_weapon_models)
        ASSERT(. == ADDR(.data) + 0x18f78, "Wrong size: build/src/game/battle/ms_1AF9E8.c.o(.data.ms_weapon_models)");
        . = 0x319478 - 0x300500;
        build/src/game/battle/ms_1B89D8.c.o(.data.ms_chr_models)
        ASSERT(. == ADDR(.data) + 0x18fc0, "Wrong size: build/src/game/battle/ms_1B89D8.c.o(.data.ms_chr_models)");
        . = 0x3194c0 - 0x300500;
        build/src/game/battle/ms_1B89D8.c.o(.data.ms_player_windows)
        ASSERT(. == ADDR(.data) + 0x18fc4, "Wrong size: build/src/game/battle/ms_1B89D8.c.o(.data.ms_player_windows)");
        . = 0x3194c4 - 0x300500;
        build/build/cut/data.data_003194C4.s.o(.data)
        . = 0x3194d0 - 0x300500;
        g_SaveAbilityMap = . + 0x21ec;
        g_SaveWalkMap = . + 0x350c;
        g_SaveMenu = . + 0x3d0c;
        g_SaveMenuOptionsHigh = . + 0x3d0e;
        g_TOAlbhedFlg = . + 0x3d10;
        g_SaveBattleCount = . + 0x3d14;
        g_SaveMenuPanel = . + 0x3d28;
        g_SaveGil = . + 0x3d48;
        g_SaveInParty = . + 0x3d58;
        D_0031D229 = . + 0x3d59;
        D_0031D22A = . + 0x3d5a;
        g_SaveOutParty = . + 0x3d5b;
        D_0031D23C = . + 0x3d6c;
        g_SaveYoujinbouCom = . + 0x3da4;
        g_MsYoujinbouType = . + 0x3da8;
        g_SaveEventFlags = . + 0x3dcc;
        D_0031D31C = . + 0x3e4c;
        g_SaveItemIds = . + 0x3ecc;
        g_SaveItemCounts = . + 0x40cc;
        g_SaveItemCheck = . + 0x41cc;
        g_SaveItemUse = . + 0x41ec;
        g_SaveMonsterMeet = . + 0x440c;
        g_SaveMonsterDefeat = . + 0x444c;
        g_SaveEquipment = . + 0x449c;
        g_SavePartySlots = . + 0x55cc;
        g_SavePartySlot0Weapon = . + 0x55f9;
        g_SaveCommandUse = . + 0x6034;
        g_SaveChrNames = . + 0x634c;
        build/src/game/battle/ms_1BC440.c.o(.data.ms_save_body)
        ASSERT(. == ADDR(.data) + 0x1f488, "Wrong size: build/src/game/battle/ms_1BC440.c.o(.data.ms_save_body)");
        . = 0x31f988 - 0x300500;
        build/src/game/battle/ms_1BC440.c.o(.data.ms_damage_percent)
        ASSERT(. == ADDR(.data) + 0x1f504, "Wrong size: build/src/game/battle/ms_1BC440.c.o(.data.ms_damage_percent)");
        . = 0x31fa04 - 0x300500;
        build/build/cut/data.data_0031FA04.s.o(.data)
        . = 0x31fa08 - 0x300500;
        build/src/game/battle/ms_1C0C98.c.o(.data.btl_accuracy)
        ASSERT(. == ADDR(.data) + 0x1f511, "Wrong size: build/src/game/battle/ms_1C0C98.c.o(.data.btl_accuracy)");
        . = 0x31fa11 - 0x300500;
        build/build/cut/data.data_0031FA11.s.o(.data)
        . = 0x31fa14 - 0x300500;
        build/src/game/battle/ms_1CCC10.c.o(.data.ms_event_effect_counter)
        ASSERT(. == ADDR(.data) + 0x1f518, "Wrong size: build/src/game/battle/ms_1CCC10.c.o(.data.ms_event_effect_counter)");
        . = 0x31fa18 - 0x300500;
        build/src/game/battle/ms_1CE8E0.c.o(.data.btl_status)
        ASSERT(. == ADDR(.data) + 0x1f54c, "Wrong size: build/src/game/battle/ms_1CE8E0.c.o(.data.btl_status)");
        . = 0x31fa4c - 0x300500;
        build/build/cut/data.data_0031FA4C.s.o(.data)
        . = 0x31fa50 - 0x300500;
        D_0031FA50 = . + 0x0;
        g_StatusTable2 = . + 0x38;
        build/src/game/battle/ms_1CE8E0.c.o(.data.btl_effects)
        ASSERT(. == ADDR(.data) + 0x1f670, "Wrong size: build/src/game/battle/ms_1CE8E0.c.o(.data.btl_effects)");
        . = 0x31fb70 - 0x300500;
        build/src/game/battle/ms_1D8078.c.o(.data.btl_number_label3)
        ASSERT(. == ADDR(.data) + 0x1f672, "Wrong size: build/src/game/battle/ms_1D8078.c.o(.data.btl_number_label3)");
        . = 0x31fb72 - 0x300500;
        build/build/cut/data.data_0031FB72.s.o(.data)
        . = 0x31fb78 - 0x300500;
        build/src/game/battle/ms_1D8078.c.o(.data.btl_number_label4)
        ASSERT(. == ADDR(.data) + 0x1f67a, "Wrong size: build/src/game/battle/ms_1D8078.c.o(.data.btl_number_label4)");
        . = 0x31fb7a - 0x300500;
        build/build/cut/data.data_0031FB7A.s.o(.data)
        . = 0x31fb80 - 0x300500;
        build/src/game/battle/ms_1D8078.c.o(.data.btl_number_label1)
        ASSERT(. == ADDR(.data) + 0x1f682, "Wrong size: build/src/game/battle/ms_1D8078.c.o(.data.btl_number_label1)");
        . = 0x31fb82 - 0x300500;
        build/build/cut/data.data_0031FB82.s.o(.data)
        . = 0x31fb88 - 0x300500;
        build/src/game/battle/ms_1D8078.c.o(.data.btl_number_label5)
        ASSERT(. == ADDR(.data) + 0x1f68a, "Wrong size: build/src/game/battle/ms_1D8078.c.o(.data.btl_number_label5)");
        . = 0x31fb8a - 0x300500;
        build/build/cut/data.data_0031FB8A.s.o(.data)
        . = 0x31fb90 - 0x300500;
        build/src/game/battle/ms_1D8078.c.o(.data.btl_number_frames)
        ASSERT(. == ADDR(.data) + 0x1f6f0, "Wrong size: build/src/game/battle/ms_1D8078.c.o(.data.btl_number_frames)");
        . = 0x31fbf0 - 0x300500;
        g_BtlGetDataGil = . + 0xcc;
        g_BtlGetDataCounts = . + 0xd0;
        g_BtlGetDataEquipment = . + 0xfe;
        build/src/game/battle/ms_1DC7A0.c.o(.data.ms_rewards)
        ASSERT(. == ADDR(.data) + 0x1f8a0, "Wrong size: build/src/game/battle/ms_1DC7A0.c.o(.data.ms_rewards)");
        . = 0x31fda0 - 0x300500;
        g_BtlGetDataMesEquipment = . + 0xfe;
        build/src/game/battle/ms_1DC7A0.c.o(.data.ms_message_rewards)
        ASSERT(. == ADDR(.data) + 0x1fa50, "Wrong size: build/src/game/battle/ms_1DC7A0.c.o(.data.ms_message_rewards)");
        . = 0x31ff50 - 0x300500;
        build/src/game/battle/ms_1DF1C0.c.o(.data.btl_shout_streams)
        ASSERT(. == ADDR(.data) + 0x1fa90, "Wrong size: build/src/game/battle/ms_1DF1C0.c.o(.data.btl_shout_streams)");
        . = 0x31ff90 - 0x300500;
        build/src/game/battle/ms_1DFC50.c.o(.data.btl_chr_se)
        ASSERT(. == ADDR(.data) + 0x1fad2, "Wrong size: build/src/game/battle/ms_1DFC50.c.o(.data.btl_chr_se)");
        . = 0x31ffd2 - 0x300500;
        build/build/cut/data.data_0031FFD2.s.o(.data)
        . = 0x31ffd8 - 0x300500;
        D_00320000 = . + 0x28;
        build/src/game/battle/ms_1DFC50.c.o(.data.btl_chr_se_other)
        ASSERT(. == ADDR(.data) + 0x1fb1a, "Wrong size: build/src/game/battle/ms_1DFC50.c.o(.data.btl_chr_se_other)");
        . = 0x32001a - 0x300500;
        build/build/cut/data.data_0032001A.s.o(.data)
        . = 0x320020 - 0x300500;
        D_00320034 = . + 0x14;
        build/src/game/battle/ms_1DFC50.c.o(.data.btl_chr_se_monster)
        ASSERT(. == ADDR(.data) + 0x1fb62, "Wrong size: build/src/game/battle/ms_1DFC50.c.o(.data.btl_chr_se_monster)");
        . = 0x320062 - 0x300500;
        build/build/cut/data.data_00320062.s.o(.data)
        . = 0x320068 - 0x300500;
        build/src/game/battle/ms_1E2360.c.o(.data.btl_tidus_limits)
        ASSERT(. == ADDR(.data) + 0x1fb70, "Wrong size: build/src/game/battle/ms_1E2360.c.o(.data.btl_tidus_limits)");
        . = 0x320070 - 0x300500;
        build/src/game/battle/ms_1E2360.c.o(.data.btl_tidus_limit_needs)
        ASSERT(. == ADDR(.data) + 0x1fb80, "Wrong size: build/src/game/battle/ms_1E2360.c.o(.data.btl_tidus_limit_needs)");
        . = 0x320080 - 0x300500;
        build/src/game/battle/ms_1E2360.c.o(.data.btl_reel_commands)
        ASSERT(. == ADDR(.data) + 0x1fba2, "Wrong size: build/src/game/battle/ms_1E2360.c.o(.data.btl_reel_commands)");
        . = 0x3200a2 - 0x300500;
        build/build/cut/data.data_003200A2.s.o(.data)
        . = 0x3200a8 - 0x300500;
        build/src/game/battle/ms_1E4CD0.c.o(.data.atel7)
        ASSERT(. == ADDR(.data) + 0x20e18, "Wrong size: build/src/game/battle/ms_1E4CD0.c.o(.data.atel7)");
        . = 0x321318 - 0x300500;
        build/src/game/battle/battle_1EF4E8.c.o(.data.atel9)
        ASSERT(. == ADDR(.data) + 0x20e28, "Wrong size: build/src/game/battle/battle_1EF4E8.c.o(.data.atel9)");
        . = 0x321328 - 0x300500;
        build/build/cut/data.data_00321328.s.o(.data)
        . = 0x323638 - 0x300500;
        build/src/game/menu/to/to_1EF910.c.o(.data.screen_w)
        ASSERT(. == ADDR(.data) + 0x2313a, "Wrong size: build/src/game/menu/to/to_1EF910.c.o(.data.screen_w)");
        . = 0x32363a - 0x300500;
        build/src/game/menu/to/to_1EF910.c.o(.data.screen_h)
        ASSERT(. == ADDR(.data) + 0x2313c, "Wrong size: build/src/game/menu/to/to_1EF910.c.o(.data.screen_h)");
        . = 0x32363c - 0x300500;
        build/src/game/menu/to/to_1EF910.c.o(.data.packet_enable)
        ASSERT(. == ADDR(.data) + 0x23140, "Wrong size: build/src/game/menu/to/to_1EF910.c.o(.data.packet_enable)");
        . = 0x323640 - 0x300500;
        build/build/cut/data.data_00323640.s.o(.data)
        . = 0x323648 - 0x300500;
        build/src/game/menu/to/to_2021E8.c.o(.data.messages)
        ASSERT(. == ADDR(.data) + 0x231d8, "Wrong size: build/src/game/menu/to/to_2021E8.c.o(.data.messages)");
        . = 0x3236d8 - 0x300500;
        build/build/cut/data.data_003236D8.s.o(.data)
        . = 0x3236e0 - 0x300500;
        build/src/game/menu/to/to_207648.c.o(.data.decimal_weights)
        ASSERT(. == ADDR(.data) + 0x23204, "Wrong size: build/src/game/menu/to/to_207648.c.o(.data.decimal_weights)");
        . = 0x323704 - 0x300500;
        build/build/cut/data.data_00323704.s.o(.data)
        . = 0x323708 - 0x300500;
        build/src/game/menu/to/to_204080.c.o(.data.macro_fallback)
        ASSERT(. == ADDR(.data) + 0x2320c, "Wrong size: build/src/game/menu/to/to_204080.c.o(.data.macro_fallback)");
        . = 0x32370c - 0x300500;
        build/build/cut/data.data_0032370C.s.o(.data)
        . = 0x323710 - 0x300500;
        build/src/game/menu/to/to_208448.c.o(.data.windows)
        ASSERT(. == ADDR(.data) + 0x23348, "Wrong size: build/src/game/menu/to/to_208448.c.o(.data.windows)");
        . = 0x323848 - 0x300500;
        build/src/game/menu/to/to_209460.c.o(.data.message_frame)
        ASSERT(. == ADDR(.data) + 0x233a8, "Wrong size: build/src/game/menu/to/to_209460.c.o(.data.message_frame)");
        . = 0x3238a8 - 0x300500;
        build/build/cut/data.data_003238A8.s.o(.data)
        . = 0x3238ac - 0x300500;
        build/src/game/menu/to/to_209460.c.o(.data.swap_lang)
        ASSERT(. == ADDR(.data) + 0x233b0, "Wrong size: build/src/game/menu/to/to_209460.c.o(.data.swap_lang)");
        . = 0x3238b0 - 0x300500;
        build/build/cut/data.data_003238B0.s.o(.data)
        . = 0x3238c0 - 0x300500;
        build/src/game/menu/to/to_209460.c.o(.data.swap_menu_lang)
        ASSERT(. == ADDR(.data) + 0x233c4, "Wrong size: build/src/game/menu/to/to_209460.c.o(.data.swap_menu_lang)");
        . = 0x3238c4 - 0x300500;
        build/build/cut/data.data_003238C4.s.o(.data)
        . = 0x3238d0 - 0x300500;
        D_003238D0 = . + 0x0;
        g_TOMenuPadHold = . + 0x12;
        g_TOMenuPadTrigger = . + 0x14;
        g_TOMenuPadRepeat = . + 0x16;
        g_TOMenuPadHold2 = . + 0x18;
        g_TOMenuPadTrigger2 = . + 0x1a;
        g_TOMenuPadRepeat2 = . + 0x1c;
        build/src/game/menu/to/to_20C188.c.o(.data.menu_pad)
        ASSERT(. == ADDR(.data) + 0x23410, "Wrong size: build/src/game/menu/to/to_20C188.c.o(.data.menu_pad)");
        . = 0x323910 - 0x300500;
        D_00323910 = . + 0x0;
        build/src/game/menu/to/to_209460.c.o(.data.menu_name_sep)
        ASSERT(. == ADDR(.data) + 0x23413, "Wrong size: build/src/game/menu/to/to_209460.c.o(.data.menu_name_sep)");
        . = 0x323913 - 0x300500;
        build/build/cut/data.data_00323913.s.o(.data)
        . = 0x323918 - 0x300500;
        build/src/game/menu/to/to_207F50.c.o(.data.menu_text_item)
        ASSERT(. == ADDR(.data) + 0x2342c, "Wrong size: build/src/game/menu/to/to_207F50.c.o(.data.menu_text_item)");
        . = 0x32392c - 0x300500;
        build/build/cut/data.data_0032392C.s.o(.data)
        . = 0x323930 - 0x300500;
        build/src/game/menu/to/to_207F50.c.o(.data.menu_glyph)
        ASSERT(. == ADDR(.data) + 0x23450, "Wrong size: build/src/game/menu/to/to_207F50.c.o(.data.menu_glyph)");
        . = 0x323950 - 0x300500;
        build/build/cut/data.data_00323950.s.o(.data)
        . = 0x3248c0 - 0x300500;
        D_003248C1 = . + 0x1;
        build/src/game/menu/menu_20E248.c.o(.data.ascii_codes)
        ASSERT(. == ADDR(.data) + 0x24476, "Wrong size: build/src/game/menu/menu_20E248.c.o(.data.ascii_codes)");
        . = 0x324976 - 0x300500;
        build/build/cut/data.data_00324976.s.o(.data)
        . = 0x324978 - 0x300500;
        build/src/game/menu/tk/tk_20EC90.c.o(.data.track_lengths)
        ASSERT(. == ADDR(.data) + 0x24483, "Wrong size: build/src/game/menu/tk/tk_20EC90.c.o(.data.track_lengths)");
        . = 0x324983 - 0x300500;
        build/build/cut/data.data_00324983.s.o(.data)
        . = 0x3249a0 - 0x300500;
        build/src/game/menu/to/to_214650.c.o(.data.btl_window_active)
        ASSERT(. == ADDR(.data) + 0x244a4, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_window_active)");
        . = 0x3249a4 - 0x300500;
        build/src/game/menu/to/to_214650.c.o(.data.btl_two_select)
        ASSERT(. == ADDR(.data) + 0x244a8, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_two_select)");
        . = 0x3249a8 - 0x300500;
        build/build/cut/data.data_003249A8.s.o(.data)
        . = 0x3249aa - 0x300500;
        D_003249AA = . + 0x0;
        build/src/game/menu/to/to_214650.c.o(.data.btl_status_visible)
        ASSERT(. == ADDR(.data) + 0x244ab, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_status_visible)");
        . = 0x3249ab - 0x300500;
        build/build/cut/data.data_003249AB.s.o(.data)
        . = 0x3249c0 - 0x300500;
        build/src/game/menu/to/to_214650.c.o(.data.btl_windows)
        ASSERT(. == ADDR(.data) + 0x24b20, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_windows)");
        . = 0x325020 - 0x300500;
        build/src/game/menu/to/to_214650.c.o(.data.btl_depth)
        ASSERT(. == ADDR(.data) + 0x24b21, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_depth)");
        . = 0x325021 - 0x300500;
        build/build/cut/data.data_00325021.s.o(.data)
        . = 0x325022 - 0x300500;
        build/src/game/menu/to/to_214650.c.o(.data.btl_min_width)
        ASSERT(. == ADDR(.data) + 0x24b24, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_min_width)");
        . = 0x325024 - 0x300500;
        build/build/cut/data.data_00325024.s.o(.data)
        . = 0x325030 - 0x300500;
        g_TOBtlTargetSelectedMask = . + 0xa8;
        D_003250E0 = . + 0xb0;
        D_00325134 = . + 0x104;
        build/src/game/menu/to/to_214650.c.o(.data.btl_target)
        ASSERT(. == ADDR(.data) + 0x24c64, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_target)");
        . = 0x325164 - 0x300500;
        build/build/cut/data.data_00325164.s.o(.data)
        . = 0x325170 - 0x300500;
        build/src/game/menu/to/to_214650.c.o(.data.btl_target_saved)
        ASSERT(. == ADDR(.data) + 0x24da4, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_target_saved)");
        . = 0x3252a4 - 0x300500;
        build/src/game/menu/to/to_214650.c.o(.data.btl_active_chr)
        ASSERT(. == ADDR(.data) + 0x24da6, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_active_chr)");
        . = 0x3252a6 - 0x300500;
        build/build/cut/data.data_003252A6.s.o(.data)
        . = 0x3252a8 - 0x300500;
        build/src/game/menu/to/to_214650.c.o(.data.btl_pending)
        ASSERT(. == ADDR(.data) + 0x24df0, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_pending)");
        . = 0x3252f0 - 0x300500;
        build/build/cut/data.data_003252F0.s.o(.data)
        . = 0x325670 - 0x300500;
        build/src/game/menu/to/to_214650.c.o(.data.btl_gil_amount)
        ASSERT(. == ADDR(.data) + 0x25174, "Wrong size: build/src/game/menu/to/to_214650.c.o(.data.btl_gil_amount)");
        . = 0x325674 - 0x300500;
        build/build/cut/data.data_00325674.s.o(.data)
        . = 0x325678 - 0x300500;
        build/src/game/menu/to/to_21FDD8.c.o(.data.menu_draw)
        ASSERT(. == ADDR(.data) + 0x25194, "Wrong size: build/src/game/menu/to/to_21FDD8.c.o(.data.menu_draw)");
        . = 0x325694 - 0x300500;
        build/build/cut/data.data_00325694.s.o(.data)
        . = 0x3257a0 - 0x300500;
        build/src/game/menu/to/to_2207E8.c.o(.data.help_ext_arg)
        ASSERT(. == ADDR(.data) + 0x252a4, "Wrong size: build/src/game/menu/to/to_2207E8.c.o(.data.help_ext_arg)");
        . = 0x3257a4 - 0x300500;
        build/build/cut/data.data_003257A4.s.o(.data)
        . = 0x3257b8 - 0x300500;
        build/src/game/menu/to/to_224430.c.o(.data.tk_world_map)
        ASSERT(. == ADDR(.data) + 0x252d8, "Wrong size: build/src/game/menu/to/to_224430.c.o(.data.tk_world_map)");
        . = 0x3257d8 - 0x300500;
        build/build/cut/data.data_003257D8.s.o(.data)
        . = 0x3257e8 - 0x300500;
        build/src/game/menu/tk/tk_224930.c.o(.data.font_shade_red)
        ASSERT(. == ADDR(.data) + 0x252f0, "Wrong size: build/src/game/menu/tk/tk_224930.c.o(.data.font_shade_red)");
        . = 0x3257f0 - 0x300500;
        build/src/game/menu/tk/tk_224930.c.o(.data.font_shade_green)
        ASSERT(. == ADDR(.data) + 0x252f8, "Wrong size: build/src/game/menu/tk/tk_224930.c.o(.data.font_shade_green)");
        . = 0x3257f8 - 0x300500;
        build/src/game/menu/tk/tk_224930.c.o(.data.font_shade_blue)
        ASSERT(. == ADDR(.data) + 0x25300, "Wrong size: build/src/game/menu/tk/tk_224930.c.o(.data.font_shade_blue)");
        . = 0x325800 - 0x300500;
        build/src/game/menu/tk/tk_224930.c.o(.data.font_shade_alpha)
        ASSERT(. == ADDR(.data) + 0x25308, "Wrong size: build/src/game/menu/tk/tk_224930.c.o(.data.font_shade_alpha)");
        . = 0x325808 - 0x300500;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_stats)
        ASSERT(. == ADDR(.data) + 0x25350, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_stats)");
        . = 0x325850 - 0x300500;
        g_TkMenuStatusLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_228B08.c.o(.data.tk_status)
        ASSERT(. == ADDR(.data) + 0x25370, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.tk_status)");
        . = 0x325870 - 0x300500;
        build/build/cut/data.data_00325870.s.o(.data)
        . = 0x325878 - 0x300500;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_ability_icon)
        ASSERT(. == ADDR(.data) + 0x2537c, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_ability_icon)");
        . = 0x32587c - 0x300500;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_bg0)
        ASSERT(. == ADDR(.data) + 0x25380, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_bg0)");
        . = 0x325880 - 0x300500;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_bg1)
        ASSERT(. == ADDR(.data) + 0x25384, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_bg1)");
        . = 0x325884 - 0x300500;
        build/build/cut/data.data_00325884.s.o(.data)
        . = 0x325888 - 0x300500;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_plate)
        ASSERT(. == ADDR(.data) + 0x253a0, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_plate)");
        . = 0x3258a0 - 0x300500;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_icon)
        ASSERT(. == ADDR(.data) + 0x253a4, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_icon)");
        . = 0x3258a4 - 0x300500;
        build/build/cut/data.data_003258A4.s.o(.data)
        . = 0x3258a8 - 0x300500;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_label)
        ASSERT(. == ADDR(.data) + 0x253ac, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_label)");
        . = 0x3258ac - 0x300500;
        build/build/cut/data.data_003258AC.s.o(.data)
        . = 0x3258b0 - 0x300500;
        g_TkMn2FaceSlideOfsY = . + 0x2;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_face_slide)
        ASSERT(. == ADDR(.data) + 0x253b4, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_face_slide)");
        . = 0x3258b4 - 0x300500;
        build/build/cut/data.data_003258B4.s.o(.data)
        . = 0x3258b8 - 0x300500;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_weapon_left)
        ASSERT(. == ADDR(.data) + 0x253c0, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_weapon_left)");
        . = 0x3258c0 - 0x300500;
        build/src/game/menu/tk/tk_228B08.c.o(.data.status_weapon_right)
        ASSERT(. == ADDR(.data) + 0x253c8, "Wrong size: build/src/game/menu/tk/tk_228B08.c.o(.data.status_weapon_right)");
        . = 0x3258c8 - 0x300500;
        build/build/cut/data.data_003258C8.s.o(.data)
        . = 0x3258d8 - 0x300500;
        g_TkMenuEquipLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_22B9F8.c.o(.data.tk_equip)
        ASSERT(. == ADDR(.data) + 0x253f8, "Wrong size: build/src/game/menu/tk/tk_22B9F8.c.o(.data.tk_equip)");
        . = 0x3258f8 - 0x300500;
        build/build/cut/data.data_003258F8.s.o(.data)
        . = 0x325900 - 0x300500;
        build/src/game/menu/tk/tk_22CE70.c.o(.data.aeon_stats)
        ASSERT(. == ADDR(.data) + 0x25518, "Wrong size: build/src/game/menu/tk/tk_22CE70.c.o(.data.aeon_stats)");
        . = 0x325a18 - 0x300500;
        g_TkMenuSummonLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_22CE70.c.o(.data.tk_summon)
        ASSERT(. == ADDR(.data) + 0x25538, "Wrong size: build/src/game/menu/tk/tk_22CE70.c.o(.data.tk_summon)");
        . = 0x325a38 - 0x300500;
        build/build/cut/data.data_00325A38.s.o(.data)
        . = 0x325a40 - 0x300500;
        build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_item_plate)
        ASSERT(. == ADDR(.data) + 0x25558, "Wrong size: build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_item_plate)");
        . = 0x325a58 - 0x300500;
        build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_cost_cell)
        ASSERT(. == ADDR(.data) + 0x2555c, "Wrong size: build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_cost_cell)");
        . = 0x325a5c - 0x300500;
        build/build/cut/data.data_00325A5C.s.o(.data)
        . = 0x325a60 - 0x300500;
        build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_cost_icon)
        ASSERT(. == ADDR(.data) + 0x25564, "Wrong size: build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_cost_icon)");
        . = 0x325a64 - 0x300500;
        build/build/cut/data.data_00325A64.s.o(.data)
        . = 0x325a68 - 0x300500;
        build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_cost_value)
        ASSERT(. == ADDR(.data) + 0x2556c, "Wrong size: build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_cost_value)");
        . = 0x325a6c - 0x300500;
        build/build/cut/data.data_00325A6C.s.o(.data)
        . = 0x325a70 - 0x300500;
        build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_cost_remain)
        ASSERT(. == ADDR(.data) + 0x25574, "Wrong size: build/src/game/menu/tk/tk_22CE70.c.o(.data.summon_cost_remain)");
        . = 0x325a74 - 0x300500;
        build/build/cut/data.data_00325A74.s.o(.data)
        . = 0x325a78 - 0x300500;
        g_TkMenuLimitLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_22FB30.c.o(.data.tk_limit)
        ASSERT(. == ADDR(.data) + 0x25598, "Wrong size: build/src/game/menu/tk/tk_22FB30.c.o(.data.tk_limit)");
        . = 0x325a98 - 0x300500;
        build/build/cut/data.data_00325A98.s.o(.data)
        . = 0x325aa0 - 0x300500;
        g_TkMenuKaizouLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_2315E8.c.o(.data.tk_kaizou)
        ASSERT(. == ADDR(.data) + 0x255c0, "Wrong size: build/src/game/menu/tk/tk_2315E8.c.o(.data.tk_kaizou)");
        . = 0x325ac0 - 0x300500;
        build/build/cut/data.data_00325AC0.s.o(.data)
        . = 0x325ac8 - 0x300500;
        build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_frame)
        ASSERT(. == ADDR(.data) + 0x255cc, "Wrong size: build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_frame)");
        . = 0x325acc - 0x300500;
        build/build/cut/data.data_00325ACC.s.o(.data)
        . = 0x325ad0 - 0x300500;
        build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_item_plate)
        ASSERT(. == ADDR(.data) + 0x255e8, "Wrong size: build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_item_plate)");
        . = 0x325ae8 - 0x300500;
        build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_item)
        ASSERT(. == ADDR(.data) + 0x255ec, "Wrong size: build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_item)");
        . = 0x325aec - 0x300500;
        build/build/cut/data.data_00325AEC.s.o(.data)
        . = 0x325af0 - 0x300500;
        build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_text4)
        ASSERT(. == ADDR(.data) + 0x255f8, "Wrong size: build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_text4)");
        . = 0x325af8 - 0x300500;
        build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_icon)
        ASSERT(. == ADDR(.data) + 0x255fc, "Wrong size: build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_icon)");
        . = 0x325afc - 0x300500;
        build/build/cut/data.data_00325AFC.s.o(.data)
        . = 0x325b00 - 0x300500;
        build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_text3)
        ASSERT(. == ADDR(.data) + 0x25608, "Wrong size: build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_text3)");
        . = 0x325b08 - 0x300500;
        build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_value)
        ASSERT(. == ADDR(.data) + 0x2560c, "Wrong size: build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_value)");
        . = 0x325b0c - 0x300500;
        build/build/cut/data.data_00325B0C.s.o(.data)
        . = 0x325b10 - 0x300500;
        build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_remain)
        ASSERT(. == ADDR(.data) + 0x25614, "Wrong size: build/src/game/menu/tk/tk_2315E8.c.o(.data.kaizou_remain)");
        . = 0x325b14 - 0x300500;
        build/build/cut/data.data_00325B14.s.o(.data)
        . = 0x325b18 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.names_jp)
        ASSERT(. == ADDR(.data) + 0x25660, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.names_jp)");
        . = 0x325b60 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.names_intl)
        ASSERT(. == ADDR(.data) + 0x256a8, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.names_intl)");
        . = 0x325ba8 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.name_other_jp)
        ASSERT(. == ADDR(.data) + 0x256ac, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.name_other_jp)");
        . = 0x325bac - 0x300500;
        build/build/cut/data.data_00325BAC.s.o(.data)
        . = 0x325bb0 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.name_other_intl)
        ASSERT(. == ADDR(.data) + 0x256b4, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.name_other_intl)");
        . = 0x325bb4 - 0x300500;
        build/build/cut/data.data_00325BB4.s.o(.data)
        . = 0x325bd8 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.cursor_intl)
        ASSERT(. == ADDR(.data) + 0x256ec, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.cursor_intl)");
        . = 0x325bec - 0x300500;
        build/build/cut/data.data_00325BEC.s.o(.data)
        . = 0x325bf0 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.cursor_jp)
        ASSERT(. == ADDR(.data) + 0x25704, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.cursor_jp)");
        . = 0x325c04 - 0x300500;
        build/build/cut/data.data_00325C04.s.o(.data)
        . = 0x325c20 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.cursor_other_jp)
        ASSERT(. == ADDR(.data) + 0x25738, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.cursor_other_jp)");
        . = 0x325c38 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.cursor_other_intl)
        ASSERT(. == ADDR(.data) + 0x25748, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.cursor_other_intl)");
        . = 0x325c48 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.name_page1)
        ASSERT(. == ADDR(.data) + 0x2576e, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.name_page1)");
        . = 0x325c6e - 0x300500;
        build/build/cut/data.data_00325C6E.s.o(.data)
        . = 0x325c70 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.name_page0)
        ASSERT(. == ADDR(.data) + 0x25796, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.name_page0)");
        . = 0x325c96 - 0x300500;
        build/build/cut/data.data_00325C96.s.o(.data)
        . = 0x325c98 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.name_page2)
        ASSERT(. == ADDR(.data) + 0x257be, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.name_page2)");
        . = 0x325cbe - 0x300500;
        build/build/cut/data.data_00325CBE.s.o(.data)
        . = 0x325cc0 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.name_keys_intl)
        ASSERT(. == ADDR(.data) + 0x257fe, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.name_keys_intl)");
        . = 0x325cfe - 0x300500;
        build/build/cut/data.data_00325CFE.s.o(.data)
        . = 0x325d00 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.name_keys_jp_en)
        ASSERT(. == ADDR(.data) + 0x25826, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.name_keys_jp_en)");
        . = 0x325d26 - 0x300500;
        build/build/cut/data.data_00325D26.s.o(.data)
        . = 0x325d28 - 0x300500;
        build/src/game/menu/tk/tk_232C88.c.o(.data.key_pages)
        ASSERT(. == ADDR(.data) + 0x25834, "Wrong size: build/src/game/menu/tk/tk_232C88.c.o(.data.key_pages)");
        . = 0x325d34 - 0x300500;
        build/build/cut/data.data_00325D34.s.o(.data)
        . = 0x325d38 - 0x300500;
        g_TkMenuNameEntryLinkDummy = . + 0x1c;
        build/src/game/menu/menu_234910.c.o(.data.tk_name_entry)
        ASSERT(. == ADDR(.data) + 0x25858, "Wrong size: build/src/game/menu/menu_234910.c.o(.data.tk_name_entry)");
        . = 0x325d58 - 0x300500;
        build/build/cut/data.data_00325D58.s.o(.data)
        . = 0x325d60 - 0x300500;
        g_TkMenuConfigVibrationItemEnabled = . + 0x1bc;
        build/src/game/menu/tk/tk_234A30.c.o(.data.config_items)
        ASSERT(. == ADDR(.data) + 0x25a70, "Wrong size: build/src/game/menu/tk/tk_234A30.c.o(.data.config_items)");
        . = 0x325f70 - 0x300500;
        build/src/game/menu/tk/tk_234A30.c.o(.data.config_hdd)
        ASSERT(. == ADDR(.data) + 0x25a94, "Wrong size: build/src/game/menu/tk/tk_234A30.c.o(.data.config_hdd)");
        . = 0x325f94 - 0x300500;
        build/build/cut/data.data_00325F94.s.o(.data)
        . = 0x325f98 - 0x300500;
        build/src/game/menu/tk/tk_234A30.c.o(.data.config_no_hdd)
        ASSERT(. == ADDR(.data) + 0x25ab8, "Wrong size: build/src/game/menu/tk/tk_234A30.c.o(.data.config_no_hdd)");
        . = 0x325fb8 - 0x300500;
        build/src/game/menu/tk/tk_234A30.c.o(.data.config_jp_hdd)
        ASSERT(. == ADDR(.data) + 0x25ae0, "Wrong size: build/src/game/menu/tk/tk_234A30.c.o(.data.config_jp_hdd)");
        . = 0x325fe0 - 0x300500;
        build/src/game/menu/tk/tk_234A30.c.o(.data.config_jp_no_hdd)
        ASSERT(. == ADDR(.data) + 0x25b04, "Wrong size: build/src/game/menu/tk/tk_234A30.c.o(.data.config_jp_no_hdd)");
        . = 0x326004 - 0x300500;
        build/build/cut/data.data_00326004.s.o(.data)
        . = 0x326008 - 0x300500;
        g_TkMenuConfigLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_234A30.c.o(.data.tk_config)
        ASSERT(. == ADDR(.data) + 0x25b28, "Wrong size: build/src/game/menu/tk/tk_234A30.c.o(.data.tk_config)");
        . = 0x326028 - 0x300500;
        build/build/cut/data.data_00326028.s.o(.data)
        . = 0x326040 - 0x300500;
        g_TkMenuWShopLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_237888.c.o(.data.tk_wshop)
        ASSERT(. == ADDR(.data) + 0x25b60, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.tk_wshop)");
        . = 0x326060 - 0x300500;
        build/build/cut/data.data_00326060.s.o(.data)
        . = 0x326064 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_color0)
        ASSERT(. == ADDR(.data) + 0x25b68, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_color0)");
        . = 0x326068 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_color1)
        ASSERT(. == ADDR(.data) + 0x25b6c, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_color1)");
        . = 0x32606c - 0x300500;
        build/build/cut/data.data_0032606C.s.o(.data)
        . = 0x326070 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_weapon)
        ASSERT(. == ADDR(.data) + 0x25b74, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_weapon)");
        . = 0x326074 - 0x300500;
        build/build/cut/data.data_00326074.s.o(.data)
        . = 0x326078 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_icon0)
        ASSERT(. == ADDR(.data) + 0x25b80, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_icon0)");
        . = 0x326080 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_abilities0)
        ASSERT(. == ADDR(.data) + 0x25b84, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_abilities0)");
        . = 0x326084 - 0x300500;
        build/build/cut/data.data_00326084.s.o(.data)
        . = 0x326088 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_icon1)
        ASSERT(. == ADDR(.data) + 0x25b90, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_icon1)");
        . = 0x326090 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_abilities1)
        ASSERT(. == ADDR(.data) + 0x25b94, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_abilities1)");
        . = 0x326094 - 0x300500;
        build/build/cut/data.data_00326094.s.o(.data)
        . = 0x326098 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_compare)
        ASSERT(. == ADDR(.data) + 0x25bb0, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_compare)");
        . = 0x3260b0 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_compare_rect)
        ASSERT(. == ADDR(.data) + 0x25bb8, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_compare_rect)");
        . = 0x3260b8 - 0x300500;
        D_003260BA = . + 0x2;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_list)
        ASSERT(. == ADDR(.data) + 0x25bbc, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_list)");
        . = 0x3260bc - 0x300500;
        build/build/cut/data.data_003260BC.s.o(.data)
        . = 0x3260c0 - 0x300500;
        g_TkMn2WShopPanelPos = . + 0x0;
        g_TkMn2WShopPanelPosY = . + 0x2;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_panel)
        ASSERT(. == ADDR(.data) + 0x25bc8, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_panel)");
        . = 0x3260c8 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_item_rect)
        ASSERT(. == ADDR(.data) + 0x25bd0, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_item_rect)");
        . = 0x3260d0 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_gil_shape1)
        ASSERT(. == ADDR(.data) + 0x25bd4, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_gil_shape1)");
        . = 0x3260d4 - 0x300500;
        build/build/cut/data.data_003260D4.s.o(.data)
        . = 0x3260d8 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_gil_shape2)
        ASSERT(. == ADDR(.data) + 0x25bdc, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_gil_shape2)");
        . = 0x3260dc - 0x300500;
        build/build/cut/data.data_003260DC.s.o(.data)
        . = 0x3260e0 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_gil_pos)
        ASSERT(. == ADDR(.data) + 0x25be4, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_gil_pos)");
        . = 0x3260e4 - 0x300500;
        build/build/cut/data.data_003260E4.s.o(.data)
        . = 0x3260e8 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_gil_rect)
        ASSERT(. == ADDR(.data) + 0x25bf0, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_gil_rect)");
        . = 0x3260f0 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_price)
        ASSERT(. == ADDR(.data) + 0x25bf4, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_price)");
        . = 0x3260f4 - 0x300500;
        build/build/cut/data.data_003260F4.s.o(.data)
        . = 0x3260f8 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_remain)
        ASSERT(. == ADDR(.data) + 0x25bfc, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_remain)");
        . = 0x3260fc - 0x300500;
        build/build/cut/data.data_003260FC.s.o(.data)
        . = 0x326100 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_buy_weapon)
        ASSERT(. == ADDR(.data) + 0x25c04, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_buy_weapon)");
        . = 0x326104 - 0x300500;
        build/build/cut/data.data_00326104.s.o(.data)
        . = 0x326108 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_scroll)
        ASSERT(. == ADDR(.data) + 0x25c10, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_scroll)");
        . = 0x326110 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_face)
        ASSERT(. == ADDR(.data) + 0x25c14, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_face)");
        . = 0x326114 - 0x300500;
        build/build/cut/data.data_00326114.s.o(.data)
        . = 0x326118 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_buy)
        ASSERT(. == ADDR(.data) + 0x25c30, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_buy)");
        . = 0x326130 - 0x300500;
        build/src/game/menu/tk/tk_237888.c.o(.data.wshop_buy_item)
        ASSERT(. == ADDR(.data) + 0x25c48, "Wrong size: build/src/game/menu/tk/tk_237888.c.o(.data.wshop_buy_item)");
        . = 0x326148 - 0x300500;
        g_TkMenuIShopLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_23A450.c.o(.data.tk_ishop)
        ASSERT(. == ADDR(.data) + 0x25c68, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.tk_ishop)");
        . = 0x326168 - 0x300500;
        build/build/cut/data.data_00326168.s.o(.data)
        . = 0x326170 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_text1)
        ASSERT(. == ADDR(.data) + 0x25c78, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_text1)");
        . = 0x326178 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_row)
        ASSERT(. == ADDR(.data) + 0x25c7c, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_row)");
        . = 0x32617c - 0x300500;
        build/build/cut/data.data_0032617C.s.o(.data)
        . = 0x326180 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_scroll)
        ASSERT(. == ADDR(.data) + 0x25c88, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_scroll)");
        . = 0x326188 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_list)
        ASSERT(. == ADDR(.data) + 0x25ca0, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_list)");
        . = 0x3261a0 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_row)
        ASSERT(. == ADDR(.data) + 0x25cb8, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_row)");
        . = 0x3261b8 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_row_price)
        ASSERT(. == ADDR(.data) + 0x25cbc, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_row_price)");
        . = 0x3261bc - 0x300500;
        build/build/cut/data.data_003261BC.s.o(.data)
        . = 0x3261c0 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_item_pos)
        ASSERT(. == ADDR(.data) + 0x25cc4, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_item_pos)");
        . = 0x3261c4 - 0x300500;
        build/build/cut/data.data_003261C4.s.o(.data)
        . = 0x3261c8 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_list_pos)
        ASSERT(. == ADDR(.data) + 0x25ccc, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_list_pos)");
        . = 0x3261cc - 0x300500;
        build/build/cut/data.data_003261CC.s.o(.data)
        . = 0x3261d0 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_pos)
        ASSERT(. == ADDR(.data) + 0x25cd4, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_pos)");
        . = 0x3261d4 - 0x300500;
        build/build/cut/data.data_003261D4.s.o(.data)
        . = 0x3261d8 - 0x300500;
        g_TkMn2IShopRowRect = . + 0x0;
        D_003261DA = . + 0x2;
        g_TkMn2IShopRowWidth = . + 0x4;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_row_bounds)
        ASSERT(. == ADDR(.data) + 0x25ce0, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_row_bounds)");
        . = 0x3261e0 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_row_icon)
        ASSERT(. == ADDR(.data) + 0x25ce4, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_row_icon)");
        . = 0x3261e4 - 0x300500;
        build/build/cut/data.data_003261E4.s.o(.data)
        . = 0x3261e8 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy)
        ASSERT(. == ADDR(.data) + 0x25d00, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy)");
        . = 0x326200 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_total)
        ASSERT(. == ADDR(.data) + 0x25d18, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_total)");
        . = 0x326218 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_item)
        ASSERT(. == ADDR(.data) + 0x25d30, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_item)");
        . = 0x326230 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_count_icon)
        ASSERT(. == ADDR(.data) + 0x25d34, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_count_icon)");
        . = 0x326234 - 0x300500;
        build/build/cut/data.data_00326234.s.o(.data)
        . = 0x326238 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_gil_pos)
        ASSERT(. == ADDR(.data) + 0x25d3c, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_gil_pos)");
        . = 0x32623c - 0x300500;
        build/build/cut/data.data_0032623C.s.o(.data)
        . = 0x326240 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_gil_rect)
        ASSERT(. == ADDR(.data) + 0x25d48, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_buy_gil_rect)");
        . = 0x326248 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_shape1)
        ASSERT(. == ADDR(.data) + 0x25d4c, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_shape1)");
        . = 0x32624c - 0x300500;
        build/build/cut/data.data_0032624C.s.o(.data)
        . = 0x326250 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_shape2)
        ASSERT(. == ADDR(.data) + 0x25d54, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_shape2)");
        . = 0x326254 - 0x300500;
        build/build/cut/data.data_00326254.s.o(.data)
        . = 0x326258 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_count)
        ASSERT(. == ADDR(.data) + 0x25d5c, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_count)");
        . = 0x32625c - 0x300500;
        build/build/cut/data.data_0032625C.s.o(.data)
        . = 0x326260 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_max_count)
        ASSERT(. == ADDR(.data) + 0x25d64, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_max_count)");
        . = 0x326264 - 0x300500;
        build/build/cut/data.data_00326264.s.o(.data)
        . = 0x326268 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_price)
        ASSERT(. == ADDR(.data) + 0x25d6c, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_price)");
        . = 0x32626c - 0x300500;
        build/build/cut/data.data_0032626C.s.o(.data)
        . = 0x326270 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_remain)
        ASSERT(. == ADDR(.data) + 0x25d74, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_remain)");
        . = 0x326274 - 0x300500;
        build/build/cut/data.data_00326274.s.o(.data)
        . = 0x326278 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_value)
        ASSERT(. == ADDR(.data) + 0x25d7c, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_value)");
        . = 0x32627c - 0x300500;
        build/build/cut/data.data_0032627C.s.o(.data)
        . = 0x326280 - 0x300500;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_base)
        ASSERT(. == ADDR(.data) + 0x25d84, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_gil_base)");
        . = 0x326284 - 0x300500;
        build/build/cut/data.data_00326284.s.o(.data)
        . = 0x326288 - 0x300500;
        g_TkMn2IShopChoPlateWidth = . + 0x4;
        build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_choice)
        ASSERT(. == ADDR(.data) + 0x25d90, "Wrong size: build/src/game/menu/tk/tk_23A450.c.o(.data.ishop_choice)");
        . = 0x326290 - 0x300500;
        build/src/game/menu/tk/tk_23C658.c.o(.data.tutorials)
        ASSERT(. == ADDR(.data) + 0x25e00, "Wrong size: build/src/game/menu/tk/tk_23C658.c.o(.data.tutorials)");
        . = 0x326300 - 0x300500;
        g_TkMenuTutoLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_23C658.c.o(.data.tk_tuto)
        ASSERT(. == ADDR(.data) + 0x25e20, "Wrong size: build/src/game/menu/tk/tk_23C658.c.o(.data.tk_tuto)");
        . = 0x326320 - 0x300500;
        build/build/cut/data.data_00326320.s.o(.data)
        . = 0x326330 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.icon_bg)
        ASSERT(. == ADDR(.data) + 0x25e70, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.icon_bg)");
        . = 0x326370 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.icon_dirs)
        ASSERT(. == ADDR(.data) + 0x25ea0, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.icon_dirs)");
        . = 0x3263a0 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.icon_colors)
        ASSERT(. == ADDR(.data) + 0x25ed0, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.icon_colors)");
        . = 0x3263d0 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.icon_ambient)
        ASSERT(. == ADDR(.data) + 0x25ee0, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.icon_ambient)");
        . = 0x3263e0 - 0x300500;
        build/build/cut/data.data_003263E0.s.o(.data)
        . = 0x3263e8 - 0x300500;
        g_TkMenuLoadLinkDummy = . + 0x1c;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.tk_load)
        ASSERT(. == ADDR(.data) + 0x25f08, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.tk_load)");
        . = 0x326408 - 0x300500;
        build/build/cut/data.data_00326408.s.o(.data)
        . = 0x326410 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.tk_save)
        ASSERT(. == ADDR(.data) + 0x25f30, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.tk_save)");
        . = 0x326430 - 0x300500;
        build/build/cut/data.data_00326430.s.o(.data)
        . = 0x326440 - 0x300500;
        build/src/game/menu/tk/tk_242040.c.o(.data.tk_first_read)
        ASSERT(. == ADDR(.data) + 0x25f60, "Wrong size: build/src/game/menu/tk/tk_242040.c.o(.data.tk_first_read)");
        . = 0x326460 - 0x300500;
        build/build/cut/data.data_00326460.s.o(.data)
        . = 0x326468 - 0x300500;
        build/src/game/menu/tk/tk_220F30.c.o(.data.tk_btl_end)
        ASSERT(. == ADDR(.data) + 0x25f88, "Wrong size: build/src/game/menu/tk/tk_220F30.c.o(.data.tk_btl_end)");
        . = 0x326488 - 0x300500;
        build/build/cut/data.data_00326488.s.o(.data)
        . = 0x326d50 - 0x300500;
        build/src/game/menu/tk/tk_249928.c.o(.data.tk_main)
        ASSERT(. == ADDR(.data) + 0x26870, "Wrong size: build/src/game/menu/tk/tk_249928.c.o(.data.tk_main)");
        . = 0x326d70 - 0x300500;
        build/build/cut/data.data_00326D70.s.o(.data)
        . = 0x326d78 - 0x300500;
        build/src/game/menu/tk/tk_249928.c.o(.data.main_cmd_order)
        ASSERT(. == ADDR(.data) + 0x26898, "Wrong size: build/src/game/menu/tk/tk_249928.c.o(.data.main_cmd_order)");
        . = 0x326d98 - 0x300500;
        build/src/game/menu/tk/tk_249928.c.o(.data.main_plate_color0)
        ASSERT(. == ADDR(.data) + 0x2689c, "Wrong size: build/src/game/menu/tk/tk_249928.c.o(.data.main_plate_color0)");
        . = 0x326d9c - 0x300500;
        build/build/cut/data.data_00326D9C.s.o(.data)
        . = 0x326da0 - 0x300500;
        build/src/game/menu/tk/tk_249928.c.o(.data.main_plate_pos)
        ASSERT(. == ADDR(.data) + 0x268a4, "Wrong size: build/src/game/menu/tk/tk_249928.c.o(.data.main_plate_pos)");
        . = 0x326da4 - 0x300500;
        build/src/game/menu/tk/tk_249928.c.o(.data.main_plate_color1)
        ASSERT(. == ADDR(.data) + 0x268a8, "Wrong size: build/src/game/menu/tk/tk_249928.c.o(.data.main_plate_color1)");
        . = 0x326da8 - 0x300500;
        g_TkMn2MainPlateHeight = . + 0x6;
        build/src/game/menu/tk/tk_249928.c.o(.data.main_plate_rect)
        ASSERT(. == ADDR(.data) + 0x268b0, "Wrong size: build/src/game/menu/tk/tk_249928.c.o(.data.main_plate_rect)");
        . = 0x326db0 - 0x300500;
        build/src/game/menu/tk/tk_249928.c.o(.data.tk_ability_map2)
        ASSERT(. == ADDR(.data) + 0x268d0, "Wrong size: build/src/game/menu/tk/tk_249928.c.o(.data.tk_ability_map2)");
        . = 0x326dd0 - 0x300500;
        build/build/cut/data.data_00326DD0.s.o(.data)
        . = 0x326dd8 - 0x300500;
        build/src/game/menu/tk/tk_24B828.c.o(.data.tk_item)
        ASSERT(. == ADDR(.data) + 0x268f8, "Wrong size: build/src/game/menu/tk/tk_24B828.c.o(.data.tk_item)");
        . = 0x326df8 - 0x300500;
        build/build/cut/data.data_00326DF8.s.o(.data)
        . = 0x326e00 - 0x300500;
        build/src/game/menu/tk/tk_24B828.c.o(.data.tk_ability)
        ASSERT(. == ADDR(.data) + 0x26920, "Wrong size: build/src/game/menu/tk/tk_24B828.c.o(.data.tk_ability)");
        . = 0x326e20 - 0x300500;
        build/build/cut/data.data_00326E20.s.o(.data)
        . = 0x326e28 - 0x300500;
        build/src/game/menu/menu_250D00.c.o(.data.tk_help)
        ASSERT(. == ADDR(.data) + 0x26948, "Wrong size: build/src/game/menu/menu_250D00.c.o(.data.tk_help)");
        . = 0x326e48 - 0x300500;
        build/build/cut/data.data_00326E48.s.o(.data)
        . = 0x326e50 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_slps25088)
        ASSERT(. == ADDR(.data) + 0x2695d, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_slps25088)");
        . = 0x326e5d - 0x300500;
        build/build/cut/data.data_00326E5D.s.o(.data)
        . = 0x326e60 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_slus20312)
        ASSERT(. == ADDR(.data) + 0x2696d, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_slus20312)");
        . = 0x326e6d - 0x300500;
        build/build/cut/data.data_00326E6D.s.o(.data)
        . = 0x326e70 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50490)
        ASSERT(. == ADDR(.data) + 0x2697d, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50490)");
        . = 0x326e7d - 0x300500;
        build/build/cut/data.data_00326E7D.s.o(.data)
        . = 0x326e80 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50492)
        ASSERT(. == ADDR(.data) + 0x2698d, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50492)");
        . = 0x326e8d - 0x300500;
        build/build/cut/data.data_00326E8D.s.o(.data)
        . = 0x326e90 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50494)
        ASSERT(. == ADDR(.data) + 0x2699d, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50494)");
        . = 0x326e9d - 0x300500;
        build/build/cut/data.data_00326E9D.s.o(.data)
        . = 0x326ea0 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50493)
        ASSERT(. == ADDR(.data) + 0x269ad, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50493)");
        . = 0x326ead - 0x300500;
        build/build/cut/data.data_00326EAD.s.o(.data)
        . = 0x326eb0 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50491)
        ASSERT(. == ADDR(.data) + 0x269bd, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_sces50491)");
        . = 0x326ebd - 0x300500;
        build/build/cut/data.data_00326EBD.s.o(.data)
        . = 0x326ec0 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_slpm65115)
        ASSERT(. == ADDR(.data) + 0x269cd, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_slpm65115)");
        . = 0x326ecd - 0x300500;
        build/build/cut/data.data_00326ECD.s.o(.data)
        . = 0x326ed0 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_testkr)
        ASSERT(. == ADDR(.data) + 0x269dd, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_testkr)");
        . = 0x326edd - 0x300500;
        build/build/cut/data.data_00326EDD.s.o(.data)
        . = 0x326ee0 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_suffix)
        ASSERT(. == ADDR(.data) + 0x269eb, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_suffix)");
        . = 0x326eeb - 0x300500;
        build/build/cut/data.data_00326EEB.s.o(.data)
        . = 0x326ef0 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_icon)
        ASSERT(. == ADDR(.data) + 0x269ff, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_icon)");
        . = 0x326eff - 0x300500;
        build/build/cut/data.data_00326EFF.s.o(.data)
        . = 0x326f00 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_title)
        ASSERT(. == ADDR(.data) + 0x26a09, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_title)");
        . = 0x326f09 - 0x300500;
        build/build/cut/data.data_00326F09.s.o(.data)
        . = 0x326f10 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_inter)
        ASSERT(. == ADDR(.data) + 0x26a19, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_inter)");
        . = 0x326f19 - 0x300500;
        build/build/cut/data.data_00326F19.s.o(.data)
        . = 0x326f20 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_zero)
        ASSERT(. == ADDR(.data) + 0x26a22, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_zero)");
        . = 0x326f22 - 0x300500;
        build/build/cut/data.data_00326F22.s.o(.data)
        . = 0x326f28 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_colon)
        ASSERT(. == ADDR(.data) + 0x26a2b, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_colon)");
        . = 0x326f2b - 0x300500;
        build/build/cut/data.data_00326F2B.s.o(.data)
        . = 0x326f38 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_space)
        ASSERT(. == ADDR(.data) + 0x26a3b, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_space)");
        . = 0x326f3b - 0x300500;
        build/build/cut/data.data_00326F3B.s.o(.data)
        . = 0x326f48 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_open)
        ASSERT(. == ADDR(.data) + 0x26a4b, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_open)");
        . = 0x326f4b - 0x300500;
        build/build/cut/data.data_00326F4B.s.o(.data)
        . = 0x326f50 - 0x300500;
        build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_close)
        ASSERT(. == ADDR(.data) + 0x26a53, "Wrong size: build/src/game/menu/tk/tk_23CBD0.c.o(.data.save_close)");
        . = 0x326f53 - 0x300500;
        build/build/cut/data.data_00326F53.s.o(.data)
        . = 0x326fd8 - 0x300500;
        build/src/game/menu/tk/tk_250F68.c.o(.data.tk_hdd)
        ASSERT(. == ADDR(.data) + 0x26af8, "Wrong size: build/src/game/menu/tk/tk_250F68.c.o(.data.tk_hdd)");
        . = 0x326ff8 - 0x300500;
        build/build/cut/data.data_00326FF8.s.o(.data)
        . = 0x327010 - 0x300500;
        build/src/game/sqs/sqs_251178.c.o(.data.sqs_standby_counts)
        ASSERT(. == ADDR(.data) + 0x26b18, "Wrong size: build/src/game/sqs/sqs_251178.c.o(.data.sqs_standby_counts)");
        . = 0x327018 - 0x300500;
        build/src/game/sqs/sqs_251178.c.o(.data.sqs_send)
        ASSERT(. == ADDR(.data) + 0x26b1c, "Wrong size: build/src/game/sqs/sqs_251178.c.o(.data.sqs_send)");
        . = 0x32701c - 0x300500;
        build/src/game/sqs/sqs_251178.c.o(.data.sqs_standby_send)
        ASSERT(. == ADDR(.data) + 0x26b20, "Wrong size: build/src/game/sqs/sqs_251178.c.o(.data.sqs_standby_send)");
        . = 0x327020 - 0x300500;
        build/src/game/sqs/sqs_251178.c.o(.data.sqs_receive)
        ASSERT(. == ADDR(.data) + 0x26b24, "Wrong size: build/src/game/sqs/sqs_251178.c.o(.data.sqs_receive)");
        . = 0x327024 - 0x300500;
        build/src/game/sqs/sqs_251178.c.o(.data.sqs_standby_receive)
        ASSERT(. == ADDR(.data) + 0x26b28, "Wrong size: build/src/game/sqs/sqs_251178.c.o(.data.sqs_standby_receive)");
        . = 0x327028 - 0x300500;
        build/src/game/sqs/sqs_251178.c.o(.data.sqs_cmd_base)
        ASSERT(. == ADDR(.data) + 0x26b2c, "Wrong size: build/src/game/sqs/sqs_251178.c.o(.data.sqs_cmd_base)");
        . = 0x32702c - 0x300500;
        build/src/game/sqs/sqs_251178.c.o(.data.sqs_cmd_cursor)
        ASSERT(. == ADDR(.data) + 0x26b30, "Wrong size: build/src/game/sqs/sqs_251178.c.o(.data.sqs_cmd_cursor)");
        . = 0x327030 - 0x300500;
        build/src/game/sqs/sqs_251178.c.o(.data.sqs_adpcm)
        ASSERT(. == ADDR(.data) + 0x26b58, "Wrong size: build/src/game/sqs/sqs_251178.c.o(.data.sqs_adpcm)");
        . = 0x327058 - 0x300500;
        build/src/game/sqs/decode.c.o(.data.atel13)
        ASSERT(. == ADDR(.data) + 0x26b68, "Wrong size: build/src/game/sqs/decode.c.o(.data.atel13)");
        . = 0x327068 - 0x300500;
        build/build/cut/data.data_00327068.s.o(.data)
        . = 0x327070 - 0x300500;
        build/src/game/sqs/decode.c.o(.data.sa_decode)
        ASSERT(. == ADDR(.data) + 0x26b7c, "Wrong size: build/src/game/sqs/decode.c.o(.data.sa_decode)");
        . = 0x32707c - 0x300500;
        build/build/cut/data.data_0032707C.s.o(.data)
        . = 0x327080 - 0x300500;
        build/src/game/sqs/read_debug.c.o(.data.btl_fat_path)
        ASSERT(. == ADDR(.data) + 0x26baa, "Wrong size: build/src/game/sqs/read_debug.c.o(.data.btl_fat_path)");
        . = 0x3270aa - 0x300500;
        build/build/cut/data.data_003270AA.s.o(.data)
        . = 0x3270b0 - 0x300500;
        build/src/game/sqs/read_debug.c.o(.data.btl_offsets_path)
        ASSERT(. == ADDR(.data) + 0x26bda, "Wrong size: build/src/game/sqs/read_debug.c.o(.data.btl_offsets_path)");
        . = 0x3270da - 0x300500;
        build/build/cut/data.data_003270DA.s.o(.data)
        . = 0x3270e0 - 0x300500;
        build/src/game/sqs/read_debug.c.o(.data.btl_names_path)
        ASSERT(. == ADDR(.data) + 0x26c0a, "Wrong size: build/src/game/sqs/read_debug.c.o(.data.btl_names_path)");
        . = 0x32710a - 0x300500;
        build/build/cut/data.data_0032710A.s.o(.data)
        . = 0x327110 - 0x300500;
        build/src/game/sqs/read_debug.c.o(.data.cdidx_fat_path)
        ASSERT(. == ADDR(.data) + 0x26c37, "Wrong size: build/src/game/sqs/read_debug.c.o(.data.cdidx_fat_path)");
        . = 0x327137 - 0x300500;
        build/build/cut/data.data_00327137.s.o(.data)
        . = 0x327138 - 0x300500;
        build/src/game/sqs/read_debug.c.o(.data.cdidx_offsets_path)
        ASSERT(. == ADDR(.data) + 0x26c5f, "Wrong size: build/src/game/sqs/read_debug.c.o(.data.cdidx_offsets_path)");
        . = 0x32715f - 0x300500;
        build/build/cut/data.data_0032715F.s.o(.data)
        . = 0x327160 - 0x300500;
        build/src/game/sqs/read_debug.c.o(.data.cdidx_sizes_path)
        ASSERT(. == ADDR(.data) + 0x26c89, "Wrong size: build/src/game/sqs/read_debug.c.o(.data.cdidx_sizes_path)");
        . = 0x327189 - 0x300500;
        build/build/cut/data.data_00327189.s.o(.data)
        . = 0x327190 - 0x300500;
        build/src/game/sqs/read_debug.c.o(.data.cdidx_modules_path)
        ASSERT(. == ADDR(.data) + 0x26cbc, "Wrong size: build/src/game/sqs/read_debug.c.o(.data.cdidx_modules_path)");
        . = 0x3271bc - 0x300500;
        build/build/cut/data.data_003271BC.s.o(.data)
        . = 0x3271c0 - 0x300500;
        build/src/game/abm/ei_258140.c.o(.data.ppp_abm)
        ASSERT(. == ADDR(.data) + 0x271c0, "Wrong size: build/src/game/abm/ei_258140.c.o(.data.ppp_abm)");
        . = 0x3276c0 - 0x300500;
        build/src/game/abm/abm_25AEB0.c.o(.data.map_textures)
        ASSERT(. == ADDR(.data) + 0x271e0, "Wrong size: build/src/game/abm/abm_25AEB0.c.o(.data.map_textures)");
        . = 0x3276e0 - 0x300500;
        build/src/game/abm/ei_258140.c.o(.data.icons_primary)
        ASSERT(. == ADDR(.data) + 0x2722c, "Wrong size: build/src/game/abm/ei_258140.c.o(.data.icons_primary)");
        . = 0x32772c - 0x300500;
        build/build/cut/data.data_0032772C.s.o(.data)
        . = 0x327730 - 0x300500;
        build/src/game/abm/ei_258140.c.o(.data.icons_secondary)
        ASSERT(. == ADDR(.data) + 0x2727c, "Wrong size: build/src/game/abm/ei_258140.c.o(.data.icons_secondary)");
        . = 0x32777c - 0x300500;
        build/build/cut/data.data_0032777C.s.o(.data)
        . = 0x327780 - 0x300500;
        build/src/game/abm/abm_25AEB0.c.o(.data.grid_textures)
        ASSERT(. == ADDR(.data) + 0x27284, "Wrong size: build/src/game/abm/abm_25AEB0.c.o(.data.grid_textures)");
        . = 0x327784 - 0x300500;
        build/build/cut/data.data_00327784.s.o(.data)
        . = 0x327790 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.player_lights)
        ASSERT(. == ADDR(.data) + 0x27300, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.player_lights)");
        . = 0x327800 - 0x300500;
        build/src/game/abm/abm_25AEB0.c.o(.data.cursor_colors)
        ASSERT(. == ADDR(.data) + 0x2731c, "Wrong size: build/src/game/abm/abm_25AEB0.c.o(.data.cursor_colors)");
        . = 0x32781c - 0x300500;
        build/build/cut/data.data_0032781C.s.o(.data)
        . = 0x327820 - 0x300500;
        build/src/game/abm/abm_25AEB0.c.o(.data.link_colors)
        ASSERT(. == ADDR(.data) + 0x273ac, "Wrong size: build/src/game/abm/abm_25AEB0.c.o(.data.link_colors)");
        . = 0x3278ac - 0x300500;
        build/build/cut/data.data_003278AC.s.o(.data)
        . = 0x3278b0 - 0x300500;
        build/src/game/abm/abm_25AEB0.c.o(.data.marker_lit)
        ASSERT(. == ADDR(.data) + 0x273cc, "Wrong size: build/src/game/abm/abm_25AEB0.c.o(.data.marker_lit)");
        . = 0x3278cc - 0x300500;
        build/build/cut/data.data_003278CC.s.o(.data)
        . = 0x3278d0 - 0x300500;
        build/src/game/abm/abm_25AEB0.c.o(.data.marker_unlit)
        ASSERT(. == ADDR(.data) + 0x273ec, "Wrong size: build/src/game/abm/abm_25AEB0.c.o(.data.marker_unlit)");
        . = 0x3278ec - 0x300500;
        build/build/cut/data.data_003278EC.s.o(.data)
        . = 0x3278f0 - 0x300500;
        build/src/game/abm/abm_25AEB0.c.o(.data.chr_ring_colors)
        ASSERT(. == ADDR(.data) + 0x27410, "Wrong size: build/src/game/abm/abm_25AEB0.c.o(.data.chr_ring_colors)");
        . = 0x327910 - 0x300500;
        build/build/cut/data.data_00327910.s.o(.data)
        . = 0x327920 - 0x300500;
        build/src/game/abm/ei_258140.c.o(.data.node_size_indices)
        ASSERT(. == ADDR(.data) + 0x27428, "Wrong size: build/src/game/abm/ei_258140.c.o(.data.node_size_indices)");
        . = 0x327928 - 0x300500;
        build/build/cut/data.data_00327928.s.o(.data)
        . = 0x36e230 - 0x300500;
        build/src/game/atel/atel_14D940.c.o(.data.capture_groups)
        ASSERT(. == ADDR(.data) + 0x6e188, "Wrong size: build/src/game/atel/atel_14D940.c.o(.data.capture_groups)");
        . = 0x36e688 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.auron_times)
        ASSERT(. == ADDR(.data) + 0x6e198, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.auron_times)");
        . = 0x36e698 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.auron_buttons)
        ASSERT(. == ADDR(.data) + 0x6e218, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.auron_buttons)");
        . = 0x36e718 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.tidus_times)
        ASSERT(. == ADDR(.data) + 0x6e228, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.tidus_times)");
        . = 0x36e728 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.start_pos0)
        ASSERT(. == ADDR(.data) + 0x6e236, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.start_pos0)");
        . = 0x36e736 - 0x300500;
        build/build/cut/data.data_0036E736.s.o(.data)
        . = 0x36e738 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.start_pos1)
        ASSERT(. == ADDR(.data) + 0x6e246, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.start_pos1)");
        . = 0x36e746 - 0x300500;
        build/build/cut/data.data_0036E746.s.o(.data)
        . = 0x36e748 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.start_pos2)
        ASSERT(. == ADDR(.data) + 0x6e256, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.start_pos2)");
        . = 0x36e756 - 0x300500;
        build/build/cut/data.data_0036E756.s.o(.data)
        . = 0x36e758 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes0_0)
        ASSERT(. == ADDR(.data) + 0x6e25a, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes0_0)");
        . = 0x36e75a - 0x300500;
        build/build/cut/data.data_0036E75A.s.o(.data)
        . = 0x36e760 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes0_1)
        ASSERT(. == ADDR(.data) + 0x6e266, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes0_1)");
        . = 0x36e766 - 0x300500;
        build/build/cut/data.data_0036E766.s.o(.data)
        . = 0x36e768 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes0_2)
        ASSERT(. == ADDR(.data) + 0x6e26c, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes0_2)");
        . = 0x36e76c - 0x300500;
        build/build/cut/data.data_0036E76C.s.o(.data)
        . = 0x36e770 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes0_3)
        ASSERT(. == ADDR(.data) + 0x6e274, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes0_3)");
        . = 0x36e774 - 0x300500;
        build/build/cut/data.data_0036E774.s.o(.data)
        . = 0x36e778 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes0_4)
        ASSERT(. == ADDR(.data) + 0x6e27c, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes0_4)");
        . = 0x36e77c - 0x300500;
        build/build/cut/data.data_0036E77C.s.o(.data)
        . = 0x36e780 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes0_5)
        ASSERT(. == ADDR(.data) + 0x6e28a, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes0_5)");
        . = 0x36e78a - 0x300500;
        build/build/cut/data.data_0036E78A.s.o(.data)
        . = 0x36e790 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes0_6)
        ASSERT(. == ADDR(.data) + 0x6e296, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes0_6)");
        . = 0x36e796 - 0x300500;
        build/build/cut/data.data_0036E796.s.o(.data)
        . = 0x36e798 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.start_nodes0)
        ASSERT(. == ADDR(.data) + 0x6e2b4, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.start_nodes0)");
        . = 0x36e7b4 - 0x300500;
        build/build/cut/data.data_0036E7B4.s.o(.data)
        . = 0x36e7b8 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes1_0)
        ASSERT(. == ADDR(.data) + 0x6e2ba, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes1_0)");
        . = 0x36e7ba - 0x300500;
        build/build/cut/data.data_0036E7BA.s.o(.data)
        . = 0x36e7c0 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes1_1)
        ASSERT(. == ADDR(.data) + 0x6e2c6, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes1_1)");
        . = 0x36e7c6 - 0x300500;
        build/build/cut/data.data_0036E7C6.s.o(.data)
        . = 0x36e7c8 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes1_2)
        ASSERT(. == ADDR(.data) + 0x6e2cc, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes1_2)");
        . = 0x36e7cc - 0x300500;
        build/build/cut/data.data_0036E7CC.s.o(.data)
        . = 0x36e7d0 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes1_3)
        ASSERT(. == ADDR(.data) + 0x6e2d4, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes1_3)");
        . = 0x36e7d4 - 0x300500;
        build/build/cut/data.data_0036E7D4.s.o(.data)
        . = 0x36e7d8 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes1_4)
        ASSERT(. == ADDR(.data) + 0x6e2dc, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes1_4)");
        . = 0x36e7dc - 0x300500;
        build/build/cut/data.data_0036E7DC.s.o(.data)
        . = 0x36e7e0 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes1_5)
        ASSERT(. == ADDR(.data) + 0x6e2ea, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes1_5)");
        . = 0x36e7ea - 0x300500;
        build/build/cut/data.data_0036E7EA.s.o(.data)
        . = 0x36e7f0 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes1_6)
        ASSERT(. == ADDR(.data) + 0x6e2f6, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes1_6)");
        . = 0x36e7f6 - 0x300500;
        build/build/cut/data.data_0036E7F6.s.o(.data)
        . = 0x36e7f8 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.start_nodes1)
        ASSERT(. == ADDR(.data) + 0x6e314, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.start_nodes1)");
        . = 0x36e814 - 0x300500;
        build/build/cut/data.data_0036E814.s.o(.data)
        . = 0x36e818 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes2_0)
        ASSERT(. == ADDR(.data) + 0x6e31a, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes2_0)");
        . = 0x36e81a - 0x300500;
        build/build/cut/data.data_0036E81A.s.o(.data)
        . = 0x36e820 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes2_1)
        ASSERT(. == ADDR(.data) + 0x6e326, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes2_1)");
        . = 0x36e826 - 0x300500;
        build/build/cut/data.data_0036E826.s.o(.data)
        . = 0x36e828 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes2_2)
        ASSERT(. == ADDR(.data) + 0x6e32c, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes2_2)");
        . = 0x36e82c - 0x300500;
        build/build/cut/data.data_0036E82C.s.o(.data)
        . = 0x36e830 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes2_3)
        ASSERT(. == ADDR(.data) + 0x6e334, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes2_3)");
        . = 0x36e834 - 0x300500;
        build/build/cut/data.data_0036E834.s.o(.data)
        . = 0x36e838 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes2_4)
        ASSERT(. == ADDR(.data) + 0x6e33c, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes2_4)");
        . = 0x36e83c - 0x300500;
        build/build/cut/data.data_0036E83C.s.o(.data)
        . = 0x36e840 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes2_5)
        ASSERT(. == ADDR(.data) + 0x6e34a, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes2_5)");
        . = 0x36e84a - 0x300500;
        build/build/cut/data.data_0036E84A.s.o(.data)
        . = 0x36e850 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.nodes2_6)
        ASSERT(. == ADDR(.data) + 0x6e356, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.nodes2_6)");
        . = 0x36e856 - 0x300500;
        build/build/cut/data.data_0036E856.s.o(.data)
        . = 0x36e858 - 0x300500;
        build/src/game/abm/ei_260A70.c.o(.data.start_nodes2)
        ASSERT(. == ADDR(.data) + 0x6e374, "Wrong size: build/src/game/abm/ei_260A70.c.o(.data.start_nodes2)");
        . = 0x36e874 - 0x300500;
        build/build/cut/data.data_0036E874.s.o(.data)
        . = 0x36e878 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend0)
        ASSERT(. == ADDR(.data) + 0x6e388, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend0)");
        . = 0x36e888 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend1)
        ASSERT(. == ADDR(.data) + 0x6e398, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend1)");
        . = 0x36e898 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend3)
        ASSERT(. == ADDR(.data) + 0x6e3a8, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend3)");
        . = 0x36e8a8 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend4)
        ASSERT(. == ADDR(.data) + 0x6e3b8, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend4)");
        . = 0x36e8b8 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend5)
        ASSERT(. == ADDR(.data) + 0x6e3c8, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend5)");
        . = 0x36e8c8 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend6)
        ASSERT(. == ADDR(.data) + 0x6e3d8, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend6)");
        . = 0x36e8d8 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend2)
        ASSERT(. == ADDR(.data) + 0x6e3e8, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend2)");
        . = 0x36e8e8 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend7)
        ASSERT(. == ADDR(.data) + 0x6e3f8, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend7)");
        . = 0x36e8f8 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend8)
        ASSERT(. == ADDR(.data) + 0x6e408, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend8)");
        . = 0x36e908 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend9)
        ASSERT(. == ADDR(.data) + 0x6e418, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend9)");
        . = 0x36e918 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend10)
        ASSERT(. == ADDR(.data) + 0x6e428, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend10)");
        . = 0x36e928 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend11)
        ASSERT(. == ADDR(.data) + 0x6e438, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend11)");
        . = 0x36e938 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend12)
        ASSERT(. == ADDR(.data) + 0x6e448, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend12)");
        . = 0x36e948 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend14)
        ASSERT(. == ADDR(.data) + 0x6e458, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend14)");
        . = 0x36e958 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend13)
        ASSERT(. == ADDR(.data) + 0x6e468, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend13)");
        . = 0x36e968 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend15)
        ASSERT(. == ADDR(.data) + 0x6e478, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend15)");
        . = 0x36e978 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend16)
        ASSERT(. == ADDR(.data) + 0x6e488, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend16)");
        . = 0x36e988 - 0x300500;
        build/src/game/menu/tk/tk_227C88.c.o(.data.legend17)
        ASSERT(. == ADDR(.data) + 0x6e498, "Wrong size: build/src/game/menu/tk/tk_227C88.c.o(.data.legend17)");
        . = 0x36e998 - 0x300500;
        build/src/game/atel/atel_12F740.c.o(.data.native_0221_values)
        ASSERT(. == ADDR(.data) + 0x6ebd4, "Wrong size: build/src/game/atel/atel_12F740.c.o(.data.native_0221_values)");
        . = 0x36f0d4 - 0x300500;
        build/build/cut/data.data_0036F0D4.s.o(.data)
        . = 0x36f0e0 - 0x300500;
        build/src/game/atel/atel_12F740.c.o(.data.native_0222_values)
        ASSERT(. == ADDR(.data) + 0x6ebe4, "Wrong size: build/src/game/atel/atel_12F740.c.o(.data.native_0222_values)");
        . = 0x36f0e4 - 0x300500;
        build/build/cut/data.data_0036F0E4.s.o(.data)
        . = 0x36f0f0 - 0x300500;
        build/src/game/menu/tk/tk_24B828.c.o(.data.item_order)
        ASSERT(. == ADDR(.data) + 0x6ecd2, "Wrong size: build/src/game/menu/tk/tk_24B828.c.o(.data.item_order)");
        . = 0x36f1d2 - 0x300500;
        build/build/cut/data.data_0036F1D2.s.o(.data)
        . = 0x36f1d8 - 0x300500;
        build/src/game/menu/tk/tk_224930.c.o(.data.overdrive_order)
        ASSERT(. == ADDR(.data) + 0x6ecec, "Wrong size: build/src/game/menu/tk/tk_224930.c.o(.data.overdrive_order)");
        . = 0x36f1ec - 0x300500;
        build/build/cut/data.data_0036F1EC.s.o(.data)
        . = 0x36f1f0 - 0x300500;
        D_0036F1FE = . + 0xe;
        build/src/game/particle/eiProg/ppp_291120.c.o(.data.ppp_ot_head)
        ASSERT(. == ADDR(.data) + 0x6ed00, "Wrong size: build/src/game/particle/eiProg/ppp_291120.c.o(.data.ppp_ot_head)");
        . = 0x36f200 - 0x300500;
        build/build/cut/data.data_0036F200.s.o(.data)
        . = 0x36f210 - 0x300500;
        D_0036F210 = . + 0x0;
        D_00370000 = . + 0xdf0;
        D_00370038 = . + 0xe28;
        D_0037003C = . + 0xe2c;
        build/src/game/particle/eiProg/ppp_268680.c.o(.data.ppp_fp)
        ASSERT(. == ADDR(.data) + 0x703b8, "Wrong size: build/src/game/particle/eiProg/ppp_268680.c.o(.data.ppp_fp)");
        . = 0x3708b8 - 0x300500;
        build/build/cut/data.data_003708B8.s.o(.data)
        . = 0x3708f0 - 0x300500;
        build/src/game/particle/eiProg/ppp_268680.c.o(.data.fp_states)
        ASSERT(. == ADDR(.data) + 0x703fc, "Wrong size: build/src/game/particle/eiProg/ppp_268680.c.o(.data.fp_states)");
        . = 0x3708fc - 0x300500;
        build/build/cut/data.data_003708FC.s.o(.data)
        . = 0x370900 - 0x300500;
        build/src/game/particle/eiProg/ppp_268680.c.o(.data.fp_kinds)
        ASSERT(. == ADDR(.data) + 0x70414, "Wrong size: build/src/game/particle/eiProg/ppp_268680.c.o(.data.fp_kinds)");
        . = 0x370914 - 0x300500;
        build/build/cut/data.data_00370914.s.o(.data)
        . = 0x370918 - 0x300500;
        D_00370918 = . + 0x0;
        build/src/game/particle/eiProg/ppp_291120.c.o(.data.ppp_full)
        ASSERT(. == ADDR(.data) + 0x72ab0, "Wrong size: build/src/game/particle/eiProg/ppp_291120.c.o(.data.ppp_full)");
        . = 0x372fb0 - 0x300500;
        build/build/cut/data.data_00372FB0.s.o(.data)
        . = 0x373000 - 0x300500;
        build/src/game/particle/ke_2803C0.c.o(.data.wobble)
        ASSERT(. == ADDR(.data) + 0x72b0c, "Wrong size: build/src/game/particle/ke_2803C0.c.o(.data.wobble)");
        . = 0x37300c - 0x300500;
        build/build/cut/data.data_0037300C.s.o(.data)
        . = 0x373010 - 0x300500;
        build/src/game/particle/ke_2803C0.c.o(.data.ke_strip_tags)
        ASSERT(. == ADDR(.data) + 0x72b40, "Wrong size: build/src/game/particle/ke_2803C0.c.o(.data.ke_strip_tags)");
        . = 0x373040 - 0x300500;
        build/src/game/particle/ke_2803C0.c.o(.data.ke_end_tag)
        ASSERT(. == ADDR(.data) + 0x72b50, "Wrong size: build/src/game/particle/ke_2803C0.c.o(.data.ke_end_tag)");
        . = 0x373050 - 0x300500;
        build/build/cut/data.data_00373050.s.o(.data)
        . = 0x373060 - 0x300500;
        build/src/game/particle/ke_2803C0.c.o(.data.ke_clut_steps)
        ASSERT(. == ADDR(.data) + 0x72b80, "Wrong size: build/src/game/particle/ke_2803C0.c.o(.data.ke_clut_steps)");
        . = 0x373080 - 0x300500;
        build/src/game/particle/ke_2803C0.c.o(.data.ke_clut_block)
        ASSERT(. == ADDR(.data) + 0x72ba0, "Wrong size: build/src/game/particle/ke_2803C0.c.o(.data.ke_clut_block)");
        . = 0x3730a0 - 0x300500;
        build/src/game/particle/eiProg/ppp_28B480.c.o(.data.ke_translate_identity)
        ASSERT(. == ADDR(.data) + 0x72bb0, "Wrong size: build/src/game/particle/eiProg/ppp_28B480.c.o(.data.ke_translate_identity)");
        . = 0x3730b0 - 0x300500;
        build/build/cut/data.data_003730B0.s.o(.data)
        . = 0x3730f8 - 0x300500;
        build/src/game/op/op_2931B0.c.o(.data.op_user_name)
        ASSERT(. == ADDR(.data) + 0x72c14, "Wrong size: build/src/game/op/op_2931B0.c.o(.data.op_user_name)");
        . = 0x373114 - 0x300500;
        build/build/cut/data.data_00373114.s.o(.data)
        . = 0x373118 - 0x300500;
        build/src/game/op/opus_294CD8.c.o(.data)
        ASSERT(. == ADDR(.data) + 0x73048, "Wrong size: build/src/game/op/opus_294CD8.c.o(.data)");
        . = 0x373548 - 0x300500;
        build/build/cut/data.data_00373548.s.o(.data)
        . = 0x373554 - 0x300500;
        build/src/game/op/op_2967E8.c.o(.data.op_last_key)
        ASSERT(. == ADDR(.data) + 0x73058, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_last_key)");
        . = 0x373558 - 0x300500;
        build/build/cut/data.data_00373558.s.o(.data)
        . = 0x373568 - 0x300500;
        build/src/game/op/op_2967E8.c.o(.data.op_map_checks)
        ASSERT(. == ADDR(.data) + 0x730b0, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_map_checks)");
        . = 0x3735b0 - 0x300500;
        build/src/game/op/opu/opu_29DC40.c.o(.data.op_vector_offsets)
        ASSERT(. == ADDR(.data) + 0x730bc, "Wrong size: build/src/game/op/opu/opu_29DC40.c.o(.data.op_vector_offsets)");
        . = 0x3735bc - 0x300500;
        build/build/cut/data.data_003735BC.s.o(.data)
        . = 0x3735c0 - 0x300500;
        D_003735C0 = . + 0x0;
        build/src/game/op/opu/opu_29DC40.c.o(.data.op_vector_scale)
        ASSERT(. == ADDR(.data) + 0x73120, "Wrong size: build/src/game/op/opu/opu_29DC40.c.o(.data.op_vector_scale)");
        . = 0x373620 - 0x300500;
        D_00373620 = . + 0x0;
        build/src/game/op/opu/opu_29DC40.c.o(.data.op_vector_scale256)
        ASSERT(. == ADDR(.data) + 0x73180, "Wrong size: build/src/game/op/opu/opu_29DC40.c.o(.data.op_vector_scale256)");
        . = 0x373680 - 0x300500;
        build/src/game/op/op_2A2220.c.o(.data.op_texture_masks)
        ASSERT(. == ADDR(.data) + 0x73184, "Wrong size: build/src/game/op/op_2A2220.c.o(.data.op_texture_masks)");
        . = 0x373684 - 0x300500;
        build/build/cut/data.data_00373684.s.o(.data)
        . = 0x373688 - 0x300500;
        build/src/game/op/opu/opu_2A43D8.c.o(.data.op_bone_axes)
        ASSERT(. == ADDR(.data) + 0x731a0, "Wrong size: build/src/game/op/opu/opu_2A43D8.c.o(.data.op_bone_axes)");
        . = 0x3736a0 - 0x300500;
        build/src/game/op/opu/opu_2A43D8.c.o(.data.op_motion_ids)
        ASSERT(. == ADDR(.data) + 0x731b8, "Wrong size: build/src/game/op/opu/opu_2A43D8.c.o(.data.op_motion_ids)");
        . = 0x3736b8 - 0x300500;
        build/build/cut/data.data_003736B8.s.o(.data)
        . = 0x3736c0 - 0x300500;
        build/src/game/op/opp_2AC750.c.o(.data.opp_draw)
        ASSERT(. == ADDR(.data) + 0x7320c, "Wrong size: build/src/game/op/opp_2AC750.c.o(.data.opp_draw)");
        . = 0x37370c - 0x300500;
        build/build/cut/data.data_0037370C.s.o(.data)
        . = 0x373720 - 0x300500;
        build/src/game/op/opp_2AE5F0.c.o(.data.opp_channel_fields)
        ASSERT(. == ADDR(.data) + 0x73228, "Wrong size: build/src/game/op/opp_2AE5F0.c.o(.data.opp_channel_fields)");
        . = 0x373728 - 0x300500;
        build/src/game/op/opp_2AC750.c.o(.data.opp_anim)
        ASSERT(. == ADDR(.data) + 0x73290, "Wrong size: build/src/game/op/opp_2AC750.c.o(.data.opp_anim)");
        . = 0x373790 - 0x300500;
        build/build/cut/data.data_00373790.s.o(.data)
        . = 0x3737a0 - 0x300500;
        build/src/game/op/op_2B1720.c.o(.data.opus_callbacks)
        ASSERT(. == ADDR(.data) + 0x73320, "Wrong size: build/src/game/op/op_2B1720.c.o(.data.opus_callbacks)");
        . = 0x373820 - 0x300500;
        build/src/game/op/op_2B1720.c.o(.data.op_particle_heap)
        ASSERT(. == ADDR(.data) + 0xf3320, "Wrong size: build/src/game/op/op_2B1720.c.o(.data.op_particle_heap)");
        . = 0x3f3820 - 0x300500;
        build/build/cut/data.data_003F3820.s.o(.data)
        . = 0x3f3900 - 0x300500;
        build/src/game/op/op_2CEFF0.c.o(.data.op_tex_sizes)
        ASSERT(. == ADDR(.data) + 0xf3440, "Wrong size: build/src/game/op/op_2CEFF0.c.o(.data.op_tex_sizes)");
        . = 0x3f3940 - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_effect_base)
        ASSERT(. == ADDR(.data) + 0xf3444, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_effect_base)");
        . = 0x3f3944 - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_effect_cursor)
        ASSERT(. == ADDR(.data) + 0xf3448, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_effect_cursor)");
        . = 0x3f3948 - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_effect_end)
        ASSERT(. == ADDR(.data) + 0xf344c, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_effect_end)");
        . = 0x3f394c - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_global_base)
        ASSERT(. == ADDR(.data) + 0xf3450, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_global_base)");
        . = 0x3f3950 - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_global_cursor)
        ASSERT(. == ADDR(.data) + 0xf3454, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_global_cursor)");
        . = 0x3f3954 - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_dma_vif0)
        ASSERT(. == ADDR(.data) + 0xf3458, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_dma_vif0)");
        . = 0x3f3958 - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_dma_vif1)
        ASSERT(. == ADDR(.data) + 0xf345c, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_dma_vif1)");
        . = 0x3f395c - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_dma_gif)
        ASSERT(. == ADDR(.data) + 0xf3460, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_dma_gif)");
        . = 0x3f3960 - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_dma_from_spr)
        ASSERT(. == ADDR(.data) + 0xf3464, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_dma_from_spr)");
        . = 0x3f3964 - 0x300500;
        build/src/game/op/op_2B1E08.c.o(.data.op_dma_to_spr)
        ASSERT(. == ADDR(.data) + 0xf3468, "Wrong size: build/src/game/op/op_2B1E08.c.o(.data.op_dma_to_spr)");
        . = 0x3f3968 - 0x300500;
        build/build/cut/data.data_003F3968.s.o(.data)
        . = 0x3f3a00 - 0x300500;
        build/src/game/op/op_2B1720.c.o(.data.op_effect_packets)
        ASSERT(. == ADDR(.data) + 0x1e3500, "Wrong size: build/src/game/op/op_2B1720.c.o(.data.op_effect_packets)");
        . = 0x4e3a00 - 0x300500;
        build/build/cut/data.data_004E3A00.s.o(.data)
        . = 0x4f3f80 - 0x300500;
        build/src/game/op/op_2B33F8.c.o(.data.op_stack_index)
        ASSERT(. == ADDR(.data) + 0x1f3a81, "Wrong size: build/src/game/op/op_2B33F8.c.o(.data.op_stack_index)");
        . = 0x4f3f81 - 0x300500;
        build/build/cut/data.data_004F3F81.s.o(.data)
        . = 0x4f3fd0 - 0x300500;
        build/src/game/op/op_2B1720.c.o(.data.op_camera_matrix)
        ASSERT(. == ADDR(.data) + 0x1f3b10, "Wrong size: build/src/game/op/op_2B1720.c.o(.data.op_camera_matrix)");
        . = 0x4f4010 - 0x300500;
        build/src/game/op/op_2B1720.c.o(.data.op_screen_matrix)
        ASSERT(. == ADDR(.data) + 0x1f3b50, "Wrong size: build/src/game/op/op_2B1720.c.o(.data.op_screen_matrix)");
        . = 0x4f4050 - 0x300500;
        build/src/game/op/op_2B33F8.c.o(.data.op_view_screen)
        ASSERT(. == ADDR(.data) + 0x1f3b90, "Wrong size: build/src/game/op/op_2B33F8.c.o(.data.op_view_screen)");
        . = 0x4f4090 - 0x300500;
        build/build/cut/data.data_004F4090.s.o(.data)
        . = 0x4f4110 - 0x300500;
        build/src/game/op/op_2B33F8.c.o(.data.op_tail_index)
        ASSERT(. == ADDR(.data) + 0x1f3c11, "Wrong size: build/src/game/op/op_2B33F8.c.o(.data.op_tail_index)");
        . = 0x4f4111 - 0x300500;
        build/build/cut/data.data_004F4111.s.o(.data)
        . = 0x4f4120 - 0x300500;
        build/src/game/op/op_2B4FF8.c.o(.data.op_axis_y)
        ASSERT(. == ADDR(.data) + 0x1f3c30, "Wrong size: build/src/game/op/op_2B4FF8.c.o(.data.op_axis_y)");
        . = 0x4f4130 - 0x300500;
        build/src/game/op/op_2B4FF8.c.o(.data.op_axis_z)
        ASSERT(. == ADDR(.data) + 0x1f3c40, "Wrong size: build/src/game/op/op_2B4FF8.c.o(.data.op_axis_z)");
        . = 0x4f4140 - 0x300500;
        D_004F4140 = . + 0x0;
        build/src/game/op/op_2B6B50.c.o(.data.op_prim_sizes)
        ASSERT(. == ADDR(.data) + 0x1f3c60, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_prim_sizes)");
        . = 0x4f4160 - 0x300500;
        build/build/cut/data.data_004F4160.s.o(.data)
        . = 0x4f4210 - 0x300500;
        build/src/game/op/op_2B6B50.c.o(.data.op_light_colors)
        ASSERT(. == ADDR(.data) + 0x1f3d50, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_light_colors)");
        . = 0x4f4250 - 0x300500;
        build/src/game/op/op_2B6B50.c.o(.data.op_light_markers)
        ASSERT(. == ADDR(.data) + 0x1f3d90, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_light_markers)");
        . = 0x4f4290 - 0x300500;
        build/build/cut/data.data_004F4290.s.o(.data)
        . = 0x4f4310 - 0x300500;
        build/src/game/op/op_2B6B50.c.o(.data.op_light_vec0)
        ASSERT(. == ADDR(.data) + 0x1f3e20, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_light_vec0)");
        . = 0x4f4320 - 0x300500;
        build/build/cut/data.data_004F4320.s.o(.data)
        . = 0x4f4324 - 0x300500;
        build/src/game/op/op_2B6B50.c.o(.data.op_light_angle1)
        ASSERT(. == ADDR(.data) + 0x1f3e28, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_light_angle1)");
        . = 0x4f4328 - 0x300500;
        build/build/cut/data.data_004F4328.s.o(.data)
        . = 0x4f4330 - 0x300500;
        build/src/game/op/op_2B6B50.c.o(.data.op_light_vec1)
        ASSERT(. == ADDR(.data) + 0x1f3e40, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_light_vec1)");
        . = 0x4f4340 - 0x300500;
        build/build/cut/data.data_004F4340.s.o(.data)
        . = 0x4f4344 - 0x300500;
        build/src/game/op/op_2B6B50.c.o(.data.op_light_angle2)
        ASSERT(. == ADDR(.data) + 0x1f3e48, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_light_angle2)");
        . = 0x4f4348 - 0x300500;
        build/build/cut/data.data_004F4348.s.o(.data)
        . = 0x4f4350 - 0x300500;
        build/src/game/op/op_2B6B50.c.o(.data.op_light_vec2)
        ASSERT(. == ADDR(.data) + 0x1f3e60, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_light_vec2)");
        . = 0x4f4360 - 0x300500;
        build/build/cut/data.data_004F4360.s.o(.data)
        . = 0x4f4364 - 0x300500;
        build/src/game/op/op_2B6B50.c.o(.data.op_light_angle3)
        ASSERT(. == ADDR(.data) + 0x1f3e68, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_light_angle3)");
        . = 0x4f4368 - 0x300500;
        build/build/cut/data.data_004F4368.s.o(.data)
        . = 0x4f4370 - 0x300500;
        build/src/game/op/op_2B6B50.c.o(.data.op_light_vec3)
        ASSERT(. == ADDR(.data) + 0x1f3e80, "Wrong size: build/src/game/op/op_2B6B50.c.o(.data.op_light_vec3)");
        . = 0x4f4380 - 0x300500;
        build/build/cut/data.data_004F4380.s.o(.data)
        . = 0x4f45d0 - 0x300500;
        build/src/game/op/op_2CEFF0.c.o(.data.op_psm_sizes)
        ASSERT(. == ADDR(.data) + 0x1f4100, "Wrong size: build/src/game/op/op_2CEFF0.c.o(.data.op_psm_sizes)");
        . = 0x4f4600 - 0x300500;
        build/src/game/op/op_2CEFF0.c.o(.data.op_tim2_formats)
        ASSERT(. == ADDR(.data) + 0x1f4106, "Wrong size: build/src/game/op/op_2CEFF0.c.o(.data.op_tim2_formats)");
        . = 0x4f4606 - 0x300500;
        build/build/cut/data.data_004F4606.s.o(.data)
        . = 0x4f4610 - 0x300500;
        D_004F8000 = . + 0x39f0;
        build/src/game/op/opf_2B0FC0.c.o(.data.op_sine)
        ASSERT(. == ADDR(.data) + 0x1f8110, "Wrong size: build/src/game/op/opf_2B0FC0.c.o(.data.op_sine)");
        . = 0x4f8610 - 0x300500;
        build/build/cut/data.data_004F8610.s.o(.data)
        . = 0x54b780 - 0x300500;
        build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_pos)
        ASSERT(. == ADDR(.data) + 0x24b290, "Wrong size: build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_pos)");
        . = 0x54b790 - 0x300500;
        build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_dir)
        ASSERT(. == ADDR(.data) + 0x24b2a0, "Wrong size: build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_dir)");
        . = 0x54b7a0 - 0x300500;
        build/src/game/op/opu/opu_2A43D8.c.o(.data.op_camera_up)
        ASSERT(. == ADDR(.data) + 0x24b2b0, "Wrong size: build/src/game/op/opu/opu_2A43D8.c.o(.data.op_camera_up)");
        . = 0x54b7b0 - 0x300500;
        build/build/cut/data.data_0054B7B0.s.o(.data)
        . = 0x54b7c0 - 0x300500;
        build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_target)
        ASSERT(. == ADDR(.data) + 0x24b2d0, "Wrong size: build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_target)");
        . = 0x54b7d0 - 0x300500;
        build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_dist)
        ASSERT(. == ADDR(.data) + 0x24b2d4, "Wrong size: build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_dist)");
        . = 0x54b7d4 - 0x300500;
        build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_height)
        ASSERT(. == ADDR(.data) + 0x24b2d8, "Wrong size: build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_height)");
        . = 0x54b7d8 - 0x300500;
        build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_angle)
        ASSERT(. == ADDR(.data) + 0x24b2dc, "Wrong size: build/src/game/op/opu/opu_29A8A8.c.o(.data.op_debug_angle)");
        . = 0x54b7dc - 0x300500;
        build/build/cut/data.data_0054B7DC.s.o(.data)
        . = 0x54b7e0 - 0x300500;
        build/src/game/op/op_2967E8.c.o(.data.op_chr_status)
        ASSERT(. == ADDR(.data) + 0x24d0e0, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_chr_status)");
        . = 0x54d5e0 - 0x300500;
        D_0054D5E0 = . + 0x0;
        build/src/game/op/op_2967E8.c.o(.data.op_active_thread)
        ASSERT(. == ADDR(.data) + 0x24d0e4, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_active_thread)");
        . = 0x54d5e4 - 0x300500;
        build/build/cut/data.data_0054D5E4.s.o(.data)
        . = 0x54d5e8 - 0x300500;
        D_0054D5E8 = . + 0x0;
        D_0054D5EC = . + 0x4;
        g_OpusOverlayPool = . + 0x4;
        build/src/game/op/op_2967E8.c.o(.data.op_pool_pointers)
        ASSERT(. == ADDR(.data) + 0x24d0f0, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_pool_pointers)");
        . = 0x54d5f0 - 0x300500;
        build/build/cut/data.data_0054D5F0.s.o(.data)
        . = 0x54d630 - 0x300500;
        build/src/game/op/op_2967E8.c.o(.data.op_eff_status)
        ASSERT(. == ADDR(.data) + 0x251130, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_eff_status)");
        . = 0x551630 - 0x300500;
        build/src/game/op/op_2967E8.c.o(.data.op_chr_handles)
        ASSERT(. == ADDR(.data) + 0x2514f0, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_chr_handles)");
        . = 0x5519f0 - 0x300500;
        build/src/game/op/op_2967E8.c.o(.data.op_hide_back)
        ASSERT(. == ADDR(.data) + 0x2515e0, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_hide_back)");
        . = 0x551ae0 - 0x300500;
        build/src/game/op/op_2967E8.c.o(.data.op_hide)
        ASSERT(. == ADDR(.data) + 0x2516d0, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_hide)");
        . = 0x551bd0 - 0x300500;
        build/build/cut/data.data_00551BD0.s.o(.data)
        . = 0x551ca8 - 0x300500;
        g_OpPad1State = . + 0x14;
        build/src/game/op/op_2B33F8.c.o(.data.op_pads)
        ASSERT(. == ADDR(.data) + 0x2517d0, "Wrong size: build/src/game/op/op_2B33F8.c.o(.data.op_pads)");
        . = 0x551cd0 - 0x300500;
        build/build/cut/data.data_00551CD0.s.o(.data)
        . = 0x551f00 - 0x300500;
        build/src/game/op/op_2967E8.c.o(.data.op_current_sub)
        ASSERT(. == ADDR(.data) + 0x251a04, "Wrong size: build/src/game/op/op_2967E8.c.o(.data.op_current_sub)");
        . = 0x551f04 - 0x300500;
        build/build/cut/data.data_00551F04.s.o(.data)
        . = 0x561f10 - 0x300500;
        build/src/game/tk/tk_2D25C8.c.o(.data.tk_pad_bits)
        ASSERT(. == ADDR(.data) + 0x261a19, "Wrong size: build/src/game/tk/tk_2D25C8.c.o(.data.tk_pad_bits)");
        . = 0x561f19 - 0x300500;
        build/build/cut/data.data_00561F19.s.o(.data)
        . = 0x561f20 - 0x300500;
        build/src/game/tk/tk_2D25C8.c.o(.data.tk_pad_repeat)
        ASSERT(. == ADDR(.data) + 0x261a28, "Wrong size: build/src/game/tk/tk_2D25C8.c.o(.data.tk_pad_repeat)");
        . = 0x561f28 - 0x300500;
        build/src/game/tk/tk_2D41A8.c.o(.data.tk_sine)
        ASSERT(. == ADDR(.data) + 0x265a28, "Wrong size: build/src/game/tk/tk_2D41A8.c.o(.data.tk_sine)");
        . = 0x565f28 - 0x300500;
        build/src/game/snd/snd_2D7C20.c.o(.data.snd_common_waves)
        ASSERT(. == ADDR(.data) + 0x265a48, "Wrong size: build/src/game/snd/snd_2D7C20.c.o(.data.snd_common_waves)");
        . = 0x565f48 - 0x300500;
        build/build/cut/data.data_00565F48.s.o(.data)
        . = 0x565f50 - 0x300500;
        build/src/game/snd/snd_2D8780.c.o(.data.tk_deci_packet)
        ASSERT(. == ADDR(.data) + 0x265b5c, "Wrong size: build/src/game/snd/snd_2D8780.c.o(.data.tk_deci_packet)");
        . = 0x56605c - 0x300500;
        build/build/cut/data.data_0056605C.s.o(.data)
        . = 0x5660b0 - 0x300500;
        D_005660B0 = . + 0x0;
        build/src/game/tk/tk_2D9188.c.o(.data.iop_hdd_args)
        ASSERT(. == ADDR(.data) + 0x265bb5, "Wrong size: build/src/game/tk/tk_2D9188.c.o(.data.iop_hdd_args)");
        . = 0x5660b5 - 0x300500;
        build/build/cut/data.data_005660B5.s.o(.data)
        . = 0x5660b8 - 0x300500;
        D_005660B8 = . + 0x0;
        build/src/game/tk/tk_2D9188.c.o(.data.iop_pfs_args)
        ASSERT(. == ADDR(.data) + 0x265bc7, "Wrong size: build/src/game/tk/tk_2D9188.c.o(.data.iop_pfs_args)");
        . = 0x5660c7 - 0x300500;
        build/build/cut/data.data_005660C7.s.o(.data)
        . = 0x5660c8 - 0x300500;
        build/src/game/tk/tk_2D9188.c.o(.data.iop_primary)
        ASSERT(. == ADDR(.data) + 0x265c88, "Wrong size: build/src/game/tk/tk_2D9188.c.o(.data.iop_primary)");
        . = 0x566188 - 0x300500;
        build/src/game/tk/tk_2D9188.c.o(.data.iop_secondary)
        ASSERT(. == ADDR(.data) + 0x265ce8, "Wrong size: build/src/game/tk/tk_2D9188.c.o(.data.iop_secondary)");
        . = 0x5661e8 - 0x300500;
        build/build/cut/data.data_005661E8.s.o(.data)
        . = 0x5661f1 - 0x300500;
        build/src/game/tk/tk_2D9188.c.o(.data.iop_reboot)
        ASSERT(. == ADDR(.data) + 0x265cf2, "Wrong size: build/src/game/tk/tk_2D9188.c.o(.data.iop_reboot)");
        . = 0x5661f2 - 0x300500;
        build/build/cut/data.data_005661F2.s.o(.data)
        . = 0x566210 - 0x300500;
        build/src/sdk/libgraph/libgraph.c.o(.data.gs_params)
        ASSERT(. == ADDR(.data) + 0x265d20, "Wrong size: build/src/sdk/libgraph/libgraph.c.o(.data.gs_params)");
        . = 0x566220 - 0x300500;
        build/src/sdk/libgraph/libgraph.c.o(.data.gs_reset_path)
        ASSERT(. == ADDR(.data) + 0x265d40, "Wrong size: build/src/sdk/libgraph/libgraph.c.o(.data.gs_reset_path)");
        . = 0x566240 - 0x300500;
        build/src/sdk/libgraph/libgraph.c.o(.data.gs_unmask)
        ASSERT(. == ADDR(.data) + 0x265d50, "Wrong size: build/src/sdk/libgraph/libgraph.c.o(.data.gs_unmask)");
        . = 0x566250 - 0x300500;
        build/src/sdk/libgraph/libgraph.c.o(.data.dma_channel_regs)
        ASSERT(. == ADDR(.data) + 0x265d78, "Wrong size: build/src/sdk/libgraph/libgraph.c.o(.data.dma_channel_regs)");
        . = 0x566278 - 0x300500;
        build/build/cut/data.data_00566278.s.o(.data)
        . = 0x566290 - 0x300500;
        build/src/sdk/libgraph/libgraph.c.o(.data.dma_channel_enable)
        ASSERT(. == ADDR(.data) + 0x265db8, "Wrong size: build/src/sdk/libgraph/libgraph.c.o(.data.dma_channel_enable)");
        . = 0x5662b8 - 0x300500;
        build/src/sdk/libgraph/libgraph.c.o(.data.dma_sts)
        ASSERT(. == ADDR(.data) + 0x265dc2, "Wrong size: build/src/sdk/libgraph/libgraph.c.o(.data.dma_sts)");
        . = 0x5662c2 - 0x300500;
        build/build/cut/data.data_005662C2.s.o(.data)
        . = 0x5662c8 - 0x300500;
        build/src/sdk/libgraph/libgraph.c.o(.data.dma_std)
        ASSERT(. == ADDR(.data) + 0x265dd2, "Wrong size: build/src/sdk/libgraph/libgraph.c.o(.data.dma_std)");
        . = 0x5662d2 - 0x300500;
        build/build/cut/data.data_005662D2.s.o(.data)
        . = 0x5662d8 - 0x300500;
        build/src/sdk/libgraph/libgraph.c.o(.data.dma_mfd)
        ASSERT(. == ADDR(.data) + 0x265de2, "Wrong size: build/src/sdk/libgraph/libgraph.c.o(.data.dma_mfd)");
        . = 0x5662e2 - 0x300500;
        build/build/cut/data.data_005662E2.s.o(.data)
        . = 0x566300 - 0x300500;
        D_00566300 = . + 0x0;
        build/src/game/platform/ffx_2DCE38.c.o(.data.vu0_sin_coeffs)
        ASSERT(. == ADDR(.data) + 0x265e10, "Wrong size: build/src/game/platform/ffx_2DCE38.c.o(.data.vu0_sin_coeffs)");
        . = 0x566310 - 0x300500;
        build/src/game/platform/ffx_2DCE38.c.o(.data.vif0_reset)
        ASSERT(. == ADDR(.data) + 0x265e30, "Wrong size: build/src/game/platform/ffx_2DCE38.c.o(.data.vif0_reset)");
        . = 0x566330 - 0x300500;
        build/build/cut/data.data_00566330.s.o(.data)
        . = 0x566344 - 0x300500;
        build/src/sdk/libpad/libpad.c.o(.data.pad_debug)
        ASSERT(. == ADDR(.data) + 0x265e48, "Wrong size: build/src/sdk/libpad/libpad.c.o(.data.pad_debug)");
        . = 0x566348 - 0x300500;
        build/src/sdk/libpad/libpad.c.o(.data.pad_state_names)
        ASSERT(. == ADDR(.data) + 0x265e68, "Wrong size: build/src/sdk/libpad/libpad.c.o(.data.pad_state_names)");
        . = 0x566368 - 0x300500;
        build/src/sdk/libpad/libpad.c.o(.data.pad_request_names)
        ASSERT(. == ADDR(.data) + 0x265e78, "Wrong size: build/src/sdk/libpad/libpad.c.o(.data.pad_request_names)");
        . = 0x566378 - 0x300500;
        build/build/cut/data.data_00566378.s.o(.data)
        . = 0x56638c - 0x300500;
        build/src/sdk/libmc/libmc.c.o(.data.mc_sema)
        ASSERT(. == ADDR(.data) + 0x265e90, "Wrong size: build/src/sdk/libmc/libmc.c.o(.data.mc_sema)");
        . = 0x566390 - 0x300500;
        build/build/cut/data.data_00566390.s.o(.data)
        . = 0x5663e0 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_callback_sema)
        ASSERT(. == ADDR(.data) + 0x265ee4, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_callback_sema)");
        . = 0x5663e4 - 0x300500;
        build/build/cut/data.data_005663E4.s.o(.data)
        . = 0x5663e8 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ncmd_sema)
        ASSERT(. == ADDR(.data) + 0x265eec, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ncmd_sema)");
        . = 0x5663ec - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_scmd_sema)
        ASSERT(. == ADDR(.data) + 0x265ef0, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_scmd_sema)");
        . = 0x5663f0 - 0x300500;
        build/build/cut/data.data_005663F0.s.o(.data)
        . = 0x5663f8 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ncmd_bind)
        ASSERT(. == ADDR(.data) + 0x265efc, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ncmd_bind)");
        . = 0x5663fc - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_poweroff)
        ASSERT(. == ADDR(.data) + 0x265f00, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_poweroff)");
        . = 0x566400 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_search_bind)
        ASSERT(. == ADDR(.data) + 0x265f04, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_search_bind)");
        . = 0x566404 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ready_bind)
        ASSERT(. == ADDR(.data) + 0x265f08, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ready_bind)");
        . = 0x566408 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_scmd_bind)
        ASSERT(. == ADDR(.data) + 0x265f0c, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_scmd_bind)");
        . = 0x56640c - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_init_bind)
        ASSERT(. == ADDR(.data) + 0x265f10, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_init_bind)");
        . = 0x566410 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_init_count)
        ASSERT(. == ADDR(.data) + 0x265f14, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_init_count)");
        . = 0x566414 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_func_code)
        ASSERT(. == ADDR(.data) + 0x265f18, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_func_code)");
        . = 0x566418 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_callback_code)
        ASSERT(. == ADDR(.data) + 0x265f1c, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_callback_code)");
        . = 0x56641c - 0x300500;
        build/build/cut/data.data_0056641C.s.o(.data)
        . = 0x566440 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ncmd_reply)
        ASSERT(. == ADDR(.data) + 0x265f48, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ncmd_reply)");
        . = 0x566448 - 0x300500;
        build/build/cut/data.data_00566448.s.o(.data)
        . = 0x5664c0 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_read_request)
        ASSERT(. == ADDR(.data) + 0x265fd8, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_read_request)");
        . = 0x5664d8 - 0x300500;
        build/build/cut/data.data_005664D8.s.o(.data)
        . = 0x5674c0 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_read_completion)
        ASSERT(. == ADDR(.data) + 0x267050, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_read_completion)");
        . = 0x567550 - 0x300500;
        build/build/cut/data.data_00567550.s.o(.data)
        . = 0x567580 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_read_position)
        ASSERT(. == ADDR(.data) + 0x267084, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_read_position)");
        . = 0x567584 - 0x300500;
        build/build/cut/data.data_00567584.s.o(.data)
        . = 0x567590 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ncmd_client)
        ASSERT(. == ADDR(.data) + 0x2670b8, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_ncmd_client)");
        . = 0x5675b8 - 0x300500;
        build/build/cut/data.data_005675B8.s.o(.data)
        . = 0x5675c0 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_scmd_reply)
        ASSERT(. == ADDR(.data) + 0x2670d8, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_scmd_reply)");
        . = 0x5675d8 - 0x300500;
        build/build/cut/data.data_005675D8.s.o(.data)
        . = 0x567a00 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_mmode_word)
        ASSERT(. == ADDR(.data) + 0x267504, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_mmode_word)");
        . = 0x567a04 - 0x300500;
        build/build/cut/data.data_00567A04.s.o(.data)
        . = 0x567e08 - 0x300500;
        build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_scmd_client)
        ASSERT(. == ADDR(.data) + 0x267930, "Wrong size: build/src/sdk/libcdvd/libcdvd.c.o(.data.cd_scmd_client)");
        . = 0x567e30 - 0x300500;
        build/build/cut/data.data_00567E30.s.o(.data)
        . = 0x567e40 - 0x300500;
        build/src/sdk/libipu/libipu_2E2220.c.o(.data.ipu_quant)
        ASSERT(. == ADDR(.data) + 0x267990, "Wrong size: build/src/sdk/libipu/libipu_2E2220.c.o(.data.ipu_quant)");
        . = 0x567e90 - 0x300500;
        build/src/sdk/libipu/libipu_2E2220.c.o(.data.ipu_vq)
        ASSERT(. == ADDR(.data) + 0x2679b0, "Wrong size: build/src/sdk/libipu/libipu_2E2220.c.o(.data.ipu_vq)");
        . = 0x567eb0 - 0x300500;
        build/src/game/platform/ffx_2D9730.c.o(.data.tk_language)
        ASSERT(. == ADDR(.data) + 0x2679b1, "Wrong size: build/src/game/platform/ffx_2D9730.c.o(.data.tk_language)");
        . = 0x567eb1 - 0x300500;
        D_00567EB1 = . + 0x0;
        build/src/game/platform/ffx_2D9730.c.o(.data.ffx_video_mode)
        ASSERT(. == ADDR(.data) + 0x2679b2, "Wrong size: build/src/game/platform/ffx_2D9730.c.o(.data.ffx_video_mode)");
        . = 0x567eb2 - 0x300500;
        build/build/cut/data.data_00567EB2.s.o(.data)
        . = 0x567eb4 - 0x300500;
        build/src/sdk/libgcc/libgcc2.c.o(.data.crt_dtor_cursor)
        ASSERT(. == ADDR(.data) + 0x2679b8, "Wrong size: build/src/sdk/libgcc/libgcc2.c.o(.data.crt_dtor_cursor)");
        . = 0x567eb8 - 0x300500;
        build/src/sdk/newlib/libc/reent/impure.c.o(.data)
        ASSERT(. == ADDR(.data) + 0x267ca8, "Wrong size: build/src/sdk/newlib/libc/reent/impure.c.o(.data)");
        . = 0x5681a8 - 0x300500;
        build/src/sdk/newlib/libc/stdlib/mallocr.c.o(.data)
        ASSERT(. == ADDR(.data) + 0x268100, "Wrong size: build/src/sdk/newlib/libc/stdlib/mallocr.c.o(.data)");
        . = 0x568600 - 0x300500;
        build/src/sdk/newlib/libc/stdlib/environ.c.o(.data)
        ASSERT(. == ADDR(.data) + 0x268108, "Wrong size: build/src/sdk/newlib/libc/stdlib/environ.c.o(.data)");
        . = 0x568608 - 0x300500;
        build/src/sdk/newlib/libc/locale/locale.c.o(.data)
        ASSERT(. == ADDR(.data) + 0x268120, "Wrong size: build/src/sdk/newlib/libc/locale/locale.c.o(.data)");
        . = 0x568620 - 0x300500;
        build/build/cut/data.data_00568620.s.o(.data)
        . = 0x568634 - 0x300500;
        build/src/sdk/libkernl/tty.c.o(.data.sbrk_cursor)
        ASSERT(. == ADDR(.data) + 0x268138, "Wrong size: build/src/sdk/libkernl/tty.c.o(.data.sbrk_cursor)");
        . = 0x568638 - 0x300500;
        build/build/cut/data.data_00568638.s.o(.data)
        . = 0x568da0 - 0x300500;
        build/src/sdk/libkernl/tty_2F9090.c.o(.data.kernel_patch_entries)
        ASSERT(. == ADDR(.data) + 0x2688e0, "Wrong size: build/src/sdk/libkernl/tty_2F9090.c.o(.data.kernel_patch_entries)");
        . = 0x568de0 - 0x300500;
        build/build/cut/data.data_00568DE0.s.o(.data)
        . = 0x568de8 - 0x300500;
        build/src/sdk/libkernl/tty_2F9318.c.o(.data.tty_sink)
        ASSERT(. == ADDR(.data) + 0x2688ec, "Wrong size: build/src/sdk/libkernl/tty_2F9318.c.o(.data.tty_sink)");
        . = 0x568dec - 0x300500;
        build/build/cut/data.data_00568DEC.s.o(.data)
        . = 0x568df8 - 0x300500;
        build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_slot_semas)
        ASSERT(. == ADDR(.data) + 0x268978, "Wrong size: build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_slot_semas)");
        . = 0x568e78 - 0x300500;
        build/build/cut/data.data_00568E78.s.o(.data)
        . = 0x568e7c - 0x300500;
        build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_sema)
        ASSERT(. == ADDR(.data) + 0x268980, "Wrong size: build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_sema)");
        . = 0x568e80 - 0x300500;
        build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_iob_sema)
        ASSERT(. == ADDR(.data) + 0x268984, "Wrong size: build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_iob_sema)");
        . = 0x568e84 - 0x300500;
        build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_slots_sema)
        ASSERT(. == ADDR(.data) + 0x268988, "Wrong size: build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_slots_sema)");
        . = 0x568e88 - 0x300500;
        build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_version)
        ASSERT(. == ADDR(.data) + 0x26898c, "Wrong size: build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.data.fio_version)");
        . = 0x568e8c - 0x300500;
        build/src/sdk/libkernl/libkernl_2FF270.c.o(.data.load_file_bind)
        ASSERT(. == ADDR(.data) + 0x268990, "Wrong size: build/src/sdk/libkernl/libkernl_2FF270.c.o(.data.load_file_bind)");
        . = 0x568e90 - 0x300500;
        build/src/sdk/libkernl/libkernl_2FF270.c.o(.data.load_file_version)
        ASSERT(. == ADDR(.data) + 0x268994, "Wrong size: build/src/sdk/libkernl/libkernl_2FF270.c.o(.data.load_file_version)");
        . = 0x568e94 - 0x300500;
        build/build/cut/data.data_00568E94.s.o(.data)
        g_CdHddAvailable = g_CdMediaNameDvdFile + 9;
        g_TkMenuAbmActive = D_00326438;
        D_0032649c = D_0032649C;
    }
    . = 0x568f00;
    .rodata : SUBALIGN(1) {   /* every piece/table is placed by an explicit `. = ADDR` */
        . = 0x568f00 - 0x568f00;
        build/asm/data/rodata/piece_00568F00.s.o(.rodata)
        . = 0x568fa0 - 0x568f00;
        build/src/game/chr/chr.c.o(.rodata.cjt0)
        . = 0x569180 - 0x568f00;
        build/src/game/chr/chr.c.o(.rodata.cjt1)
        . = 0x5691e0 - 0x568f00;
        build/src/game/chr/chr.c.o(.rodata.cjt2)
        . = 0x569200 - 0x568f00;
        build/asm/data/rodata/piece_00569200.s.o(.rodata)
        . = 0x569350 - 0x568f00;
        build/src/game/chr/chr.c.o(.rodata.cjt3)
        . = 0x569390 - 0x568f00;
        build/asm/data/rodata/piece_00569390.s.o(.rodata)
        . = 0x5694d0 - 0x568f00;
        build/src/game/chr/ch_104718.c.o(.rodata.cjt0)
        . = 0x5694f0 - 0x568f00;
        build/src/game/chr/ch_104718.c.o(.rodata.cjt1)
        . = 0x569510 - 0x568f00;
        build/src/game/chr/ch_104718.c.o(.rodata.cjt2)
        . = 0x569530 - 0x568f00;
        build/asm/data/rodata/piece_00569530.s.o(.rodata)
        . = 0x569570 - 0x568f00;
        build/src/game/chr/ch_106DC8.c.o(.rodata.cjt0)
        . = 0x5695b8 - 0x568f00;
        D_005695B8 = . + 0x0;
        build/src/game/chr/ch_1074A8.c.o(.rodata)
        . = 0x5695c0 - 0x568f00;
        build/asm/data/rodata/piece_005695C0.s.o(.rodata)
        . = 0x569610 - 0x568f00;
        D_00569610 = . + 0x0;
        build/src/game/chr/ch_10AD70.c.o(.rodata)
        . = 0x569618 - 0x568f00;
        build/asm/data/rodata/piece_00569618.s.o(.rodata)
        . = 0x569720 - 0x568f00;
        build/src/game/chr/ch_111B50.c.o(.rodata.cjt0)
        . = 0x569748 - 0x568f00;
        build/asm/data/rodata/piece_00569748.s.o(.rodata)
        . = 0x5697e0 - 0x568f00;
        build/src/game/chr/ch_113FF8.c.o(.rodata.cjt0)
        . = 0x5699d0 - 0x568f00;
        build/src/game/chr/ch_113FF8.c.o(.rodata.cjt1)
        . = 0x5699e8 - 0x568f00;
        build/asm/data/rodata/piece_005699E8.s.o(.rodata)
        . = 0x569a00 - 0x568f00;
        build/src/game/main/sg_117D78.c.o(.rodata.cjt0)
        . = 0x569a30 - 0x568f00;
        build/src/game/main/sg_1194E0.c.o(.rodata.cjt0)
        . = 0x569a48 - 0x568f00;
        build/asm/data/rodata/piece_00569A48.s.o(.rodata)
        . = 0x569c90 - 0x568f00;
        build/src/game/main/mem.c.o(.rodata.cjt0)
        . = 0x569cd0 - 0x568f00;
        build/src/game/main/mem.c.o(.rodata.cjt1)
        . = 0x569ce8 - 0x568f00;
        build/asm/data/rodata/piece_00569CE8.s.o(.rodata)
        . = 0x569fc8 - 0x568f00;
        D_00569FC8 = . + 0x0;
        build/src/game/main/sg_1201B0.c.o(.rodata)
        . = 0x569fd0 - 0x568f00;
        build/asm/data/rodata/piece_00569FD0.s.o(.rodata)
        . = 0x56a440 - 0x568f00;
        build/src/game/atel/atel_126D68.c.o(.rodata.cjt0)
        . = 0x56a460 - 0x568f00;
        build/src/game/atel/atel_126D68.c.o(.rodata.cjt1)
        . = 0x56a480 - 0x568f00;
        build/src/game/atel/atel_12CE80.c.o(.rodata.cjt0)
        . = 0x56a4a0 - 0x568f00;
        build/src/game/atel/atel_12F740.c.o(.rodata.cjt0)
        . = 0x56a4f0 - 0x568f00;
        build/src/game/atel/atel_12F740.c.o(.rodata.cjt1)
        . = 0x56a510 - 0x568f00;
        build/asm/data/rodata/piece_0056A510.s.o(.rodata)
        . = 0x56a7f0 - 0x568f00;
        build/src/game/atel/atel_13A940.c.o(.rodata.cjt0)
        . = 0x56a810 - 0x568f00;
        build/asm/data/rodata/piece_0056A810.s.o(.rodata)
        . = 0x56a890 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt0)
        . = 0x56a8b0 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt1)
        . = 0x56a8d0 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt2)
        . = 0x56a8f0 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt3)
        . = 0x56a910 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt4)
        . = 0x56a930 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt5)
        . = 0x56a960 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt6)
        . = 0x56a980 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt7)
        . = 0x56a9a0 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt8)
        . = 0x56a9d0 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt9)
        . = 0x56a9f0 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt10)
        . = 0x56aa50 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt11)
        . = 0x56aac0 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt12)
        . = 0x56ab10 - 0x568f00;
        build/src/game/atel/atel_13CA80.c.o(.rodata.cjt13)
        . = 0x56ad00 - 0x568f00;
        build/src/game/atel/atel_143BD0.c.o(.rodata.cjt0)
        . = 0x56ad20 - 0x568f00;
        build/src/game/atel/atel_143BD0.c.o(.rodata.cjt1)
        . = 0x56ad38 - 0x568f00;
        build/asm/data/rodata/piece_0056AD38.s.o(.rodata)
        . = 0x56adb0 - 0x568f00;
        build/src/game/atel/atel_145938.c.o(.rodata.cjt0)
        . = 0x56add8 - 0x568f00;
        build/asm/data/rodata/piece_0056ADD8.s.o(.rodata)
        . = 0x56ade0 - 0x568f00;
        build/src/game/atel/atel_145938.c.o(.rodata.cjt1)
        . = 0x56ae00 - 0x568f00;
        build/asm/data/rodata/piece_0056AE00.s.o(.rodata)
        . = 0x56ae10 - 0x568f00;
        build/src/game/atel/atel_145938.c.o(.rodata.cjt2)
        . = 0x56ae28 - 0x568f00;
        build/asm/data/rodata/piece_0056AE28.s.o(.rodata)
        . = 0x56ae30 - 0x568f00;
        build/src/game/atel/atel_145938.c.o(.rodata.cjt3)
        . = 0x56ae70 - 0x568f00;
        build/asm/data/rodata/piece_0056AE70.s.o(.rodata)
        . = 0x56aeb0 - 0x568f00;
        build/src/game/atel/atel_145938.c.o(.rodata.cjt4)
        . = 0x56aed0 - 0x568f00;
        build/src/game/atel/atel_148F40.c.o(.rodata.cjt0)
        . = 0x56aef0 - 0x568f00;
        build/src/game/atel/atel_148F40.c.o(.rodata.cjt1)
        . = 0x56af10 - 0x568f00;
        build/src/game/atel/atel_148F40.c.o(.rodata.cjt2)
        . = 0x56af30 - 0x568f00;
        build/asm/data/rodata/piece_0056AF30.s.o(.rodata)
        . = 0x56af60 - 0x568f00;
        build/src/game/atel/atel_14B260.c.o(.rodata.cjt0)
        . = 0x56af80 - 0x568f00;
        build/src/game/atel/atel_14B260.c.o(.rodata.cjt1)
        . = 0x56af98 - 0x568f00;
        build/asm/data/rodata/piece_0056AF98.s.o(.rodata)
        . = 0x56afd0 - 0x568f00;
        build/src/game/atel/atel_14C3A8.c.o(.rodata.cjt0)
        . = 0x56b0b0 - 0x568f00;
        build/src/game/atel/atel_14D940.c.o(.rodata.cjt0)
        . = 0x56b0d0 - 0x568f00;
        build/asm/data/rodata/piece_0056B0D0.s.o(.rodata)
        . = 0x56b1b0 - 0x568f00;
        build/src/game/atel/atel_14D940.c.o(.rodata.cjt1)
        . = 0x56b1d0 - 0x568f00;
        build/asm/data/rodata/piece_0056B1D0.s.o(.rodata)
        . = 0x56b5e0 - 0x568f00;
        build/src/game/movie/movie_157798.c.o(.rodata.cjt0)
        . = 0x56b778 - 0x568f00;
        build/asm/data/rodata/piece_0056B778.s.o(.rodata)
        . = 0x56b970 - 0x568f00;
        build/src/game/chr/tex_anim.c.o(.rodata.cjt0)
        . = 0x56b988 - 0x568f00;
        build/asm/data/rodata/piece_0056B988.s.o(.rodata)
        . = 0x56b990 - 0x568f00;
        build/src/game/chr/tex_anim.c.o(.rodata.cjt1)
        . = 0x56b9b0 - 0x568f00;
        build/asm/data/rodata/piece_0056B9B0.s.o(.rodata)
        . = 0x56b9c0 - 0x568f00;
        build/src/game/chr/tex_anim_old.c.o(.rodata.cjt0)
        . = 0x56b9e0 - 0x568f00;
        build/src/game/chr/tex_anim_old.c.o(.rodata.cjt1)
        . = 0x56ba00 - 0x568f00;
        build/src/game/libmscd.c.o(.rodata.cjt0)
        . = 0x56ba20 - 0x568f00;
        build/src/game/libmscd.c.o(.rodata.cjt1)
        . = 0x56ba40 - 0x568f00;
        build/src/game/libmscd.c.o(.rodata.cjt2)
        . = 0x56ba60 - 0x568f00;
        build/src/game/libmscd.c.o(.rodata.cjt3)
        . = 0x56ba80 - 0x568f00;
        build/src/game/libmscd.c.o(.rodata.cjt4)
        . = 0x56baa0 - 0x568f00;
        build/src/game/libmscd.c.o(.rodata.cjt5)
        . = 0x56bac0 - 0x568f00;
        build/src/game/libmscd.c.o(.rodata.cjt6)
        . = 0x56bae0 - 0x568f00;
        build/src/game/libmscd.c.o(.rodata.cjt7)
        . = 0x56bb00 - 0x568f00;
        build/src/game/libmscd.c.o(.rodata.cjt8)
        . = 0x56bb20 - 0x568f00;
        build/asm/data/rodata/piece_0056BB20.s.o(.rodata)
        . = 0x56bfb0 - 0x568f00;
        build/src/game/hddcopy.c.o(.rodata.cjt0)
        . = 0x56bfd0 - 0x568f00;
        build/asm/data/rodata/piece_0056BFD0.s.o(.rodata)
        . = 0x56c040 - 0x568f00;
        build/src/game/menu/to/to_1691C8.c.o(.rodata.cjt0)
        . = 0x56c060 - 0x568f00;
        build/src/game/menu/to/to_1691C8.c.o(.rodata.cjt1)
        . = 0x56c080 - 0x568f00;
        build/src/game/menu/to/to_1691C8.c.o(.rodata.cjt2)
        . = 0x56c0a0 - 0x568f00;
        build/src/game/menu/to/to_1691C8.c.o(.rodata.cjt3)
        . = 0x56c118 - 0x568f00;
        build/asm/data/rodata/piece_0056C118.s.o(.rodata)
        . = 0x56c160 - 0x568f00;
        build/src/game/menu/to/to_1691C8.c.o(.rodata.cjt4)
        . = 0x56c178 - 0x568f00;
        build/asm/data/rodata/piece_0056C178.s.o(.rodata)
        . = 0x56c1e0 - 0x568f00;
        build/src/game/yi/yi_171EF0.c.o(.rodata.cjt0)
        . = 0x56c238 - 0x568f00;
        build/asm/data/rodata/piece_0056C238.s.o(.rodata)
        . = 0x56c320 - 0x568f00;
        D_0056C320 = . + 0x0;
        D_0056C330 = . + 0x10;
        D_0056C334 = . + 0x14;
        build/src/game/yi/yirender_174FF8.c.o(.rodata)
        . = 0x56c338 - 0x568f00;
        build/asm/data/rodata/piece_0056C338.s.o(.rodata)
        . = 0x56c420 - 0x568f00;
        build/src/game/yi/yi_17A9C0.c.o(.rodata.cjt0)
        . = 0x56c448 - 0x568f00;
        D_0056C448 = . + 0x0;
        g_YiSwizzleWidthErrorMsg = . + 0x8;
        build/src/game/yi/yi_17A9C0.c.o(.rodata)
        . = 0x56c470 - 0x568f00;
        build/src/game/yi/yi_17A9C0.c.o(.rodata.cjt1)
        . = 0x56c530 - 0x568f00;
        build/src/game/yi/yi_17A9C0.c.o(.rodata.cjt2)
        . = 0x56c5f0 - 0x568f00;
        build/src/game/yi/yi_17A9C0.c.o(.rodata.cjt3)
        . = 0x56c6a8 - 0x568f00;
        build/asm/data/rodata/piece_0056C6A8.s.o(.rodata)
        . = 0x56c840 - 0x568f00;
        build/src/game/yi/yiimage_17DC98.c.o(.rodata.cjt0)
        . = 0x56c860 - 0x568f00;
        build/src/game/yi/yiimage_17DC98.c.o(.rodata.cjt1)
        . = 0x56c8c0 - 0x568f00;
        build/src/game/yi/yiimage_17DC98.c.o(.rodata.cjt2)
        . = 0x56c928 - 0x568f00;
        build/asm/data/rodata/piece_0056C928.s.o(.rodata)
        . = 0x56c9b0 - 0x568f00;
        build/src/game/yi/yiimage_17DC98.c.o(.rodata.cjt3)
        . = 0x56ca08 - 0x568f00;
        build/asm/data/rodata/piece_0056CA08.s.o(.rodata)
        . = 0x56ca20 - 0x568f00;
        build/src/game/yi/yiimage_17DC98.c.o(.rodata.cjt4)
        . = 0x56ca78 - 0x568f00;
        build/asm/data/rodata/piece_0056CA78.s.o(.rodata)
        . = 0x56cde0 - 0x568f00;
        build/src/game/yi/yi_180B70.c.o(.rodata.cjt0)
        . = 0x56cf64 - 0x568f00;
        build/asm/data/rodata/piece_0056CF64.s.o(.rodata)
        . = 0x56cff0 - 0x568f00;
        build/src/game/yi/yi_184EA0.c.o(.rodata.cjt0)
        . = 0x56d040 - 0x568f00;
        build/src/game/yi/yi_184EA0.c.o(.rodata.cjt1)
        . = 0x56d0a0 - 0x568f00;
        build/src/game/yi/yi_184EA0.c.o(.rodata.cjt2)
        . = 0x56d100 - 0x568f00;
        D_0056D100 = . + 0x0;
        D_0056D108 = . + 0x8;
        D_0056D110 = . + 0x10;
        build/src/game/yi/yi_187260.c.o(.rodata)
        . = 0x56d120 - 0x568f00;
        build/src/game/yi/yi_187260.c.o(.rodata.cjt0)
        . = 0x56d140 - 0x568f00;
        build/asm/data/rodata/piece_0056D140.s.o(.rodata)
        . = 0x56d150 - 0x568f00;
        D_0056D150 = . + 0x0;
        D_0056D158 = . + 0x8;
        D_0056D160 = . + 0x10;
        D_0056D168 = . + 0x18;
        D_0056D170 = . + 0x20;
        D_0056D178 = . + 0x28;
        D_0056D180 = . + 0x30;
        D_0056D188 = . + 0x38;
        build/src/game/yi/yi_188D98.c.o(.rodata)
        . = 0x56d190 - 0x568f00;
        build/asm/data/rodata/piece_0056D190.s.o(.rodata)
        . = 0x56d1b0 - 0x568f00;
        build/src/game/yi/yi_18B680.c.o(.rodata.cjt0)
        . = 0x56d1d0 - 0x568f00;
        build/asm/data/rodata/piece_0056D1D0.s.o(.rodata)
        . = 0x56d2a0 - 0x568f00;
        build/src/game/yi/yi_18B680.c.o(.rodata.cjt1)
        . = 0x56d310 - 0x568f00;
        build/src/game/yi/yi_18B680.c.o(.rodata.cjt2)
        . = 0x56d378 - 0x568f00;
        build/asm/data/rodata/piece_0056D378.s.o(.rodata)
        . = 0x56d8a0 - 0x568f00;
        build/src/game/rc/bg/rcbgMain.c.o(.rodata.cjt0)
        . = 0x56d8d0 - 0x568f00;
        build/asm/data/rodata/piece_0056D8D0.s.o(.rodata)
        . = 0x56d9e0 - 0x568f00;
        D_0056D9E0 = . + 0x0;
        D_0056DA20 = . + 0x40;
        D_0056DA40 = . + 0x60;
        build/src/game/rc/bg/rcbgGuide.c.o(.rodata)
        . = 0x56da48 - 0x568f00;
        build/asm/data/rodata/piece_0056DA48.s.o(.rodata)
        . = 0x56da70 - 0x568f00;
        build/src/game/rc/bg/rcbgGuide.c.o(.rodata.cjt0)
        . = 0x56da88 - 0x568f00;
        build/asm/data/rodata/piece_0056DA88.s.o(.rodata)
        . = 0x56db80 - 0x568f00;
        build/src/game/rc/bg/rcbgFP.c.o(.rodata.cjt0)
        . = 0x56db98 - 0x568f00;
        build/asm/data/rodata/piece_0056DB98.s.o(.rodata)
        . = 0x56dc70 - 0x568f00;
        build/src/game/rc/dt/rcdtRsd2.c.o(.rodata.cjt0)
        . = 0x56dc88 - 0x568f00;
        build/asm/data/rodata/piece_0056DC88.s.o(.rodata)
        . = 0x56dd40 - 0x568f00;
        build/src/game/rc/dt/rcdtRsd2.c.o(.rodata.cjt1)
        . = 0x56dd88 - 0x568f00;
        build/asm/data/rodata/piece_0056DD88.s.o(.rodata)
        . = 0x56de08 - 0x568f00;
        D_0056DE08 = . + 0x0;
        D_0056DE10 = . + 0x8;
        D_0056DE18 = . + 0x10;
        build/src/game/rc/rcef_1A21E0.c.o(.rodata)
        . = 0x56de20 - 0x568f00;
        build/asm/data/rodata/piece_0056DE20.s.o(.rodata)
        . = 0x56de80 - 0x568f00;
        build/src/game/battle/ms_1A56F8.c.o(.rodata.cjt0)
        . = 0x56ded0 - 0x568f00;
        build/src/game/battle/ms_1A56F8.c.o(.rodata.cjt1)
        . = 0x56dee8 - 0x568f00;
        build/asm/data/rodata/piece_0056DEE8.s.o(.rodata)
        . = 0x56df10 - 0x568f00;
        build/src/game/battle/ms_1A56F8.c.o(.rodata.cjt2)
        . = 0x56df30 - 0x568f00;
        build/src/game/battle/ms_1A56F8.c.o(.rodata.cjt3)
        . = 0x56df58 - 0x568f00;
        D_0056DF58 = . + 0x0;
        D_0056DF60 = . + 0x8;
        D_0056DF68 = . + 0x10;
        D_0056DF70 = . + 0x18;
        D_0056DF78 = . + 0x20;
        build/src/game/battle/ms_1A56F8.c.o(.rodata)
        . = 0x56df80 - 0x568f00;
        build/asm/data/rodata/piece_0056DF80.s.o(.rodata)
        . = 0x56e000 - 0x568f00;
        build/src/game/battle/ms_1ACFD8.c.o(.rodata.cjt0)
        . = 0x56e020 - 0x568f00;
        build/asm/data/rodata/piece_0056E020.s.o(.rodata)
        . = 0x56e150 - 0x568f00;
        build/src/game/battle/ms_1ACFD8.c.o(.rodata.cjt1)
        . = 0x56e170 - 0x568f00;
        build/asm/data/rodata/piece_0056E170.s.o(.rodata)
        . = 0x56e1c0 - 0x568f00;
        build/src/game/battle/ms_1ACFD8.c.o(.rodata.cjt2)
        . = 0x56e1e0 - 0x568f00;
        build/src/game/battle/ms_1AF9E8.c.o(.rodata.cjt0)
        . = 0x56e230 - 0x568f00;
        build/asm/data/rodata/piece_0056E230.s.o(.rodata)
        . = 0x56e270 - 0x568f00;
        build/src/game/battle/ms_1AF9E8.c.o(.rodata.cjt1)
        . = 0x56e2a0 - 0x568f00;
        build/asm/data/rodata/piece_0056E2A0.s.o(.rodata)
        . = 0x56e2d0 - 0x568f00;
        build/src/game/battle/ms_1B15C8.c.o(.rodata.cjt0)
        . = 0x56e300 - 0x568f00;
        build/src/game/battle/ms_1B3388.c.o(.rodata.cjt0)
        . = 0x56e340 - 0x568f00;
        build/src/game/battle/ms_1B3388.c.o(.rodata.cjt1)
        . = 0x56e370 - 0x568f00;
        build/asm/data/rodata/piece_0056E370.s.o(.rodata)
        . = 0x56e380 - 0x568f00;
        build/src/game/battle/ms_1B72F0.c.o(.rodata.cjt0)
        . = 0x56e3c0 - 0x568f00;
        build/src/game/battle/ms_1B72F0.c.o(.rodata.cjt1)
        . = 0x56e430 - 0x568f00;
        build/asm/data/rodata/piece_0056E430.s.o(.rodata)
        . = 0x56e450 - 0x568f00;
        build/src/game/battle/ms_1B89D8.c.o(.rodata.cjt0)
        . = 0x56e490 - 0x568f00;
        build/src/game/battle/ms_1B89D8.c.o(.rodata.cjt1)
        . = 0x56e4d0 - 0x568f00;
        build/src/game/battle/ms_1BB380.c.o(.rodata.cjt0)
        . = 0x56e500 - 0x568f00;
        build/asm/data/rodata/piece_0056E500.s.o(.rodata)
        . = 0x56e550 - 0x568f00;
        build/src/game/battle/ms_1BC440.c.o(.rodata.cjt0)
        . = 0x56e5b0 - 0x568f00;
        build/src/game/battle/ms_1C0C98.c.o(.rodata.cjt0)
        . = 0x56e5e0 - 0x568f00;
        build/src/game/battle/ms_1C0C98.c.o(.rodata.cjt1)
        . = 0x56e640 - 0x568f00;
        build/src/game/battle/ms_1C0C98.c.o(.rodata.cjt2)
        . = 0x56e660 - 0x568f00;
        build/src/game/battle/ms_1C0C98.c.o(.rodata.cjt3)
        . = 0x56e680 - 0x568f00;
        build/src/game/battle/ms_1C5E90.c.o(.rodata.cjt0)
        . = 0x56e6c0 - 0x568f00;
        build/src/game/battle/ms_1C8C80.c.o(.rodata.cjt0)
        . = 0x56e740 - 0x568f00;
        build/src/game/battle/ms_1C8C80.c.o(.rodata.cjt1)
        . = 0x56e760 - 0x568f00;
        build/src/game/battle/ms_1C8C80.c.o(.rodata.cjt2)
        . = 0x56e780 - 0x568f00;
        build/asm/data/rodata/piece_0056E780.s.o(.rodata)
        . = 0x56e7a0 - 0x568f00;
        build/src/game/battle/ms_1C8C80.c.o(.rodata.cjt3)
        . = 0x56e7b8 - 0x568f00;
        build/asm/data/rodata/piece_0056E7B8.s.o(.rodata)
        . = 0x56e8b0 - 0x568f00;
        build/src/game/battle/ms_1CCC10.c.o(.rodata.cjt0)
        . = 0x56e8f0 - 0x568f00;
        build/asm/data/rodata/piece_0056E8F0.s.o(.rodata)
        . = 0x56e910 - 0x568f00;
        build/src/game/battle/ms_1CCC10.c.o(.rodata.cjt1)
        . = 0x56e930 - 0x568f00;
        build/asm/data/rodata/piece_0056E930.s.o(.rodata)
        . = 0x56e980 - 0x568f00;
        build/src/game/battle/ms_1CE8E0.c.o(.rodata.cjt0)
        . = 0x56e9f0 - 0x568f00;
        build/src/game/battle/ms_1CE8E0.c.o(.rodata.cjt1)
        . = 0x56ea20 - 0x568f00;
        build/src/game/battle/ms_1D00D8.c.o(.rodata.cjt0)
        . = 0x56ea98 - 0x568f00;
        D_0056EA98 = . + 0x0;
        build/src/game/battle/ms_1D00D8.c.o(.rodata)
        . = 0x56eaa0 - 0x568f00;
        build/src/game/battle/ms_1D00D8.c.o(.rodata.cjt1)
        . = 0x56eac0 - 0x568f00;
        build/src/game/battle/ms_1D27C0.c.o(.rodata.cjt0)
        . = 0x56eaf8 - 0x568f00;
        D_0056EAF8 = . + 0x0;
        D_0056EB00 = . + 0x8;
        D_0056EB08 = . + 0x10;
        D_0056EB10 = . + 0x18;
        build/src/game/battle/ms_1D27C0.c.o(.rodata)
        . = 0x56eb20 - 0x568f00;
        build/src/game/battle/ms_1D27C0.c.o(.rodata.cjt1)
        . = 0x56eb70 - 0x568f00;
        build/src/game/battle/ms_1D48D0.c.o(.rodata.cjt0)
        . = 0x56f0e0 - 0x568f00;
        build/src/game/battle/ms_1D48D0.c.o(.rodata.cjt1)
        . = 0x56f650 - 0x568f00;
        build/src/game/battle/ms_1D48D0.c.o(.rodata.cjt2)
        . = 0x56f680 - 0x568f00;
        build/src/game/battle/ms_1D48D0.c.o(.rodata.cjt3)
        . = 0x56f6a8 - 0x568f00;
        build/asm/data/rodata/piece_0056F6A8.s.o(.rodata)
        . = 0x56f6c0 - 0x568f00;
        D_0056F6C0 = . + 0x0;
        D_0056F6C8 = . + 0x8;
        D_0056F6D0 = . + 0x10;
        D_0056F6D8 = . + 0x18;
        D_0056F6E0 = . + 0x20;
        D_0056F6E8 = . + 0x28;
        D_0056F6F0 = . + 0x30;
        D_0056F6F8 = . + 0x38;
        D_0056F700 = . + 0x40;
        build/src/game/battle/ms_1D8C28.c.o(.rodata)
        . = 0x56f710 - 0x568f00;
        build/asm/data/rodata/piece_0056F710.s.o(.rodata)
        . = 0x56f720 - 0x568f00;
        build/src/game/battle/ms_1DBB50.c.o(.rodata.cjt0)
        . = 0x56f770 - 0x568f00;
        build/src/game/battle/ms_1DBB50.c.o(.rodata.cjt1)
        . = 0x56f7b8 - 0x568f00;
        build/asm/data/rodata/piece_0056F7B8.s.o(.rodata)
        . = 0x56f7e8 - 0x568f00;
        D_0056F7E8 = . + 0x0;
        D_0056F7F0 = . + 0x8;
        build/src/game/battle/ms_1DFC50.c.o(.rodata)
        . = 0x56f7f8 - 0x568f00;
        build/asm/data/rodata/piece_0056F7F8.s.o(.rodata)
        . = 0x56f810 - 0x568f00;
        build/src/game/battle/ms_1E08F0.c.o(.rodata.cjt0)
        . = 0x56f840 - 0x568f00;
        build/src/game/battle/ms_1E08F0.c.o(.rodata.cjt1)
        . = 0x56f890 - 0x568f00;
        build/src/game/battle/ms_1E08F0.c.o(.rodata.cjt2)
        . = 0x56f8b0 - 0x568f00;
        build/src/game/battle/ms_1E08F0.c.o(.rodata.cjt3)
        . = 0x56f8d0 - 0x568f00;
        build/asm/data/rodata/piece_0056F8D0.s.o(.rodata)
        . = 0x56f8d8 - 0x568f00;
        D_0056F8D8 = . + 0x0;
        build/src/game/battle/ms_1E2360.c.o(.rodata)
        . = 0x56f8e0 - 0x568f00;
        build/src/game/battle/ms_1E2360.c.o(.rodata.cjt0)
        . = 0x56f9b0 - 0x568f00;
        build/src/game/battle/ms_1E4CD0.c.o(.rodata.cjt0)
        . = 0x56f9f0 - 0x568f00;
        build/asm/data/rodata/piece_0056F9F0.s.o(.rodata)
        . = 0x56fa00 - 0x568f00;
        build/src/game/battle/ms_1E4CD0.c.o(.rodata.cjt1)
        . = 0x56fa20 - 0x568f00;
        build/asm/data/rodata/piece_0056FA20.s.o(.rodata)
        . = 0x56fbe0 - 0x568f00;
        build/src/game/battle/ms_1E7AF0.c.o(.rodata.cjt0)
        . = 0x56fc20 - 0x568f00;
        build/src/game/battle/ms_1E7AF0.c.o(.rodata.cjt1)
        . = 0x56fc40 - 0x568f00;
        build/src/game/battle/ms_1E7AF0.c.o(.rodata.cjt2)
        . = 0x56fc60 - 0x568f00;
        build/src/game/battle/ms_1E7AF0.c.o(.rodata.cjt3)
        . = 0x56fc80 - 0x568f00;
        build/src/game/battle/ms_1E7AF0.c.o(.rodata.cjt4)
        . = 0x56fc98 - 0x568f00;
        build/asm/data/rodata/piece_0056FC98.s.o(.rodata)
        . = 0x56fd70 - 0x568f00;
        build/src/game/battle/battle_1EA000.c.o(.rodata.cjt0)
        . = 0x56fde0 - 0x568f00;
        build/src/game/battle/battle_1EA000.c.o(.rodata.cjt1)
        . = 0x56fe48 - 0x568f00;
        build/asm/data/rodata/piece_0056FE48.s.o(.rodata)
        . = 0x56feb0 - 0x568f00;
        build/src/game/menu/menu_1F4818.c.o(.rodata.cjt0)
        . = 0x56ff20 - 0x568f00;
        build/src/game/menu/menu_1F4818.c.o(.rodata.cjt1)
        . = 0x56ff90 - 0x568f00;
        build/asm/data/rodata/piece_0056FF90.s.o(.rodata)
        . = 0x5700d0 - 0x568f00;
        build/src/game/menu/to/to_2021E8.c.o(.rodata.cjt0)
        . = 0x570160 - 0x568f00;
        build/src/game/menu/to/to_2021E8.c.o(.rodata.cjt1)
        . = 0x570220 - 0x568f00;
        build/src/game/menu/to/to_2021E8.c.o(.rodata.cjt2)
        . = 0x570250 - 0x568f00;
        build/src/game/menu/to/to_2021E8.c.o(.rodata.cjt3)
        . = 0x570280 - 0x568f00;
        build/src/game/menu/to/to_2021E8.c.o(.rodata.cjt4)
        . = 0x5702d0 - 0x568f00;
        build/asm/data/rodata/piece_005702D0.s.o(.rodata)
        . = 0x5702f0 - 0x568f00;
        build/src/game/menu/to/to_204080.c.o(.rodata.cjt0)
        . = 0x570340 - 0x568f00;
        build/asm/data/rodata/piece_00570340.s.o(.rodata)
        . = 0x570840 - 0x568f00;
        build/src/game/menu/to/to_209460.c.o(.rodata.cjt0)
        . = 0x570860 - 0x568f00;
        build/src/game/menu/to/to_209460.c.o(.rodata.cjt1)
        . = 0x570880 - 0x568f00;
        build/src/game/menu/to/to_209460.c.o(.rodata.cjt2)
        . = 0x5708a0 - 0x568f00;
        build/asm/data/rodata/piece_005708A0.s.o(.rodata)
        . = 0x5708c0 - 0x568f00;
        build/src/game/menu/to/to_209460.c.o(.rodata.cjt3)
        . = 0x570940 - 0x568f00;
        build/src/game/menu/to/to_209460.c.o(.rodata.cjt4)
        . = 0x570960 - 0x568f00;
        build/src/game/menu/to/to_20C188.c.o(.rodata.cjt0)
        . = 0x570980 - 0x568f00;
        build/src/game/menu/to/to_20C188.c.o(.rodata.cjt1)
        . = 0x570a38 - 0x568f00;
        build/asm/data/rodata/piece_00570A38.s.o(.rodata)
        . = 0x570a80 - 0x568f00;
        build/src/game/menu/tk/tk_20EC90.c.o(.rodata.cjt0)
        . = 0x570aa0 - 0x568f00;
        build/src/game/menu/tk/tk_20EC90.c.o(.rodata.cjt1)
        . = 0x570ad0 - 0x568f00;
        build/src/game/menu/to/to_210340.c.o(.rodata.cjt0)
        . = 0x570b30 - 0x568f00;
        build/src/game/menu/to/to_210340.c.o(.rodata.cjt1)
        . = 0x570b90 - 0x568f00;
        build/asm/data/rodata/piece_00570B90.s.o(.rodata)
        . = 0x570c50 - 0x568f00;
        build/src/game/menu/to/to_210340.c.o(.rodata.cjt2)
        . = 0x570c90 - 0x568f00;
        build/asm/data/rodata/piece_00570C90.s.o(.rodata)
        . = 0x570d30 - 0x568f00;
        build/src/game/menu/to/to_214650.c.o(.rodata.cjt0)
        . = 0x570d50 - 0x568f00;
        build/src/game/menu/to/to_214650.c.o(.rodata.cjt1)
        . = 0x570d90 - 0x568f00;
        build/src/game/menu/to/to_214650.c.o(.rodata.cjt2)
        . = 0x570dd8 - 0x568f00;
        build/asm/data/rodata/piece_00570DD8.s.o(.rodata)
        . = 0x570f20 - 0x568f00;
        build/src/game/menu/to/to_218A78.c.o(.rodata.cjt0)
        . = 0x570f50 - 0x568f00;
        build/src/game/menu/to/to_218A78.c.o(.rodata.cjt1)
        . = 0x570f78 - 0x568f00;
        build/asm/data/rodata/piece_00570F78.s.o(.rodata)
        . = 0x570fb0 - 0x568f00;
        build/src/game/menu/to/to_218A78.c.o(.rodata.cjt2)
        . = 0x570fe0 - 0x568f00;
        build/src/game/menu/to/to_218A78.c.o(.rodata.cjt3)
        . = 0x571010 - 0x568f00;
        build/asm/data/rodata/piece_00571010.s.o(.rodata)
        . = 0x571030 - 0x568f00;
        build/src/game/menu/to/to_218A78.c.o(.rodata.cjt4)
        . = 0x571060 - 0x568f00;
        build/src/game/menu/to/to_218A78.c.o(.rodata.cjt5)
        . = 0x571090 - 0x568f00;
        build/asm/data/rodata/piece_00571090.s.o(.rodata)
        . = 0x5710e0 - 0x568f00;
        build/src/game/menu/to/to_218A78.c.o(.rodata.cjt6)
        . = 0x571110 - 0x568f00;
        build/src/game/menu/to/to_218A78.c.o(.rodata.cjt7)
        . = 0x571138 - 0x568f00;
        build/asm/data/rodata/piece_00571138.s.o(.rodata)
        . = 0x571168 - 0x568f00;
        D_00571168 = . + 0x0;
        D_00571170 = . + 0x8;
        build/src/game/menu/to/to_21D048.c.o(.rodata)
        . = 0x571178 - 0x568f00;
        build/asm/data/rodata/piece_00571178.s.o(.rodata)
        . = 0x5711a0 - 0x568f00;
        build/src/game/menu/tk/tk_220F30.c.o(.rodata.cjt0)
        . = 0x5711b8 - 0x568f00;
        build/asm/data/rodata/piece_005711B8.s.o(.rodata)
        . = 0x5711d0 - 0x568f00;
        build/src/game/menu/tk/tk_220F30.c.o(.rodata.cjt1)
        . = 0x571280 - 0x568f00;
        build/asm/data/rodata/piece_00571280.s.o(.rodata)
        . = 0x571290 - 0x568f00;
        build/src/game/menu/tk/tk_220F30.c.o(.rodata.cjt2)
        . = 0x5712b0 - 0x568f00;
        build/src/game/menu/tk/tk_220F30.c.o(.rodata.cjt3)
        . = 0x5712c8 - 0x568f00;
        build/asm/data/rodata/piece_005712C8.s.o(.rodata)
        . = 0x5712f0 - 0x568f00;
        build/src/game/menu/to/to_224430.c.o(.rodata.cjt0)
        . = 0x571320 - 0x568f00;
        build/src/game/menu/tk/tk_224930.c.o(.rodata.cjt0)
        . = 0x571378 - 0x568f00;
        build/asm/data/rodata/piece_00571378.s.o(.rodata)
        . = 0x571420 - 0x568f00;
        build/src/game/menu/tk/tk_227C88.c.o(.rodata.cjt0)
        . = 0x571470 - 0x568f00;
        build/asm/data/rodata/piece_00571470.s.o(.rodata)
        . = 0x5717e0 - 0x568f00;
        build/src/game/menu/tk/tk_228B08.c.o(.rodata.cjt0)
        . = 0x571830 - 0x568f00;
        build/asm/data/rodata/piece_00571830.s.o(.rodata)
        . = 0x571840 - 0x568f00;
        build/src/game/menu/tk/tk_228B08.c.o(.rodata.cjt1)
        . = 0x571860 - 0x568f00;
        build/asm/data/rodata/piece_00571860.s.o(.rodata)
        . = 0x5718b0 - 0x568f00;
        build/src/game/menu/tk/tk_22B9F8.c.o(.rodata.cjt0)
        . = 0x5718e0 - 0x568f00;
        build/asm/data/rodata/piece_005718E0.s.o(.rodata)
        . = 0x571930 - 0x568f00;
        build/src/game/menu/tk/tk_22B9F8.c.o(.rodata.cjt1)
        . = 0x5719b0 - 0x568f00;
        build/asm/data/rodata/piece_005719B0.s.o(.rodata)
        . = 0x571b20 - 0x568f00;
        build/src/game/menu/tk/tk_22CE70.c.o(.rodata.cjt0)
        . = 0x571b68 - 0x568f00;
        build/asm/data/rodata/piece_00571B68.s.o(.rodata)
        . = 0x571b80 - 0x568f00;
        build/src/game/menu/tk/tk_22CE70.c.o(.rodata.cjt1)
        . = 0x571bb0 - 0x568f00;
        build/asm/data/rodata/piece_00571BB0.s.o(.rodata)
        . = 0x571c20 - 0x568f00;
        build/src/game/menu/tk/tk_22CE70.c.o(.rodata.cjt2)
        . = 0x571cb8 - 0x568f00;
        build/asm/data/rodata/piece_00571CB8.s.o(.rodata)
        . = 0x571cc0 - 0x568f00;
        build/src/game/menu/tk/tk_22CE70.c.o(.rodata.cjt3)
        . = 0x571ce0 - 0x568f00;
        build/asm/data/rodata/piece_00571CE0.s.o(.rodata)
        . = 0x571d70 - 0x568f00;
        build/src/game/menu/tk/tk_22FB30.c.o(.rodata.cjt0)
        . = 0x571dc0 - 0x568f00;
        build/src/game/menu/tk/tk_22FB30.c.o(.rodata.cjt1)
        . = 0x571e00 - 0x568f00;
        build/asm/data/rodata/piece_00571E00.s.o(.rodata)
        . = 0x571e50 - 0x568f00;
        build/src/game/menu/tk/tk_22FB30.c.o(.rodata.cjt2)
        . = 0x571e90 - 0x568f00;
        build/asm/data/rodata/piece_00571E90.s.o(.rodata)
        . = 0x571ff0 - 0x568f00;
        build/src/game/menu/tk/tk_2315E8.c.o(.rodata.cjt0)
        . = 0x572030 - 0x568f00;
        build/src/game/menu/tk/tk_2315E8.c.o(.rodata.cjt1)
        . = 0x572050 - 0x568f00;
        build/src/game/menu/tk/tk_2315E8.c.o(.rodata.cjt2)
        . = 0x572068 - 0x568f00;
        build/asm/data/rodata/piece_00572068.s.o(.rodata)
        . = 0x5721c0 - 0x568f00;
        build/src/game/menu/tk/tk_232C88.c.o(.rodata.cjt0)
        . = 0x5721f0 - 0x568f00;
        build/src/game/menu/tk/tk_232C88.c.o(.rodata.cjt1)
        . = 0x572210 - 0x568f00;
        build/asm/data/rodata/piece_00572210.s.o(.rodata)
        . = 0x572340 - 0x568f00;
        build/src/game/menu/tk/tk_234A30.c.o(.rodata.cjt0)
        . = 0x572370 - 0x568f00;
        g_TkMenuConfigSeqScene4 = . + 0x0;
        g_TkMenuConfigSeqScene17 = . + 0x8;
        build/src/game/menu/tk/tk_234A30.c.o(.rodata)
        . = 0x572380 - 0x568f00;
        build/src/game/menu/menu_235C38.c.o(.rodata.cjt0)
        . = 0x5723a0 - 0x568f00;
        build/src/game/menu/menu_235C38.c.o(.rodata.cjt1)
        . = 0x5723c0 - 0x568f00;
        build/asm/data/rodata/piece_005723C0.s.o(.rodata)
        . = 0x5723d0 - 0x568f00;
        build/src/game/menu/to/to_2362B8.c.o(.rodata.cjt0)
        . = 0x572420 - 0x568f00;
        build/asm/data/rodata/piece_00572420.s.o(.rodata)
        . = 0x5725c0 - 0x568f00;
        build/src/game/menu/tk/tk_237888.c.o(.rodata.cjt0)
        . = 0x5725e0 - 0x568f00;
        build/src/game/menu/tk/tk_237888.c.o(.rodata.cjt1)
        . = 0x572600 - 0x568f00;
        build/asm/data/rodata/piece_00572600.s.o(.rodata)
        . = 0x572610 - 0x568f00;
        build/src/game/menu/tk/tk_237888.c.o(.rodata.cjt2)
        . = 0x5726a8 - 0x568f00;
        build/asm/data/rodata/piece_005726A8.s.o(.rodata)
        . = 0x572a30 - 0x568f00;
        build/src/game/menu/tk/tk_23A450.c.o(.rodata.cjt0)
        . = 0x572a50 - 0x568f00;
        build/src/game/menu/tk/tk_23A450.c.o(.rodata.cjt1)
        . = 0x572a70 - 0x568f00;
        build/asm/data/rodata/piece_00572A70.s.o(.rodata)
        . = 0x572a80 - 0x568f00;
        build/src/game/menu/tk/tk_23A450.c.o(.rodata.cjt2)
        . = 0x572b08 - 0x568f00;
        build/asm/data/rodata/piece_00572B08.s.o(.rodata)
        . = 0x572c80 - 0x568f00;
        build/src/game/menu/tk/tk_23C658.c.o(.rodata.cjt0)
        . = 0x572cb0 - 0x568f00;
        build/asm/data/rodata/piece_00572CB0.s.o(.rodata)
        . = 0x572d00 - 0x568f00;
        build/src/game/menu/tk/tk_23CBD0.c.o(.rodata.cjt0)
        . = 0x572d50 - 0x568f00;
        build/src/game/menu/tk/tk_23CBD0.c.o(.rodata.cjt1)
        . = 0x572d70 - 0x568f00;
        build/src/game/menu/tk/tk_23CBD0.c.o(.rodata.cjt2)
        . = 0x572db0 - 0x568f00;
        build/src/game/menu/tk/tk_23CBD0.c.o(.rodata.cjt3)
        . = 0x572f80 - 0x568f00;
        build/src/game/menu/tk/tk_23CBD0.c.o(.rodata.cjt4)
        . = 0x572fd0 - 0x568f00;
        build/asm/data/rodata/piece_00572FD0.s.o(.rodata)
        . = 0x572ff0 - 0x568f00;
        build/src/game/menu/tk/tk_242040.c.o(.rodata.cjt0)
        . = 0x573058 - 0x568f00;
        build/asm/data/rodata/piece_00573058.s.o(.rodata)
        . = 0x5730f0 - 0x568f00;
        build/src/game/menu/tk/tk_249928.c.o(.rodata.cjt0)
        . = 0x573150 - 0x568f00;
        build/src/game/menu/tk/tk_249928.c.o(.rodata.cjt1)
        . = 0x5731f0 - 0x568f00;
        build/asm/data/rodata/piece_005731F0.s.o(.rodata)
        . = 0x573270 - 0x568f00;
        build/src/game/menu/tk/tk_249928.c.o(.rodata.cjt2)
        . = 0x573288 - 0x568f00;
        build/asm/data/rodata/piece_00573288.s.o(.rodata)
        . = 0x5732a0 - 0x568f00;
        build/src/game/menu/tk/tk_249928.c.o(.rodata.cjt3)
        . = 0x573300 - 0x568f00;
        build/asm/data/rodata/piece_00573300.s.o(.rodata)
        . = 0x5733b0 - 0x568f00;
        build/src/game/menu/tk/tk_24B828.c.o(.rodata.cjt0)
        . = 0x5733d0 - 0x568f00;
        build/src/game/menu/tk/tk_24B828.c.o(.rodata.cjt1)
        . = 0x5733f0 - 0x568f00;
        build/src/game/menu/tk/tk_24B828.c.o(.rodata.cjt2)
        . = 0x573428 - 0x568f00;
        build/asm/data/rodata/piece_00573428.s.o(.rodata)
        . = 0x5734b0 - 0x568f00;
        build/src/game/menu/tk/tk_24B828.c.o(.rodata.cjt3)
        . = 0x573510 - 0x568f00;
        build/src/game/menu/tk/tk_24B828.c.o(.rodata.cjt4)
        . = 0x5735f8 - 0x568f00;
        build/asm/data/rodata/piece_005735F8.s.o(.rodata)
        . = 0x573620 - 0x568f00;
        build/src/game/menu/tk/tk_24B828.c.o(.rodata.cjt5)
        . = 0x573670 - 0x568f00;
        build/asm/data/rodata/piece_00573670.s.o(.rodata)
        . = 0x573a10 - 0x568f00;
        build/src/game/abm/abm_25AEB0.c.o(.rodata.cjt0)
        . = 0x573a24 - 0x568f00;
        build/asm/data/rodata/piece_00573A24.s.o(.rodata)
        . = 0x573a28 - 0x568f00;
        D_00573A28 = . + 0x0;
        D_00573A30 = . + 0x8;
        build/src/game/abm/ei_260A70.c.o(.rodata)
        . = 0x573a40 - 0x568f00;
        build/src/game/abm/ei_260A70.c.o(.rodata.cjt0)
        . = 0x573a60 - 0x568f00;
        build/src/game/abm/ei_260A70.c.o(.rodata.cjt1)
        . = 0x573a90 - 0x568f00;
        build/asm/data/rodata/piece_00573A90.s.o(.rodata)
        . = 0x573ad0 - 0x568f00;
        build/src/game/abm/abm_265F78.c.o(.rodata.cjt0)
        . = 0x573b20 - 0x568f00;
        build/asm/data/rodata/piece_00573B20.s.o(.rodata)
        . = 0x573cc0 - 0x568f00;
        build/src/game/abm/abm_265F78.c.o(.rodata.cjt1)
        . = 0x573d10 - 0x568f00;
        build/asm/data/rodata/piece_00573D10.s.o(.rodata)
        . = 0x573d30 - 0x568f00;
        build/src/game/abm/abm_265F78.c.o(.rodata.cjt2)
        . = 0x573d90 - 0x568f00;
        build/src/game/abm/abm_265F78.c.o(.rodata.cjt3)
        . = 0x573df0 - 0x568f00;
        build/asm/data/rodata/piece_00573DF0.s.o(.rodata)
        . = 0x573e10 - 0x568f00;
        build/src/game/particle/particle_266A48.c.o(.rodata.cjt0)
        . = 0x573e40 - 0x568f00;
        build/src/game/particle/particle_266A48.c.o(.rodata.cjt1)
        . = 0x573e70 - 0x568f00;
        build/src/game/particle/particle_266A48.c.o(.rodata.cjt2)
        . = 0x573ea0 - 0x568f00;
        build/src/game/particle/particle_266A48.c.o(.rodata.cjt3)
        . = 0x573ed0 - 0x568f00;
        build/src/game/particle/particle_266A48.c.o(.rodata.cjt4)
        . = 0x573f00 - 0x568f00;
        build/src/game/particle/particle_266A48.c.o(.rodata.cjt5)
        . = 0x573f30 - 0x568f00;
        build/src/game/particle/particle_266A48.c.o(.rodata.cjt6)
        . = 0x573f60 - 0x568f00;
        build/src/game/particle/particle_266A48.c.o(.rodata.cjt7)
        . = 0x573f88 - 0x568f00;
        build/asm/data/rodata/piece_00573F88.s.o(.rodata)
        . = 0x574020 - 0x568f00;
        build/src/game/particle/eiProg/ppp_268680.c.o(.rodata.cjt0)
        . = 0x574038 - 0x568f00;
        build/asm/data/rodata/piece_00574038.s.o(.rodata)
        . = 0x574390 - 0x568f00;
        build/src/game/particle/eiProg/pppYanagi.c.o(.rodata.cjt0)
        . = 0x5743d0 - 0x568f00;
        build/src/game/particle/eiProg/pppYanagi.c.o(.rodata.cjt1)
        . = 0x5743e8 - 0x568f00;
        g_pppKeThAnglePi = . + 0x0;
        g_pppKeThAngleDegToRad = . + 0x8;
        g_KeBornPtOriTimedPiRotZ = . + 0x10;
        g_KeBornPtOriTimedPiRotX = . + 0x18;
        build/src/game/particle/ke_2803C0.c.o(.rodata)
        . = 0x574408 - 0x568f00;
        g_KeDirAnglePiRotZ = . + 0x0;
        g_KeDirAnglePiRotX = . + 0x8;
        build/src/game/particle/eiProg/ppp_2856F0.c.o(.rodata)
        . = 0x574418 - 0x568f00;
        build/asm/data/rodata/piece_00574418.s.o(.rodata)
        . = 0x5744a8 - 0x568f00;
        g_pppKeHitChkPxBMinTime = . + 0x0;
        build/src/game/particle/eiProg/ppp_28B480.c.o(.rodata)
        . = 0x5744b0 - 0x568f00;
        build/build/cut/piece_005744A8_005744B0.s.o(.rodata)
        . = 0x575470 - 0x568f00;
        build/src/game/op/opu/opu_29A8A8.c.o(.rodata.cjt0)
        . = 0x5754a0 - 0x568f00;
        build/src/game/op/opu/opu_29A8A8.c.o(.rodata.cjt1)
        . = 0x5754d8 - 0x568f00;
        build/asm/data/rodata/piece_005754D8.s.o(.rodata)
        . = 0x575530 - 0x568f00;
        build/src/game/op/opu/opu_29A8A8.c.o(.rodata.cjt2)
        . = 0x575550 - 0x568f00;
        build/src/game/op/opu/opu_29DC40.c.o(.rodata.cjt0)
        . = 0x575570 - 0x568f00;
        build/src/game/op/opu/opu_29DC40.c.o(.rodata.cjt1)
        . = 0x575590 - 0x568f00;
        build/src/game/op/opu/opu_29DC40.c.o(.rodata.cjt2)
        . = 0x5755b0 - 0x568f00;
        build/src/game/op/opu/opu_29DC40.c.o(.rodata.cjt3)
        . = 0x5755d0 - 0x568f00;
        build/src/game/op/opu/opu_2A0820.c.o(.rodata.cjt0)
        . = 0x5755e8 - 0x568f00;
        build/asm/data/rodata/piece_005755E8.s.o(.rodata)
        . = 0x575670 - 0x568f00;
        build/src/game/op/opu/opu_2A43D8.c.o(.rodata.cjt0)
        . = 0x5756a0 - 0x568f00;
        build/asm/data/rodata/piece_005756A0.s.o(.rodata)
        . = 0x575780 - 0x568f00;
        build/src/game/op/opu/opu_2A6FE8.c.o(.rodata.cjt0)
        . = 0x5757a0 - 0x568f00;
        build/src/game/op/opu/opu_2A6FE8.c.o(.rodata.cjt1)
        . = 0x5757f0 - 0x568f00;
        build/asm/data/rodata/piece_005757F0.s.o(.rodata)
        . = 0x575820 - 0x568f00;
        build/src/game/op/opu/opu_2A6FE8.c.o(.rodata.cjt2)
        . = 0x575860 - 0x568f00;
        build/src/game/op/opu/opu_2A6FE8.c.o(.rodata.cjt3)
        . = 0x575878 - 0x568f00;
        build/asm/data/rodata/piece_00575878.s.o(.rodata)
        . = 0x575a70 - 0x568f00;
        build/src/game/op/opp_2AC750.c.o(.rodata.cjt0)
        . = 0x575a90 - 0x568f00;
        build/src/game/op/opp_2AF1D0.c.o(.rodata.cjt0)
        . = 0x575aa8 - 0x568f00;
        build/asm/data/rodata/piece_00575AA8.s.o(.rodata)
        . = 0x575b48 - 0x568f00;
        g_OpSplineDrawStep = . + 0x0;
        build/src/game/op/op_2B33F8.c.o(.rodata)
        . = 0x575b50 - 0x568f00;
        build/asm/data/rodata/piece_00575B50.s.o(.rodata)
        . = 0x575ca0 - 0x568f00;
        build/src/game/op/op_2B4FF8.c.o(.rodata.cjt0)
        . = 0x575cb8 - 0x568f00;
        g_RcAngle2DHalfPi = . + 0x0;
        g_RcAngle2DQuadrantAngle = . + 0x8;
        build/src/game/op/op_2B4FF8.c.o(.rodata)
        . = 0x575cc8 - 0x568f00;
        build/asm/data/rodata/piece_00575CC8.s.o(.rodata)
        . = 0x575d30 - 0x568f00;
        build/src/game/op/op_2B6B50.c.o(.rodata.cjt0)
        . = 0x575d50 - 0x568f00;
        build/src/game/op/op_2B6B50.c.o(.rodata.cjt1)
        . = 0x575de0 - 0x568f00;
        build/src/game/op/op_2B6B50.c.o(.rodata.cjt2)
        . = 0x575e00 - 0x568f00;
        build/asm/data/rodata/piece_00575E00.s.o(.rodata)
        . = 0x575e50 - 0x568f00;
        build/src/game/op/op_2B6B50.c.o(.rodata.cjt3)
        . = 0x575e70 - 0x568f00;
        build/asm/data/rodata/piece_00575E70.s.o(.rodata)
        . = 0x575ea0 - 0x568f00;
        build/src/game/op/op_2B6B50.c.o(.rodata.cjt4)
        . = 0x575ec0 - 0x568f00;
        build/asm/data/rodata/piece_00575EC0.s.o(.rodata)
        . = 0x575f20 - 0x568f00;
        build/src/game/op/op_2B6B50.c.o(.rodata.cjt5)
        . = 0x575f40 - 0x568f00;
        build/asm/data/rodata/piece_00575F40.s.o(.rodata)
        . = 0x576020 - 0x568f00;
        build/src/game/tk/tk_2D25C8.c.o(.rodata.cjt0)
        . = 0x576040 - 0x568f00;
        build/asm/data/rodata/piece_00576040.s.o(.rodata)
        . = 0x576060 - 0x568f00;
        build/src/game/snd/snd_2D6808.c.o(.rodata.cjt0)
        . = 0x5760a0 - 0x568f00;
        build/src/game/snd/snd_2D6808.c.o(.rodata.cjt1)
        . = 0x5760e0 - 0x568f00;
        build/src/game/snd/snd_2D6808.c.o(.rodata.cjt2)
        . = 0x576100 - 0x568f00;
        build/src/game/snd/snd_2D6808.c.o(.rodata.cjt3)
        . = 0x576140 - 0x568f00;
        build/src/game/snd/snd_2D6808.c.o(.rodata.cjt4)
        . = 0x576180 - 0x568f00;
        build/asm/data/rodata/piece_00576180.s.o(.rodata)
        . = 0x5766b0 - 0x568f00;
        build/src/sdk/libgraph/libgraph.c.o(.rodata.cjt0)
        . = 0x5767a0 - 0x568f00;
        build/asm/data/rodata/piece_005767A0.s.o(.rodata)
        . = 0x5768c0 - 0x568f00;
        build/src/sdk/libgraph/libgraph.c.o(.rodata.cjt1)
        . = 0x5769b0 - 0x568f00;
        build/asm/data/rodata/piece_005769B0.s.o(.rodata)
        . = 0x5769d0 - 0x568f00;
        build/src/game/platform/platform_2DC1A0.c.o(.rodata.cjt0)
        . = 0x5769f0 - 0x568f00;
        build/src/game/platform/ffx_2DC650.c.o(.rodata.cjt0)
        . = 0x576a08 - 0x568f00;
        build/build/cut/piece_00576A08_00576A08.s.o(.rodata)
        . = 0x576df0 - 0x568f00;
        build/src/sdk/newlib/libm/math/e_acos.c.o(.rodata)
        . = 0x576f80 - 0x568f00;
        build/src/sdk/newlib/libm/math/e_atan2.c.o(.rodata)
        . = 0x577030 - 0x568f00;
        build/src/sdk/newlib/libm/math/e_fmod.c.o(.rodata)
        . = 0x577048 - 0x568f00;
        build/src/sdk/newlib/libm/math/e_pow.c.o(.rodata)
        . = 0x577218 - 0x568f00;
        build/src/sdk/newlib/libm/math/e_rem_pio2.c.o(.rodata)
        . = 0x577468 - 0x568f00;
        build/src/sdk/newlib/libm/math/e_sqrt.c.o(.rodata)
        . = 0x577478 - 0x568f00;
        build/src/sdk/newlib/libm/math/ef_acos.c.o(.rodata)
        . = 0x5774b0 - 0x568f00;
        build/src/sdk/newlib/libm/math/ef_atan2.c.o(.rodata)
        . = 0x5774d0 - 0x568f00;
        build/src/sdk/newlib/libm/math/ef_fmod.c.o(.rodata)
        . = 0x5774e0 - 0x568f00;
        build/src/sdk/newlib/libm/math/ef_rem_pio2.c.o(.rodata)
        . = 0x5778a0 - 0x568f00;
        build/src/sdk/newlib/libm/math/ef_sqrt.c.o(.rodata)
        . = 0x5778a8 - 0x568f00;
        build/src/sdk/newlib/libm/math/k_cos.c.o(.rodata)
        . = 0x577910 - 0x568f00;
        build/src/sdk/newlib/libm/math/k_rem_pio2.c.o(.rodata)
        . = 0x577980 - 0x568f00;
        build/src/sdk/newlib/libm/math/k_sin.c.o(.rodata)
        . = 0x5779f0 - 0x568f00;
        build/src/sdk/newlib/libm/math/kf_cos.c.o(.rodata)
        . = 0x577a10 - 0x568f00;
        build/src/sdk/newlib/libm/math/kf_rem_pio2.c.o(.rodata)
        . = 0x577a5c - 0x568f00;
        build/src/sdk/newlib/libm/math/kf_sin.c.o(.rodata)
        . = 0x577a78 - 0x568f00;
        build/src/sdk/newlib/libm/math/kf_tan.c.o(.rodata)
        . = 0x577ac0 - 0x568f00;
        build/src/sdk/newlib/libm/math/s_atan.c.o(.rodata)
        . = 0x577b70 - 0x568f00;
        build/src/sdk/newlib/libm/math/s_floor.c.o(.rodata)
        . = 0x577b80 - 0x568f00;
        build/src/sdk/newlib/libm/math/s_infconst.c.o(.rodata)
        . = 0x577b88 - 0x568f00;
        build/src/sdk/newlib/libm/common/s_lib_ver.c.o(.rodata)
        . = 0x577b90 - 0x568f00;
        build/src/sdk/newlib/libm/common/s_rint.c.o(.rodata)
        . = 0x577ba0 - 0x568f00;
        build/src/sdk/newlib/libm/common/s_scalbn.c.o(.rodata)
        . = 0x577bd0 - 0x568f00;
        build/src/sdk/newlib/libm/math/sf_atan.c.o(.rodata)
        . = 0x577c24 - 0x568f00;
        build/src/sdk/newlib/libm/math/sf_cos.c.o(.rodata)
        . = 0x577c28 - 0x568f00;
        build/src/sdk/newlib/libm/math/sf_floor.c.o(.rodata)
        . = 0x577c2c - 0x568f00;
        build/src/sdk/newlib/libm/common/sf_scalbn.c.o(.rodata)
        . = 0x577c40 - 0x568f00;
        build/src/sdk/newlib/libm/math/w_acos.c.o(.rodata)
        . = 0x577c48 - 0x568f00;
        build/src/sdk/newlib/libm/math/w_atan2.c.o(.rodata)
        . = 0x577c50 - 0x568f00;
        build/src/sdk/newlib/libm/math/w_fmod.c.o(.rodata)
        . = 0x577c60 - 0x568f00;
        build/src/sdk/newlib/libm/math/w_pow.c.o(.rodata)
        . = 0x577c80 - 0x568f00;
        build/src/sdk/newlib/libm/math/w_sqrt.c.o(.rodata)
        . = 0x577c90 - 0x568f00;
        build/src/sdk/newlib/libm/math/wf_acos.c.o(.rodata)
        . = 0x577c98 - 0x568f00;
        build/src/sdk/newlib/libm/math/wf_atan2.c.o(.rodata)
        . = 0x577ca0 - 0x568f00;
        build/src/sdk/newlib/libm/math/wf_fmod.c.o(.rodata)
        . = 0x577cb0 - 0x568f00;
        build/src/sdk/newlib/libm/math/wf_sqrt.c.o(.rodata)
        . = 0x577cc0 - 0x568f00;
        build/src/sdk/newlib/libm/common/s_modf.c.o(.rodata)
        . = 0x577cc8 - 0x568f00;
        build/build/cut/piece_00577C80_00577CC8.s.o(.rodata)
        . = 0x5780c8 - 0x568f00;
        build/src/sdk/newlib/libc/ctype/ctype_.c.o(.rodata)
        . = 0x5781d0 - 0x568f00;
        build/src/sdk/newlib/libc/reent/impure.c.o(.rodata)
        . = 0x5781d8 - 0x568f00;
        build/src/sdk/newlib/libc/stdio/puts.c.o(.rodata)
        . = 0x5781e0 - 0x568f00;
        build/src/sdk/newlib/libc/stdlib/strtod.c.o(.rodata)
        . = 0x5782b0 - 0x568f00;
        build/src/sdk/newlib/libc/stdio/vfprintf.c.o(.rodata)
        . = 0x5784c0 - 0x568f00;
        build/src/sdk/newlib/libc/stdio/vfscanf.c.o(.rodata)
        . = 0x578930 - 0x568f00;
        build/src/sdk/newlib/libc/stdlib/dtoa.c.o(.rodata)
        . = 0x578988 - 0x568f00;
        build/src/sdk/newlib/libc/locale/locale.c.o(.rodata)
        . = 0x5789d0 - 0x568f00;
        build/src/sdk/newlib/libc/stdlib/mprec.c.o(.rodata)
        . = 0x578af8 - 0x568f00;
        build/build/cut/piece_00578988_00578AF8.s.o(.rodata)
        . = 0x578ba8 - 0x568f00;
        D_00578BA8 = . + 0x0;
        D_00578BB0 = . + 0x8;
        D_00578BB8 = . + 0x10;
        build/src/sdk/libkernl/tty_2F9318.c.o(.rodata)
        . = 0x578bc0 - 0x568f00;
        build/src/sdk/libkernl/tty_2F9318.c.o(.rodata.cjt0)
        . = 0x578cf0 - 0x568f00;
        build/src/sdk/libkernl/libkernl_2FBBE8.c.o(.rodata.cjt0)
        . = 0x578d58 - 0x568f00;
        build/asm/data/rodata/piece_00578D58.s.o(.rodata)
        g_FFXPcFlag = g_FfxVideoModeFmt + 0x11;
        D_00569642 = g_ChrVu1DrawModeTable + 2;
    }
    . = 0x578e00;
    .vutext : {
        build/assets/vutext.bin.o(.data)
        g_YiRenderVu1ProgramPacket = g_ChrVu1SetupRefTag + 0xd00;
    }
    . = 0x57c680;
    _gp = . + 0x7ff0;
    .lit4 : SUBALIGN(4) {         . = 0x57c680 - 0x57c680;
        build/src/game/chr/chr.c.o(.lit4)
        . = 0x57c6bc - 0x57c680;
        build/src/game/main/sg_106440.c.o(.lit4)
        . = 0x57c70c - 0x57c680;
        build/src/game/chr/ch_1074A8.c.o(.lit4)
        . = 0x57c824 - 0x57c680;
        build/src/game/chr/ch_neck.c.o(.lit4)
        . = 0x57c870 - 0x57c680;
        build/src/game/chr/ch_10AD70.c.o(.lit4)
        . = 0x57c878 - 0x57c680;
        build/src/game/chr/ch_110158.c.o(.lit4)
        . = 0x57c88c - 0x57c680;
        build/src/game/chr/ch_111B50.c.o(.lit4)
        . = 0x57c8ec - 0x57c680;
        build/src/game/chr/ch_113FF8.c.o(.lit4)
        . = 0x57c914 - 0x57c680;
        build/src/game/main/sg_115E70.c.o(.lit4)
        . = 0x57c93c - 0x57c680;
        build/src/game/main/sg_1194E0.c.o(.lit4)
        . = 0x57c984 - 0x57c680;
        build/src/game/main/sg_11E2C8.c.o(.lit4)
        . = 0x57c988 - 0x57c680;
        build/src/game/main/sg_1201B0.c.o(.lit4)
        . = 0x57c9d8 - 0x57c680;
        build/build/lit4_gap_57c9d8.s.o(.data) }
    . = 0x57cb80;
    .bss (NOLOAD) : {
        build/asm/data/47DB0C.bss.s.o(.bss)
        g_HddModuleSectorCounts = g_CdDecodeWork + 4;
        g_HddWallNextProgress = g_CdDecodeWork + 8;
        g_HddWallFrameIndex = g_CdDecodeWork + 12;
        errno = g_CdDecodeWork + 0x40;
        g_EeArgs = D_0057CC00;
        /* Projection and menu views inside larger allocations. */
        D_00600110 = D_006000A4 + 0x6c;
        g_TOBtlHelpMesHeight = g_TOBtlHelpMesWH + 2;
        g_TkMenuDrawSkipMask = g_TkMenuMainActiveMask + 4;
        /* DEBT(FAKE): distinct aliases keep the original lui/addiu pairs. */
        D_0069a7fc = g_TkMenuDrawShadeRatio;
        D_0069a800 = g_TkMenuDrawShadeRatioStep;
        D_0069a804 = g_TkMenuFrameCount;
        D_0069a86c = g_TkMenuMainActiveMask;
        D_0069a870 = g_TkMenuDrawSkipMask;
        D_0069a87c = g_TkMenuMainMode;
        D_0069bba0 = g_TkMenuPlayerList;
        D_0069bba8 = g_TkMenuPlayerListMax;
        D_0069bbb0 = g_TkMenuInPartyCount;
        D_0069Bbb0 = g_TkMenuInPartyCount;
        D_0069bbb8 = g_TkMenuPartyBits;
        D_0069bbc0 = g_TkMenuPlayerListMask;
        D_0069bbf8 = g_TkMenuDBuffFrameCount;
        D_0069Bbf8 = g_TkMenuDBuffFrameCount;
        D_0069bcd0 = g_TkMn2MainFrameRatioDiff;
        D_0069bcd4 = g_TkMn2MainFrameRatio;
        /* SDK storage extends past splat's truncated NOLOAD input. */
        D_795340 = g_LoadFileBuf + 0x200;
        D_795368 = D_795340 + 0x28;
        D_795380 = D_795340 + 0x40;
        . = D_795380 + 0x68;
        D_7953E8 = .;
        g_EeBssEnd = .;
    }
    /DISCARD/ : { *(.MIPS.abiflags) *(.reginfo) *(.gnu.attributes) *(.comment) *(.pdr) *(.mdebug*) }
}
