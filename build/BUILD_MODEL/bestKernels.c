#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#include "bestKernels.h"
#ifdef __EMUL__
unsigned int __L3_Read, __L3_Write, __L2_Read, __L2_Write;
#endif
L1_CL_MEM AT_L1_POINTER best_L1_Memory;
L2_MEM AT_L2_POINTER best_L2_Memory;
L2_MEM AT_L2_POINTER best_L2_Memory_Dyn;
AT_DEFAULTRAM_POINTER best_L3_Memory;
AT_DEFAULTRAM_POINTER best_L3_Memory_Dyn;
static AT_DEFAULTRAM_T DefaultRam;
static AT_DEFAULTFLASH_FS_T DefaultFlash;
void  S3_Conv_0_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 113060 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;
	KerConvLinReduct_SQ8_T S_KerArg3, *KerArg3 = &S_KerArg3;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 32][D0 Dim: Init: 3, Tiled: 1]
	Ker Arg: ConvOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 32 logical tiles, 1 physical tiles
			@ 20880 (Total Size: 1966080 )[Tile0, 32:[160x4, 30:160x4, 160x4], 96][D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]][Tile0, 32:[160x4], 96]
		Tile0: [0, 61440, 96], Tile1: [0, 61440, 96], Tile2; [0, 61440, 96]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 17280 (Total Size: 96 )[D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]]
		Tile0: [0, 96, 96], Tile1: [0, 96, 96], Tile2; [0, 96, 96]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 17376 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 17400 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 17424 (Total Size: 3456 )[D1, [0 x 3456, 3456]][D0, [0 x 3456, 3456]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 3456, 3456]][D0, [0 x 3456, 3456]]
		Tile0: [0, 3456, 3456], Tile1: [0, 3456, 3456], Tile2; [0, 3456, 3456]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 32 logical tiles, 32 physical tiles
			@ 0 (Total Size: 245760 )[Tile0, 32:[320x8, 30:320x9, 320x9], 3][D0, [0 x 3, 3]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 32:[320x8, 30:320x9, 320x9], 3][D0, [0 x 3, 3]]
		Tile0: [0, 7680, 3], Tile1: [6720, 8640, 3], Tile2; [14400, 8640, 3]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 32 logical tiles, 32 physical tiles
			@ 82320 (Total Size: 491520 )[Tile0, 32:[160x4, 30:160x4, 160x4], 24][D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]][Tile0, 32:[160x4], 24]
		Tile0: [0, 15360, 24], Tile1: [15360, 15360, 24], Tile2; [30720, 15360, 24]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 32 logical tiles, 1 physical tiles
			@ 113040 (Total Size: 20 )[Tile0, 32:[20x1, 30:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 32:[20x1, 30:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+17424);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+17280);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+20880);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+17376);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+17400);
	KerArg2->Tile_InFeat = (unsigned short int) (3);
	KerArg2->TotalInFeatures = (unsigned short int) (3);
	KerArg2->Tile_InW = (unsigned short int) (320);
	KerArg2->Tile_OutFeat = (unsigned short int) (24);
	KerArg2->Tile_OutH = (unsigned short int) (4);
	KerArg2->Tile_OutW = (unsigned short int) (160);
	KerArg2->Pad_Val = (unsigned short int) (0);
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947607);
	KerArg3->In = (int *__restrict__) (best_L1_Memory+20880);
	KerArg3->Feat = (unsigned short int) (24);
	KerArg3->W = (unsigned short int) (160);
	KerArg3->H = (unsigned short int) (4);
	KerArg3->Scale = (unsigned char *__restrict__) (best_L1_Memory+17376);
	KerArg3->ScaleN = (unsigned char *__restrict__) (best_L1_Memory+17400);
	KerArg3->Infos = (signed char *__restrict__) (best_L1_Memory+113040);
	KerArg3->Extra = (void *) (0);
	/*================================= Read Tiles Prolog ===============================*/
	_C_Out=0; _SC_Out=15360; _LC_Out=24;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 7680, 0, DmaR_Evt1);
	_N_In=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+17424), 3456, 0, DmaR_Evt2);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+17280), 96, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+17376), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+17400), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+113040), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1, D1Ind_NextLast = 1;
		for (T0Ind=0; T0Ind<32; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==31), T0Ind_NextLast = ((T0Ind+1)==31);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (7680-(960*(T0Ind==0))); _SN_In = (((T0Ind_NextLast)?2880:2880)*(3)); 
			} else if (!(1)) {
				_N_In = _N_In + (-237120); _SN_In = (2560*(3)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+8640*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+8640*((T0Ind_Total)%2));
				KerArg2->Tile_InH = (unsigned short int) (9-1*(T0Ind==0)-0*(T0Ind_Last));
				KerArg2->Pad = (v4s) ((v4s){1,0,1*(T0Ind==0),0*(T0Ind_Last)});
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+113040))[4]);
				KerConv3x3Stride2_NE16(KerArg2);
			} /* End iteration on D0 */
			/*====================== Call Kernel LOC_D0_EPILOG =========================*/
			KerArg3->Out = (void *__restrict__) (best_L1_Memory+82320+15360*((T0Ind_Total)%2));
			AT_FORK(gap_ncore(), (void *) KerReduct_CC_NoScale_LeakyReLU_USQ8, (void *) KerArg3);
			__CALL(KerReduct_CC_NoScale_LeakyReLU_USQ8, KerArg3);
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+82320+15360*((T0Ind_Total)%2)),
					_SC_Out, 24, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (15360); _LC_Out = (24); _SC_Out = (640*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S6_Conv_2_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 87860 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;
	KerConvLinReduct_SQ8_T S_KerArg3, *KerArg3 = &S_KerArg3;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Total=0, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_Filter;
	unsigned int _SN_Filter;
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 48, Tiled: 2][Tile0 Dim: 32][D0 Dim: Init: 24, Tiled: 1]
	Ker Arg: ConvOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 64 logical tiles, 1 physical tiles
			@ 57120 (Total Size: 983040 )[Tile0, 32:[80x2, 30:80x2, 80x2], 192][D1, [1 x 128, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 64]][Tile0, 32:[80x2, 80x2], 192]
		Tile0: [0, 20480, 128], Tile1: [0, 20480, 128], Tile2; [0, 20480, 128]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 38400 (Total Size: 192 )[D1, [1 x 128, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 64]]
		Tile0: [0, 192, 192], Tile1: [0, 192, 192], Tile2; [0, 192, 192]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 38592 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 38640 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: Filter, Tiled Space: D1
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 2 logical tiles, 2 physical tiles
			@ 38688 (Total Size: 13824 )[D1, [1 x 9216, 4608]][D0, [0 x 9216, 9216]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 9216, 4608]][D0, [0 x 9216, 9216]]
		Tile0: [0, 9216, 9216], Tile1: [9216, 4608, 4608], Tile2; [0, 9216, 9216]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 32 logical tiles, 32 physical tiles
			@ 0 (Total Size: 491520 )[Tile0, 32:[160x4, 30:160x5, 160x5], 24][D0, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 32:[160x4, 30:160x5, 160x5], 24][D0, [0 x 24, 24]]
		Tile0: [0, 15360, 24], Tile1: [11520, 19200, 24], Tile2; [26880, 19200, 24]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 64 logical tiles, 64 physical tiles
			@ 77600 (Total Size: 245760 )[Tile0, 32:[80x2, 30:80x2, 80x2], 48][D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]][Tile0, 32:[80x2, 80x2], 48]
		Tile0: [0, 5120, 32], Tile1: [7680, 5120, 32], Tile2; [15360, 5120, 32]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 32 logical tiles, 1 physical tiles
			@ 87840 (Total Size: 20 )[Tile0, 32:[20x1, 30:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 32:[20x1, 30:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+57120);
	KerArg2->Tile_InFeat = (unsigned short int) (24);
	KerArg2->TotalInFeatures = (unsigned short int) (24);
	KerArg2->Tile_InW = (unsigned short int) (160);
	KerArg2->Tile_OutH = (unsigned short int) (2);
	KerArg2->Tile_OutW = (unsigned short int) (80);
	KerArg2->Pad_Val = (unsigned short int) (24);
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947607);
	KerArg3->In = (int *__restrict__) (best_L1_Memory+57120);
	KerArg3->W = (unsigned short int) (80);
	KerArg3->H = (unsigned short int) (2);
	KerArg3->Infos = (signed char *__restrict__) (best_L1_Memory+87840);
	KerArg3->Extra = (void *) (0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 15360, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=5120; _LC_Out=32;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+38688+0), 9216, 0, DmaR_Evt2);
	_N_Filter=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+38400), 192, 0, DmaR_Evt3);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+38592), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+38640), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+87840), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	for (D1Ind=0; D1Ind<2; D1Ind++, D1Ind_Total++) { /* Iteration on D1 */
		int D1Ind_Last = (D1Ind==1), D1Ind_NextLast = ((D1Ind+1)==1);
		/*================================= Prepare Tiles ===================================*/
		_SN_Filter = 0;
		if (!(D1Ind_Last)) {
			_N_Filter = _N_Filter + (9216); _SN_Filter = ((1)?4608:9216); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Filter */
		if (_SN_Filter) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+_N_Filter), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+38688+9216*((D1Ind_Total+1)%2)),
					1*(_SN_Filter), 0, DmaR_Evt2);
		}
		/*============================= End Read Tiles ======================================*/
		for (T0Ind=0; T0Ind<32; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==31), T0Ind_NextLast = ((T0Ind+1)==31);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (15360-(3840*(T0Ind==0))); _SN_In = (((T0Ind_NextLast)?800:800)*(24)); 
			} else if (!(D1Ind_Last)) {
				_N_In = _N_In + (-472320); _SN_In = (640*(24)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+19200*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+19200*((T0Ind_Total)%2));
				KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+38688+9216*((D1Ind_Total)%2));
				KerArg2->Bias = (int * __restrict__) (best_L1_Memory+38400+((D1Ind)*128));
				KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+38592+((D1Ind)*32));
				KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+38640+((D1Ind)*32));
				KerArg2->Tile_InH = (unsigned short int) (5-1*(T0Ind==0)-0*(T0Ind_Last));
				KerArg2->Tile_OutFeat = (unsigned short int) ((D1Ind_Last)?16:32);
				KerArg2->Pad = (v4s) ((v4s){1,0,1*(T0Ind==0),0*(T0Ind_Last)});
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+87840))[4]);
				KerConv3x3Stride2_NE16(KerArg2);
			} /* End iteration on D0 */
			/*====================== Call Kernel LOC_D0_EPILOG =========================*/
			KerArg3->Out = (void *__restrict__) (best_L1_Memory+77600+5120*((T0Ind_Total)%2));
			KerArg3->Feat = (unsigned short int) ((D1Ind_Last)?16:32);
			KerArg3->Scale = (unsigned char *__restrict__) (best_L1_Memory+38592+((D1Ind)*32));
			KerArg3->ScaleN = (unsigned char *__restrict__) (best_L1_Memory+38640+((D1Ind)*32));
			AT_FORK(gap_ncore(), (void *) KerReduct_CC_NoScale_LeakyReLU_USQ8, (void *) KerArg3);
			__CALL(KerReduct_CC_NoScale_LeakyReLU_USQ8, KerArg3);
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+77600+5120*((T0Ind_Total)%2)),
					_SC_Out, 48, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (7680); _LC_Out = ((D1Ind_Last)?16:32); _SC_Out = (160*_LC_Out); 
			} else if (!(D1Ind_Last)) {
				_C_Out = _C_Out + (32)+(-238080); _LC_Out = ((1)?16:32); _SC_Out = (160*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
		/*================================= Update Arg Pipeline =============================*/
		/*============================= End Update Arg Pipeline =============================*/
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S9_Conv_4_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 106724 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 8][D0 Dim: Init: 48, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 8 logical tiles, 8 physical tiles
			@ 0 (Total Size: 245760 )[Tile0, 8:[80x9, 6:80x9, 80x1], 48][D0, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 8:[80x9, 6:80x9, 80x1], 48][D0, [0 x 48, 48]]
		Tile0: [0, 34560, 48], Tile1: [34560, 34560, 48], Tile2; [69120, 34560, 48]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 69120 (Total Size: 96 )[D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]]
		Tile0: [0, 96, 96], Tile1: [0, 96, 96], Tile2; [0, 96, 96]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 69216 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 69240 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 69264 (Total Size: 1152 )[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 8 logical tiles, 8 physical tiles
			@ 70416 (Total Size: 122880 )[Tile0, 8:[80x9, 6:80x9, 80x1], 24][D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]][Tile0, 8:[80x9], 24]
		Tile0: [0, 17280, 24], Tile1: [17280, 17280, 24], Tile2; [34560, 17280, 24]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 8 logical tiles, 1 physical tiles
			@ 104976 (Total Size: 20 )[Tile0, 8:[20x1, 6:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 8:[20x1, 6:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 104996 (Total Size: 1728 )[D1, [0 x 1728, 1728]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1728, 1728]]
		Tile0: [0, 1728, 1728], Tile1: [0, 1728, 1728], Tile2; [0, 1728, 1728]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+69264);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+69120);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+69216);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+69240);
	KerArg2->Tile_InFeat = (unsigned short int) (48);
	KerArg2->TotalInFeatures = (unsigned short int) (48);
	KerArg2->Tile_InW = (unsigned short int) (80);
	KerArg2->Tile_OutFeat = (unsigned short int) (24);
	KerArg2->Tile_OutW = (unsigned short int) (80);
	KerArg2->Pad_Val = (unsigned short int) (23);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+104996);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+104976);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 34560, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=17280; _LC_Out=24;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+69264), 1152, 0, DmaR_Evt2);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+69120), 96, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+69216), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+69240), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+104976), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1, D1Ind_NextLast = 1;
		for (T0Ind=0; T0Ind<8; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==7), T0Ind_NextLast = ((T0Ind+1)==7);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (34560); _SN_In = (((T0Ind_NextLast)?80:720)*(48)); 
			} else if (!(1)) {
				_N_In = _N_In + (-241920); _SN_In = (720*(48)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+34560*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+34560*((T0Ind_Total)%2));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+70416+17280*((T0Ind_Total)%2));
				KerArg2->Tile_InH = (unsigned short int) (T0Ind_Last?1:9);
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?1:9);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+104976))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+70416+17280*((T0Ind_Total)%2)),
					_SC_Out, 24, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (17280); _LC_Out = (24); _SC_Out = (((T0Ind_NextLast)?80:720)*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S12_Conv_6_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 106724 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 8][D0 Dim: Init: 48, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 8 logical tiles, 8 physical tiles
			@ 0 (Total Size: 245760 )[Tile0, 8:[80x9, 6:80x9, 80x1], 48][D0, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 8:[80x9, 6:80x9, 80x1], 48][D0, [0 x 48, 48]]
		Tile0: [0, 34560, 48], Tile1: [34560, 34560, 48], Tile2; [69120, 34560, 48]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 69120 (Total Size: 96 )[D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]]
		Tile0: [0, 96, 96], Tile1: [0, 96, 96], Tile2; [0, 96, 96]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 69216 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 69240 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 69264 (Total Size: 1152 )[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 8 logical tiles, 8 physical tiles
			@ 70416 (Total Size: 122880 )[Tile0, 8:[80x9, 6:80x9, 80x1], 24][D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]][Tile0, 8:[80x9], 24]
		Tile0: [0, 17280, 24], Tile1: [17280, 17280, 24], Tile2; [34560, 17280, 24]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 8 logical tiles, 1 physical tiles
			@ 104976 (Total Size: 20 )[Tile0, 8:[20x1, 6:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 8:[20x1, 6:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 104996 (Total Size: 1728 )[D1, [0 x 1728, 1728]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1728, 1728]]
		Tile0: [0, 1728, 1728], Tile1: [0, 1728, 1728], Tile2; [0, 1728, 1728]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+69264);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+69120);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+69216);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+69240);
	KerArg2->Tile_InFeat = (unsigned short int) (48);
	KerArg2->TotalInFeatures = (unsigned short int) (48);
	KerArg2->Tile_InW = (unsigned short int) (80);
	KerArg2->Tile_OutFeat = (unsigned short int) (24);
	KerArg2->Tile_OutW = (unsigned short int) (80);
	KerArg2->Pad_Val = (unsigned short int) (23);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+104996);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+104976);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 34560, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=17280; _LC_Out=24;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+69264), 1152, 0, DmaR_Evt2);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+69120), 96, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+69216), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+69240), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+104976), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1, D1Ind_NextLast = 1;
		for (T0Ind=0; T0Ind<8; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==7), T0Ind_NextLast = ((T0Ind+1)==7);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (34560); _SN_In = (((T0Ind_NextLast)?80:720)*(48)); 
			} else if (!(1)) {
				_N_In = _N_In + (-241920); _SN_In = (720*(48)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+34560*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+34560*((T0Ind_Total)%2));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+70416+17280*((T0Ind_Total)%2));
				KerArg2->Tile_InH = (unsigned short int) (T0Ind_Last?1:9);
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?1:9);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+104976))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+70416+17280*((T0Ind_Total)%2)),
					_SC_Out, 24, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (17280); _LC_Out = (24); _SC_Out = (((T0Ind_NextLast)?80:720)*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S13_Conv_6_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 115688 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Total=0, D0Ind_Last, D0Ind_NextLast;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 122880, Tiled: 5]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 5 logical tiles, 5 physical tiles
			@ 0 (Total Size: 122880 )[D0, [4 x 28920, 7200]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [4 x 28920, 7200]]
		Tile0: [0, 28920, 28920], Tile1: [28920, 28920, 28920], Tile2; [57840, 28920, 28920]
	Ker Arg: Out, Tiled Space: D0
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 5 logical tiles, 5 physical tiles
			@ 57840 (Total Size: 122880 )[D0, [4 x 28920, 7200]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [4 x 28920, 7200]]
		Tile0: [0, 28920, 28920], Tile1: [28920, 28920, 28920], Tile2; [57840, 28920, 28920]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 115680 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+115680);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 28920, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=28920;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+115680), 8, 0, DmaR_Evt2);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		for (D0Ind=0; D0Ind<5; D0Ind++, D0Ind_Total++) { /* Iteration on D0 */
			int D0Ind_Last = (D0Ind==4), D0Ind_NextLast = ((D0Ind+1)==4);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(D0Ind_Last)) {
				_N_In = _N_In + (28920); _SN_In = ((D0Ind_NextLast)?7200:28920); 
			} else if (!(1)) {
				_N_In = _N_In + (-115680); _SN_In = (28920); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+28920*((D0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			/*====================== Call Kernel LOC_D0 =========================*/
			KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0+28920*((D0Ind_Total)%2));
			KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+57840+28920*((D0Ind_Total)%2));
			KerArg0->W = (unsigned short int) ((D0Ind_Last)?7200:28920);
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57840+28920*((D0Ind_Total)%2)),
					_SC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(D0Ind_Last)) {
				_C_Out = _C_Out + (28920); _SC_Out = ((D0Ind_NextLast)?7200:28920); 
			} else if (!(1)) {
				_C_Out = _C_Out + (-115680); _SC_Out = (28920); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S16_Conv_8_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 108644 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 6][D0 Dim: Init: 24, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 0 (Total Size: 122880 )[Tile0, 6:[80x13, 4:80x14, 80x5], 24][D0, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[80x13, 4:80x14, 80x5], 24][D0, [0 x 24, 24]]
		Tile0: [0, 24960, 24], Tile1: [21120, 26880, 24], Tile2; [44160, 26880, 24]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 53760 (Total Size: 96 )[D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]]
		Tile0: [0, 96, 96], Tile1: [0, 96, 96], Tile2; [0, 96, 96]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 53856 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 53880 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 53904 (Total Size: 6912 )[D1, [0 x 6912, 6912]][D0, [0 x 6912, 6912]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 6912, 6912]][D0, [0 x 6912, 6912]]
		Tile0: [0, 6912, 6912], Tile1: [0, 6912, 6912], Tile2; [0, 6912, 6912]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 60816 (Total Size: 122880 )[Tile0, 6:[80x12, 4:80x12, 80x4], 24][D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]][Tile0, 6:[80x12], 24]
		Tile0: [0, 23040, 24], Tile1: [23040, 23040, 24], Tile2; [46080, 23040, 24]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 6 logical tiles, 1 physical tiles
			@ 106896 (Total Size: 20 )[Tile0, 6:[20x1, 4:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[20x1, 4:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 106916 (Total Size: 1728 )[D1, [0 x 1728, 1728]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1728, 1728]]
		Tile0: [0, 1728, 1728], Tile1: [0, 1728, 1728], Tile2; [0, 1728, 1728]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+53904);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+53760);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+53856);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+53880);
	KerArg2->Tile_InFeat = (unsigned short int) (24);
	KerArg2->TotalInFeatures = (unsigned short int) (24);
	KerArg2->Tile_InW = (unsigned short int) (80);
	KerArg2->Tile_OutFeat = (unsigned short int) (24);
	KerArg2->Tile_OutW = (unsigned short int) (80);
	KerArg2->Pad_Val = (unsigned short int) (88);
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+106916);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+106896);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 24960, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=23040; _LC_Out=24;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53904), 6912, 0, DmaR_Evt2);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53760), 96, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53856), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53880), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+106896), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1, D1Ind_NextLast = 1;
		for (T0Ind=0; T0Ind<6; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==5), T0Ind_NextLast = ((T0Ind+1)==5);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (23040-(1920*(T0Ind==0))); _SN_In = (((T0Ind_NextLast)?400:1120)*(24)); 
			} else if (!(1)) {
				_N_In = _N_In + (-113280); _SN_In = (1040*(24)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+26880*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+26880*((T0Ind_Total)%2));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+60816+23040*((T0Ind_Total)%2));
				KerArg2->Tile_InH = (unsigned short int) (((T0Ind_Last)?5:14)-1*(T0Ind==0));
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?4:12);
				KerArg2->Pad = (v4s) ((v4s){1,1,1*(T0Ind==0),1*(T0Ind_Last)});
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+106896))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+60816+23040*((T0Ind_Total)%2)),
					_SC_Out, 24, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (23040); _LC_Out = (24); _SC_Out = (((T0Ind_NextLast)?320:960)*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S17_Conv_8_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 115688 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_DEFAULTRAM_CL_EVENT _UchanHR1, *UchanHR1 = &_UchanHR1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Total=0, D0Ind_Last, D0Ind_NextLast, D0Ind_NextNextLast;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _P_Out, _C_Out;
	unsigned int _SPP_Out, _SP_Out, _SC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 122880, Tiled: 5]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 5 logical tiles, 5 physical tiles
			@ 0 (Total Size: 122880 )[D0, [4 x 28920, 7200]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [4 x 28920, 7200]]
		Tile0: [0, 28920, 28920], Tile1: [28920, 28920, 28920], Tile2; [57840, 28920, 28920]
	Ker Arg: Out, Tiled Space: D0
		Min Pipe Depth: -2, Max Pipe Depth: 2
		KerArgItSpace: 5 logical tiles, 5 physical tiles
			@ 57840 (Total Size: 122880 )[D0, [4 x 28920, 7200]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [4 x 28920, 7200]]
		Tile0: [0, 28920, 28920], Tile1: [28920, 28920, 28920], Tile2; [57840, 28920, 28920]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 115680 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+115680);
	/*================================= Read Tiles Prolog ===============================*/
	_C_Out=0; _SC_Out=28920;
	_SPP_Out=0; _SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 28920, 0, DmaR_Evt1);
	_N_In=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+115680), 8, 0, DmaR_Evt2);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		for (D0Ind=0; D0Ind<5; D0Ind++, D0Ind_Total++) { /* Iteration on D0 */
			int D0Ind_Last = (D0Ind==4), D0Ind_NextLast = ((D0Ind+1)==4), D0Ind_NextNextLast = ((D0Ind+2)==4);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(D0Ind_Last)) {
				_N_In = _N_In + (28920); _SN_In = ((D0Ind_NextLast)?7200:28920); 
			} else if (!(1)) {
				_N_In = _N_In + (-115680); _SN_In = (28920); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+28920*((D0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			/*====================== Call Kernel LOC_D0 =========================*/
			KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0+28920*((D0Ind_Total)%2));
			KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+57840+28920*((D0Ind_Total)%2));
			KerArg0->W = (unsigned short int) ((D0Ind_Last)?7200:28920);
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			if (_SPP_Out) AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1); /* Wait previous uDMA write Out */
			if (_SP_Out) AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) Out+_P_Out), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn+0+28920*((D0Ind_Total+-1)%2)),
						_SP_Out, 1, UchanHR1);
			AT_L2_COPY(0, ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn+0+28920*((D0Ind_Total)%2)), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57840+28920*((D0Ind_Total)%2)),
					_SC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SPP_Out = _SP_Out;
			_P_Out = _C_Out;_SP_Out = _SC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(D0Ind_Last)) {
				_C_Out = _C_Out + (28920); _SC_Out = ((D0Ind_NextLast)?7200:28920); 
			} else if (!(1)) {
				_C_Out = _C_Out + (-115680); _SC_Out = (28920); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	if (_SPP_Out) AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1); /* Wait previous uDMA write Out */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) Out+_P_Out), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn+0+28920*((D0Ind_Total+-1)%2)), _SP_Out, 1, UchanHR1);
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1); /* Wait current uDMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S20_Conv_10_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 108644 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 6][D0 Dim: Init: 24, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 0 (Total Size: 122880 )[Tile0, 6:[80x13, 4:80x14, 80x5], 24][D0, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[80x13, 4:80x14, 80x5], 24][D0, [0 x 24, 24]]
		Tile0: [0, 24960, 24], Tile1: [21120, 26880, 24], Tile2; [44160, 26880, 24]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 53760 (Total Size: 96 )[D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]]
		Tile0: [0, 96, 96], Tile1: [0, 96, 96], Tile2; [0, 96, 96]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 53856 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 53880 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 53904 (Total Size: 6912 )[D1, [0 x 6912, 6912]][D0, [0 x 6912, 6912]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 6912, 6912]][D0, [0 x 6912, 6912]]
		Tile0: [0, 6912, 6912], Tile1: [0, 6912, 6912], Tile2; [0, 6912, 6912]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 60816 (Total Size: 122880 )[Tile0, 6:[80x12, 4:80x12, 80x4], 24][D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]][Tile0, 6:[80x12], 24]
		Tile0: [0, 23040, 24], Tile1: [23040, 23040, 24], Tile2; [46080, 23040, 24]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 6 logical tiles, 1 physical tiles
			@ 106896 (Total Size: 20 )[Tile0, 6:[20x1, 4:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[20x1, 4:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 106916 (Total Size: 1728 )[D1, [0 x 1728, 1728]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1728, 1728]]
		Tile0: [0, 1728, 1728], Tile1: [0, 1728, 1728], Tile2; [0, 1728, 1728]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+53904);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+53760);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+53856);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+53880);
	KerArg2->Tile_InFeat = (unsigned short int) (24);
	KerArg2->TotalInFeatures = (unsigned short int) (24);
	KerArg2->Tile_InW = (unsigned short int) (80);
	KerArg2->Tile_OutFeat = (unsigned short int) (24);
	KerArg2->Tile_OutW = (unsigned short int) (80);
	KerArg2->Pad_Val = (unsigned short int) (33);
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+106916);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+106896);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 24960, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=23040; _LC_Out=24;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53904), 6912, 0, DmaR_Evt2);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53760), 96, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53856), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53880), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+106896), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1, D1Ind_NextLast = 1;
		for (T0Ind=0; T0Ind<6; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==5), T0Ind_NextLast = ((T0Ind+1)==5);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (23040-(1920*(T0Ind==0))); _SN_In = (((T0Ind_NextLast)?400:1120)*(24)); 
			} else if (!(1)) {
				_N_In = _N_In + (-113280); _SN_In = (1040*(24)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+26880*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+26880*((T0Ind_Total)%2));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+60816+23040*((T0Ind_Total)%2));
				KerArg2->Tile_InH = (unsigned short int) (((T0Ind_Last)?5:14)-1*(T0Ind==0));
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?4:12);
				KerArg2->Pad = (v4s) ((v4s){1,1,1*(T0Ind==0),1*(T0Ind_Last)});
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+106896))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+60816+23040*((T0Ind_Total)%2)),
					_SC_Out, 24, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (23040); _LC_Out = (24); _SC_Out = (((T0Ind_NextLast)?320:960)*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S21_Concat_12(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ In3,
		unsigned char * __restrict__ In4,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 113664 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt4, *DmaR_Evt4 = &_DmaR_Evt4;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	AT_DEFAULTRAM_CL_EVENT _UchanHR1, *UchanHR1 = &_UchanHR1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast, T0Ind_NextNextLast;
	/* User kernel arguments related variables */
	unsigned int _N_In1;
	unsigned int _SN_In1;
	unsigned int _NN_In2;
	unsigned int _SN_In2, _SNN_In2;
	unsigned int _N_In3;
	unsigned int _SN_In3;
	unsigned int _N_In4;
	unsigned int _SN_In4;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 18]
	Ker Arg: In1, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 18 logical tiles, 18 physical tiles
			@ 0 (Total Size: 122880 )[Tile0, 18:[24x296, 16:24x296, 24x88], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 18:[24x296, 16:24x296, 24x88], 1]
		Tile0: [0, 7104, 7104], Tile1: [7104, 7104, 7104], Tile2; [14208, 7104, 7104]
	Ker Arg: In2, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 2
		KerArgItSpace: 18 logical tiles, 18 physical tiles
			@ 14208 (Total Size: 122880 )[Tile0, 18:[24x296, 16:24x296, 24x88], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 18:[24x296, 16:24x296, 24x88], 1]
		Tile0: [0, 7104, 7104], Tile1: [7104, 7104, 7104], Tile2; [14208, 7104, 7104]
	Ker Arg: In3, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 18 logical tiles, 18 physical tiles
			@ 28416 (Total Size: 122880 )[Tile0, 18:[24x296, 16:24x296, 24x88], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 18:[24x296, 16:24x296, 24x88], 1]
		Tile0: [0, 7104, 7104], Tile1: [7104, 7104, 7104], Tile2; [14208, 7104, 7104]
	Ker Arg: In4, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 18 logical tiles, 18 physical tiles
			@ 42624 (Total Size: 122880 )[Tile0, 18:[24x296, 16:24x296, 24x88], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 18:[24x296, 16:24x296, 24x88], 1]
		Tile0: [0, 7104, 7104], Tile1: [7104, 7104, 7104], Tile2; [14208, 7104, 7104]
	Ker Arg: Out, Tiled Space: Tile0
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 18 logical tiles, 18 physical tiles
			@ 56832 (Total Size: 491520 )[Tile0, 18:[96x296, 16:96x296, 96x88], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 18:[96x296, 16:96x296, 96x88], 1]
		Tile0: [0, 28416, 28416], Tile1: [28416, 28416, 28416], Tile2; [56832, 28416, 28416]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->W1 = (unsigned short int) (24);
	KerArg0->W2 = (unsigned short int) (24);
	KerArg0->W3 = (unsigned short int) (24);
	KerArg0->W4 = (unsigned short int) (24);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	_C_Out=0; _SC_Out=28416;
	_SP_Out=0;
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) In2+0), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn+860160+0), 7104, 0, UchanHR1);
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1); /* Wait previous uDMA read In2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) In2+7104), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn+860160+7104), 7104, 0, UchanHR1);
	AT_L2_COPY(0, ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn+860160+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+14208+0), 7104, 0, DmaR_Evt1);
	_NN_In2=7104; _SN_In2=7104;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 7104, 0, DmaR_Evt2);
	_N_In1=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In3+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+28416+0), 7104, 0, DmaR_Evt3);
	_N_In3=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In4+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+42624+0), 7104, 0, DmaR_Evt4);
	_N_In4=0;
	/*============================= End Read Tiles Prolog ===============================*/
	for (T0Ind=0; T0Ind<18; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
		int T0Ind_Last = (T0Ind==17), T0Ind_NextLast = ((T0Ind+1)==17), T0Ind_NextNextLast = ((T0Ind+2)==17);
		/*================================= Prepare Tiles ===================================*/
		_SN_In1 = 0;
		if (!(T0Ind_Last)) {
			_N_In1 = _N_In1 + (7104); _SN_In1 = ((T0Ind_NextLast)?2112:7104); 
		}
		_SNN_In2 = 0;
		if (!(T0Ind_Last)) {
			if (!(T0Ind_NextLast)) {
				_NN_In2 = _NN_In2 + (7104); _SNN_In2 = ((T0Ind_NextNextLast)?2112:7104); 
			}
		}
		_SN_In3 = 0;
		if (!(T0Ind_Last)) {
			_N_In3 = _N_In3 + (7104); _SN_In3 = ((T0Ind_NextLast)?2112:7104); 
		}
		_SN_In4 = 0;
		if (!(T0Ind_Last)) {
			_N_In4 = _N_In4 + (7104); _SN_In4 = ((T0Ind_NextLast)?2112:7104); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read In1 */
		if (_SN_In1) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+_N_In1), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+7104*((T0Ind_Total+1)%2)),
					1*(_SN_In1), 0, DmaR_Evt2);
		}
		AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1); /* Wait previous uDMA read In2 */
		AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In2 before starting the next buffer load from L3 which will overwrite this */
		if (_SNN_In2) {
			AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) In2+_NN_In2), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn+860160+7104*((T0Ind_Total)%2)),
					1*(_SNN_In2), 0, UchanHR1);
		}
		if (_SN_In2) {
			AT_L2_COPY(0, ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn+860160+7104*((T0Ind_Total+1)%2)), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+14208+7104*((T0Ind_Total+1)%2)),
					1*(_SN_In2), 0, DmaR_Evt1);
		}
		AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read In3 */
		if (_SN_In3) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In3+_N_In3), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+28416+7104*((T0Ind_Total+1)%2)),
					1*(_SN_In3), 0, DmaR_Evt3);
		}
		AT_L2_WAIT(0, DmaR_Evt4); /* Wait previous DMA read In4 */
		if (_SN_In4) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In4+_N_In4), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+42624+7104*((T0Ind_Total+1)%2)),
					1*(_SN_In4), 0, DmaR_Evt4);
		}
		/*============================= End Read Tiles ======================================*/
		/*====================== Call Kernel LOC_LOOP =========================*/
		KerArg0->Out = (void *__restrict__) (best_L1_Memory+56832+28416*((T0Ind_Total)%2));
		KerArg0->H = (unsigned short int) (T0Ind_Last?88:296);
		KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0+7104*((T0Ind_Total)%2));
		KerArg0->In2 = (void *__restrict__) (best_L1_Memory+14208+7104*((T0Ind_Total)%2));
		KerArg0->In3 = (void *__restrict__) (best_L1_Memory+28416+7104*((T0Ind_Total)%2));
		KerArg0->In4 = (void *__restrict__) (best_L1_Memory+42624+7104*((T0Ind_Total)%2));
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
		/*================================= Write Tiles =====================================*/
		if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
		AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+56832+28416*((T0Ind_Total)%2)),
				_SC_Out, 1, DmaW_Evt1);
		/*============================= End Write Tiles =====================================*/
		/*================================= Update Arg Pipeline =============================*/
		_SN_In2 = _SNN_In2;
		_SP_Out = _SC_Out;
		/*============================= End Update Arg Pipeline =============================*/
		/*================================= Prepare Tiles ===================================*/
		_SC_Out = 0;
		if (!(T0Ind_Last)) {
			_C_Out = _C_Out + (28416); _SC_Out = ((T0Ind_NextLast)?8448:28416); 
		}
		/*============================= End Prepare Tiles ===================================*/
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S24_Conv_13_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 110804 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	KerConvLinReduct_SQ8_T S_KerArg3, *KerArg3 = &S_KerArg3;
	Ker_MM_Pool_USQ8_T S_KerArg4, *KerArg4 = &S_KerArg4;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _N_In;
	unsigned int _SN_In;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 16][D0 Dim: Init: 96, Tiled: 1]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 16 logical tiles, 16 physical tiles
			@ 105664 (Total Size: 40960 )[Tile0, 16:[40x2, 14:40x2, 40x2], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 16:[40x2], 32]
		Tile0: [0, 2560, 2560], Tile1: [2560, 2560, 2560], Tile2; [5120, 2560, 2560]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 61440 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 61568 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 61600 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 61632 (Total Size: 3072 )[D1, [0 x 3072, 3072]][D0, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 3072, 3072]][D0, [0 x 96, 96]]
		Tile0: [0, 3072, 3072], Tile1: [0, 3072, 3072], Tile2; [0, 3072, 3072]
	Ker Arg: ConvOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 16 logical tiles, 1 physical tiles
			@ 64704 (Total Size: 655360 )[Tile0, 16:[80x4, 14:80x4, 80x4], 128][D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]][Tile0, 16:[80x4], 128]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 16 logical tiles, 16 physical tiles
			@ 0 (Total Size: 491520 )[Tile0, 16:[80x4, 14:80x4, 80x4], 96][D0, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 16:[80x4, 14:80x4, 80x4], 96][D0, [0 x 96, 96]]
		Tile0: [0, 30720, 96], Tile1: [30720, 30720, 96], Tile2; [61440, 30720, 96]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 16 logical tiles, 1 physical tiles
			@ 110784 (Total Size: 20 )[Tile0, 16:[20x1, 14:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 16:[20x1, 14:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg3->In = (int *__restrict__) (best_L1_Memory+64704);
	KerArg3->Out = (void *__restrict__) (best_L1_Memory+64704);
	KerArg3->Feat = (unsigned short int) (32);
	KerArg3->W = (unsigned short int) (80);
	KerArg3->H = (unsigned short int) (4);
	KerArg3->Scale = (unsigned char *__restrict__) (best_L1_Memory+61568);
	KerArg3->ScaleN = (unsigned char *__restrict__) (best_L1_Memory+61600);
	KerArg3->Infos = (signed char *__restrict__) (best_L1_Memory+110784);
	KerArg3->Extra = (void *) (0);
	KerArg4->In = (unsigned char * __restrict__) (best_L1_Memory+64704);
	KerArg4->W = (unsigned short int) (80);
	KerArg4->H = (unsigned short int) (4);
	KerArg4->Fx = (unsigned short int) (2);
	KerArg4->Fy = (unsigned short int) (2);
	KerArg4->Sx = (unsigned char) (2);
	KerArg4->Sy = (unsigned char) (2);
	KerArg4->Pad = (v4s) 0;
	KerArg4->Feat = (unsigned short int) (32);
	KerArg4->Wo = (unsigned short int) (40);
	KerArg4->Ho = (unsigned short int) (2);
	KerArg4->Infos = (signed char * __restrict__) (best_L1_Memory+110784);
	KerArg4->Extra = (void *) (0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 30720, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=2560;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+61632), 3072, 0, DmaR_Evt2);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+61440), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+61568), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+61600), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+110784), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1, D1Ind_NextLast = 1;
		for (T0Ind=0; T0Ind<16; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==15), T0Ind_NextLast = ((T0Ind+1)==15);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (30720); _SN_In = (320*(96)); 
			} else if (!(1)) {
				_N_In = _N_In + (-460800); _SN_In = (320*(96)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+30720*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerConv1x1_SmallHW_Stride1_NE16Seq(
					(unsigned char * __restrict__) (best_L1_Memory+0+30720*((T0Ind_Total)%2)),  // In
					(unsigned char * __restrict__) (best_L1_Memory+64704),  // Out
					(int * __restrict__) (best_L1_Memory+61440),  // Bias
					(unsigned char * __restrict__) (best_L1_Memory+61632),  // Filter
					(unsigned char * __restrict__) (best_L1_Memory+61568),  // Scale
					(unsigned char * __restrict__) (best_L1_Memory+61600),  // ScaleN
					(unsigned int) (((96) % (16))?(((96) / (16)) + (1)):((96) / (16))),  // Nb_KI
					(unsigned int) (((96) % (16))?((96) % (16)):(16)),  // Rem_KI
					(unsigned int) (((32) % (32))?(((32) / (32)) + (1)):((32) / (32))),  // Nb_KO
					(unsigned int) (((32) % (32))?((32) % (32)):(32)),  // Rem_KO
					(unsigned int) (((4) * (80)) / (3)),  // Nb_HO
					(unsigned int) (((4) * (80)) % (3)),  // Rem_HO
					(unsigned int) (0),  // Nb_WO
					(unsigned int) (0),  // Rem_WO
					(unsigned int) (0),  // Rem_HI
					(unsigned int) (0),  // Rem_WI
					(unsigned int) ((96) * (1)),  // InD0
					(unsigned int) (((96) * (80)) * (1)),  // InD1
					(unsigned int) (0),  // InD2
					(unsigned int) (16),  // WD0
					(unsigned int) (0),  // WD1
					(unsigned int) (0),  // WD2
					(unsigned int) (32),  // OutD0
					(unsigned int) ((32) * (4)),  // OutD1
					(unsigned int) (0),  // OutD2
					(v4s) 0,  // Pad
					(unsigned int) (70),  // PadVal
					(unsigned int) (((int *)(best_L1_Memory+110784))[4]),  // WOffset
					(unsigned char) ((1)),  // LastD0
					(unsigned char) ((1)),  // FirstD0
					(unsigned int) (62947415)  // NE16JobCfg
				);
			} /* End iteration on D0 */
			/*====================== Call Kernel LOC_D0_EPILOG =========================*/
			AT_FORK(gap_ncore(), (void *) KerReductIO_CC_NoScale_LeakyReLU_USQ8, (void *) KerArg3);
			__CALL(KerReductIO_CC_NoScale_LeakyReLU_USQ8, KerArg3);
			KerArg4->FirstTile = (unsigned char) ((T0Ind==0));
			KerArg4->Out = (unsigned char * __restrict__) (best_L1_Memory+105664+2560*((T0Ind_Total)%2));
			AT_FORK(gap_ncore(), (void *) KerParMaxPoolNxMStrideSxSy_HWC_USQ8, (void *) KerArg4);
			__CALL(KerParMaxPoolNxMStrideSxSy_HWC_USQ8, KerArg4);
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+105664+2560*((T0Ind_Total)%2)),
					_SC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (2560); _SC_Out = (80*(32)); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S27_Conv_16_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 85460 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 32, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 40960 )[Tile0, 1:[40x32], 32][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x32], 32][D0, [0 x 32, 32]]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 40960 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41088 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41120 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41152 (Total Size: 1024 )[D1, [0 x 1024, 1024]][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1024, 1024]][D0, [0 x 32, 32]]
		Tile0: [0, 1024, 1024], Tile1: [0, 1024, 1024], Tile2; [0, 1024, 1024]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 42176 (Total Size: 40960 )[Tile0, 1:[40x32], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 1:[40x32], 32]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 83136 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 83156 (Total Size: 2304 )[D1, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+41152);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+40960);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+42176);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+41088);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+41120);
	KerArg2->Tile_InFeat = (unsigned short int) (32);
	KerArg2->TotalInFeatures = (unsigned short int) (32);
	KerArg2->Tile_InH = (unsigned short int) (32);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutFeat = (unsigned short int) (32);
	KerArg2->Tile_OutH = (unsigned short int) (32);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (49);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+83156);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+83136);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 40960, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41152), 1024, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+40960), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41088), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41120), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+83136), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+83136))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+42176), 40960, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S30_Conv_18_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 85460 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 32, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 40960 )[Tile0, 1:[40x32], 32][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x32], 32][D0, [0 x 32, 32]]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 40960 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41088 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41120 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41152 (Total Size: 1024 )[D1, [0 x 1024, 1024]][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1024, 1024]][D0, [0 x 32, 32]]
		Tile0: [0, 1024, 1024], Tile1: [0, 1024, 1024], Tile2; [0, 1024, 1024]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 42176 (Total Size: 40960 )[Tile0, 1:[40x32], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 1:[40x32], 32]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 83136 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 83156 (Total Size: 2304 )[D1, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+41152);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+40960);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+42176);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+41088);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+41120);
	KerArg2->Tile_InFeat = (unsigned short int) (32);
	KerArg2->TotalInFeatures = (unsigned short int) (32);
	KerArg2->Tile_InH = (unsigned short int) (32);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutFeat = (unsigned short int) (32);
	KerArg2->Tile_OutH = (unsigned short int) (32);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (49);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+83156);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+83136);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 40960, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41152), 1024, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+40960), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41088), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41120), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+83136), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+83136))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+42176), 40960, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S31_Conv_18_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 81928 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 40960, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 40960 )[D0, [0 x 40960, 40960]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40960, 40960]]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 40960 (Total Size: 40960 )[D0, [0 x 40960, 40960]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40960, 40960]]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 81920 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+40960);
	KerArg0->W = (unsigned short int) (40960);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+81920);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 40960, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+81920), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+40960), 40960, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S34_Conv_20_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 93652 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 32, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 40960 )[Tile0, 1:[40x32], 32][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x32], 32][D0, [0 x 32, 32]]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 40960 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41088 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41120 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41152 (Total Size: 9216 )[D1, [0 x 9216, 9216]][D0, [0 x 288, 288]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 9216, 9216]][D0, [0 x 288, 288]]
		Tile0: [0, 9216, 9216], Tile1: [0, 9216, 9216], Tile2; [0, 9216, 9216]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 50368 (Total Size: 40960 )[Tile0, 1:[40x32], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 1:[40x32], 32]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 91328 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 91348 (Total Size: 2304 )[D1, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+41152);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+40960);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+50368);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+41088);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+41120);
	KerArg2->Tile_InFeat = (unsigned short int) (32);
	KerArg2->TotalInFeatures = (unsigned short int) (32);
	KerArg2->Tile_InH = (unsigned short int) (32);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutFeat = (unsigned short int) (32);
	KerArg2->Tile_OutH = (unsigned short int) (32);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (28);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+91348);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+91328);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 40960, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41152), 9216, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+40960), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41088), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41120), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+91328), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+91328))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+50368), 40960, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S35_Conv_20_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 81928 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 40960, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 40960 )[D0, [0 x 40960, 40960]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40960, 40960]]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 40960 (Total Size: 40960 )[D0, [0 x 40960, 40960]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40960, 40960]]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 81920 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+40960);
	KerArg0->W = (unsigned short int) (40960);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+81920);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 40960, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+81920), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+40960), 40960, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S38_Conv_22_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 93652 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 32, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 40960 )[Tile0, 1:[40x32], 32][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x32], 32][D0, [0 x 32, 32]]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 40960 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41088 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41120 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41152 (Total Size: 9216 )[D1, [0 x 9216, 9216]][D0, [0 x 288, 288]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 9216, 9216]][D0, [0 x 288, 288]]
		Tile0: [0, 9216, 9216], Tile1: [0, 9216, 9216], Tile2; [0, 9216, 9216]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 50368 (Total Size: 40960 )[Tile0, 1:[40x32], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 1:[40x32], 32]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 91328 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 91348 (Total Size: 2304 )[D1, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+41152);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+40960);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+50368);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+41088);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+41120);
	KerArg2->Tile_InFeat = (unsigned short int) (32);
	KerArg2->TotalInFeatures = (unsigned short int) (32);
	KerArg2->Tile_InH = (unsigned short int) (32);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutFeat = (unsigned short int) (32);
	KerArg2->Tile_OutH = (unsigned short int) (32);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (26);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+91348);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+91328);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 40960, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41152), 9216, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+40960), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41088), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41120), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+91328), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+91328))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+50368), 40960, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S39_Concat_24(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ In3,
		unsigned char * __restrict__ In4,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 114688 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt4, *DmaR_Evt4 = &_DmaR_Evt4;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	/* User kernel arguments related variables */
	unsigned int _N_In1;
	unsigned int _SN_In1;
	unsigned int _N_In2;
	unsigned int _SN_In2;
	unsigned int _N_In3;
	unsigned int _SN_In3;
	unsigned int _N_In4;
	unsigned int _SN_In4;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 6]
	Ker Arg: In1, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 0 (Total Size: 40960 )[Tile0, 6:[32x224, 4:32x224, 32x160], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[32x224, 4:32x224, 32x160], 1]
		Tile0: [0, 7168, 7168], Tile1: [7168, 7168, 7168], Tile2; [14336, 7168, 7168]
	Ker Arg: In2, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 14336 (Total Size: 40960 )[Tile0, 6:[32x224, 4:32x224, 32x160], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[32x224, 4:32x224, 32x160], 1]
		Tile0: [0, 7168, 7168], Tile1: [7168, 7168, 7168], Tile2; [14336, 7168, 7168]
	Ker Arg: In3, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 28672 (Total Size: 40960 )[Tile0, 6:[32x224, 4:32x224, 32x160], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[32x224, 4:32x224, 32x160], 1]
		Tile0: [0, 7168, 7168], Tile1: [7168, 7168, 7168], Tile2; [14336, 7168, 7168]
	Ker Arg: In4, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 43008 (Total Size: 40960 )[Tile0, 6:[32x224, 4:32x224, 32x160], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[32x224, 4:32x224, 32x160], 1]
		Tile0: [0, 7168, 7168], Tile1: [7168, 7168, 7168], Tile2; [14336, 7168, 7168]
	Ker Arg: Out, Tiled Space: Tile0
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 57344 (Total Size: 163840 )[Tile0, 6:[128x224, 4:128x224, 128x160], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[128x224, 4:128x224, 128x160], 1]
		Tile0: [0, 28672, 28672], Tile1: [28672, 28672, 28672], Tile2; [57344, 28672, 28672]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->W1 = (unsigned short int) (32);
	KerArg0->W2 = (unsigned short int) (32);
	KerArg0->W3 = (unsigned short int) (32);
	KerArg0->W4 = (unsigned short int) (32);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	_C_Out=0; _SC_Out=28672;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 7168, 0, DmaR_Evt1);
	_N_In1=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In2+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+14336+0), 7168, 0, DmaR_Evt2);
	_N_In2=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In3+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+28672+0), 7168, 0, DmaR_Evt3);
	_N_In3=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In4+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+43008+0), 7168, 0, DmaR_Evt4);
	_N_In4=0;
	/*============================= End Read Tiles Prolog ===============================*/
	for (T0Ind=0; T0Ind<6; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
		int T0Ind_Last = (T0Ind==5), T0Ind_NextLast = ((T0Ind+1)==5);
		/*================================= Prepare Tiles ===================================*/
		_SN_In1 = 0;
		if (!(T0Ind_Last)) {
			_N_In1 = _N_In1 + (7168); _SN_In1 = ((T0Ind_NextLast)?5120:7168); 
		}
		_SN_In2 = 0;
		if (!(T0Ind_Last)) {
			_N_In2 = _N_In2 + (7168); _SN_In2 = ((T0Ind_NextLast)?5120:7168); 
		}
		_SN_In3 = 0;
		if (!(T0Ind_Last)) {
			_N_In3 = _N_In3 + (7168); _SN_In3 = ((T0Ind_NextLast)?5120:7168); 
		}
		_SN_In4 = 0;
		if (!(T0Ind_Last)) {
			_N_In4 = _N_In4 + (7168); _SN_In4 = ((T0Ind_NextLast)?5120:7168); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In1 */
		if (_SN_In1) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+_N_In1), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+7168*((T0Ind_Total+1)%2)),
					1*(_SN_In1), 0, DmaR_Evt1);
		}
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read In2 */
		if (_SN_In2) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In2+_N_In2), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+14336+7168*((T0Ind_Total+1)%2)),
					1*(_SN_In2), 0, DmaR_Evt2);
		}
		AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read In3 */
		if (_SN_In3) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In3+_N_In3), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+28672+7168*((T0Ind_Total+1)%2)),
					1*(_SN_In3), 0, DmaR_Evt3);
		}
		AT_L2_WAIT(0, DmaR_Evt4); /* Wait previous DMA read In4 */
		if (_SN_In4) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In4+_N_In4), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+43008+7168*((T0Ind_Total+1)%2)),
					1*(_SN_In4), 0, DmaR_Evt4);
		}
		/*============================= End Read Tiles ======================================*/
		/*====================== Call Kernel LOC_LOOP =========================*/
		KerArg0->Out = (void *__restrict__) (best_L1_Memory+57344+28672*((T0Ind_Total)%2));
		KerArg0->H = (unsigned short int) (T0Ind_Last?160:224);
		KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0+7168*((T0Ind_Total)%2));
		KerArg0->In2 = (void *__restrict__) (best_L1_Memory+14336+7168*((T0Ind_Total)%2));
		KerArg0->In3 = (void *__restrict__) (best_L1_Memory+28672+7168*((T0Ind_Total)%2));
		KerArg0->In4 = (void *__restrict__) (best_L1_Memory+43008+7168*((T0Ind_Total)%2));
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
		/*================================= Write Tiles =====================================*/
		if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
		AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57344+28672*((T0Ind_Total)%2)),
				_SC_Out, 1, DmaW_Evt1);
		/*============================= End Write Tiles =====================================*/
		/*================================= Update Arg Pipeline =============================*/
		_SP_Out = _SC_Out;
		/*============================= End Update Arg Pipeline =============================*/
		/*================================= Prepare Tiles ===================================*/
		_SC_Out = 0;
		if (!(T0Ind_Last)) {
			_C_Out = _C_Out + (28672); _SC_Out = ((T0Ind_NextLast)?20480:28672); 
		}
		/*============================= End Prepare Tiles ===================================*/
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S42_Conv_25_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 87556 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Total=0, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _N_Filter;
	unsigned int _SN_Filter;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 2][Tile0 Dim: 6][D0 Dim: Init: 128, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 0 (Total Size: 163840 )[Tile0, 6:[40x6, 4:40x6, 40x2], 128][D0, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[40x6, 4:40x6, 40x2], 128][D0, [0 x 128, 128]]
		Tile0: [0, 30720, 128], Tile1: [30720, 30720, 128], Tile2; [61440, 30720, 128]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 61440 (Total Size: 160 )[D1, [1 x 128, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 32]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 61600 (Total Size: 40 )[D1, [1 x 32, 8]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 8]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 61640 (Total Size: 40 )[D1, [1 x 32, 8]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 8]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: D1
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 2 logical tiles, 2 physical tiles
			@ 61680 (Total Size: 5120 )[D1, [1 x 4096, 1024]][D0, [0 x 4096, 4096]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 4096, 1024]][D0, [0 x 4096, 4096]]
		Tile0: [0, 4096, 4096], Tile1: [4096, 1024, 1024], Tile2; [0, 4096, 4096]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 12 logical tiles, 12 physical tiles
			@ 69872 (Total Size: 51200 )[Tile0, 6:[40x6, 4:40x6, 40x2], 40][D1, [1 x 32, 8]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 8]][Tile0, 6:[40x6, 40x2], 40]
		Tile0: [0, 7680, 32], Tile1: [9600, 7680, 32], Tile2; [19200, 7680, 32]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 6 logical tiles, 1 physical tiles
			@ 85232 (Total Size: 20 )[Tile0, 6:[20x1, 4:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[20x1, 4:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 85252 (Total Size: 2880 )[D1, [1 x 2304, 576]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 2304, 576]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Tile_InFeat = (unsigned short int) (128);
	KerArg2->TotalInFeatures = (unsigned short int) (128);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (21);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+85252);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+85232);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 30720, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=7680; _LC_Out=32;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+61680+0), 4096, 0, DmaR_Evt2);
	_N_Filter=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+61440), 160, 0, DmaR_Evt3);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+61600), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+61640), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+85232), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	for (D1Ind=0; D1Ind<2; D1Ind++, D1Ind_Total++) { /* Iteration on D1 */
		int D1Ind_Last = (D1Ind==1), D1Ind_NextLast = ((D1Ind+1)==1);
		/*================================= Prepare Tiles ===================================*/
		_SN_Filter = 0;
		if (!(D1Ind_Last)) {
			_N_Filter = _N_Filter + (4096); _SN_Filter = ((1)?1024:4096); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Filter */
		if (_SN_Filter) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+_N_Filter), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+61680+4096*((D1Ind_Total+1)%2)),
					1*(_SN_Filter), 0, DmaR_Evt2);
		}
		/*============================= End Read Tiles ======================================*/
		for (T0Ind=0; T0Ind<6; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==5), T0Ind_NextLast = ((T0Ind+1)==5);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (30720); _SN_In = (((T0Ind_NextLast)?80:240)*(128)); 
			} else if (!(D1Ind_Last)) {
				_N_In = _N_In + (-153600); _SN_In = (240*(128)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+30720*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+30720*((T0Ind_Total)%2));
				KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+61680+4096*((D1Ind_Total)%2));
				KerArg2->Bias = (int * __restrict__) (best_L1_Memory+61440+((D1Ind)*128));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+69872+7680*((T0Ind_Total)%2));
				KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+61600+((D1Ind)*32));
				KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+61640+((D1Ind)*32));
				KerArg2->Tile_InH = (unsigned short int) (T0Ind_Last?2:6);
				KerArg2->Tile_OutFeat = (unsigned short int) ((D1Ind_Last)?8:32);
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?2:6);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+85232))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+69872+7680*((T0Ind_Total)%2)),
					_SC_Out, 40, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (9600); _LC_Out = ((D1Ind_Last)?8:32); _SC_Out = (((T0Ind_NextLast)?80:240)*_LC_Out); 
			} else if (!(D1Ind_Last)) {
				_C_Out = _C_Out + (32)+(-48000); _LC_Out = ((1)?8:32); _SC_Out = (240*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
		/*================================= Update Arg Pipeline =============================*/
		/*============================= End Update Arg Pipeline =============================*/
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S43_MaxPool_27(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 64016 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	Ker_MM_Pool_USQ8_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 51200 )[Tile0, 1:[40x32], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40, 40]][Tile0, 1:[40x32], 40]
		Tile0: [0, 51200, 51200], Tile1: [0, 51200, 51200], Tile2; [0, 51200, 51200]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51200 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 64000 (Total Size: 13 )[Tile0, 1:[13x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[13x1], 1]
		Tile0: [0, 13, 13], Tile1: [0, 13, 13], Tile2; [0, 13, 13]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg0->W = (unsigned short int) (40);
	KerArg0->H = (unsigned short int) (32);
	KerArg0->Fx = (unsigned short int) (2);
	KerArg0->Fy = (unsigned short int) (2);
	KerArg0->Sx = (unsigned char) (2);
	KerArg0->Sy = (unsigned char) (2);
	KerArg0->FirstTile = (unsigned char) ((1));
	KerArg0->Pad = (v4s) 0;
	KerArg0->Out = (unsigned char * __restrict__) (best_L1_Memory+51200);
	KerArg0->Feat = (unsigned short int) (40);
	KerArg0->Wo = (unsigned short int) (20);
	KerArg0->Ho = (unsigned short int) (16);
	KerArg0->Infos = (signed char * __restrict__) (best_L1_Memory+64000);
	KerArg0->Extra = (void *) (0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 51200, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+64000), 13, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on D0 */
		int D0Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			/*====================== Call Kernel LOC_LOOP =========================*/
			AT_FORK(gap_ncore(), (void *) KerParMaxPoolNxMStrideSxSy_HWC_USQ8, (void *) KerArg0);
			__CALL(KerParMaxPoolNxMStrideSxSy_HWC_USQ8, KerArg0);
		} /* End iteration on Tile0 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51200), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S46_Conv_28_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 30660 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 40, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 160 )[D1, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 160, 160]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12960 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13000 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13040 (Total Size: 1920 )[D1, [0 x 1920, 1920]][D0, [0 x 1920, 1920]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1920, 1920]][D0, [0 x 1920, 1920]]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 14960 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 27760 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 27780 (Total Size: 2880 )[D1, [0 x 2880, 2880]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2880, 2880]]
		Tile0: [0, 2880, 2880], Tile1: [0, 2880, 2880], Tile2; [0, 2880, 2880]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+13040);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+12800);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+14960);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+12960);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+13000);
	KerArg2->Tile_InFeat = (unsigned short int) (40);
	KerArg2->TotalInFeatures = (unsigned short int) (40);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (40);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (26);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+27780);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+27760);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13040), 1920, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 160, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12960), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13000), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+27760), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+27760))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+14960), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S49_Conv_30_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 30660 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 40, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 160 )[D1, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 160, 160]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12960 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13000 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13040 (Total Size: 1920 )[D1, [0 x 1920, 1920]][D0, [0 x 1920, 1920]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1920, 1920]][D0, [0 x 1920, 1920]]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 14960 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 27760 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 27780 (Total Size: 2880 )[D1, [0 x 2880, 2880]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2880, 2880]]
		Tile0: [0, 2880, 2880], Tile1: [0, 2880, 2880], Tile2; [0, 2880, 2880]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+13040);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+12800);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+14960);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+12960);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+13000);
	KerArg2->Tile_InFeat = (unsigned short int) (40);
	KerArg2->TotalInFeatures = (unsigned short int) (40);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (40);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (26);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+27780);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+27760);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13040), 1920, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 160, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12960), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13000), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+27760), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+27760))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+14960), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S50_Conv_30_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25608 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 12800, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+12800);
	KerArg0->W = (unsigned short int) (12800);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+25600);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S53_Conv_32_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 46020 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 40, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 160 )[D1, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 160, 160]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12960 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13000 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13040 (Total Size: 17280 )[D1, [0 x 17280, 17280]][D0, [0 x 17280, 17280]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 17280, 17280]][D0, [0 x 17280, 17280]]
		Tile0: [0, 17280, 17280], Tile1: [0, 17280, 17280], Tile2; [0, 17280, 17280]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 30320 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 43120 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 43140 (Total Size: 2880 )[D1, [0 x 2880, 2880]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2880, 2880]]
		Tile0: [0, 2880, 2880], Tile1: [0, 2880, 2880], Tile2; [0, 2880, 2880]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+13040);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+12800);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+30320);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+12960);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+13000);
	KerArg2->Tile_InFeat = (unsigned short int) (40);
	KerArg2->TotalInFeatures = (unsigned short int) (40);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (40);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (20);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+43140);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+43120);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13040), 17280, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 160, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12960), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13000), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+43120), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+43120))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+30320), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S54_Conv_32_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25608 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 12800, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+12800);
	KerArg0->W = (unsigned short int) (12800);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+25600);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S57_Conv_34_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 46020 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 40, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 160 )[D1, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 160, 160]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12960 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13000 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13040 (Total Size: 17280 )[D1, [0 x 17280, 17280]][D0, [0 x 17280, 17280]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 17280, 17280]][D0, [0 x 17280, 17280]]
		Tile0: [0, 17280, 17280], Tile1: [0, 17280, 17280], Tile2; [0, 17280, 17280]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 30320 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 43120 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 43140 (Total Size: 2880 )[D1, [0 x 2880, 2880]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2880, 2880]]
		Tile0: [0, 2880, 2880], Tile1: [0, 2880, 2880], Tile2; [0, 2880, 2880]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+13040);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+12800);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+30320);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+12960);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+13000);
	KerArg2->Tile_InFeat = (unsigned short int) (40);
	KerArg2->TotalInFeatures = (unsigned short int) (40);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (40);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (28);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+43140);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+43120);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13040), 17280, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 160, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12960), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13000), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+43120), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+43120))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+30320), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S58_Concat_36(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ In3,
		unsigned char * __restrict__ In4,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 102400 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1]
	Ker Arg: In1, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: In2, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: In3, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: In4, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 38400 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51200 (Total Size: 51200 )[Tile0, 1:[160x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[160x320], 1]
		Tile0: [0, 51200, 51200], Tile1: [0, 51200, 51200], Tile2; [0, 51200, 51200]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->Out = (void *__restrict__) (best_L1_Memory+51200);
	KerArg0->H = (unsigned short int) (320);
	KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0);
	KerArg0->W1 = (unsigned short int) (40);
	KerArg0->In2 = (void *__restrict__) (best_L1_Memory+12800);
	KerArg0->W2 = (unsigned short int) (40);
	KerArg0->In3 = (void *__restrict__) (best_L1_Memory+25600);
	KerArg0->W3 = (unsigned short int) (40);
	KerArg0->In4 = (void *__restrict__) (best_L1_Memory+38400);
	KerArg0->W4 = (unsigned short int) (40);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In2+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In3+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 12800, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In4+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+38400), 12800, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In4 */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		/*====================== Call Kernel LOC_LOOP =========================*/
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51200), 51200, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S61_Conv_37_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 73540 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 160, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 51200 )[Tile0, 1:[20x16], 160][D0, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 160][D0, [0 x 160, 160]]
		Tile0: [0, 51200, 51200], Tile1: [0, 51200, 51200], Tile2; [0, 51200, 51200]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51200 (Total Size: 160 )[D1, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 160, 160]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51360 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51400 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51440 (Total Size: 6400 )[D1, [0 x 6400, 6400]][D0, [0 x 6400, 6400]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 6400, 6400]][D0, [0 x 6400, 6400]]
		Tile0: [0, 6400, 6400], Tile1: [0, 6400, 6400], Tile2; [0, 6400, 6400]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 57840 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 70640 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 70660 (Total Size: 2880 )[D1, [0 x 2880, 2880]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2880, 2880]]
		Tile0: [0, 2880, 2880], Tile1: [0, 2880, 2880], Tile2; [0, 2880, 2880]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+51440);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+51200);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+57840);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+51360);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+51400);
	KerArg2->Tile_InFeat = (unsigned short int) (160);
	KerArg2->TotalInFeatures = (unsigned short int) (160);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (40);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (25);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+70660);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+70640);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 51200, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51440), 6400, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51200), 160, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51360), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51400), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+70640), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+70640))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57840), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S64_Conv_39_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 30660 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 40, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 160 )[D1, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 160, 160]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12960 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13000 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13040 (Total Size: 1920 )[D1, [0 x 1920, 1920]][D0, [0 x 1920, 1920]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1920, 1920]][D0, [0 x 1920, 1920]]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 14960 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 27760 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 27780 (Total Size: 2880 )[D1, [0 x 2880, 2880]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2880, 2880]]
		Tile0: [0, 2880, 2880], Tile1: [0, 2880, 2880], Tile2; [0, 2880, 2880]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+13040);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+12800);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+14960);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+12960);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+13000);
	KerArg2->Tile_InFeat = (unsigned short int) (40);
	KerArg2->TotalInFeatures = (unsigned short int) (40);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (40);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (15);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+27780);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+27760);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13040), 1920, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 160, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12960), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13000), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+27760), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+27760))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+14960), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S67_Conv_41_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 30660 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 40, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 160 )[D1, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 160, 160]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12960 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13000 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 13040 (Total Size: 1920 )[D1, [0 x 1920, 1920]][D0, [0 x 1920, 1920]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1920, 1920]][D0, [0 x 1920, 1920]]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 14960 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 27760 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 27780 (Total Size: 2880 )[D1, [0 x 2880, 2880]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2880, 2880]]
		Tile0: [0, 2880, 2880], Tile1: [0, 2880, 2880], Tile2; [0, 2880, 2880]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+13040);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+12800);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+14960);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+12960);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+13000);
	KerArg2->Tile_InFeat = (unsigned short int) (40);
	KerArg2->TotalInFeatures = (unsigned short int) (40);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (40);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (15);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+27780);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+27760);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13040), 1920, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 160, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12960), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13000), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+27760), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+27760))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+14960), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S68_Conv_41_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25608 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 12800, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+12800);
	KerArg0->W = (unsigned short int) (12800);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+25600);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S69_MaxPool_43(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25616 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	Ker_MM_Pool_USQ8_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 13 )[Tile0, 1:[13x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[13x1], 1]
		Tile0: [0, 13, 13], Tile1: [0, 13, 13], Tile2; [0, 13, 13]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg0->W = (unsigned short int) (20);
	KerArg0->H = (unsigned short int) (16);
	KerArg0->Fx = (unsigned short int) (5);
	KerArg0->Fy = (unsigned short int) (5);
	KerArg0->Sx = (unsigned char) (1);
	KerArg0->Sy = (unsigned char) (1);
	KerArg0->FirstTile = (unsigned char) ((1));
	KerArg0->Pad = (v4s) ((v4s){2,2,2,2});
	KerArg0->Out = (unsigned char * __restrict__) (best_L1_Memory+12800);
	KerArg0->Feat = (unsigned short int) (40);
	KerArg0->Wo = (unsigned short int) (20);
	KerArg0->Ho = (unsigned short int) (16);
	KerArg0->Infos = (signed char * __restrict__) (best_L1_Memory+25600);
	KerArg0->Extra = (void *) (0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 13, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on D0 */
		int D0Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			/*====================== Call Kernel LOC_LOOP =========================*/
			AT_FORK(gap_ncore(), (void *) KerParMaxPoolNxMStrideSxSy_HWC_USQ8, (void *) KerArg0);
			__CALL(KerParMaxPoolNxMStrideSxSy_HWC_USQ8, KerArg0);
		} /* End iteration on Tile0 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S70_MaxPool_43_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25608 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 12800, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+12800);
	KerArg0->W = (unsigned short int) (12800);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+25600);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S71_MaxPool_44(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25616 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	Ker_MM_Pool_USQ8_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 13 )[Tile0, 1:[13x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[13x1], 1]
		Tile0: [0, 13, 13], Tile1: [0, 13, 13], Tile2; [0, 13, 13]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg0->W = (unsigned short int) (20);
	KerArg0->H = (unsigned short int) (16);
	KerArg0->Fx = (unsigned short int) (9);
	KerArg0->Fy = (unsigned short int) (9);
	KerArg0->Sx = (unsigned char) (1);
	KerArg0->Sy = (unsigned char) (1);
	KerArg0->FirstTile = (unsigned char) ((1));
	KerArg0->Pad = (v4s) ((v4s){4,4,4,4});
	KerArg0->Out = (unsigned char * __restrict__) (best_L1_Memory+12800);
	KerArg0->Feat = (unsigned short int) (40);
	KerArg0->Wo = (unsigned short int) (20);
	KerArg0->Ho = (unsigned short int) (16);
	KerArg0->Infos = (signed char * __restrict__) (best_L1_Memory+25600);
	KerArg0->Extra = (void *) (0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 13, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on D0 */
		int D0Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			/*====================== Call Kernel LOC_LOOP =========================*/
			AT_FORK(gap_ncore(), (void *) KerParMaxPoolNxMStrideSxSy_HWC_USQ8, (void *) KerArg0);
			__CALL(KerParMaxPoolNxMStrideSxSy_HWC_USQ8, KerArg0);
		} /* End iteration on Tile0 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S72_MaxPool_44_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25608 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 12800, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+12800);
	KerArg0->W = (unsigned short int) (12800);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+25600);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S73_MaxPool_45(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25616 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	Ker_MM_Pool_USQ8_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 13 )[Tile0, 1:[13x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[13x1], 1]
		Tile0: [0, 13, 13], Tile1: [0, 13, 13], Tile2; [0, 13, 13]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg0->W = (unsigned short int) (20);
	KerArg0->H = (unsigned short int) (16);
	KerArg0->Fx = (unsigned short int) (13);
	KerArg0->Fy = (unsigned short int) (13);
	KerArg0->Sx = (unsigned char) (1);
	KerArg0->Sy = (unsigned char) (1);
	KerArg0->FirstTile = (unsigned char) ((1));
	KerArg0->Pad = (v4s) ((v4s){6,6,6,6});
	KerArg0->Out = (unsigned char * __restrict__) (best_L1_Memory+12800);
	KerArg0->Feat = (unsigned short int) (40);
	KerArg0->Wo = (unsigned short int) (20);
	KerArg0->Ho = (unsigned short int) (16);
	KerArg0->Infos = (signed char * __restrict__) (best_L1_Memory+25600);
	KerArg0->Extra = (void *) (0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 13, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on D0 */
		int D0Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			/*====================== Call Kernel LOC_LOOP =========================*/
			AT_FORK(gap_ncore(), (void *) KerParMaxPoolNxMStrideSxSy_HWC_USQ8, (void *) KerArg0);
			__CALL(KerParMaxPoolNxMStrideSxSy_HWC_USQ8, KerArg0);
		} /* End iteration on Tile0 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S74_MaxPool_45_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25608 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 12800, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+12800);
	KerArg0->W = (unsigned short int) (12800);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+25600);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S75_Conv_41_fusion_qout0_0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25608 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 12800, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+12800);
	KerArg0->W = (unsigned short int) (12800);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+25600);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S76_Concat_46(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ In3,
		unsigned char * __restrict__ In4,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 102400 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1]
	Ker Arg: In1, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: In2, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: In3, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: In4, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 38400 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51200 (Total Size: 51200 )[Tile0, 1:[160x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[160x320], 1]
		Tile0: [0, 51200, 51200], Tile1: [0, 51200, 51200], Tile2; [0, 51200, 51200]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->Out = (void *__restrict__) (best_L1_Memory+51200);
	KerArg0->H = (unsigned short int) (320);
	KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0);
	KerArg0->W1 = (unsigned short int) (40);
	KerArg0->In2 = (void *__restrict__) (best_L1_Memory+12800);
	KerArg0->W2 = (unsigned short int) (40);
	KerArg0->In3 = (void *__restrict__) (best_L1_Memory+25600);
	KerArg0->W3 = (unsigned short int) (40);
	KerArg0->In4 = (void *__restrict__) (best_L1_Memory+38400);
	KerArg0->W4 = (unsigned short int) (40);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In2+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In3+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 12800, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In4+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+38400), 12800, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In4 */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		/*====================== Call Kernel LOC_LOOP =========================*/
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51200), 51200, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S79_Conv_47_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 73540 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 160, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 51200 )[Tile0, 1:[20x16], 160][D0, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 160][D0, [0 x 160, 160]]
		Tile0: [0, 51200, 51200], Tile1: [0, 51200, 51200], Tile2; [0, 51200, 51200]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51200 (Total Size: 160 )[D1, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 160, 160]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51360 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51400 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51440 (Total Size: 6400 )[D1, [0 x 6400, 6400]][D0, [0 x 6400, 6400]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 6400, 6400]][D0, [0 x 6400, 6400]]
		Tile0: [0, 6400, 6400], Tile1: [0, 6400, 6400], Tile2; [0, 6400, 6400]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 57840 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 70640 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 70660 (Total Size: 2880 )[D1, [0 x 2880, 2880]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2880, 2880]]
		Tile0: [0, 2880, 2880], Tile1: [0, 2880, 2880], Tile2; [0, 2880, 2880]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+51440);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+51200);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+57840);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+51360);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+51400);
	KerArg2->Tile_InFeat = (unsigned short int) (160);
	KerArg2->TotalInFeatures = (unsigned short int) (160);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (40);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (128);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+70660);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+70640);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 51200, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51440), 6400, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51200), 160, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51360), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51400), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+70640), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+70640))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57840), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S80_Concat_49(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 51200 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1]
	Ker Arg: In1, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: In2, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 25600 )[Tile0, 1:[80x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[80x320], 1]
		Tile0: [0, 25600, 25600], Tile1: [0, 25600, 25600], Tile2; [0, 25600, 25600]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->Out = (void *__restrict__) (best_L1_Memory+25600);
	KerArg0->H = (unsigned short int) (320);
	KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0);
	KerArg0->W1 = (unsigned short int) (40);
	KerArg0->In2 = (void *__restrict__) (best_L1_Memory+12800);
	KerArg0->W2 = (unsigned short int) (40);
	KerArg0->W3 = (unsigned short int) (0);
	KerArg0->W4 = (unsigned short int) (0);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In2+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In2 */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		/*====================== Call Kernel LOC_LOOP =========================*/
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 25600, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S83_Conv_50_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 44740 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 80, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 25600 )[Tile0, 1:[20x16], 80][D0, [0 x 80, 80]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 80][D0, [0 x 80, 80]]
		Tile0: [0, 25600, 25600], Tile1: [0, 25600, 25600], Tile2; [0, 25600, 25600]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 160 )[D1, [0 x 160, 160]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 160, 160]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25760 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25800 (Total Size: 40 )[D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25840 (Total Size: 3200 )[D1, [0 x 3200, 3200]][D0, [0 x 3200, 3200]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 3200, 3200]][D0, [0 x 3200, 3200]]
		Tile0: [0, 3200, 3200], Tile1: [0, 3200, 3200], Tile2; [0, 3200, 3200]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 29040 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D1, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 40, 40]][Tile0, 1:[20x16], 40]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41840 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41860 (Total Size: 2880 )[D1, [0 x 2880, 2880]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2880, 2880]]
		Tile0: [0, 2880, 2880], Tile1: [0, 2880, 2880], Tile2; [0, 2880, 2880]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+25840);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+25600);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+29040);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+25760);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+25800);
	KerArg2->Tile_InFeat = (unsigned short int) (80);
	KerArg2->TotalInFeatures = (unsigned short int) (80);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (40);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (26);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+41860);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+41840);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 25600, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25840), 3200, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 160, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25760), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25800), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41840), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+41840))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+29040), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S84_Conv_50_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 25608 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 12800, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[D0, [0 x 12800, 12800]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 12800, 12800]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+12800);
	KerArg0->W = (unsigned short int) (12800);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+25600);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S87_Conv_52_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 23524 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 40, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 40][D0, [0 x 40, 40]]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 96 )[D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]]
		Tile0: [0, 96, 96], Tile1: [0, 96, 96], Tile2; [0, 96, 96]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12896 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12920 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12944 (Total Size: 1152 )[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 14096 (Total Size: 7680 )[Tile0, 1:[20x16], 24][D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]][Tile0, 1:[20x16], 24]
		Tile0: [0, 7680, 7680], Tile1: [0, 7680, 7680], Tile2; [0, 7680, 7680]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 21776 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 21796 (Total Size: 1728 )[D1, [0 x 1728, 1728]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1728, 1728]]
		Tile0: [0, 1728, 1728], Tile1: [0, 1728, 1728], Tile2; [0, 1728, 1728]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+12944);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+12800);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+14096);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+12896);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+12920);
	KerArg2->Tile_InFeat = (unsigned short int) (40);
	KerArg2->TotalInFeatures = (unsigned short int) (40);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (24);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (41);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+21796);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+21776);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12944), 1152, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 96, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12896), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12920), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+21776), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+21776))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+14096), 7680, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S88_Conv_52_fusion_trans_out0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 15360 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerMatTranspose_fp_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: 1][Tile0 Dim: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 7680 )[D0, [0 x 7680, 7680]][Tile0, 1:[24x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 7680, 7680]][Tile0, 1:[24x320], 1]
		Tile0: [0, 7680, 7680], Tile1: [0, 7680, 7680], Tile2; [0, 7680, 7680]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 7680 (Total Size: 7680 )[D0, [0 x 7680, 7680]][Tile0, 1:[24x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 7680, 7680]][Tile0, 1:[24x320], 1]
		Tile0: [0, 7680, 7680], Tile1: [0, 7680, 7680], Tile2; [0, 7680, 7680]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (void *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (void *__restrict__) (best_L1_Memory+7680);
	KerArg0->Feat = (unsigned short int) (1);
	KerArg0->W = (unsigned short int) (24);
	KerArg0->H = (unsigned short int) (320);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 7680, 0, DmaR_Evt1);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on D0 */
		int D0Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			/*====================== Call Kernel LOC_LOOP =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_Transpose_fps, (void *) KerArg0);
			__CALL(CNN_Transpose_fps, KerArg0);
		} /* End iteration on Tile0 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+7680), 7680, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S89_Resize_55(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 38400 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerResize_ArgT S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: 24][Tile0 Dim: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 24 logical tiles, 1 physical tiles
			@ 0 (Total Size: 7680 )[D0, [23 x 320, 320]][Tile0, 1:[20x16], 1]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [23 x 320, 320]][Tile0, 1:[20x16], 1]
		Tile0: [0, 7680, 7680], Tile1: [0, 7680, 7680], Tile2; [0, 7680, 7680]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 24 logical tiles, 1 physical tiles
			@ 7680 (Total Size: 30720 )[D0, [23 x 1280, 1280]][Tile0, 1:[40x32], 1]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [23 x 1280, 1280]][Tile0, 1:[40x32], 1]
		Tile0: [0, 30720, 30720], Tile1: [0, 30720, 30720], Tile2; [0, 30720, 30720]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->Win = (unsigned int) (20);
	KerArg0->Hin = (unsigned int) (16);
	KerArg0->Wout = (unsigned int) (40);
	KerArg0->HTileIn = (unsigned int) (16);
	KerArg0->HTileOut = (unsigned int) (32);
	KerArg0->WStep = (unsigned int) (31927);
	KerArg0->HStep = (unsigned int) (31710);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 7680, 0, DmaR_Evt1);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
	/*============================= End Read Tiles Prolog ===============================*/
	for (D0Ind=0; D0Ind<24; D0Ind++) { /* Iteration on D0 */
		int D0Ind_Last = (D0Ind==23);
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			/*====================== Call Kernel LOC_LOOP =========================*/
			KerArg0->In = (void * __restrict__) (best_L1_Memory+0+((D0Ind)*320));
			KerArg0->Out = (void * __restrict__) (best_L1_Memory+7680+((D0Ind)*1280));
			KerArg0->HTileInIndex = (unsigned int) ((32767*(0)*15)>>16);
			KerArg0->HTileOutIndex = (unsigned int) ((0)*32);
			AT_FORK(gap_ncore(), (void *) KerResizeNearestNeighbor, (void *) KerArg0);
			__CALL(KerResizeNearestNeighbor, KerArg0);
		} /* End iteration on Tile0 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+7680), 30720, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S90_Resize_55_trans(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 61440 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerMatTranspose_fp_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: 1][Tile0 Dim: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 30720 )[D0, [0 x 30720, 30720]][Tile0, 1:[1280x24], 1]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 30720, 30720]][Tile0, 1:[1280x24], 1]
		Tile0: [0, 30720, 30720], Tile1: [0, 30720, 30720], Tile2; [0, 30720, 30720]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 30720 (Total Size: 30720 )[D0, [0 x 30720, 30720]][Tile0, 1:[1280x24], 1]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 30720, 30720]][Tile0, 1:[1280x24], 1]
		Tile0: [0, 30720, 30720], Tile1: [0, 30720, 30720], Tile2; [0, 30720, 30720]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (void *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (void *__restrict__) (best_L1_Memory+30720);
	KerArg0->Feat = (unsigned short int) (1);
	KerArg0->W = (unsigned short int) (1280);
	KerArg0->H = (unsigned short int) (24);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 30720, 0, DmaR_Evt1);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on D0 */
		int D0Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			/*====================== Call Kernel LOC_LOOP =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_Transpose_fps, (void *) KerArg0);
			__CALL(CNN_Transpose_fps, KerArg0);
		} /* End iteration on Tile0 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+30720), 30720, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S93_Conv_56_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 84964 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 40, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 51200 )[Tile0, 1:[40x32], 40][D0, [0 x 40, 40]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x32], 40][D0, [0 x 40, 40]]
		Tile0: [0, 51200, 51200], Tile1: [0, 51200, 51200], Tile2; [0, 51200, 51200]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51200 (Total Size: 96 )[D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]]
		Tile0: [0, 96, 96], Tile1: [0, 96, 96], Tile2; [0, 96, 96]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51296 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51320 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 51344 (Total Size: 1152 )[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 52496 (Total Size: 30720 )[Tile0, 1:[40x32], 24][D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]][Tile0, 1:[40x32], 24]
		Tile0: [0, 30720, 30720], Tile1: [0, 30720, 30720], Tile2; [0, 30720, 30720]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 83216 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 83236 (Total Size: 1728 )[D1, [0 x 1728, 1728]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1728, 1728]]
		Tile0: [0, 1728, 1728], Tile1: [0, 1728, 1728], Tile2; [0, 1728, 1728]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+51344);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+51200);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+52496);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+51296);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+51320);
	KerArg2->Tile_InFeat = (unsigned short int) (40);
	KerArg2->TotalInFeatures = (unsigned short int) (40);
	KerArg2->Tile_InH = (unsigned short int) (32);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutFeat = (unsigned short int) (24);
	KerArg2->Tile_OutH = (unsigned short int) (32);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (26);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+83236);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+83216);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 51200, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51344), 1152, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51200), 96, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51296), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+51320), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+83216), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+83216))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+52496), 30720, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S94_Concat_58(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 115200 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	/* User kernel arguments related variables */
	unsigned int _N_In1;
	unsigned int _SN_In1;
	unsigned int _N_In2;
	unsigned int _SN_In2;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 3]
	Ker Arg: In1, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 0 (Total Size: 30720 )[Tile0, 3:[24x600, 1:24x600, 24x80], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[24x600, 1:24x600, 24x80], 1]
		Tile0: [0, 14400, 14400], Tile1: [14400, 14400, 14400], Tile2; [28800, 1920, 1920]
	Ker Arg: In2, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 28800 (Total Size: 30720 )[Tile0, 3:[24x600, 1:24x600, 24x80], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[24x600, 1:24x600, 24x80], 1]
		Tile0: [0, 14400, 14400], Tile1: [14400, 14400, 14400], Tile2; [28800, 1920, 1920]
	Ker Arg: Out, Tiled Space: Tile0
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 57600 (Total Size: 61440 )[Tile0, 3:[48x600, 1:48x600, 48x80], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[48x600, 1:48x600, 48x80], 1]
		Tile0: [0, 28800, 28800], Tile1: [28800, 28800, 28800], Tile2; [57600, 3840, 3840]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->W1 = (unsigned short int) (24);
	KerArg0->W2 = (unsigned short int) (24);
	KerArg0->W3 = (unsigned short int) (0);
	KerArg0->W4 = (unsigned short int) (0);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	_C_Out=0; _SC_Out=28800;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 14400, 0, DmaR_Evt1);
	_N_In1=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In2+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+28800+0), 14400, 0, DmaR_Evt2);
	_N_In2=0;
	/*============================= End Read Tiles Prolog ===============================*/
	for (T0Ind=0; T0Ind<3; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
		int T0Ind_Last = (T0Ind==2), T0Ind_NextLast = ((T0Ind+1)==2);
		/*================================= Prepare Tiles ===================================*/
		_SN_In1 = 0;
		if (!(T0Ind_Last)) {
			_N_In1 = _N_In1 + (14400); _SN_In1 = ((T0Ind_NextLast)?1920:14400); 
		}
		_SN_In2 = 0;
		if (!(T0Ind_Last)) {
			_N_In2 = _N_In2 + (14400); _SN_In2 = ((T0Ind_NextLast)?1920:14400); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In1 */
		if (_SN_In1) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+_N_In1), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+14400*((T0Ind_Total+1)%2)),
					1*(_SN_In1), 0, DmaR_Evt1);
		}
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read In2 */
		if (_SN_In2) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In2+_N_In2), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+28800+14400*((T0Ind_Total+1)%2)),
					1*(_SN_In2), 0, DmaR_Evt2);
		}
		/*============================= End Read Tiles ======================================*/
		/*====================== Call Kernel LOC_LOOP =========================*/
		KerArg0->Out = (void *__restrict__) (best_L1_Memory+57600+28800*((T0Ind_Total)%2));
		KerArg0->H = (unsigned short int) (T0Ind_Last?80:600);
		KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0+14400*((T0Ind_Total)%2));
		KerArg0->In2 = (void *__restrict__) (best_L1_Memory+28800+14400*((T0Ind_Total)%2));
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
		/*================================= Write Tiles =====================================*/
		if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
		AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57600+28800*((T0Ind_Total)%2)),
				_SC_Out, 1, DmaW_Evt1);
		/*============================= End Write Tiles =====================================*/
		/*================================= Update Arg Pipeline =============================*/
		_SP_Out = _SC_Out;
		/*============================= End Update Arg Pipeline =============================*/
		/*================================= Prepare Tiles ===================================*/
		_SC_Out = 0;
		if (!(T0Ind_Last)) {
			_C_Out = _C_Out + (28800); _SC_Out = ((T0Ind_NextLast)?3840:28800); 
		}
		/*============================= End Prepare Tiles ===================================*/
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S97_Conv_59_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 101684 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Total=0, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _N_Filter;
	unsigned int _SN_Filter;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 48, Tiled: 2][Tile0 Dim: 3][D0 Dim: Init: 48, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 0 (Total Size: 61440 )[Tile0, 3:[40x15, 1:40x15, 40x2], 48][D0, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[40x15, 1:40x15, 40x2], 48][D0, [0 x 48, 48]]
		Tile0: [0, 28800, 48], Tile1: [28800, 28800, 48], Tile2; [57600, 3840, 48]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 57600 (Total Size: 192 )[D1, [1 x 128, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 64]]
		Tile0: [0, 192, 192], Tile1: [0, 192, 192], Tile2; [0, 192, 192]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 57792 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 57840 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: Filter, Tiled Space: D1
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 2 logical tiles, 2 physical tiles
			@ 57888 (Total Size: 2304 )[D1, [1 x 1536, 768]][D0, [0 x 1536, 1536]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 1536, 768]][D0, [0 x 1536, 1536]]
		Tile0: [0, 1536, 1536], Tile1: [1536, 768, 768], Tile2; [0, 1536, 1536]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 60960 (Total Size: 61440 )[Tile0, 3:[40x15, 1:40x15, 40x2], 48][D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]][Tile0, 3:[40x15, 40x2], 48]
		Tile0: [0, 19200, 32], Tile1: [28800, 19200, 32], Tile2; [57600, 2560, 32]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 1 physical tiles
			@ 99360 (Total Size: 20 )[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 99380 (Total Size: 3456 )[D1, [1 x 2304, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 2304, 1152]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Tile_InFeat = (unsigned short int) (48);
	KerArg2->TotalInFeatures = (unsigned short int) (48);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (13);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+99380);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+99360);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 28800, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=19200; _LC_Out=32;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57888+0), 1536, 0, DmaR_Evt2);
	_N_Filter=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57600), 192, 0, DmaR_Evt3);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57792), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57840), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+99360), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	for (D1Ind=0; D1Ind<2; D1Ind++, D1Ind_Total++) { /* Iteration on D1 */
		int D1Ind_Last = (D1Ind==1), D1Ind_NextLast = ((D1Ind+1)==1);
		/*================================= Prepare Tiles ===================================*/
		_SN_Filter = 0;
		if (!(D1Ind_Last)) {
			_N_Filter = _N_Filter + (1536); _SN_Filter = ((1)?768:1536); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Filter */
		if (_SN_Filter) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+_N_Filter), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57888+1536*((D1Ind_Total+1)%2)),
					1*(_SN_Filter), 0, DmaR_Evt2);
		}
		/*============================= End Read Tiles ======================================*/
		for (T0Ind=0; T0Ind<3; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==2), T0Ind_NextLast = ((T0Ind+1)==2);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (28800); _SN_In = (((T0Ind_NextLast)?80:600)*(48)); 
			} else if (!(D1Ind_Last)) {
				_N_In = _N_In + (-57600); _SN_In = (600*(48)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+28800*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+28800*((T0Ind_Total)%2));
				KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+57888+1536*((D1Ind_Total)%2));
				KerArg2->Bias = (int * __restrict__) (best_L1_Memory+57600+((D1Ind)*128));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+60960+19200*((T0Ind_Total)%2));
				KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+57792+((D1Ind)*32));
				KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+57840+((D1Ind)*32));
				KerArg2->Tile_InH = (unsigned short int) (T0Ind_Last?2:15);
				KerArg2->Tile_OutFeat = (unsigned short int) ((D1Ind_Last)?16:32);
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?2:15);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+99360))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+60960+19200*((T0Ind_Total)%2)),
					_SC_Out, 48, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (28800); _LC_Out = ((D1Ind_Last)?16:32); _SC_Out = (((T0Ind_NextLast)?80:600)*_LC_Out); 
			} else if (!(D1Ind_Last)) {
				_C_Out = _C_Out + (32)+(-57600); _LC_Out = ((1)?16:32); _SC_Out = (600*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
		/*================================= Update Arg Pipeline =============================*/
		/*============================= End Update Arg Pipeline =============================*/
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S100_Conv_61_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 101684 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Total=0, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _N_Filter;
	unsigned int _SN_Filter;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 48, Tiled: 2][Tile0 Dim: 3][D0 Dim: Init: 48, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 0 (Total Size: 61440 )[Tile0, 3:[40x15, 1:40x15, 40x2], 48][D0, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[40x15, 1:40x15, 40x2], 48][D0, [0 x 48, 48]]
		Tile0: [0, 28800, 48], Tile1: [28800, 28800, 48], Tile2; [57600, 3840, 48]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 57600 (Total Size: 192 )[D1, [1 x 128, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 64]]
		Tile0: [0, 192, 192], Tile1: [0, 192, 192], Tile2; [0, 192, 192]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 57792 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 57840 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: Filter, Tiled Space: D1
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 2 logical tiles, 2 physical tiles
			@ 57888 (Total Size: 2304 )[D1, [1 x 1536, 768]][D0, [0 x 1536, 1536]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 1536, 768]][D0, [0 x 1536, 1536]]
		Tile0: [0, 1536, 1536], Tile1: [1536, 768, 768], Tile2; [0, 1536, 1536]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 60960 (Total Size: 61440 )[Tile0, 3:[40x15, 1:40x15, 40x2], 48][D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]][Tile0, 3:[40x15, 40x2], 48]
		Tile0: [0, 19200, 32], Tile1: [28800, 19200, 32], Tile2; [57600, 2560, 32]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 1 physical tiles
			@ 99360 (Total Size: 20 )[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 99380 (Total Size: 3456 )[D1, [1 x 2304, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 2304, 1152]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Tile_InFeat = (unsigned short int) (48);
	KerArg2->TotalInFeatures = (unsigned short int) (48);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (13);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+99380);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+99360);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 28800, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=19200; _LC_Out=32;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57888+0), 1536, 0, DmaR_Evt2);
	_N_Filter=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57600), 192, 0, DmaR_Evt3);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57792), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57840), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+99360), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	for (D1Ind=0; D1Ind<2; D1Ind++, D1Ind_Total++) { /* Iteration on D1 */
		int D1Ind_Last = (D1Ind==1), D1Ind_NextLast = ((D1Ind+1)==1);
		/*================================= Prepare Tiles ===================================*/
		_SN_Filter = 0;
		if (!(D1Ind_Last)) {
			_N_Filter = _N_Filter + (1536); _SN_Filter = ((1)?768:1536); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Filter */
		if (_SN_Filter) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+_N_Filter), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57888+1536*((D1Ind_Total+1)%2)),
					1*(_SN_Filter), 0, DmaR_Evt2);
		}
		/*============================= End Read Tiles ======================================*/
		for (T0Ind=0; T0Ind<3; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==2), T0Ind_NextLast = ((T0Ind+1)==2);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (28800); _SN_In = (((T0Ind_NextLast)?80:600)*(48)); 
			} else if (!(D1Ind_Last)) {
				_N_In = _N_In + (-57600); _SN_In = (600*(48)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+28800*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+28800*((T0Ind_Total)%2));
				KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+57888+1536*((D1Ind_Total)%2));
				KerArg2->Bias = (int * __restrict__) (best_L1_Memory+57600+((D1Ind)*128));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+60960+19200*((T0Ind_Total)%2));
				KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+57792+((D1Ind)*32));
				KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+57840+((D1Ind)*32));
				KerArg2->Tile_InH = (unsigned short int) (T0Ind_Last?2:15);
				KerArg2->Tile_OutFeat = (unsigned short int) ((D1Ind_Last)?16:32);
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?2:15);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+99360))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+60960+19200*((T0Ind_Total)%2)),
					_SC_Out, 48, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (28800); _LC_Out = ((D1Ind_Last)?16:32); _SC_Out = (((T0Ind_NextLast)?80:600)*_LC_Out); 
			} else if (!(D1Ind_Last)) {
				_C_Out = _C_Out + (32)+(-57600); _LC_Out = ((1)?16:32); _SC_Out = (600*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
		/*================================= Update Arg Pipeline =============================*/
		/*============================= End Update Arg Pipeline =============================*/
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S101_Conv_61_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 115688 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Total=0, D0Ind_Last, D0Ind_NextLast;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 61440, Tiled: 3]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 0 (Total Size: 61440 )[D0, [2 x 28920, 3600]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [2 x 28920, 3600]]
		Tile0: [0, 28920, 28920], Tile1: [28920, 28920, 28920], Tile2; [57840, 3600, 3600]
	Ker Arg: Out, Tiled Space: D0
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 57840 (Total Size: 61440 )[D0, [2 x 28920, 3600]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [2 x 28920, 3600]]
		Tile0: [0, 28920, 28920], Tile1: [28920, 28920, 28920], Tile2; [57840, 3600, 3600]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 115680 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+115680);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 28920, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=28920;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+115680), 8, 0, DmaR_Evt2);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		for (D0Ind=0; D0Ind<3; D0Ind++, D0Ind_Total++) { /* Iteration on D0 */
			int D0Ind_Last = (D0Ind==2), D0Ind_NextLast = ((D0Ind+1)==2);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(D0Ind_Last)) {
				_N_In = _N_In + (28920); _SN_In = ((D0Ind_NextLast)?3600:28920); 
			} else if (!(1)) {
				_N_In = _N_In + (-57840); _SN_In = (28920); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+28920*((D0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			/*====================== Call Kernel LOC_D0 =========================*/
			KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0+28920*((D0Ind_Total)%2));
			KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+57840+28920*((D0Ind_Total)%2));
			KerArg0->W = (unsigned short int) ((D0Ind_Last)?3600:28920);
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57840+28920*((D0Ind_Total)%2)),
					_SC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(D0Ind_Last)) {
				_C_Out = _C_Out + (28920); _SC_Out = ((D0Ind_NextLast)?3600:28920); 
			} else if (!(1)) {
				_C_Out = _C_Out + (-57840); _SC_Out = (28920); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S104_Conv_63_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 114740 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Total=0, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _N_Filter;
	unsigned int _SN_Filter;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 48, Tiled: 2][Tile0 Dim: 3][D0 Dim: Init: 48, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 0 (Total Size: 61440 )[Tile0, 3:[40x13, 1:40x14, 40x9], 48][D0, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[40x13, 1:40x14, 40x9], 48][D0, [0 x 48, 48]]
		Tile0: [0, 24960, 48], Tile1: [21120, 26880, 48], Tile2; [44160, 17280, 48]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 53760 (Total Size: 192 )[D1, [1 x 128, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 64]]
		Tile0: [0, 192, 192], Tile1: [0, 192, 192], Tile2; [0, 192, 192]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 53952 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 54000 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: Filter, Tiled Space: D1
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 2 logical tiles, 2 physical tiles
			@ 54048 (Total Size: 20736 )[D1, [1 x 13824, 6912]][D0, [0 x 13824, 13824]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 13824, 6912]][D0, [0 x 13824, 13824]]
		Tile0: [0, 13824, 13824], Tile1: [13824, 6912, 6912], Tile2; [0, 13824, 13824]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 81696 (Total Size: 61440 )[Tile0, 3:[40x12, 1:40x12, 40x8], 48][D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]][Tile0, 3:[40x12, 40x8], 48]
		Tile0: [0, 15360, 32], Tile1: [23040, 15360, 32], Tile2; [46080, 10240, 32]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 1 physical tiles
			@ 112416 (Total Size: 20 )[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 112436 (Total Size: 3456 )[D1, [1 x 2304, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 2304, 1152]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Tile_InFeat = (unsigned short int) (48);
	KerArg2->TotalInFeatures = (unsigned short int) (48);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (22);
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+112436);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+112416);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 24960, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=15360; _LC_Out=32;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+54048+0), 13824, 0, DmaR_Evt2);
	_N_Filter=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53760), 192, 0, DmaR_Evt3);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53952), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+54000), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+112416), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	for (D1Ind=0; D1Ind<2; D1Ind++, D1Ind_Total++) { /* Iteration on D1 */
		int D1Ind_Last = (D1Ind==1), D1Ind_NextLast = ((D1Ind+1)==1);
		/*================================= Prepare Tiles ===================================*/
		_SN_Filter = 0;
		if (!(D1Ind_Last)) {
			_N_Filter = _N_Filter + (13824); _SN_Filter = ((1)?6912:13824); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Filter */
		if (_SN_Filter) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+_N_Filter), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+54048+13824*((D1Ind_Total+1)%2)),
					1*(_SN_Filter), 0, DmaR_Evt2);
		}
		/*============================= End Read Tiles ======================================*/
		for (T0Ind=0; T0Ind<3; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==2), T0Ind_NextLast = ((T0Ind+1)==2);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (23040-(1920*(T0Ind==0))); _SN_In = (((T0Ind_NextLast)?360:560)*(48)); 
			} else if (!(D1Ind_Last)) {
				_N_In = _N_In + (-44160); _SN_In = (520*(48)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+26880*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+26880*((T0Ind_Total)%2));
				KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+54048+13824*((D1Ind_Total)%2));
				KerArg2->Bias = (int * __restrict__) (best_L1_Memory+53760+((D1Ind)*128));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+81696+15360*((T0Ind_Total)%2));
				KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+53952+((D1Ind)*32));
				KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+54000+((D1Ind)*32));
				KerArg2->Tile_InH = (unsigned short int) (((T0Ind_Last)?9:14)-1*(T0Ind==0));
				KerArg2->Tile_OutFeat = (unsigned short int) ((D1Ind_Last)?16:32);
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?8:12);
				KerArg2->Pad = (v4s) ((v4s){1,1,1*(T0Ind==0),1*(T0Ind_Last)});
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+112416))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+81696+15360*((T0Ind_Total)%2)),
					_SC_Out, 48, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (23040); _LC_Out = ((D1Ind_Last)?16:32); _SC_Out = (((T0Ind_NextLast)?320:480)*_LC_Out); 
			} else if (!(D1Ind_Last)) {
				_C_Out = _C_Out + (32)+(-46080); _LC_Out = ((1)?16:32); _SC_Out = (480*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
		/*================================= Update Arg Pipeline =============================*/
		/*============================= End Update Arg Pipeline =============================*/
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S105_Conv_63_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 115688 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Total=0, D0Ind_Last, D0Ind_NextLast;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 61440, Tiled: 3]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 0 (Total Size: 61440 )[D0, [2 x 28920, 3600]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [2 x 28920, 3600]]
		Tile0: [0, 28920, 28920], Tile1: [28920, 28920, 28920], Tile2; [57840, 3600, 3600]
	Ker Arg: Out, Tiled Space: D0
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 57840 (Total Size: 61440 )[D0, [2 x 28920, 3600]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [2 x 28920, 3600]]
		Tile0: [0, 28920, 28920], Tile1: [28920, 28920, 28920], Tile2; [57840, 3600, 3600]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 115680 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+115680);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 28920, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=28920;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+115680), 8, 0, DmaR_Evt2);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		for (D0Ind=0; D0Ind<3; D0Ind++, D0Ind_Total++) { /* Iteration on D0 */
			int D0Ind_Last = (D0Ind==2), D0Ind_NextLast = ((D0Ind+1)==2);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(D0Ind_Last)) {
				_N_In = _N_In + (28920); _SN_In = ((D0Ind_NextLast)?3600:28920); 
			} else if (!(1)) {
				_N_In = _N_In + (-57840); _SN_In = (28920); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+28920*((D0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			/*====================== Call Kernel LOC_D0 =========================*/
			KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0+28920*((D0Ind_Total)%2));
			KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+57840+28920*((D0Ind_Total)%2));
			KerArg0->W = (unsigned short int) ((D0Ind_Last)?3600:28920);
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+57840+28920*((D0Ind_Total)%2)),
					_SC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(D0Ind_Last)) {
				_C_Out = _C_Out + (28920); _SC_Out = ((D0Ind_NextLast)?3600:28920); 
			} else if (!(1)) {
				_C_Out = _C_Out + (-57840); _SC_Out = (28920); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S108_Conv_65_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 114740 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Total=0, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _N_Filter;
	unsigned int _SN_Filter;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 48, Tiled: 2][Tile0 Dim: 3][D0 Dim: Init: 48, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 0 (Total Size: 61440 )[Tile0, 3:[40x13, 1:40x14, 40x9], 48][D0, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[40x13, 1:40x14, 40x9], 48][D0, [0 x 48, 48]]
		Tile0: [0, 24960, 48], Tile1: [21120, 26880, 48], Tile2; [44160, 17280, 48]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 53760 (Total Size: 192 )[D1, [1 x 128, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 64]]
		Tile0: [0, 192, 192], Tile1: [0, 192, 192], Tile2; [0, 192, 192]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 53952 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 54000 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: Filter, Tiled Space: D1
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 2 logical tiles, 2 physical tiles
			@ 54048 (Total Size: 20736 )[D1, [1 x 13824, 6912]][D0, [0 x 13824, 13824]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 13824, 6912]][D0, [0 x 13824, 13824]]
		Tile0: [0, 13824, 13824], Tile1: [13824, 6912, 6912], Tile2; [0, 13824, 13824]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 81696 (Total Size: 61440 )[Tile0, 3:[40x12, 1:40x12, 40x8], 48][D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]][Tile0, 3:[40x12, 40x8], 48]
		Tile0: [0, 15360, 32], Tile1: [23040, 15360, 32], Tile2; [46080, 10240, 32]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 1 physical tiles
			@ 112416 (Total Size: 20 )[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 112436 (Total Size: 3456 )[D1, [1 x 2304, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 2304, 1152]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Tile_InFeat = (unsigned short int) (48);
	KerArg2->TotalInFeatures = (unsigned short int) (48);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (28);
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+112436);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+112416);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 24960, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=15360; _LC_Out=32;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+54048+0), 13824, 0, DmaR_Evt2);
	_N_Filter=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53760), 192, 0, DmaR_Evt3);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+53952), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+54000), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+112416), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	for (D1Ind=0; D1Ind<2; D1Ind++, D1Ind_Total++) { /* Iteration on D1 */
		int D1Ind_Last = (D1Ind==1), D1Ind_NextLast = ((D1Ind+1)==1);
		/*================================= Prepare Tiles ===================================*/
		_SN_Filter = 0;
		if (!(D1Ind_Last)) {
			_N_Filter = _N_Filter + (13824); _SN_Filter = ((1)?6912:13824); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Filter */
		if (_SN_Filter) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+_N_Filter), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+54048+13824*((D1Ind_Total+1)%2)),
					1*(_SN_Filter), 0, DmaR_Evt2);
		}
		/*============================= End Read Tiles ======================================*/
		for (T0Ind=0; T0Ind<3; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==2), T0Ind_NextLast = ((T0Ind+1)==2);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (23040-(1920*(T0Ind==0))); _SN_In = (((T0Ind_NextLast)?360:560)*(48)); 
			} else if (!(D1Ind_Last)) {
				_N_In = _N_In + (-44160); _SN_In = (520*(48)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+26880*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+26880*((T0Ind_Total)%2));
				KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+54048+13824*((D1Ind_Total)%2));
				KerArg2->Bias = (int * __restrict__) (best_L1_Memory+53760+((D1Ind)*128));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+81696+15360*((T0Ind_Total)%2));
				KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+53952+((D1Ind)*32));
				KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+54000+((D1Ind)*32));
				KerArg2->Tile_InH = (unsigned short int) (((T0Ind_Last)?9:14)-1*(T0Ind==0));
				KerArg2->Tile_OutFeat = (unsigned short int) ((D1Ind_Last)?16:32);
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?8:12);
				KerArg2->Pad = (v4s) ((v4s){1,1,1*(T0Ind==0),1*(T0Ind_Last)});
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+112416))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+81696+15360*((T0Ind_Total)%2)),
					_SC_Out, 48, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (23040); _LC_Out = ((D1Ind_Last)?16:32); _SC_Out = (((T0Ind_NextLast)?320:480)*_LC_Out); 
			} else if (!(D1Ind_Last)) {
				_C_Out = _C_Out + (32)+(-46080); _LC_Out = ((1)?16:32); _SC_Out = (480*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
		/*================================= Update Arg Pipeline =============================*/
		/*============================= End Update Arg Pipeline =============================*/
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S109_Concat_67(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ In3,
		unsigned char * __restrict__ In4,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 110592 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt4, *DmaR_Evt4 = &_DmaR_Evt4;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	/* User kernel arguments related variables */
	unsigned int _N_In1;
	unsigned int _SN_In1;
	unsigned int _N_In2;
	unsigned int _SN_In2;
	unsigned int _N_In3;
	unsigned int _SN_In3;
	unsigned int _N_In4;
	unsigned int _SN_In4;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 9]
	Ker Arg: In1, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 9 logical tiles, 9 physical tiles
			@ 0 (Total Size: 61440 )[Tile0, 9:[48x144, 7:48x144, 48x128], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 9:[48x144, 7:48x144, 48x128], 1]
		Tile0: [0, 6912, 6912], Tile1: [6912, 6912, 6912], Tile2; [13824, 6912, 6912]
	Ker Arg: In2, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 9 logical tiles, 9 physical tiles
			@ 13824 (Total Size: 61440 )[Tile0, 9:[48x144, 7:48x144, 48x128], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 9:[48x144, 7:48x144, 48x128], 1]
		Tile0: [0, 6912, 6912], Tile1: [6912, 6912, 6912], Tile2; [13824, 6912, 6912]
	Ker Arg: In3, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 9 logical tiles, 9 physical tiles
			@ 27648 (Total Size: 61440 )[Tile0, 9:[48x144, 7:48x144, 48x128], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 9:[48x144, 7:48x144, 48x128], 1]
		Tile0: [0, 6912, 6912], Tile1: [6912, 6912, 6912], Tile2; [13824, 6912, 6912]
	Ker Arg: In4, Tiled Space: Tile0
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 9 logical tiles, 9 physical tiles
			@ 41472 (Total Size: 61440 )[Tile0, 9:[48x144, 7:48x144, 48x128], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 9:[48x144, 7:48x144, 48x128], 1]
		Tile0: [0, 6912, 6912], Tile1: [6912, 6912, 6912], Tile2; [13824, 6912, 6912]
	Ker Arg: Out, Tiled Space: Tile0
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 9 logical tiles, 9 physical tiles
			@ 55296 (Total Size: 245760 )[Tile0, 9:[192x144, 7:192x144, 192x128], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 9:[192x144, 7:192x144, 192x128], 1]
		Tile0: [0, 27648, 27648], Tile1: [27648, 27648, 27648], Tile2; [55296, 27648, 27648]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->W1 = (unsigned short int) (48);
	KerArg0->W2 = (unsigned short int) (48);
	KerArg0->W3 = (unsigned short int) (48);
	KerArg0->W4 = (unsigned short int) (48);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	_C_Out=0; _SC_Out=27648;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 6912, 0, DmaR_Evt1);
	_N_In1=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In2+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13824+0), 6912, 0, DmaR_Evt2);
	_N_In2=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In3+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+27648+0), 6912, 0, DmaR_Evt3);
	_N_In3=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In4+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41472+0), 6912, 0, DmaR_Evt4);
	_N_In4=0;
	/*============================= End Read Tiles Prolog ===============================*/
	for (T0Ind=0; T0Ind<9; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
		int T0Ind_Last = (T0Ind==8), T0Ind_NextLast = ((T0Ind+1)==8);
		/*================================= Prepare Tiles ===================================*/
		_SN_In1 = 0;
		if (!(T0Ind_Last)) {
			_N_In1 = _N_In1 + (6912); _SN_In1 = ((T0Ind_NextLast)?6144:6912); 
		}
		_SN_In2 = 0;
		if (!(T0Ind_Last)) {
			_N_In2 = _N_In2 + (6912); _SN_In2 = ((T0Ind_NextLast)?6144:6912); 
		}
		_SN_In3 = 0;
		if (!(T0Ind_Last)) {
			_N_In3 = _N_In3 + (6912); _SN_In3 = ((T0Ind_NextLast)?6144:6912); 
		}
		_SN_In4 = 0;
		if (!(T0Ind_Last)) {
			_N_In4 = _N_In4 + (6912); _SN_In4 = ((T0Ind_NextLast)?6144:6912); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In1 */
		if (_SN_In1) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+_N_In1), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+6912*((T0Ind_Total+1)%2)),
					1*(_SN_In1), 0, DmaR_Evt1);
		}
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read In2 */
		if (_SN_In2) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In2+_N_In2), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+13824+6912*((T0Ind_Total+1)%2)),
					1*(_SN_In2), 0, DmaR_Evt2);
		}
		AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read In3 */
		if (_SN_In3) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In3+_N_In3), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+27648+6912*((T0Ind_Total+1)%2)),
					1*(_SN_In3), 0, DmaR_Evt3);
		}
		AT_L2_WAIT(0, DmaR_Evt4); /* Wait previous DMA read In4 */
		if (_SN_In4) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In4+_N_In4), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41472+6912*((T0Ind_Total+1)%2)),
					1*(_SN_In4), 0, DmaR_Evt4);
		}
		/*============================= End Read Tiles ======================================*/
		/*====================== Call Kernel LOC_LOOP =========================*/
		KerArg0->Out = (void *__restrict__) (best_L1_Memory+55296+27648*((T0Ind_Total)%2));
		KerArg0->H = (unsigned short int) (T0Ind_Last?128:144);
		KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0+6912*((T0Ind_Total)%2));
		KerArg0->In2 = (void *__restrict__) (best_L1_Memory+13824+6912*((T0Ind_Total)%2));
		KerArg0->In3 = (void *__restrict__) (best_L1_Memory+27648+6912*((T0Ind_Total)%2));
		KerArg0->In4 = (void *__restrict__) (best_L1_Memory+41472+6912*((T0Ind_Total)%2));
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
		/*================================= Write Tiles =====================================*/
		if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
		AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+55296+27648*((T0Ind_Total)%2)),
				_SC_Out, 1, DmaW_Evt1);
		/*============================= End Write Tiles =====================================*/
		/*================================= Update Arg Pipeline =============================*/
		_SP_Out = _SC_Out;
		/*============================= End Update Arg Pipeline =============================*/
		/*================================= Prepare Tiles ===================================*/
		_SC_Out = 0;
		if (!(T0Ind_Last)) {
			_C_Out = _C_Out + (27648); _SC_Out = ((T0Ind_NextLast)?24576:27648); 
		}
		/*============================= End Prepare Tiles ===================================*/
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S112_Conv_68_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 68660 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Total=0, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _N_Filter;
	unsigned int _SN_Filter;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 48, Tiled: 2][Tile0 Dim: 11][D0 Dim: Init: 192, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 11 logical tiles, 11 physical tiles
			@ 0 (Total Size: 245760 )[Tile0, 11:[40x3, 9:40x3, 40x2], 192][D0, [0 x 192, 192]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 11:[40x3, 9:40x3, 40x2], 192][D0, [0 x 192, 192]]
		Tile0: [0, 23040, 192], Tile1: [23040, 23040, 192], Tile2; [46080, 23040, 192]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 46080 (Total Size: 192 )[D1, [1 x 128, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 64]]
		Tile0: [0, 192, 192], Tile1: [0, 192, 192], Tile2; [0, 192, 192]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 46272 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 46320 (Total Size: 48 )[D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: Filter, Tiled Space: D1
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 2 logical tiles, 2 physical tiles
			@ 46368 (Total Size: 9216 )[D1, [1 x 6144, 3072]][D0, [0 x 6144, 6144]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 6144, 3072]][D0, [0 x 6144, 6144]]
		Tile0: [0, 6144, 6144], Tile1: [6144, 3072, 3072], Tile2; [0, 6144, 6144]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 22 logical tiles, 22 physical tiles
			@ 58656 (Total Size: 61440 )[Tile0, 11:[40x3, 9:40x3, 40x2], 48][D1, [1 x 32, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 16]][Tile0, 11:[40x3, 40x2], 48]
		Tile0: [0, 3840, 32], Tile1: [5760, 3840, 32], Tile2; [11520, 3840, 32]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 11 logical tiles, 1 physical tiles
			@ 66336 (Total Size: 20 )[Tile0, 11:[20x1, 9:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 11:[20x1, 9:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 66356 (Total Size: 3456 )[D1, [1 x 2304, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 2304, 1152]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Tile_InFeat = (unsigned short int) (192);
	KerArg2->TotalInFeatures = (unsigned short int) (192);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (30);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+66356);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+66336);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 23040, 0, DmaR_Evt1);
	_N_In=0;
	_C_Out=0; _SC_Out=3840; _LC_Out=32;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+46368+0), 6144, 0, DmaR_Evt2);
	_N_Filter=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+46080), 192, 0, DmaR_Evt3);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+46272), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+46320), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+66336), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	for (D1Ind=0; D1Ind<2; D1Ind++, D1Ind_Total++) { /* Iteration on D1 */
		int D1Ind_Last = (D1Ind==1), D1Ind_NextLast = ((D1Ind+1)==1);
		/*================================= Prepare Tiles ===================================*/
		_SN_Filter = 0;
		if (!(D1Ind_Last)) {
			_N_Filter = _N_Filter + (6144); _SN_Filter = ((1)?3072:6144); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Filter */
		if (_SN_Filter) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+_N_Filter), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+46368+6144*((D1Ind_Total+1)%2)),
					1*(_SN_Filter), 0, DmaR_Evt2);
		}
		/*============================= End Read Tiles ======================================*/
		for (T0Ind=0; T0Ind<11; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==10), T0Ind_NextLast = ((T0Ind+1)==10);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (23040); _SN_In = (((T0Ind_NextLast)?80:120)*(192)); 
			} else if (!(D1Ind_Last)) {
				_N_In = _N_In + (-230400); _SN_In = (120*(192)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+23040*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+23040*((T0Ind_Total)%2));
				KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+46368+6144*((D1Ind_Total)%2));
				KerArg2->Bias = (int * __restrict__) (best_L1_Memory+46080+((D1Ind)*128));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+58656+3840*((T0Ind_Total)%2));
				KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+46272+((D1Ind)*32));
				KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+46320+((D1Ind)*32));
				KerArg2->Tile_InH = (unsigned short int) (T0Ind_Last?2:3);
				KerArg2->Tile_OutFeat = (unsigned short int) ((D1Ind_Last)?16:32);
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?2:3);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+66336))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+58656+3840*((T0Ind_Total)%2)),
					_SC_Out, 48, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (5760); _LC_Out = ((D1Ind_Last)?16:32); _SC_Out = (((T0Ind_NextLast)?80:120)*_LC_Out); 
			} else if (!(D1Ind_Last)) {
				_C_Out = _C_Out + (32)+(-57600); _LC_Out = ((1)?16:32); _SC_Out = (120*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
		/*================================= Update Arg Pipeline =============================*/
		/*============================= End Update Arg Pipeline =============================*/
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S115_Conv_70_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 100868 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt3, *DmaR_Evt3 = &_DmaR_Evt3;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;
	KerConvLinReduct_SQ8_T S_KerArg3, *KerArg3 = &S_KerArg3;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Total=0, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_Filter;
	unsigned int _SN_Filter;
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 40, Tiled: 2][Tile0 Dim: 3][D0 Dim: Init: 48, Tiled: 1]
	Ker Arg: ConvOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 6 logical tiles, 1 physical tiles
			@ 77808 (Total Size: 51200 )[Tile0, 3:[20x6, 1:20x6, 20x4], 160][D1, [1 x 128, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 32]][Tile0, 3:[20x6, 20x4], 160]
		Tile0: [0, 15360, 128], Tile1: [0, 15360, 128], Tile2; [0, 15360, 128]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 49920 (Total Size: 160 )[D1, [1 x 128, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 128, 32]]
		Tile0: [0, 160, 160], Tile1: [0, 160, 160], Tile2; [0, 160, 160]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 50080 (Total Size: 40 )[D1, [1 x 32, 8]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 8]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 2 logical tiles, 1 physical tiles
			@ 50120 (Total Size: 40 )[D1, [1 x 32, 8]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 8]]
		Tile0: [0, 40, 40], Tile1: [0, 40, 40], Tile2; [0, 40, 40]
	Ker Arg: Filter, Tiled Space: D1
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 2 logical tiles, 2 physical tiles
			@ 50160 (Total Size: 17280 )[D1, [1 x 13824, 3456]][D0, [0 x 13824, 13824]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 13824, 3456]][D0, [0 x 13824, 13824]]
		Tile0: [0, 13824, 13824], Tile1: [13824, 3456, 3456], Tile2; [0, 13824, 13824]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 0 (Total Size: 61440 )[Tile0, 3:[40x12, 1:40x13, 40x9], 48][D0, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[40x12, 1:40x13, 40x9], 48][D0, [0 x 48, 48]]
		Tile0: [0, 23040, 48], Tile1: [21120, 24960, 48], Tile2; [44160, 17280, 48]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 93168 (Total Size: 12800 )[Tile0, 3:[20x6, 1:20x6, 20x4], 40][D1, [1 x 32, 8]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [1 x 32, 8]][Tile0, 3:[20x6, 20x4], 40]
		Tile0: [0, 3840, 32], Tile1: [4800, 3840, 32], Tile2; [9600, 2560, 32]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 1 physical tiles
			@ 100848 (Total Size: 20 )[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 3:[20x1, 1:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+77808);
	KerArg2->Tile_InFeat = (unsigned short int) (48);
	KerArg2->TotalInFeatures = (unsigned short int) (48);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (26);
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947607);
	KerArg3->In = (int *__restrict__) (best_L1_Memory+77808);
	KerArg3->W = (unsigned short int) (20);
	KerArg3->Infos = (signed char *__restrict__) (best_L1_Memory+100848);
	KerArg3->Extra = (void *) (0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 23040, 0, DmaR_Evt1);
	_N_In=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+50160+0), 13824, 0, DmaR_Evt2);
	_N_Filter=0;
	_C_Out=0; _SC_Out=3840; _LC_Out=32;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+49920), 160, 0, DmaR_Evt3);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+50080), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+50120), 40, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+100848), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt3); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	for (D1Ind=0; D1Ind<2; D1Ind++, D1Ind_Total++) { /* Iteration on D1 */
		int D1Ind_Last = (D1Ind==1), D1Ind_NextLast = ((D1Ind+1)==1);
		/*================================= Prepare Tiles ===================================*/
		_SN_Filter = 0;
		if (!(D1Ind_Last)) {
			_N_Filter = _N_Filter + (13824); _SN_Filter = ((1)?3456:13824); 
		}
		/*============================= End Prepare Tiles ===================================*/
		/*================================= Read Tiles ======================================*/
		AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Filter */
		if (_SN_Filter) {
			AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+_N_Filter), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+50160+13824*((D1Ind_Total+1)%2)),
					1*(_SN_Filter), 0, DmaR_Evt2);
		}
		/*============================= End Read Tiles ======================================*/
		for (T0Ind=0; T0Ind<3; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==2), T0Ind_NextLast = ((T0Ind+1)==2);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (23040-(1920*(T0Ind==0))); _SN_In = (((T0Ind_NextLast)?360:520)*(48)); 
			} else if (!(D1Ind_Last)) {
				_N_In = _N_In + (-44160); _SN_In = (480*(48)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+24960*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+24960*((T0Ind_Total)%2));
				KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+50160+13824*((D1Ind_Total)%2));
				KerArg2->Bias = (int * __restrict__) (best_L1_Memory+49920+((D1Ind)*128));
				KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+50080+((D1Ind)*32));
				KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+50120+((D1Ind)*32));
				KerArg2->Tile_InH = (unsigned short int) (((T0Ind_Last)?9:13)-1*(T0Ind==0));
				KerArg2->Tile_OutFeat = (unsigned short int) ((D1Ind_Last)?8:32);
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?4:6);
				KerArg2->Pad = (v4s) ((v4s){1,0,1*(T0Ind==0),0*(T0Ind_Last)});
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+100848))[4]);
				KerConv3x3Stride2_NE16(KerArg2);
			} /* End iteration on D0 */
			/*====================== Call Kernel LOC_D0_EPILOG =========================*/
			KerArg3->Out = (void *__restrict__) (best_L1_Memory+93168+3840*((T0Ind_Total)%2));
			KerArg3->Feat = (unsigned short int) ((D1Ind_Last)?8:32);
			KerArg3->H = (unsigned short int) (T0Ind_Last?4:6);
			KerArg3->Scale = (unsigned char *__restrict__) (best_L1_Memory+50080+((D1Ind)*32));
			KerArg3->ScaleN = (unsigned char *__restrict__) (best_L1_Memory+50120+((D1Ind)*32));
			AT_FORK(gap_ncore(), (void *) KerReduct_CC_NoScale_LeakyReLU_USQ8, (void *) KerArg3);
			__CALL(KerReduct_CC_NoScale_LeakyReLU_USQ8, KerArg3);
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+93168+3840*((T0Ind_Total)%2)),
					_SC_Out, 40, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (4800); _LC_Out = ((D1Ind_Last)?8:32); _SC_Out = (((T0Ind_NextLast)?80:120)*_LC_Out); 
			} else if (!(D1Ind_Last)) {
				_C_Out = _C_Out + (32)+(-9600); _LC_Out = ((1)?8:32); _SC_Out = (120*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
		/*================================= Update Arg Pipeline =============================*/
		/*============================= End Update Arg Pipeline =============================*/
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S116_Concat_72(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 51200 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1]
	Ker Arg: In1, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: In2, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 12800 (Total Size: 12800 )[Tile0, 1:[40x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x320], 1]
		Tile0: [0, 12800, 12800], Tile1: [0, 12800, 12800], Tile2; [0, 12800, 12800]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 25600 )[Tile0, 1:[80x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[80x320], 1]
		Tile0: [0, 25600, 25600], Tile1: [0, 25600, 25600], Tile2; [0, 25600, 25600]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->Out = (void *__restrict__) (best_L1_Memory+25600);
	KerArg0->H = (unsigned short int) (320);
	KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0);
	KerArg0->W1 = (unsigned short int) (40);
	KerArg0->In2 = (void *__restrict__) (best_L1_Memory+12800);
	KerArg0->W2 = (unsigned short int) (40);
	KerArg0->W3 = (unsigned short int) (0);
	KerArg0->W4 = (unsigned short int) (0);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 12800, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In2+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+12800), 12800, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In2 */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		/*====================== Call Kernel LOC_LOOP =========================*/
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 25600, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S119_Conv_73_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 40916 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 80, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 25600 )[Tile0, 1:[20x16], 80][D0, [0 x 80, 80]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 80][D0, [0 x 80, 80]]
		Tile0: [0, 25600, 25600], Tile1: [0, 25600, 25600], Tile2; [0, 25600, 25600]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25728 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25760 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25792 (Total Size: 2560 )[D1, [0 x 2560, 2560]][D0, [0 x 80, 80]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2560, 2560]][D0, [0 x 80, 80]]
		Tile0: [0, 2560, 2560], Tile1: [0, 2560, 2560], Tile2; [0, 2560, 2560]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 28352 (Total Size: 10240 )[Tile0, 1:[20x16], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 1:[20x16], 32]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 38592 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 38612 (Total Size: 2304 )[D1, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+25792);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+25600);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+28352);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+25728);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+25760);
	KerArg2->Tile_InFeat = (unsigned short int) (80);
	KerArg2->TotalInFeatures = (unsigned short int) (80);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (32);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (44);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+38612);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+38592);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 25600, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25792), 2560, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25728), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25760), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+38592), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+38592))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+28352), 10240, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S122_Conv_75_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 40916 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 80, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 25600 )[Tile0, 1:[20x16], 80][D0, [0 x 80, 80]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 80][D0, [0 x 80, 80]]
		Tile0: [0, 25600, 25600], Tile1: [0, 25600, 25600], Tile2; [0, 25600, 25600]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25600 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25728 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25760 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 25792 (Total Size: 2560 )[D1, [0 x 2560, 2560]][D0, [0 x 80, 80]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2560, 2560]][D0, [0 x 80, 80]]
		Tile0: [0, 2560, 2560], Tile1: [0, 2560, 2560], Tile2; [0, 2560, 2560]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 28352 (Total Size: 10240 )[Tile0, 1:[20x16], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 1:[20x16], 32]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 38592 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 38612 (Total Size: 2304 )[D1, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+25792);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+25600);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+28352);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+25728);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+25760);
	KerArg2->Tile_InFeat = (unsigned short int) (80);
	KerArg2->TotalInFeatures = (unsigned short int) (80);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (32);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (44);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+38612);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+38592);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 25600, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25792), 2560, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25600), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25728), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+25760), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+38592), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+38592))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+28352), 10240, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S123_Conv_75_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 20488 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 10240, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 10240 )[D0, [0 x 10240, 10240]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 10240, 10240]]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10240 (Total Size: 10240 )[D0, [0 x 10240, 10240]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 10240, 10240]]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 20480 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+10240);
	KerArg0->W = (unsigned short int) (10240);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+20480);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 10240, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+20480), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10240), 10240, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S126_Conv_77_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 32212 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 32, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 10240 )[Tile0, 1:[20x16], 32][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 32][D0, [0 x 32, 32]]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10240 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10368 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10400 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10432 (Total Size: 9216 )[D1, [0 x 9216, 9216]][D0, [0 x 288, 288]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 9216, 9216]][D0, [0 x 288, 288]]
		Tile0: [0, 9216, 9216], Tile1: [0, 9216, 9216], Tile2; [0, 9216, 9216]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 19648 (Total Size: 10240 )[Tile0, 1:[20x16], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 1:[20x16], 32]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 29888 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 29908 (Total Size: 2304 )[D1, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+10432);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+10240);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+19648);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+10368);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+10400);
	KerArg2->Tile_InFeat = (unsigned short int) (32);
	KerArg2->TotalInFeatures = (unsigned short int) (32);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (32);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (33);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+29908);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+29888);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 10240, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10432), 9216, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10240), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10368), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10400), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+29888), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+29888))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+19648), 10240, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S127_Conv_77_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 20488 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 10240, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 10240 )[D0, [0 x 10240, 10240]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 10240, 10240]]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10240 (Total Size: 10240 )[D0, [0 x 10240, 10240]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 10240, 10240]]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 20480 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+10240);
	KerArg0->W = (unsigned short int) (10240);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+20480);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 10240, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+20480), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10240), 10240, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S130_Conv_79_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 32212 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 32, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 10240 )[Tile0, 1:[20x16], 32][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 32][D0, [0 x 32, 32]]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10240 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10368 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10400 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10432 (Total Size: 9216 )[D1, [0 x 9216, 9216]][D0, [0 x 288, 288]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 9216, 9216]][D0, [0 x 288, 288]]
		Tile0: [0, 9216, 9216], Tile1: [0, 9216, 9216], Tile2; [0, 9216, 9216]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 19648 (Total Size: 10240 )[Tile0, 1:[20x16], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 1:[20x16], 32]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 29888 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 29908 (Total Size: 2304 )[D1, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+10432);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+10240);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+19648);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+10368);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+10400);
	KerArg2->Tile_InFeat = (unsigned short int) (32);
	KerArg2->TotalInFeatures = (unsigned short int) (32);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (32);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (20);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+29908);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+29888);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 10240, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10432), 9216, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10240), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10368), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10400), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+29888), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+29888))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+19648), 10240, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S131_Concat_81(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ In3,
		unsigned char * __restrict__ In4,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 81920 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1]
	Ker Arg: In1, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 10240 )[Tile0, 1:[32x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[32x320], 1]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: In2, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10240 (Total Size: 10240 )[Tile0, 1:[32x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[32x320], 1]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: In3, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 20480 (Total Size: 10240 )[Tile0, 1:[32x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[32x320], 1]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: In4, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 30720 (Total Size: 10240 )[Tile0, 1:[32x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[32x320], 1]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 40960 (Total Size: 40960 )[Tile0, 1:[128x320], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[128x320], 1]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->Out = (void *__restrict__) (best_L1_Memory+40960);
	KerArg0->H = (unsigned short int) (320);
	KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0);
	KerArg0->W1 = (unsigned short int) (32);
	KerArg0->In2 = (void *__restrict__) (best_L1_Memory+10240);
	KerArg0->W2 = (unsigned short int) (32);
	KerArg0->In3 = (void *__restrict__) (best_L1_Memory+20480);
	KerArg0->W3 = (unsigned short int) (32);
	KerArg0->In4 = (void *__restrict__) (best_L1_Memory+30720);
	KerArg0->W4 = (unsigned short int) (32);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 10240, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In2+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10240), 10240, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In3+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+20480), 10240, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In4+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+30720), 10240, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In4 */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		/*====================== Call Kernel LOC_LOOP =========================*/
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+40960), 40960, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S134_Conv_82_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 57812 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 32, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 128, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 40960 )[Tile0, 1:[20x16], 128][D0, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 128][D0, [0 x 128, 128]]
		Tile0: [0, 40960, 40960], Tile1: [0, 40960, 40960], Tile2; [0, 40960, 40960]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 40960 (Total Size: 128 )[D1, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 128, 128]]
		Tile0: [0, 128, 128], Tile1: [0, 128, 128], Tile2; [0, 128, 128]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41088 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41120 (Total Size: 32 )[D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]]
		Tile0: [0, 32, 32], Tile1: [0, 32, 32], Tile2; [0, 32, 32]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 41152 (Total Size: 4096 )[D1, [0 x 4096, 4096]][D0, [0 x 128, 128]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 4096, 4096]][D0, [0 x 128, 128]]
		Tile0: [0, 4096, 4096], Tile1: [0, 4096, 4096], Tile2; [0, 4096, 4096]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 45248 (Total Size: 10240 )[Tile0, 1:[20x16], 32][D1, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 32, 32]][Tile0, 1:[20x16], 32]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 55488 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 55508 (Total Size: 2304 )[D1, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+41152);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+40960);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+45248);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+41088);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+41120);
	KerArg2->Tile_InFeat = (unsigned short int) (128);
	KerArg2->TotalInFeatures = (unsigned short int) (128);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (32);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (22);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+55508);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+55488);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 40960, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41152), 4096, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+40960), 128, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41088), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+41120), 32, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+55488), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+55488))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+45248), 10240, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S137_Conv_84_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 26916 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;
	KerConvLinReduct_SQ8_T S_KerArg3, *KerArg3 = &S_KerArg3;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 32, Tiled: 1]
	Ker Arg: ConvOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 17296 (Total Size: 7680 )[Tile0, 1:[10x8], 96][D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]][Tile0, 1:[10x8], 96]
		Tile0: [0, 7680, 96], Tile1: [0, 7680, 96], Tile2; [0, 7680, 96]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10240 (Total Size: 96 )[D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]]
		Tile0: [0, 96, 96], Tile1: [0, 96, 96], Tile2; [0, 96, 96]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10336 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10360 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10384 (Total Size: 6912 )[D1, [0 x 6912, 6912]][D0, [0 x 6912, 6912]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 6912, 6912]][D0, [0 x 6912, 6912]]
		Tile0: [0, 6912, 6912], Tile1: [0, 6912, 6912], Tile2; [0, 6912, 6912]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 10240 )[Tile0, 1:[20x16], 32][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 32][D0, [0 x 32, 32]]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 24976 (Total Size: 1920 )[Tile0, 1:[10x8], 24][D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]][Tile0, 1:[10x8], 24]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 26896 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+10384);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+10240);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+17296);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+10336);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+10360);
	KerArg2->Tile_InFeat = (unsigned short int) (32);
	KerArg2->TotalInFeatures = (unsigned short int) (32);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (24);
	KerArg2->Tile_OutH = (unsigned short int) (8);
	KerArg2->Tile_OutW = (unsigned short int) (10);
	KerArg2->Pad_Val = (unsigned short int) (27);
	KerArg2->Pad = (v4s) ((v4s){1,0,1,0});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947607);
	KerArg3->In = (int *__restrict__) (best_L1_Memory+17296);
	KerArg3->Out = (void *__restrict__) (best_L1_Memory+24976);
	KerArg3->Feat = (unsigned short int) (24);
	KerArg3->W = (unsigned short int) (10);
	KerArg3->H = (unsigned short int) (8);
	KerArg3->Scale = (unsigned char *__restrict__) (best_L1_Memory+10336);
	KerArg3->ScaleN = (unsigned char *__restrict__) (best_L1_Memory+10360);
	KerArg3->Infos = (signed char *__restrict__) (best_L1_Memory+26896);
	KerArg3->Extra = (void *) (0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 10240, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10384), 6912, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10240), 96, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10336), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10360), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+26896), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+26896))[4]);
				KerConv3x3Stride2_NE16(KerArg2);
			} /* End iteration on D0 */
			/*====================== Call Kernel LOC_D0_EPILOG =========================*/
			AT_FORK(gap_ncore(), (void *) KerReduct_CC_NoScale_LeakyReLU_USQ8, (void *) KerArg3);
			__CALL(KerReduct_CC_NoScale_LeakyReLU_USQ8, KerArg3);
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+24976), 1920, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S140_Conv_86_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 4980 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 16, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 24, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1920 )[Tile0, 1:[10x8], 24][D0, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[10x8], 24][D0, [0 x 24, 24]]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1920 (Total Size: 64 )[D1, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 64, 64]]
		Tile0: [0, 64, 64], Tile1: [0, 64, 64], Tile2; [0, 64, 64]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1984 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2000 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2016 (Total Size: 512 )[D1, [0 x 512, 512]][D0, [0 x 512, 512]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 512, 512]][D0, [0 x 512, 512]]
		Tile0: [0, 512, 512], Tile1: [0, 512, 512], Tile2; [0, 512, 512]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2528 (Total Size: 1280 )[Tile0, 1:[10x8], 16][D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]][Tile0, 1:[10x8], 16]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 3808 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 3828 (Total Size: 1152 )[D1, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+2016);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+1920);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+2528);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+1984);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+2000);
	KerArg2->Tile_InFeat = (unsigned short int) (24);
	KerArg2->TotalInFeatures = (unsigned short int) (24);
	KerArg2->Tile_InH = (unsigned short int) (8);
	KerArg2->Tile_InW = (unsigned short int) (10);
	KerArg2->Tile_OutFeat = (unsigned short int) (16);
	KerArg2->Tile_OutH = (unsigned short int) (8);
	KerArg2->Tile_OutW = (unsigned short int) (10);
	KerArg2->Pad_Val = (unsigned short int) (25);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+3828);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+3808);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1920, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2016), 512, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1920), 64, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+3808), 20, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1984), 16, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2000), 16, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read ScaleN */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+3808))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2528), 1280, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S143_Conv_88_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 4980 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 16, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 24, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1920 )[Tile0, 1:[10x8], 24][D0, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[10x8], 24][D0, [0 x 24, 24]]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1920 (Total Size: 64 )[D1, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 64, 64]]
		Tile0: [0, 64, 64], Tile1: [0, 64, 64], Tile2; [0, 64, 64]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1984 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2000 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2016 (Total Size: 512 )[D1, [0 x 512, 512]][D0, [0 x 512, 512]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 512, 512]][D0, [0 x 512, 512]]
		Tile0: [0, 512, 512], Tile1: [0, 512, 512], Tile2; [0, 512, 512]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2528 (Total Size: 1280 )[Tile0, 1:[10x8], 16][D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]][Tile0, 1:[10x8], 16]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 3808 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 3828 (Total Size: 1152 )[D1, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+2016);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+1920);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+2528);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+1984);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+2000);
	KerArg2->Tile_InFeat = (unsigned short int) (24);
	KerArg2->TotalInFeatures = (unsigned short int) (24);
	KerArg2->Tile_InH = (unsigned short int) (8);
	KerArg2->Tile_InW = (unsigned short int) (10);
	KerArg2->Tile_OutFeat = (unsigned short int) (16);
	KerArg2->Tile_OutH = (unsigned short int) (8);
	KerArg2->Tile_OutW = (unsigned short int) (10);
	KerArg2->Pad_Val = (unsigned short int) (25);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+3828);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+3808);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1920, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2016), 512, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1920), 64, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+3808), 20, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1984), 16, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2000), 16, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read ScaleN */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+3808))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2528), 1280, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S144_Conv_88_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 2568 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 1280, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1280 )[D0, [0 x 1280, 1280]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 1280, 1280]]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1280 (Total Size: 1280 )[D0, [0 x 1280, 1280]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 1280, 1280]]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2560 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+1280);
	KerArg0->W = (unsigned short int) (1280);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+2560);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1280, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2560), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1280), 1280, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S147_Conv_90_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 6132 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 16, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 16, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1280 )[Tile0, 1:[10x8], 16][D0, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[10x8], 16][D0, [0 x 16, 16]]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1280 (Total Size: 64 )[D1, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 64, 64]]
		Tile0: [0, 64, 64], Tile1: [0, 64, 64], Tile2; [0, 64, 64]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1344 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1360 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1376 (Total Size: 2304 )[D1, [0 x 2304, 2304]][D0, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]][D0, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 3680 (Total Size: 1280 )[Tile0, 1:[10x8], 16][D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]][Tile0, 1:[10x8], 16]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 4960 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 4980 (Total Size: 1152 )[D1, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+1376);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+1280);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+3680);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+1344);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+1360);
	KerArg2->Tile_InFeat = (unsigned short int) (16);
	KerArg2->TotalInFeatures = (unsigned short int) (16);
	KerArg2->Tile_InH = (unsigned short int) (8);
	KerArg2->Tile_InW = (unsigned short int) (10);
	KerArg2->Tile_OutFeat = (unsigned short int) (16);
	KerArg2->Tile_OutH = (unsigned short int) (8);
	KerArg2->Tile_OutW = (unsigned short int) (10);
	KerArg2->Pad_Val = (unsigned short int) (35);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+4980);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+4960);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1376), 2304, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1280, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1280), 64, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+4960), 20, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1344), 16, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1360), 16, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read ScaleN */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+4960))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+3680), 1280, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S148_Conv_90_fusion_qout0(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Out,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 2568 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_UFpsUFps_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1][D0 Dim: Init: 1280, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1280 )[D0, [0 x 1280, 1280]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 1280, 1280]]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1280 (Total Size: 1280 )[D0, [0 x 1280, 1280]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 1280, 1280]]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2560 (Total Size: 8 )[Tile0, 1:[1x1], 8]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[1x1], 8]
		Tile0: [0, 8, 8], Tile1: [0, 8, 8], Tile2; [0, 8, 8]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->In = (unsigned char *__restrict__) (best_L1_Memory+0);
	KerArg0->Out = (unsigned char *__restrict__) (best_L1_Memory+1280);
	KerArg0->W = (unsigned short int) (1280);
	KerArg0->H = (unsigned short int) (1);
	KerArg0->Infos = (signed char *__restrict__) (best_L1_Memory+2560);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1280, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2560), 8, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		{ /* Single iteration on D0 */
			int D0Ind_Last = 1;
			/*====================== Call Kernel LOC_D0 =========================*/
			AT_FORK(gap_ncore(), (void *) CNN_UFpsUFpsScaled, (void *) KerArg0);
			__CALL(CNN_UFpsUFpsScaled, KerArg0);
		} /* End iteration on D0 */
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1280), 1280, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S151_Conv_92_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 6132 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 16, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 16, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1280 )[Tile0, 1:[10x8], 16][D0, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[10x8], 16][D0, [0 x 16, 16]]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1280 (Total Size: 64 )[D1, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 64, 64]]
		Tile0: [0, 64, 64], Tile1: [0, 64, 64], Tile2; [0, 64, 64]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1344 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1360 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1376 (Total Size: 2304 )[D1, [0 x 2304, 2304]][D0, [0 x 2304, 2304]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 2304, 2304]][D0, [0 x 2304, 2304]]
		Tile0: [0, 2304, 2304], Tile1: [0, 2304, 2304], Tile2; [0, 2304, 2304]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 3680 (Total Size: 1280 )[Tile0, 1:[10x8], 16][D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]][Tile0, 1:[10x8], 16]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 4960 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 4980 (Total Size: 1152 )[D1, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+1376);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+1280);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+3680);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+1344);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+1360);
	KerArg2->Tile_InFeat = (unsigned short int) (16);
	KerArg2->TotalInFeatures = (unsigned short int) (16);
	KerArg2->Tile_InH = (unsigned short int) (8);
	KerArg2->Tile_InW = (unsigned short int) (10);
	KerArg2->Tile_OutFeat = (unsigned short int) (16);
	KerArg2->Tile_OutH = (unsigned short int) (8);
	KerArg2->Tile_OutW = (unsigned short int) (10);
	KerArg2->Pad_Val = (unsigned short int) (24);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+4980);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+4960);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1376), 2304, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1280, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1280), 64, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+4960), 20, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1344), 16, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1360), 16, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read ScaleN */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+4960))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+3680), 1280, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S152_Concat_94(
		unsigned char * __restrict__ In1,
		unsigned char * __restrict__ In2,
		unsigned char * __restrict__ In3,
		unsigned char * __restrict__ In4,
		unsigned char * __restrict__ Out)

{
	/* Shared L1: 10240 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	CNN_Concat_Width_Arg_T S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[Tile0 Dim: 1]
	Ker Arg: In1, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1280 )[Tile0, 1:[16x80], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[16x80], 1]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: In2, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1280 (Total Size: 1280 )[Tile0, 1:[16x80], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[16x80], 1]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: In3, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2560 (Total Size: 1280 )[Tile0, 1:[16x80], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[16x80], 1]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: In4, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 3840 (Total Size: 1280 )[Tile0, 1:[16x80], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[16x80], 1]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 5120 (Total Size: 5120 )[Tile0, 1:[64x80], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[64x80], 1]
		Tile0: [0, 5120, 5120], Tile1: [0, 5120, 5120], Tile2; [0, 5120, 5120]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->Out = (void *__restrict__) (best_L1_Memory+5120);
	KerArg0->H = (unsigned short int) (80);
	KerArg0->In1 = (void *__restrict__) (best_L1_Memory+0);
	KerArg0->W1 = (unsigned short int) (16);
	KerArg0->In2 = (void *__restrict__) (best_L1_Memory+1280);
	KerArg0->W2 = (unsigned short int) (16);
	KerArg0->In3 = (void *__restrict__) (best_L1_Memory+2560);
	KerArg0->W3 = (unsigned short int) (16);
	KerArg0->In4 = (void *__restrict__) (best_L1_Memory+3840);
	KerArg0->W4 = (unsigned short int) (16);
	KerArg0->DataSize = (unsigned char) (1);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1280, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In2+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1280), 1280, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In3+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2560), 1280, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In4+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+3840), 1280, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In4 */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on Tile0 */
		int T0Ind_Last = 1;
		/*====================== Call Kernel LOC_LOOP =========================*/
		AT_FORK(gap_ncore(), (void *) CNN_Concat_Width, (void *) KerArg0);
		__CALL(CNN_Concat_Width, KerArg0);
	} /* End iteration on Tile0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+5120), 5120, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S155_Conv_95_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 8692 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 16, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 64, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 5120 )[Tile0, 1:[10x8], 64][D0, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[10x8], 64][D0, [0 x 64, 64]]
		Tile0: [0, 5120, 5120], Tile1: [0, 5120, 5120], Tile2; [0, 5120, 5120]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 5120 (Total Size: 64 )[D1, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 64, 64]]
		Tile0: [0, 64, 64], Tile1: [0, 64, 64], Tile2; [0, 64, 64]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 5184 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 5200 (Total Size: 16 )[D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]]
		Tile0: [0, 16, 16], Tile1: [0, 16, 16], Tile2; [0, 16, 16]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 5216 (Total Size: 1024 )[D1, [0 x 1024, 1024]][D0, [0 x 1024, 1024]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1024, 1024]][D0, [0 x 1024, 1024]]
		Tile0: [0, 1024, 1024], Tile1: [0, 1024, 1024], Tile2; [0, 1024, 1024]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 6240 (Total Size: 1280 )[Tile0, 1:[10x8], 16][D1, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 16, 16]][Tile0, 1:[10x8], 16]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 7520 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 7540 (Total Size: 1152 )[D1, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+5216);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+5120);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+6240);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+5184);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+5200);
	KerArg2->Tile_InFeat = (unsigned short int) (64);
	KerArg2->TotalInFeatures = (unsigned short int) (64);
	KerArg2->Tile_InH = (unsigned short int) (8);
	KerArg2->Tile_InW = (unsigned short int) (10);
	KerArg2->Tile_OutFeat = (unsigned short int) (16);
	KerArg2->Tile_OutH = (unsigned short int) (8);
	KerArg2->Tile_OutW = (unsigned short int) (10);
	KerArg2->Pad_Val = (unsigned short int) (45);
	KerArg2->Pad = (v4s) 0;
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947415);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+7540);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+7520);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 5120, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+5216), 1024, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+5120), 64, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+7520), 20, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+5184), 16, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+5200), 16, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read ScaleN */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+7520))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv1x1_SmallHW_Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv1x1_SmallHW_Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+6240), 1280, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S158_Conv_97_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 94100 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Total=0, T0Ind_Last, T0Ind_NextLast;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _N_In;
	unsigned int _SN_In;
	unsigned int _C_Out;
	unsigned int _SP_Out, _SC_Out;
	unsigned int _LP_Out, _LC_Out;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 64, Tiled: 1][Tile0 Dim: 6][D0 Dim: Init: 48, Tiled: 1]
	Ker Arg: In, Tiled Space: D0
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 0 (Total Size: 61440 )[Tile0, 6:[40x7, 4:40x8, 40x3], 48][D0, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[40x7, 4:40x8, 40x3], 48][D0, [0 x 48, 48]]
		Tile0: [0, 13440, 48], Tile1: [9600, 15360, 48], Tile2; [21120, 15360, 48]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 30720 (Total Size: 256 )[D1, [0 x 256, 256]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 256, 256]]
		Tile0: [0, 256, 256], Tile1: [0, 256, 256], Tile2; [0, 256, 256]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 30976 (Total Size: 64 )[D1, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 64, 64]]
		Tile0: [0, 64, 64], Tile1: [0, 64, 64], Tile2; [0, 64, 64]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 31040 (Total Size: 64 )[D1, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 64, 64]]
		Tile0: [0, 64, 64], Tile1: [0, 64, 64], Tile2; [0, 64, 64]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 31104 (Total Size: 27648 )[D1, [0 x 27648, 27648]][D0, [0 x 27648, 27648]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 27648, 27648]][D0, [0 x 27648, 27648]]
		Tile0: [0, 27648, 27648], Tile1: [0, 27648, 27648], Tile2; [0, 27648, 27648]
	Ker Arg: Out, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 6 logical tiles, 6 physical tiles
			@ 58752 (Total Size: 81920 )[Tile0, 6:[40x6, 4:40x6, 40x2], 64][D1, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 64, 64]][Tile0, 6:[40x6], 64]
		Tile0: [0, 15360, 64], Tile1: [15360, 15360, 64], Tile2; [30720, 15360, 64]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 6 logical tiles, 1 physical tiles
			@ 89472 (Total Size: 20 )[Tile0, 6:[20x1, 4:20x1, 20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 6:[20x1, 4:20x1, 20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 89492 (Total Size: 4608 )[D1, [0 x 4608, 4608]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 4608, 4608]]
		Tile0: [0, 4608, 4608], Tile1: [0, 4608, 4608], Tile2; [0, 4608, 4608]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+31104);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+30720);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+30976);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+31040);
	KerArg2->Tile_InFeat = (unsigned short int) (48);
	KerArg2->TotalInFeatures = (unsigned short int) (48);
	KerArg2->Tile_InW = (unsigned short int) (40);
	KerArg2->Tile_OutFeat = (unsigned short int) (64);
	KerArg2->Tile_OutW = (unsigned short int) (40);
	KerArg2->Pad_Val = (unsigned short int) (26);
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+89492);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+89472);
	/*================================= Read Tiles Prolog ===============================*/
	_C_Out=0; _SC_Out=15360; _LC_Out=64;
	_SP_Out=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+0), 13440, 0, DmaR_Evt1);
	_N_In=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+31104), 27648, 0, DmaR_Evt2);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+30720), 256, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+30976), 64, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+31040), 64, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+89472), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1, D1Ind_NextLast = 1;
		for (T0Ind=0; T0Ind<6; T0Ind++, T0Ind_Total++) { /* Iteration on Tile0 */
			int T0Ind_Last = (T0Ind==5), T0Ind_NextLast = ((T0Ind+1)==5);
			/*================================= Prepare Tiles ===================================*/
			_SN_In = 0;
			if (!(T0Ind_Last)) {
				_N_In = _N_In + (11520-(1920*(T0Ind==0))); _SN_In = (((T0Ind_NextLast)?120:320)*(48)); 
			} else if (!(1)) {
				_N_In = _N_In + (-55680); _SN_In = (280*(48)); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read In */
			if (_SN_In) {
				AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+_N_In), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+15360*((T0Ind_Total+1)%2)),
						1*(_SN_In), 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0+15360*((T0Ind_Total)%2));
				KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+58752+15360*((T0Ind_Total)%2));
				KerArg2->Tile_InH = (unsigned short int) (((T0Ind_Last)?3:8)-1*(T0Ind==0));
				KerArg2->Tile_OutH = (unsigned short int) (T0Ind_Last?2:6);
				KerArg2->Pad = (v4s) ((v4s){1,1,1*(T0Ind==0),1*(T0Ind_Last)});
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+89472))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
			/*================================= Write Tiles =====================================*/
			if (_SP_Out) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) Out+_C_Out), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+58752+15360*((T0Ind_Total)%2)),
					_SC_Out, 64, _LC_Out, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_Out = _SC_Out;_LP_Out = _LC_Out;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_Out = 0;
			if (!(T0Ind_Last)) {
				_C_Out = _C_Out + (15360); _LC_Out = (64); _SC_Out = (((T0Ind_NextLast)?80:240)*_LC_Out); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S161_Conv_99_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 43188 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 48, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 32, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 10240 )[Tile0, 1:[20x16], 32][D0, [0 x 32, 32]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 32][D0, [0 x 32, 32]]
		Tile0: [0, 10240, 10240], Tile1: [0, 10240, 10240], Tile2; [0, 10240, 10240]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10240 (Total Size: 192 )[D1, [0 x 192, 192]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 192, 192]]
		Tile0: [0, 192, 192], Tile1: [0, 192, 192], Tile2; [0, 192, 192]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10432 (Total Size: 48 )[D1, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 48, 48]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10480 (Total Size: 48 )[D1, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 48, 48]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 10528 (Total Size: 13824 )[D1, [0 x 13824, 13824]][D0, [0 x 13824, 13824]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 13824, 13824]][D0, [0 x 13824, 13824]]
		Tile0: [0, 13824, 13824], Tile1: [0, 13824, 13824], Tile2; [0, 13824, 13824]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 24352 (Total Size: 15360 )[Tile0, 1:[20x16], 48][D1, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 48, 48]][Tile0, 1:[20x16], 48]
		Tile0: [0, 15360, 15360], Tile1: [0, 15360, 15360], Tile2; [0, 15360, 15360]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 39712 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 39732 (Total Size: 3456 )[D1, [0 x 3456, 3456]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 3456, 3456]]
		Tile0: [0, 3456, 3456], Tile1: [0, 3456, 3456], Tile2; [0, 3456, 3456]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+10528);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+10240);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+24352);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+10432);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+10480);
	KerArg2->Tile_InFeat = (unsigned short int) (32);
	KerArg2->TotalInFeatures = (unsigned short int) (32);
	KerArg2->Tile_InH = (unsigned short int) (16);
	KerArg2->Tile_InW = (unsigned short int) (20);
	KerArg2->Tile_OutFeat = (unsigned short int) (48);
	KerArg2->Tile_OutH = (unsigned short int) (16);
	KerArg2->Tile_OutW = (unsigned short int) (20);
	KerArg2->Pad_Val = (unsigned short int) (27);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+39732);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+39712);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10528), 13824, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 10240, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10240), 192, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10432), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+10480), 48, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+39712), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+39712))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+24352), 15360, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S164_Conv_101_fusion(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 8548 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	KerConv_NE16_T S_KerArg2, *KerArg2 = &S_KerArg2;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 16, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1280 )[Tile0, 1:[10x8], 16][D0, [0 x 16, 16]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[10x8], 16][D0, [0 x 16, 16]]
		Tile0: [0, 1280, 1280], Tile1: [0, 1280, 1280], Tile2; [0, 1280, 1280]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1280 (Total Size: 96 )[D1, [0 x 96, 96]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 96, 96]]
		Tile0: [0, 96, 96], Tile1: [0, 96, 96], Tile2; [0, 96, 96]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1376 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1400 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1424 (Total Size: 3456 )[D1, [0 x 3456, 3456]][D0, [0 x 3456, 3456]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 3456, 3456]][D0, [0 x 3456, 3456]]
		Tile0: [0, 3456, 3456], Tile1: [0, 3456, 3456], Tile2; [0, 3456, 3456]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 4880 (Total Size: 1920 )[Tile0, 1:[10x8], 24][D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]][Tile0, 1:[10x8], 24]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 6800 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	Ker Arg: BuffOut, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 6820 (Total Size: 1728 )[D1, [0 x 1728, 1728]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1728, 1728]]
		Tile0: [0, 1728, 1728], Tile1: [0, 1728, 1728], Tile2; [0, 1728, 1728]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg2->In = (unsigned char * __restrict__) (best_L1_Memory+0);
	KerArg2->Filter = (unsigned short * __restrict__) (best_L1_Memory+1424);
	KerArg2->Bias = (int * __restrict__) (best_L1_Memory+1280);
	KerArg2->Out = (unsigned char * __restrict__) (best_L1_Memory+4880);
	KerArg2->Scale = (unsigned char * __restrict__) (best_L1_Memory+1376);
	KerArg2->ScaleN = (unsigned char * __restrict__) (best_L1_Memory+1400);
	KerArg2->Tile_InFeat = (unsigned short int) (16);
	KerArg2->TotalInFeatures = (unsigned short int) (16);
	KerArg2->Tile_InH = (unsigned short int) (8);
	KerArg2->Tile_InW = (unsigned short int) (10);
	KerArg2->Tile_OutFeat = (unsigned short int) (24);
	KerArg2->Tile_OutH = (unsigned short int) (8);
	KerArg2->Tile_OutW = (unsigned short int) (10);
	KerArg2->Pad_Val = (unsigned short int) (25);
	KerArg2->Pad = (v4s) ((v4s){1,1,1,1});
	KerArg2->LastD0 = (unsigned char) ((1));
	KerArg2->FirstD0 = (unsigned char) ((1));
	KerArg2->Qw = (unsigned char) (8);
	KerArg2->Default_NE16_Job_Cfg = (unsigned int) (62947351);
	KerArg2->BuffOut = (int * __restrict__) (best_L1_Memory+6820);
	KerArg2->Infos = (unsigned char * __restrict__) (best_L1_Memory+6800);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1424), 3456, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1280, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1280), 96, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1376), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1400), 24, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+6800), 20, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read Infos */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerArg2->W_Offset = (int) (((int *)(best_L1_Memory+6800))[4]);
				AT_FORK_CC(gap_ncore(), (void *) KerConv3x3Stride1Leaky_NE16, (void *) KerArg2);
				__CALL(KerConv3x3Stride1Leaky_NE16, KerArg2);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+4880), 1920, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S166_expr_0(
		signed char * __restrict__ expr_0_in_0,
		unsigned char * __restrict__ expr_0_in_1,
		unsigned char * __restrict__ expr_0_out_0)

{
	/* Shared L1: 112704 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	AT_L2_EVENT _DmaR_Evt2, *DmaR_Evt2 = &_DmaR_Evt2;
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	s166_kernel_args_t S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last, D0Ind_NextLast;
	int D1Ind, D1Ind_Total=0, D1Ind_Last, D1Ind_NextLast;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	unsigned int _C_expr_0_out_0;
	unsigned int _SP_expr_0_out_0, _SC_expr_0_out_0;
	unsigned int _LP_expr_0_out_0, _LC_expr_0_out_0;
	unsigned int _N_expr_0_in_1;
	unsigned int _SN_expr_0_in_1;
	unsigned int _LN_expr_0_in_1;
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: Init: 1280, Tiled: 1][D1 Dim: Init: 64, Tiled: 3][Tile0 Dim: 1]
	Ker Arg: expr_0_out_0, Tiled Space: D1
		Min Pipe Depth: -1, Max Pipe Depth: 1
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 0 (Total Size: 81920 )[D0, [0 x 81920, 81920]][D1, [2 x 28160, 25600]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 81920, 81920]][D1, [2 x 28160, 25600]]
		Tile0: [0, 28160, 22], Tile1: [22, 28160, 22], Tile2; [44, 25600, 20]
	Ker Arg: expr_0_in_0, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 3 logical tiles, 1 physical tiles
			@ 56320 (Total Size: 64 )[D1, [2 x 22, 20]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [2 x 22, 20]]
		Tile0: [0, 64, 64], Tile1: [0, 64, 64], Tile2; [0, 64, 64]
	Ker Arg: expr_0_in_1, Tiled Space: D1
		Min Pipe Depth: 0, Max Pipe Depth: 1
		KerArgItSpace: 3 logical tiles, 3 physical tiles
			@ 56384 (Total Size: 81920 )[D0, [0 x 81920, 81920]][D1, [2 x 28160, 25600]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 81920, 81920]][D1, [2 x 28160, 25600]]
		Tile0: [0, 28160, 22], Tile1: [22, 28160, 22], Tile2; [44, 25600, 20]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->I0 = (unsigned int) (1280);
	/*================================= Read Tiles Prolog ===============================*/
	_C_expr_0_out_0=0; _SC_expr_0_out_0=28160; _LC_expr_0_out_0=22;
	_SP_expr_0_out_0=0;
	AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) expr_0_in_1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+56384+0), 28160, 64, 22, 0, DmaR_Evt1);
	_N_expr_0_in_1=0;
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) expr_0_in_0+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+56320), 64, 0, DmaR_Evt2);
	AT_L2_WAIT(0, DmaR_Evt2); /* Wait previous DMA read expr_0_in_0 */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on D0 */
		int D0Ind_Last = 1, D0Ind_NextLast = 1;
		for (D1Ind=0; D1Ind<3; D1Ind++, D1Ind_Total++) { /* Iteration on D1 */
			int D1Ind_Last = (D1Ind==2), D1Ind_NextLast = ((D1Ind+1)==2);
			/*================================= Prepare Tiles ===================================*/
			_SN_expr_0_in_1 = 0;
			if (!(D1Ind_Last)) {
				_N_expr_0_in_1 = _N_expr_0_in_1 + (22); _LN_expr_0_in_1 = ((D1Ind_NextLast)?20:22); _SN_expr_0_in_1 = (1280*_LN_expr_0_in_1); 
			}
			/*============================= End Prepare Tiles ===================================*/
			/*================================= Read Tiles ======================================*/
			AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read expr_0_in_1 */
			if (_SN_expr_0_in_1) {
				AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) expr_0_in_1+_N_expr_0_in_1), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+56384+28160*((D1Ind_Total+1)%2)),
						1*(_SN_expr_0_in_1), 64, _LN_expr_0_in_1, 0, DmaR_Evt1);
			}
			/*============================= End Read Tiles ======================================*/
			{ /* Single iteration on Tile0 */
				int T0Ind_Last = 1;
			} /* End iteration on Tile0 */
			/*====================== Call Kernel LOC_D1 =========================*/
			KerArg0->I1 = (unsigned int) ((D1Ind_Last)?20:22);
			KerArg0->expr_0_in_0 = (signed char *__restrict__ ) (best_L1_Memory+56320+((D1Ind)*22));
			KerArg0->expr_0_in_1 = (unsigned char *__restrict__ ) (best_L1_Memory+56384+28160*((D1Ind_Total)%2));
			KerArg0->expr_0_out_0 = (unsigned char *__restrict__ ) (best_L1_Memory+0+28160*((D1Ind_Total)%2));
			AT_FORK(gap_ncore(), (void *) s166_kernel, (void *) KerArg0);
			__CALL(s166_kernel, KerArg0);
			/*================================= Write Tiles =====================================*/
			if (_SP_expr_0_out_0) AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write expr_0_out_0 */
			AT_L2_COPY2D(0, ((AT_L2_EXT_ADDR_TYPE) expr_0_out_0+_C_expr_0_out_0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0+28160*((D1Ind_Total)%2)),
					_SC_expr_0_out_0, 64, _LC_expr_0_out_0, 1, DmaW_Evt1);
			/*============================= End Write Tiles =====================================*/
			/*================================= Update Arg Pipeline =============================*/
			_SP_expr_0_out_0 = _SC_expr_0_out_0;_LP_expr_0_out_0 = _LC_expr_0_out_0;
			/*============================= End Update Arg Pipeline =============================*/
			/*================================= Prepare Tiles ===================================*/
			_SC_expr_0_out_0 = 0;
			if (!(D1Ind_Last)) {
				_C_expr_0_out_0 = _C_expr_0_out_0 + (22); _LC_expr_0_out_0 = ((D1Ind_NextLast)?20:22); _SC_expr_0_out_0 = (1280*_LC_expr_0_out_0); 
			}
			/*============================= End Prepare Tiles ===================================*/
		} /* End iteration on D1 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait previous DMA write expr_0_out_0 */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S170_Conv_104(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 106244 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 18, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 64, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 81920 )[Tile0, 1:[40x32], 64][D0, [0 x 64, 64]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[40x32], 64][D0, [0 x 64, 64]]
		Tile0: [0, 81920, 81920], Tile1: [0, 81920, 81920], Tile2; [0, 81920, 81920]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 81920 (Total Size: 72 )[D1, [0 x 72, 72]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 72, 72]]
		Tile0: [0, 72, 72], Tile1: [0, 72, 72], Tile2; [0, 72, 72]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 81992 (Total Size: 18 )[D1, [0 x 18, 18]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 18, 18]]
		Tile0: [0, 18, 18], Tile1: [0, 18, 18], Tile2; [0, 18, 18]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 82012 (Total Size: 18 )[D1, [0 x 18, 18]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 18, 18]]
		Tile0: [0, 18, 18], Tile1: [0, 18, 18], Tile2; [0, 18, 18]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 82032 (Total Size: 1152 )[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 1152, 1152]][D0, [0 x 1152, 1152]]
		Tile0: [0, 1152, 1152], Tile1: [0, 1152, 1152], Tile2; [0, 1152, 1152]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 83184 (Total Size: 23040 )[Tile0, 1:[40x32], 18][D1, [0 x 18, 18]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 18, 18]][Tile0, 1:[40x32], 18]
		Tile0: [0, 23040, 23040], Tile1: [0, 23040, 23040], Tile2; [0, 23040, 23040]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 106224 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 81920, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+82032), 1152, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+81920), 72, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+106224), 20, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+81992), 18, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+82012), 18, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read ScaleN */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerConv1x1_SmallHW_Stride1_NE16Seq(
					(unsigned char * __restrict__) (best_L1_Memory+0),  // In
					(unsigned char * __restrict__) (best_L1_Memory+83184),  // Out
					(int * __restrict__) (best_L1_Memory+81920),  // Bias
					(unsigned char * __restrict__) (best_L1_Memory+82032),  // Filter
					(unsigned char * __restrict__) (best_L1_Memory+81992),  // Scale
					(unsigned char * __restrict__) (best_L1_Memory+82012),  // ScaleN
					(unsigned int) (((64) % (16))?(((64) / (16)) + (1)):((64) / (16))),  // Nb_KI
					(unsigned int) (((64) % (16))?((64) % (16)):(16)),  // Rem_KI
					(unsigned int) (((18) % (32))?(((18) / (32)) + (1)):((18) / (32))),  // Nb_KO
					(unsigned int) (((18) % (32))?((18) % (32)):(32)),  // Rem_KO
					(unsigned int) (((32) * (40)) / (3)),  // Nb_HO
					(unsigned int) (((32) * (40)) % (3)),  // Rem_HO
					(unsigned int) (0),  // Nb_WO
					(unsigned int) (0),  // Rem_WO
					(unsigned int) (0),  // Rem_HI
					(unsigned int) (0),  // Rem_WI
					(unsigned int) ((64) * (1)),  // InD0
					(unsigned int) (((64) * (40)) * (1)),  // InD1
					(unsigned int) (0),  // InD2
					(unsigned int) (16),  // WD0
					(unsigned int) (0),  // WD1
					(unsigned int) (0),  // WD2
					(unsigned int) (0),  // OutD0
					(unsigned int) ((18) * (1)),  // OutD1
					(unsigned int) (0),  // OutD2
					(v4s) 0,  // Pad
					(unsigned int) (55),  // PadVal
					(unsigned int) (((int *)(best_L1_Memory+106224))[4]),  // WOffset
					(unsigned char) ((1)),  // LastD0
					(unsigned char) ((1)),  // FirstD0
					(unsigned int) (50364503)  // NE16JobCfg
				);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+83184), 23040, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S174_expr_1(
		signed char * __restrict__ expr_1_in_0,
		unsigned char * __restrict__ expr_1_in_1,
		unsigned char * __restrict__ expr_1_out_0)

{
	/* Shared L1: 30768 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	s174_kernel_args_t S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last;
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: Init: 320, Tiled: 1][D1 Dim: Init: 48, Tiled: 1][Tile0 Dim: 1]
	Ker Arg: expr_1_out_0, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 15360 )[D0, [0 x 15360, 15360]][D1, [0 x 15360, 15360]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 15360, 15360]][D1, [0 x 15360, 15360]]
		Tile0: [0, 15360, 15360], Tile1: [0, 15360, 15360], Tile2; [0, 15360, 15360]
	Ker Arg: expr_1_in_0, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 15360 (Total Size: 48 )[D1, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 48, 48]]
		Tile0: [0, 48, 48], Tile1: [0, 48, 48], Tile2; [0, 48, 48]
	Ker Arg: expr_1_in_1, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 15408 (Total Size: 15360 )[D0, [0 x 15360, 15360]][D1, [0 x 15360, 15360]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 15360, 15360]][D1, [0 x 15360, 15360]]
		Tile0: [0, 15360, 15360], Tile1: [0, 15360, 15360], Tile2; [0, 15360, 15360]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->I0 = (unsigned int) (320);
	KerArg0->I1 = (unsigned int) (48);
	KerArg0->expr_1_in_0 = (signed char *__restrict__ ) (best_L1_Memory+15360);
	KerArg0->expr_1_in_1 = (unsigned char *__restrict__ ) (best_L1_Memory+15408);
	KerArg0->expr_1_out_0 = (unsigned char *__restrict__ ) (best_L1_Memory+0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) expr_1_in_1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+15408), 15360, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) expr_1_in_0+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+15360), 48, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read expr_1_in_0 */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on D0 */
		int D0Ind_Last = 1;
		{ /* Single iteration on D1 */
			int D1Ind_Last = 1;
			{ /* Single iteration on Tile0 */
				int T0Ind_Last = 1;
			} /* End iteration on Tile0 */
			/*====================== Call Kernel LOC_D1 =========================*/
			AT_FORK(gap_ncore(), (void *) s174_kernel, (void *) KerArg0);
			__CALL(s174_kernel, KerArg0);
		} /* End iteration on D1 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) expr_1_out_0+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 15360, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write expr_1_out_0 */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S178_Conv_109(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 22116 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 18, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 48, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 15360 )[Tile0, 1:[20x16], 48][D0, [0 x 48, 48]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x16], 48][D0, [0 x 48, 48]]
		Tile0: [0, 15360, 15360], Tile1: [0, 15360, 15360], Tile2; [0, 15360, 15360]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 15360 (Total Size: 72 )[D1, [0 x 72, 72]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 72, 72]]
		Tile0: [0, 72, 72], Tile1: [0, 72, 72], Tile2; [0, 72, 72]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 15432 (Total Size: 18 )[D1, [0 x 18, 18]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 18, 18]]
		Tile0: [0, 18, 18], Tile1: [0, 18, 18], Tile2; [0, 18, 18]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 15452 (Total Size: 18 )[D1, [0 x 18, 18]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 18, 18]]
		Tile0: [0, 18, 18], Tile1: [0, 18, 18], Tile2; [0, 18, 18]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 15472 (Total Size: 864 )[D1, [0 x 864, 864]][D0, [0 x 864, 864]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 864, 864]][D0, [0 x 864, 864]]
		Tile0: [0, 864, 864], Tile1: [0, 864, 864], Tile2; [0, 864, 864]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 16336 (Total Size: 5760 )[Tile0, 1:[20x16], 18][D1, [0 x 18, 18]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 18, 18]][Tile0, 1:[20x16], 18]
		Tile0: [0, 5760, 5760], Tile1: [0, 5760, 5760], Tile2; [0, 5760, 5760]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 22096 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 15360, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+15472), 864, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+15360), 72, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+22096), 20, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+15432), 18, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+15452), 18, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read ScaleN */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerConv1x1_SmallHW_Stride1_NE16Seq(
					(unsigned char * __restrict__) (best_L1_Memory+0),  // In
					(unsigned char * __restrict__) (best_L1_Memory+16336),  // Out
					(int * __restrict__) (best_L1_Memory+15360),  // Bias
					(unsigned char * __restrict__) (best_L1_Memory+15472),  // Filter
					(unsigned char * __restrict__) (best_L1_Memory+15432),  // Scale
					(unsigned char * __restrict__) (best_L1_Memory+15452),  // ScaleN
					(unsigned int) (((48) % (16))?(((48) / (16)) + (1)):((48) / (16))),  // Nb_KI
					(unsigned int) (((48) % (16))?((48) % (16)):(16)),  // Rem_KI
					(unsigned int) (((18) % (32))?(((18) / (32)) + (1)):((18) / (32))),  // Nb_KO
					(unsigned int) (((18) % (32))?((18) % (32)):(32)),  // Rem_KO
					(unsigned int) (((16) * (20)) / (3)),  // Nb_HO
					(unsigned int) (((16) * (20)) % (3)),  // Rem_HO
					(unsigned int) (0),  // Nb_WO
					(unsigned int) (0),  // Rem_WO
					(unsigned int) (0),  // Rem_HI
					(unsigned int) (0),  // Rem_WI
					(unsigned int) ((48) * (1)),  // InD0
					(unsigned int) (((48) * (20)) * (1)),  // InD1
					(unsigned int) (0),  // InD2
					(unsigned int) (16),  // WD0
					(unsigned int) (0),  // WD1
					(unsigned int) (0),  // WD2
					(unsigned int) (0),  // OutD0
					(unsigned int) ((18) * (1)),  // OutD1
					(unsigned int) (0),  // OutD2
					(v4s) 0,  // Pad
					(unsigned int) (53),  // PadVal
					(unsigned int) (((int *)(best_L1_Memory+22096))[4]),  // WOffset
					(unsigned char) ((1)),  // LastD0
					(unsigned char) ((1)),  // FirstD0
					(unsigned int) (50364503)  // NE16JobCfg
				);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+16336), 5760, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S182_expr_2(
		signed char * __restrict__ expr_2_in_0,
		unsigned char * __restrict__ expr_2_in_1,
		unsigned char * __restrict__ expr_2_out_0)

{
	/* Shared L1: 3864 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	s182_kernel_args_t S_KerArg0, *KerArg0 = &S_KerArg0;

	/* Iteration space related variables */
	int D0Ind, D0Ind_Last;
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D0 Dim: Init: 80, Tiled: 1][D1 Dim: Init: 24, Tiled: 1][Tile0 Dim: 1]
	Ker Arg: expr_2_out_0, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1920 )[D0, [0 x 1920, 1920]][D1, [0 x 1920, 1920]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 1920, 1920]][D1, [0 x 1920, 1920]]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: expr_2_in_0, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1920 (Total Size: 24 )[D1, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 24, 24]]
		Tile0: [0, 24, 24], Tile1: [0, 24, 24], Tile2; [0, 24, 24]
	Ker Arg: expr_2_in_1, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1944 (Total Size: 1920 )[D0, [0 x 1920, 1920]][D1, [0 x 1920, 1920]]
		KerArgItSpace (User Kernel Iter Order):
			[D0, [0 x 1920, 1920]][D1, [0 x 1920, 1920]]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*=========================== Call Kernel, Invariant assignment =====================*/
	KerArg0->I0 = (unsigned int) (80);
	KerArg0->I1 = (unsigned int) (24);
	KerArg0->expr_2_in_0 = (signed char *__restrict__ ) (best_L1_Memory+1920);
	KerArg0->expr_2_in_1 = (unsigned char *__restrict__ ) (best_L1_Memory+1944);
	KerArg0->expr_2_out_0 = (unsigned char *__restrict__ ) (best_L1_Memory+0);
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) expr_2_in_1+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1944), 1920, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) expr_2_in_0+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1920), 24, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read expr_2_in_0 */
	/*============================= End Read Tiles Prolog ===============================*/
	{ /* Single iteration on D0 */
		int D0Ind_Last = 1;
		{ /* Single iteration on D1 */
			int D1Ind_Last = 1;
			{ /* Single iteration on Tile0 */
				int T0Ind_Last = 1;
			} /* End iteration on Tile0 */
			/*====================== Call Kernel LOC_D1 =========================*/
			AT_FORK(gap_ncore(), (void *) s182_kernel, (void *) KerArg0);
			__CALL(s182_kernel, KerArg0);
		} /* End iteration on D1 */
	} /* End iteration on D0 */
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) expr_2_out_0+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1920, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write expr_2_out_0 */
	/*============================ End Write Tiles Epilog ===============================*/
}
void  S186_Conv_114(
		unsigned char * __restrict__ In,
		unsigned char * __restrict__ Filter,
		int * __restrict__ Bias,
		unsigned char * __restrict__ Out,
		unsigned char * __restrict__ Scale,
		signed char * __restrict__ ScaleN,
		signed char * __restrict__ Infos)

{
	/* Shared L1: 4068 bytes, L2 buffer: 0 bytes */
	/* Local variables used by this kernel */
	AT_L2_EVENT _DmaR_Evt1, *DmaR_Evt1 = &_DmaR_Evt1;
	AT_L2_EVENT _DmaW_Evt1, *DmaW_Evt1 = &_DmaW_Evt1;

	/* Iteration space related variables */
	int D1Ind, D1Ind_Last;
	int T0Ind, T0Ind_Last;
	int D0Ind, D0Ind_Last;
	/* User kernel arguments related variables */
	/*============================= Ker Arg Iter Spaces =========================================
	User Kernel Iteration Space:
		[D1 Dim: Init: 18, Tiled: 1][Tile0 Dim: 1][D0 Dim: Init: 24, Tiled: 1]
	Ker Arg: In, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 0 (Total Size: 1920 )[Tile0, 1:[10x8], 24][D0, [0 x 24, 24]]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[10x8], 24][D0, [0 x 24, 24]]
		Tile0: [0, 1920, 1920], Tile1: [0, 1920, 1920], Tile2; [0, 1920, 1920]
	Ker Arg: Bias, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1920 (Total Size: 72 )[D1, [0 x 72, 72]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 72, 72]]
		Tile0: [0, 72, 72], Tile1: [0, 72, 72], Tile2; [0, 72, 72]
	Ker Arg: Scale, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 1992 (Total Size: 18 )[D1, [0 x 18, 18]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 18, 18]]
		Tile0: [0, 18, 18], Tile1: [0, 18, 18], Tile2; [0, 18, 18]
	Ker Arg: ScaleN, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2012 (Total Size: 18 )[D1, [0 x 18, 18]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 18, 18]]
		Tile0: [0, 18, 18], Tile1: [0, 18, 18], Tile2; [0, 18, 18]
	Ker Arg: Filter, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2032 (Total Size: 576 )[D1, [0 x 576, 576]][D0, [0 x 576, 576]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 576, 576]][D0, [0 x 576, 576]]
		Tile0: [0, 576, 576], Tile1: [0, 576, 576], Tile2; [0, 576, 576]
	Ker Arg: Out, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 2608 (Total Size: 1440 )[Tile0, 1:[10x8], 18][D1, [0 x 18, 18]]
		KerArgItSpace (User Kernel Iter Order):
			[D1, [0 x 18, 18]][Tile0, 1:[10x8], 18]
		Tile0: [0, 1440, 1440], Tile1: [0, 1440, 1440], Tile2; [0, 1440, 1440]
	Ker Arg: Infos, Tiled Space: Buffer
		Min Pipe Depth: 0, Max Pipe Depth: 0
		KerArgItSpace: 1 logical tiles, 1 physical tiles
			@ 4048 (Total Size: 20 )[Tile0, 1:[20x1], 1]
		KerArgItSpace (User Kernel Iter Order):
			[Tile0, 1:[20x1], 1]
		Tile0: [0, 20, 20], Tile1: [0, 20, 20], Tile2; [0, 20, 20]
	======================== End Ker Arg Iter Spaces =========================================*/
	/*================================= Read Tiles Prolog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) In+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+0), 1920, 0, DmaR_Evt1);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Filter+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2032), 576, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Bias+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1920), 72, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Infos+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+4048), 20, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) Scale+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+1992), 18, 0, 0);
	AT_L2_COPY_MERGED(0, ((AT_L2_EXT_ADDR_TYPE) ScaleN+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2012), 18, 0, 0);
	AT_L2_WAIT(0, DmaR_Evt1); /* Wait previous DMA read ScaleN */
	/*============================= End Read Tiles Prolog ===============================*/
	/*====================== Call Kernel LOC_D1_PROLOG =========================*/
	NE16_Enable(
	);
	{ /* Single iteration on D1 */
		int D1Ind_Last = 1;
		{ /* Single iteration on Tile0 */
			int T0Ind_Last = 1;
			{ /* Single iteration on D0 */
				int D0Ind_Last = 1;
				/*====================== Call Kernel LOC_D0 =========================*/
				NE16_SoftReset(
				);
				KerConv1x1_SmallHW_Stride1_NE16Seq(
					(unsigned char * __restrict__) (best_L1_Memory+0),  // In
					(unsigned char * __restrict__) (best_L1_Memory+2608),  // Out
					(int * __restrict__) (best_L1_Memory+1920),  // Bias
					(unsigned char * __restrict__) (best_L1_Memory+2032),  // Filter
					(unsigned char * __restrict__) (best_L1_Memory+1992),  // Scale
					(unsigned char * __restrict__) (best_L1_Memory+2012),  // ScaleN
					(unsigned int) (((24) % (16))?(((24) / (16)) + (1)):((24) / (16))),  // Nb_KI
					(unsigned int) (((24) % (16))?((24) % (16)):(16)),  // Rem_KI
					(unsigned int) (((18) % (32))?(((18) / (32)) + (1)):((18) / (32))),  // Nb_KO
					(unsigned int) (((18) % (32))?((18) % (32)):(32)),  // Rem_KO
					(unsigned int) (((8) * (10)) / (3)),  // Nb_HO
					(unsigned int) (((8) * (10)) % (3)),  // Rem_HO
					(unsigned int) (0),  // Nb_WO
					(unsigned int) (0),  // Rem_WO
					(unsigned int) (0),  // Rem_HI
					(unsigned int) (0),  // Rem_WI
					(unsigned int) ((24) * (1)),  // InD0
					(unsigned int) (((24) * (10)) * (1)),  // InD1
					(unsigned int) (0),  // InD2
					(unsigned int) (16),  // WD0
					(unsigned int) (0),  // WD1
					(unsigned int) (0),  // WD2
					(unsigned int) (0),  // OutD0
					(unsigned int) ((18) * (1)),  // OutD1
					(unsigned int) (0),  // OutD2
					(v4s) 0,  // Pad
					(unsigned int) (73),  // PadVal
					(unsigned int) (((int *)(best_L1_Memory+4048))[4]),  // WOffset
					(unsigned char) ((1)),  // LastD0
					(unsigned char) ((1)),  // FirstD0
					(unsigned int) (50364503)  // NE16JobCfg
				);
			} /* End iteration on D0 */
		} /* End iteration on Tile0 */
	} /* End iteration on D1 */
	/*====================== Call Kernel LOC_D1_EPILOG =========================*/
	NE16_Disable(
	);
	/*================================ Write Tiles Epilog ===============================*/
	AT_L2_COPY(0, ((AT_L2_EXT_ADDR_TYPE) Out+0), ((AT_L2_INT_ADDR_TYPE) best_L1_Memory+2608), 1440, 1, DmaW_Evt1);
	AT_L2_WAIT(0, DmaW_Evt1); /* Wait DMA write Out */
	/*============================ End Write Tiles Epilog ===============================*/
}
#pragma GCC diagnostic pop
int  bestCNN_Construct()

{
	AT_DEFAULTRAM_CONF_T DefaultRamConf;
	AT_DEFAULTFLASH_FS_CONF_T DefaultFlashConf;

	int Error;
	AT_DEFAULTRAM_CONF_INIT(&DefaultRamConf, AT_MEM_L3_DEFAULTRAM, 0);
	AT_DEFAULTFLASH_FS_CONF_INIT(&DefaultFlashConf, AT_MEM_L3_DEFAULTFLASH, 0);
	AT_DEFAULTRAM_OPEN(&DefaultRam, &DefaultRamConf, &Error);
	if (Error) return AT_FLASH_OPEN_ERROR;
	AT_DEFAULTFLASH_FS_OPEN(&DefaultFlash, &DefaultFlashConf, 0, "best_L3_Flash_Const.dat", &Error);
	if (Error) return AT_FLASH_OPEN_ERROR;

	best_L3_Memory = (AT_DEFAULTRAM_POINTER) AT_DEFAULTRAM_ALLOC(&DefaultRam, 174816);
	if (best_L3_Memory == 0) return AT_RAM_OPEN_ERROR;
	best_L3_Memory_Dyn = (AT_DEFAULTRAM_POINTER) AT_DEFAULTRAM_ALLOC(&DefaultRam, 226560);
	if (best_L3_Memory_Dyn == 0) return AT_RAM_OPEN_ERROR;
	best_L2_Memory = (AT_L2_POINTER) AT_L2_ALLOC(0, 125632);
	if (best_L2_Memory == 0) return AT_L2_OPEN_ERROR;
	best_L2_Memory_Dyn = (AT_L2_POINTER) AT_L2_ALLOC(0, 874368);
	if (best_L2_Memory_Dyn == 0) return AT_L2_OPEN_ERROR;
	best_L1_Memory = (AT_L1_POINTER) AT_L1_ALLOC(0, 115688);
	if (best_L1_Memory == 0) return AT_L1_OPEN_ERROR;
	AT_DEFAULTFLASH_FS_FC_EVENT _UchanHF1, *UchanHF1 = &_UchanHF1;
	AT_DEFAULTRAM_FC_EVENT _UchanHR2, *UchanHR2 = &_UchanHR2;
	/* Moving Conv_2_weights, size 13824 from DefaultFlash at 120960 to (size 13824) DefaultRam at 17280..31103 */
	{
		int Size = 13824, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 120960 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 17280 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S13_Infos, size 8 from DefaultFlash at 294128 to (size 8) DefaultRam at 174672..174679 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294128 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174672 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_8_weights, size 6912 from DefaultFlash at 194688 to (size 6912) DefaultRam at 81792..88703 */
	{
		int Size = 6912, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 194688 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 81792 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_4_conv_bias, size 96 from DefaultFlash at 288864 to (size 96) DefaultRam at 169728..169823 */
	{
		int Size = 96, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 288864 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169728 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S16_Mul_scale, size 24 from DefaultFlash at 292552 to (size 24) DefaultRam at 173176..173199 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292552 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173176 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S16_Mul_shift, size 24 from DefaultFlash at 292576 to (size 24) DefaultRam at 173200..173223 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292576 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173200 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S16_Infos, size 20 from DefaultFlash at 292944 to (size 20) DefaultRam at 173488..173507 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292944 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173488 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S17_Infos, size 8 from DefaultFlash at 294136 to (size 8) DefaultRam at 174680..174687 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294136 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174680 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_10_weights, size 6912 from DefaultFlash at 201600 to (size 6912) DefaultRam at 88704..95615 */
	{
		int Size = 6912, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 201600 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 88704 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_5_conv_bias, size 96 from DefaultFlash at 288960 to (size 96) DefaultRam at 169824..169919 */
	{
		int Size = 96, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 288960 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169824 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S20_Mul_scale, size 24 from DefaultFlash at 292600 to (size 24) DefaultRam at 173224..173247 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292600 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173224 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S20_Mul_shift, size 24 from DefaultFlash at 292624 to (size 24) DefaultRam at 173248..173271 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292624 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173248 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S20_Infos, size 20 from DefaultFlash at 292964 to (size 20) DefaultRam at 173508..173527 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292964 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173508 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_13_weights, size 3072 from DefaultFlash at 247552 to (size 3072) DefaultRam at 131200..134271 */
	{
		int Size = 3072, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 247552 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 131200 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_7_conv_bias, size 128 from DefaultFlash at 287296 to (size 128) DefaultRam at 168448..168575 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 287296 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168448 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S24_Mul_shift, size 32 from DefaultFlash at 291800 to (size 32) DefaultRam at 172568..172599 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291800 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172568 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S24_Infos, size 20 from DefaultFlash at 292984 to (size 20) DefaultRam at 173528..173547 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292984 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173528 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_9_conv_bias, size 128 from DefaultFlash at 287424 to (size 128) DefaultRam at 168576..168703 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 287424 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168576 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S27_Mul_scale, size 32 from DefaultFlash at 291832 to (size 32) DefaultRam at 172600..172631 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291832 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172600 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S27_Mul_shift, size 32 from DefaultFlash at 291864 to (size 32) DefaultRam at 172632..172663 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291864 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172632 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S27_Infos, size 20 from DefaultFlash at 293004 to (size 20) DefaultRam at 173548..173567 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293004 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173548 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_18_weights, size 1024 from DefaultFlash at 279424 to (size 1024) DefaultRam at 160768..161791 */
	{
		int Size = 1024, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 279424 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 160768 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_10_conv_bias, size 128 from DefaultFlash at 287552 to (size 128) DefaultRam at 168704..168831 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 287552 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168704 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S30_Mul_scale, size 32 from DefaultFlash at 291896 to (size 32) DefaultRam at 172664..172695 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291896 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172664 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S30_Mul_shift, size 32 from DefaultFlash at 291928 to (size 32) DefaultRam at 172696..172727 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291928 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172696 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S30_Infos, size 20 from DefaultFlash at 293024 to (size 20) DefaultRam at 173568..173587 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293024 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173568 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S31_Infos, size 8 from DefaultFlash at 294144 to (size 8) DefaultRam at 174688..174695 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294144 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174688 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_20_weights, size 9216 from DefaultFlash at 148608 to (size 9216) DefaultRam at 44928..54143 */
	{
		int Size = 9216, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 148608 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 44928 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_11_conv_bias, size 128 from DefaultFlash at 287680 to (size 128) DefaultRam at 168832..168959 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 287680 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168832 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S34_Mul_scale, size 32 from DefaultFlash at 291960 to (size 32) DefaultRam at 172728..172759 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291960 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172728 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S34_Mul_shift, size 32 from DefaultFlash at 291992 to (size 32) DefaultRam at 172760..172791 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291992 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172760 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S34_Infos, size 20 from DefaultFlash at 293044 to (size 20) DefaultRam at 173588..173607 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293044 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173588 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S35_Infos, size 8 from DefaultFlash at 294152 to (size 8) DefaultRam at 174696..174703 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294152 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174696 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_22_weights, size 9216 from DefaultFlash at 157824 to (size 9216) DefaultRam at 54144..63359 */
	{
		int Size = 9216, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 157824 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 54144 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_12_conv_bias, size 128 from DefaultFlash at 287808 to (size 128) DefaultRam at 168960..169087 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 287808 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168960 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S38_Mul_scale, size 32 from DefaultFlash at 292024 to (size 32) DefaultRam at 172792..172823 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292024 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172792 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S38_Mul_shift, size 32 from DefaultFlash at 292056 to (size 32) DefaultRam at 172824..172855 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292056 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172824 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S38_Infos, size 20 from DefaultFlash at 293064 to (size 20) DefaultRam at 173608..173627 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293064 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173608 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_14_conv_bias, size 160 from DefaultFlash at 285536 to (size 160) DefaultRam at 166688..166847 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 285536 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166688 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S42_Mul_scale, size 40 from DefaultFlash at 290888 to (size 40) DefaultRam at 171656..171695 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290888 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171656 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S42_Mul_shift, size 40 from DefaultFlash at 290928 to (size 40) DefaultRam at 171696..171735 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290928 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171696 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S42_Infos, size 20 from DefaultFlash at 293084 to (size 20) DefaultRam at 173628..173647 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293084 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173628 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S43_Infos, size 13 from DefaultFlash at 293904 to (size 13) DefaultRam at 174448..174460 */
	{
		int Size = 13, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293904 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174448 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_28_weights, size 1920 from DefaultFlash at 264960 to (size 1920) DefaultRam at 148608..150527 */
	{
		int Size = 1920, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 264960 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 148608 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_16_conv_bias, size 160 from DefaultFlash at 285696 to (size 160) DefaultRam at 166848..167007 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 285696 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166848 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S46_Mul_scale, size 40 from DefaultFlash at 290968 to (size 40) DefaultRam at 171736..171775 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290968 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171736 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S46_Mul_shift, size 40 from DefaultFlash at 291008 to (size 40) DefaultRam at 171776..171815 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291008 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171776 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S46_Infos, size 20 from DefaultFlash at 293104 to (size 20) DefaultRam at 173648..173667 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293104 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173648 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_30_weights, size 1920 from DefaultFlash at 266880 to (size 1920) DefaultRam at 150528..152447 */
	{
		int Size = 1920, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 266880 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 150528 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_17_conv_bias, size 160 from DefaultFlash at 285856 to (size 160) DefaultRam at 167008..167167 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 285856 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167008 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S49_Mul_scale, size 40 from DefaultFlash at 291048 to (size 40) DefaultRam at 171816..171855 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291048 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171816 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S49_Mul_shift, size 40 from DefaultFlash at 291088 to (size 40) DefaultRam at 171856..171895 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291088 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171856 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S49_Infos, size 20 from DefaultFlash at 293124 to (size 20) DefaultRam at 173668..173687 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293124 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173668 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S50_Infos, size 8 from DefaultFlash at 294160 to (size 8) DefaultRam at 174704..174711 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294160 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174704 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_18_conv_bias, size 160 from DefaultFlash at 286016 to (size 160) DefaultRam at 167168..167327 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 286016 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167168 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S53_Mul_scale, size 40 from DefaultFlash at 291128 to (size 40) DefaultRam at 171896..171935 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291128 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171896 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S53_Mul_shift, size 40 from DefaultFlash at 291168 to (size 40) DefaultRam at 171936..171975 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291168 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171936 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S53_Infos, size 20 from DefaultFlash at 293144 to (size 20) DefaultRam at 173688..173707 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293144 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173688 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S54_Infos, size 8 from DefaultFlash at 294168 to (size 8) DefaultRam at 174712..174719 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294168 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174712 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_19_conv_bias, size 160 from DefaultFlash at 286176 to (size 160) DefaultRam at 167328..167487 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 286176 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167328 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S57_Mul_scale, size 40 from DefaultFlash at 291208 to (size 40) DefaultRam at 171976..172015 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291208 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171976 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S57_Mul_shift, size 40 from DefaultFlash at 291248 to (size 40) DefaultRam at 172016..172055 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291248 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172016 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S57_Infos, size 20 from DefaultFlash at 293164 to (size 20) DefaultRam at 173708..173727 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293164 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173708 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_37_weights, size 6400 from DefaultFlash at 215424 to (size 6400) DefaultRam at 102528..108927 */
	{
		int Size = 6400, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 215424 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 102528 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_21_conv_bias, size 160 from DefaultFlash at 286336 to (size 160) DefaultRam at 167488..167647 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 286336 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167488 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S61_Mul_scale, size 40 from DefaultFlash at 291288 to (size 40) DefaultRam at 172056..172095 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291288 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172056 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S61_Mul_shift, size 40 from DefaultFlash at 291328 to (size 40) DefaultRam at 172096..172135 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291328 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172096 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S61_Infos, size 20 from DefaultFlash at 293184 to (size 20) DefaultRam at 173728..173747 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293184 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173728 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_39_weights, size 1920 from DefaultFlash at 268800 to (size 1920) DefaultRam at 152448..154367 */
	{
		int Size = 1920, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 268800 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 152448 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_22_conv_bias, size 160 from DefaultFlash at 286496 to (size 160) DefaultRam at 167648..167807 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 286496 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167648 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S64_Mul_scale, size 40 from DefaultFlash at 291368 to (size 40) DefaultRam at 172136..172175 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291368 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172136 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S64_Mul_shift, size 40 from DefaultFlash at 291408 to (size 40) DefaultRam at 172176..172215 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291408 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172176 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S64_Infos, size 20 from DefaultFlash at 293204 to (size 20) DefaultRam at 173748..173767 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293204 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173748 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_41_weights, size 1920 from DefaultFlash at 270720 to (size 1920) DefaultRam at 154368..156287 */
	{
		int Size = 1920, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 270720 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 154368 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_23_conv_bias, size 160 from DefaultFlash at 286656 to (size 160) DefaultRam at 167808..167967 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 286656 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167808 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S67_Mul_scale, size 40 from DefaultFlash at 291448 to (size 40) DefaultRam at 172216..172255 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291448 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172216 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S67_Mul_shift, size 40 from DefaultFlash at 291488 to (size 40) DefaultRam at 172256..172295 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291488 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172256 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S67_Infos, size 20 from DefaultFlash at 293224 to (size 20) DefaultRam at 173768..173787 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293224 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173768 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S68_Infos, size 8 from DefaultFlash at 294176 to (size 8) DefaultRam at 174720..174727 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294176 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174720 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S69_Infos, size 13 from DefaultFlash at 293920 to (size 13) DefaultRam at 174464..174476 */
	{
		int Size = 13, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293920 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174464 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S70_Infos, size 8 from DefaultFlash at 294184 to (size 8) DefaultRam at 174728..174735 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294184 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174728 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S71_Infos, size 13 from DefaultFlash at 293936 to (size 13) DefaultRam at 174480..174492 */
	{
		int Size = 13, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293936 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174480 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S72_Infos, size 8 from DefaultFlash at 294192 to (size 8) DefaultRam at 174736..174743 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294192 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174736 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S73_Infos, size 13 from DefaultFlash at 293952 to (size 13) DefaultRam at 174496..174508 */
	{
		int Size = 13, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293952 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174496 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S74_Infos, size 8 from DefaultFlash at 294200 to (size 8) DefaultRam at 174744..174751 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294200 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174744 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S75_Infos, size 8 from DefaultFlash at 294208 to (size 8) DefaultRam at 174752..174759 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294208 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174752 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_47_weights, size 6400 from DefaultFlash at 221824 to (size 6400) DefaultRam at 108928..115327 */
	{
		int Size = 6400, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 221824 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 108928 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_28_conv_bias, size 160 from DefaultFlash at 286816 to (size 160) DefaultRam at 167968..168127 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 286816 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167968 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S79_Mul_scale, size 40 from DefaultFlash at 291528 to (size 40) DefaultRam at 172296..172335 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291528 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172296 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S79_Mul_shift, size 40 from DefaultFlash at 291568 to (size 40) DefaultRam at 172336..172375 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291568 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172336 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S79_Infos, size 20 from DefaultFlash at 293244 to (size 20) DefaultRam at 173788..173807 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293244 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173788 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_50_weights, size 3200 from DefaultFlash at 244352 to (size 3200) DefaultRam at 128000..131199 */
	{
		int Size = 3200, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 244352 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 128000 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_30_conv_bias, size 160 from DefaultFlash at 286976 to (size 160) DefaultRam at 168128..168287 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 286976 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168128 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S83_Mul_scale, size 40 from DefaultFlash at 291608 to (size 40) DefaultRam at 172376..172415 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291608 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172376 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S83_Mul_shift, size 40 from DefaultFlash at 291648 to (size 40) DefaultRam at 172416..172455 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291648 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172416 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S83_Infos, size 20 from DefaultFlash at 293264 to (size 20) DefaultRam at 173808..173827 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293264 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173808 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S84_Infos, size 8 from DefaultFlash at 294216 to (size 8) DefaultRam at 174760..174767 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294216 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174760 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_52_weights, size 1152 from DefaultFlash at 274944 to (size 1152) DefaultRam at 156288..157439 */
	{
		int Size = 1152, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 274944 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 156288 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_31_conv_bias, size 96 from DefaultFlash at 289056 to (size 96) DefaultRam at 169920..170015 */
	{
		int Size = 96, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289056 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169920 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S87_Mul_scale, size 24 from DefaultFlash at 292648 to (size 24) DefaultRam at 173272..173295 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292648 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173272 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S87_Mul_shift, size 24 from DefaultFlash at 292672 to (size 24) DefaultRam at 173296..173319 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292672 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173296 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S87_Infos, size 20 from DefaultFlash at 293284 to (size 20) DefaultRam at 173828..173847 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293284 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173828 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_56_weights, size 1152 from DefaultFlash at 276096 to (size 1152) DefaultRam at 157440..158591 */
	{
		int Size = 1152, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 276096 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 157440 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_33_conv_bias, size 96 from DefaultFlash at 289152 to (size 96) DefaultRam at 170016..170111 */
	{
		int Size = 96, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289152 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170016 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S93_Mul_scale, size 24 from DefaultFlash at 292696 to (size 24) DefaultRam at 173320..173343 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292696 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173320 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S93_Mul_shift, size 24 from DefaultFlash at 292720 to (size 24) DefaultRam at 173344..173367 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292720 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173344 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S93_Infos, size 20 from DefaultFlash at 293304 to (size 20) DefaultRam at 173848..173867 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293304 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173848 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_59_weights, size 2304 from DefaultFlash at 255744 to (size 2304) DefaultRam at 139392..141695 */
	{
		int Size = 2304, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 255744 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 139392 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_35_conv_bias, size 192 from DefaultFlash at 284384 to (size 192) DefaultRam at 165536..165727 */
	{
		int Size = 192, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 284384 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 165536 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S97_Mul_scale, size 48 from DefaultFlash at 290264 to (size 48) DefaultRam at 171032..171079 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290264 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171032 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S97_Mul_shift, size 48 from DefaultFlash at 290312 to (size 48) DefaultRam at 171080..171127 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290312 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171080 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S97_Infos, size 20 from DefaultFlash at 293324 to (size 20) DefaultRam at 173868..173887 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293324 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173868 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_61_weights, size 2304 from DefaultFlash at 258048 to (size 2304) DefaultRam at 141696..143999 */
	{
		int Size = 2304, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 258048 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 141696 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_36_conv_bias, size 192 from DefaultFlash at 284576 to (size 192) DefaultRam at 165728..165919 */
	{
		int Size = 192, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 284576 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 165728 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S100_Mul_scale, size 48 from DefaultFlash at 290360 to (size 48) DefaultRam at 171128..171175 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290360 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171128 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S100_Mul_shift, size 48 from DefaultFlash at 290408 to (size 48) DefaultRam at 171176..171223 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290408 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171176 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S100_Infos, size 20 from DefaultFlash at 293344 to (size 20) DefaultRam at 173888..173907 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293344 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173888 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S101_Infos, size 8 from DefaultFlash at 294224 to (size 8) DefaultRam at 174768..174775 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294224 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174768 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_37_conv_bias, size 192 from DefaultFlash at 284768 to (size 192) DefaultRam at 165920..166111 */
	{
		int Size = 192, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 284768 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 165920 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S104_Mul_scale, size 48 from DefaultFlash at 290456 to (size 48) DefaultRam at 171224..171271 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290456 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171224 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S104_Mul_shift, size 48 from DefaultFlash at 290504 to (size 48) DefaultRam at 171272..171319 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290504 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171272 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S104_Infos, size 20 from DefaultFlash at 293364 to (size 20) DefaultRam at 173908..173927 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293364 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173908 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S105_Infos, size 8 from DefaultFlash at 294232 to (size 8) DefaultRam at 174776..174783 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294232 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174776 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_38_conv_bias, size 192 from DefaultFlash at 284960 to (size 192) DefaultRam at 166112..166303 */
	{
		int Size = 192, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 284960 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166112 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S108_Mul_scale, size 48 from DefaultFlash at 290552 to (size 48) DefaultRam at 171320..171367 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290552 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171320 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S108_Mul_shift, size 48 from DefaultFlash at 290600 to (size 48) DefaultRam at 171368..171415 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290600 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171368 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S108_Infos, size 20 from DefaultFlash at 293384 to (size 20) DefaultRam at 173928..173947 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293384 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173928 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_68_weights, size 9216 from DefaultFlash at 167040 to (size 9216) DefaultRam at 63360..72575 */
	{
		int Size = 9216, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 167040 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 63360 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_40_conv_bias, size 192 from DefaultFlash at 285152 to (size 192) DefaultRam at 166304..166495 */
	{
		int Size = 192, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 285152 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166304 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S112_Mul_scale, size 48 from DefaultFlash at 290648 to (size 48) DefaultRam at 171416..171463 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290648 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171416 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S112_Mul_shift, size 48 from DefaultFlash at 290696 to (size 48) DefaultRam at 171464..171511 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290696 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171464 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S112_Infos, size 20 from DefaultFlash at 293404 to (size 20) DefaultRam at 173948..173967 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293404 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173948 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_70_weights, size 17280 from DefaultFlash at 103680 to (size 17280) DefaultRam at 0..17279 */
	{
		int Size = 17280, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 103680 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 0 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_41_conv_bias, size 160 from DefaultFlash at 287136 to (size 160) DefaultRam at 168288..168447 */
	{
		int Size = 160, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 287136 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168288 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S115_Mul_scale, size 40 from DefaultFlash at 291688 to (size 40) DefaultRam at 172456..172495 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291688 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172456 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S115_Mul_shift, size 40 from DefaultFlash at 291728 to (size 40) DefaultRam at 172496..172535 */
	{
		int Size = 40, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291728 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172496 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S115_Infos, size 20 from DefaultFlash at 293424 to (size 20) DefaultRam at 173968..173987 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293424 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173968 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_73_weights, size 2560 from DefaultFlash at 250624 to (size 2560) DefaultRam at 134272..136831 */
	{
		int Size = 2560, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 250624 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 134272 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_43_conv_bias, size 128 from DefaultFlash at 287936 to (size 128) DefaultRam at 169088..169215 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 287936 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169088 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S119_Mul_scale, size 32 from DefaultFlash at 292088 to (size 32) DefaultRam at 172856..172887 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292088 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172856 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S119_Mul_shift, size 32 from DefaultFlash at 292120 to (size 32) DefaultRam at 172888..172919 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292120 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172888 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S119_Infos, size 20 from DefaultFlash at 293444 to (size 20) DefaultRam at 173988..174007 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293444 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173988 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_75_weights, size 2560 from DefaultFlash at 253184 to (size 2560) DefaultRam at 136832..139391 */
	{
		int Size = 2560, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 253184 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 136832 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_44_conv_bias, size 128 from DefaultFlash at 288064 to (size 128) DefaultRam at 169216..169343 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 288064 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169216 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S122_Mul_scale, size 32 from DefaultFlash at 292152 to (size 32) DefaultRam at 172920..172951 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292152 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172920 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S122_Mul_shift, size 32 from DefaultFlash at 292184 to (size 32) DefaultRam at 172952..172983 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292184 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172952 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S122_Infos, size 20 from DefaultFlash at 293464 to (size 20) DefaultRam at 174008..174027 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293464 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174008 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S123_Infos, size 8 from DefaultFlash at 294240 to (size 8) DefaultRam at 174784..174791 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294240 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174784 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_45_conv_bias, size 128 from DefaultFlash at 288192 to (size 128) DefaultRam at 169344..169471 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 288192 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169344 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S126_Mul_scale, size 32 from DefaultFlash at 292216 to (size 32) DefaultRam at 172984..173015 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292216 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172984 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S126_Mul_shift, size 32 from DefaultFlash at 292248 to (size 32) DefaultRam at 173016..173047 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292248 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173016 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S126_Infos, size 20 from DefaultFlash at 293484 to (size 20) DefaultRam at 174028..174047 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293484 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174028 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S127_Infos, size 8 from DefaultFlash at 294248 to (size 8) DefaultRam at 174792..174799 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294248 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174792 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_79_weights, size 9216 from DefaultFlash at 185472 to (size 9216) DefaultRam at 72576..81791 */
	{
		int Size = 9216, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 185472 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 72576 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_46_conv_bias, size 128 from DefaultFlash at 288320 to (size 128) DefaultRam at 169472..169599 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 288320 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169472 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S130_Mul_scale, size 32 from DefaultFlash at 292280 to (size 32) DefaultRam at 173048..173079 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292280 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173048 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S130_Mul_shift, size 32 from DefaultFlash at 292312 to (size 32) DefaultRam at 173080..173111 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292312 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173080 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S130_Infos, size 20 from DefaultFlash at 293504 to (size 20) DefaultRam at 174048..174067 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293504 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174048 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_82_weights, size 4096 from DefaultFlash at 233344 to (size 4096) DefaultRam at 120448..124543 */
	{
		int Size = 4096, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 233344 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 120448 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_48_conv_bias, size 128 from DefaultFlash at 288448 to (size 128) DefaultRam at 169600..169727 */
	{
		int Size = 128, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 288448 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169600 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S134_Mul_scale, size 32 from DefaultFlash at 292344 to (size 32) DefaultRam at 173112..173143 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292344 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173112 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S134_Mul_shift, size 32 from DefaultFlash at 292376 to (size 32) DefaultRam at 173144..173175 */
	{
		int Size = 32, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292376 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173144 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S134_Infos, size 20 from DefaultFlash at 293524 to (size 20) DefaultRam at 174068..174087 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293524 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174068 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_84_weights, size 6912 from DefaultFlash at 208512 to (size 6912) DefaultRam at 95616..102527 */
	{
		int Size = 6912, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 208512 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 95616 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_49_conv_bias, size 96 from DefaultFlash at 289248 to (size 96) DefaultRam at 170112..170207 */
	{
		int Size = 96, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289248 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170112 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S137_Mul_scale, size 24 from DefaultFlash at 292744 to (size 24) DefaultRam at 173368..173391 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292744 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173368 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S137_Mul_shift, size 24 from DefaultFlash at 292768 to (size 24) DefaultRam at 173392..173415 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292768 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173392 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S137_Infos, size 20 from DefaultFlash at 293544 to (size 20) DefaultRam at 174088..174107 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293544 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174088 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_86_weights, size 512 from DefaultFlash at 282912 to (size 512) DefaultRam at 164256..164767 */
	{
		int Size = 512, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 282912 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 164256 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_50_conv_bias, size 64 from DefaultFlash at 289656 to (size 64) DefaultRam at 170520..170583 */
	{
		int Size = 64, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289656 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170520 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S140_Mul_scale, size 16 from DefaultFlash at 293968 to (size 16) DefaultRam at 174512..174527 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293968 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174512 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S140_Mul_shift, size 16 from DefaultFlash at 293984 to (size 16) DefaultRam at 174528..174543 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293984 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174528 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S140_Infos, size 20 from DefaultFlash at 293564 to (size 20) DefaultRam at 174108..174127 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293564 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174108 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_88_weights, size 512 from DefaultFlash at 283424 to (size 512) DefaultRam at 164768..165279 */
	{
		int Size = 512, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 283424 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 164768 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_51_conv_bias, size 64 from DefaultFlash at 289720 to (size 64) DefaultRam at 170584..170647 */
	{
		int Size = 64, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289720 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170584 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S143_Mul_scale, size 16 from DefaultFlash at 294000 to (size 16) DefaultRam at 174544..174559 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294000 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174544 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S143_Mul_shift, size 16 from DefaultFlash at 294016 to (size 16) DefaultRam at 174560..174575 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294016 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174560 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S143_Infos, size 20 from DefaultFlash at 293584 to (size 20) DefaultRam at 174128..174147 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293584 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174128 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S144_Infos, size 8 from DefaultFlash at 294256 to (size 8) DefaultRam at 174800..174807 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294256 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174800 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_90_weights, size 2304 from DefaultFlash at 260352 to (size 2304) DefaultRam at 144000..146303 */
	{
		int Size = 2304, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 260352 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 144000 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_52_conv_bias, size 64 from DefaultFlash at 289784 to (size 64) DefaultRam at 170648..170711 */
	{
		int Size = 64, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289784 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170648 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S147_Mul_scale, size 16 from DefaultFlash at 294032 to (size 16) DefaultRam at 174576..174591 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294032 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174576 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S147_Mul_shift, size 16 from DefaultFlash at 294048 to (size 16) DefaultRam at 174592..174607 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294048 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174592 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S147_Infos, size 20 from DefaultFlash at 293604 to (size 20) DefaultRam at 174148..174167 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293604 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174148 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S148_Infos, size 8 from DefaultFlash at 294264 to (size 8) DefaultRam at 174808..174815 */
	{
		int Size = 8, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294264 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174808 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_92_weights, size 2304 from DefaultFlash at 262656 to (size 2304) DefaultRam at 146304..148607 */
	{
		int Size = 2304, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 262656 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 146304 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_53_conv_bias, size 64 from DefaultFlash at 289848 to (size 64) DefaultRam at 170712..170775 */
	{
		int Size = 64, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289848 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170712 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S151_Mul_scale, size 16 from DefaultFlash at 294064 to (size 16) DefaultRam at 174608..174623 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294064 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174608 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S151_Mul_shift, size 16 from DefaultFlash at 294080 to (size 16) DefaultRam at 174624..174639 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294080 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174624 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S151_Infos, size 20 from DefaultFlash at 293624 to (size 20) DefaultRam at 174168..174187 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293624 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174168 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_95_weights, size 1024 from DefaultFlash at 280448 to (size 1024) DefaultRam at 161792..162815 */
	{
		int Size = 1024, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 280448 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 161792 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_55_conv_bias, size 64 from DefaultFlash at 289912 to (size 64) DefaultRam at 170776..170839 */
	{
		int Size = 64, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289912 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170776 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S155_Mul_scale, size 16 from DefaultFlash at 294096 to (size 16) DefaultRam at 174640..174655 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294096 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174640 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S155_Mul_shift, size 16 from DefaultFlash at 294112 to (size 16) DefaultRam at 174656..174671 */
	{
		int Size = 16, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 294112 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174656 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S155_Infos, size 20 from DefaultFlash at 293644 to (size 20) DefaultRam at 174188..174207 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293644 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174188 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_56_conv_bias, size 256 from DefaultFlash at 283936 to (size 256) DefaultRam at 165280..165535 */
	{
		int Size = 256, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 283936 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 165280 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S158_Mul_scale, size 64 from DefaultFlash at 289976 to (size 64) DefaultRam at 170840..170903 */
	{
		int Size = 64, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289976 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170840 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S158_Mul_shift, size 64 from DefaultFlash at 290040 to (size 64) DefaultRam at 170904..170967 */
	{
		int Size = 64, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290040 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170904 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S158_Infos, size 20 from DefaultFlash at 293664 to (size 20) DefaultRam at 174208..174227 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293664 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174208 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_99_weights, size 13824 from DefaultFlash at 134784 to (size 13824) DefaultRam at 31104..44927 */
	{
		int Size = 13824, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 134784 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 31104 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_57_conv_bias, size 192 from DefaultFlash at 285344 to (size 192) DefaultRam at 166496..166687 */
	{
		int Size = 192, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 285344 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166496 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S161_Mul_scale, size 48 from DefaultFlash at 290744 to (size 48) DefaultRam at 171512..171559 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290744 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171512 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S161_Mul_shift, size 48 from DefaultFlash at 290792 to (size 48) DefaultRam at 171560..171607 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290792 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171560 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S161_Infos, size 20 from DefaultFlash at 293684 to (size 20) DefaultRam at 174228..174247 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293684 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174228 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_101_weights, size 3456 from DefaultFlash at 240896 to (size 3456) DefaultRam at 124544..127999 */
	{
		int Size = 3456, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 240896 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 124544 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_58_conv_bias, size 96 from DefaultFlash at 289344 to (size 96) DefaultRam at 170208..170303 */
	{
		int Size = 96, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289344 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170208 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S164_Mul_scale, size 24 from DefaultFlash at 292792 to (size 24) DefaultRam at 173416..173439 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292792 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173416 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S164_Mul_shift, size 24 from DefaultFlash at 292816 to (size 24) DefaultRam at 173440..173463 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292816 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173440 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S164_Infos, size 20 from DefaultFlash at 293704 to (size 20) DefaultRam at 174248..174267 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293704 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174248 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_59_ia_0_implicit, size 64 from DefaultFlash at 290104 to (size 64) DefaultRam at 170968..171031 */
	{
		int Size = 64, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290104 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170968 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_104_weights, size 1152 from DefaultFlash at 277248 to (size 1152) DefaultRam at 158592..159743 */
	{
		int Size = 1152, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 277248 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 158592 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_59_m_0_bias, size 72 from DefaultFlash at 289440 to (size 72) DefaultRam at 170304..170375 */
	{
		int Size = 72, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289440 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170304 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S170_Mul_scale, size 18 from DefaultFlash at 293724 to (size 18) DefaultRam at 174268..174285 */
	{
		int Size = 18, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293724 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174268 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S170_Mul_shift, size 18 from DefaultFlash at 293744 to (size 18) DefaultRam at 174288..174305 */
	{
		int Size = 18, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293744 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174288 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S170_Infos, size 20 from DefaultFlash at 293764 to (size 20) DefaultRam at 174308..174327 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293764 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174308 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_59_ia_1_implicit, size 48 from DefaultFlash at 290840 to (size 48) DefaultRam at 171608..171655 */
	{
		int Size = 48, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290840 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171608 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_109_weights, size 864 from DefaultFlash at 281472 to (size 864) DefaultRam at 162816..163679 */
	{
		int Size = 864, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 281472 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 162816 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_59_m_1_bias, size 72 from DefaultFlash at 289512 to (size 72) DefaultRam at 170376..170447 */
	{
		int Size = 72, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289512 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170376 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S178_Mul_scale, size 18 from DefaultFlash at 293784 to (size 18) DefaultRam at 174328..174345 */
	{
		int Size = 18, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293784 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174328 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S178_Mul_shift, size 18 from DefaultFlash at 293804 to (size 18) DefaultRam at 174348..174365 */
	{
		int Size = 18, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293804 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174348 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S178_Infos, size 20 from DefaultFlash at 293824 to (size 20) DefaultRam at 174368..174387 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293824 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174368 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_59_ia_2_implicit, size 24 from DefaultFlash at 292840 to (size 24) DefaultRam at 173464..173487 */
	{
		int Size = 24, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292840 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173464 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Conv_114_weights, size 576 from DefaultFlash at 282336 to (size 576) DefaultRam at 163680..164255 */
	{
		int Size = 576, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 282336 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 163680 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving Constant_model_59_m_2_bias, size 72 from DefaultFlash at 289584 to (size 72) DefaultRam at 170448..170519 */
	{
		int Size = 72, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 289584 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170448 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S186_Mul_scale, size 18 from DefaultFlash at 293844 to (size 18) DefaultRam at 174388..174405 */
	{
		int Size = 18, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293844 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174388 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S186_Mul_shift, size 18 from DefaultFlash at 293864 to (size 18) DefaultRam at 174408..174425 */
	{
		int Size = 18, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293864 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174408 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Moving S186_Infos, size 20 from DefaultFlash at 293884 to (size 20) DefaultRam at 174428..174447 */
	{
		int Size = 20, Base = 0;
		while (Size) {
			int Chunk = Min(Size, 1024);
			AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 293884 + Base), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 0, UchanHF1);
			AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
			AT_DEFAULTRAM_FC_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174428 + Base), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), Chunk, 1, UchanHR2);
			AT_DEFAULTRAM_FC_WAIT(&DefaultRam, UchanHR2);
			Base += Chunk;
			Size -= Chunk;
		}
	}
	/* Static Moving Conv_0_weights, size 3456 from DefaultFlash at 237440 to (size 3456) L2 at 9216..12671 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 237440), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 9216), 3456, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Constant_model_0_conv_bias, size 96 from DefaultFlash at 288576 to (size 96) L2 at 15168..15263 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 288576), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15168), 96, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S3_Mul_scale, size 24 from DefaultFlash at 292408 to (size 24) L2 at 15552..15575 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292408), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15552), 24, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S3_Mul_shift, size 24 from DefaultFlash at 292432 to (size 24) L2 at 15576..15599 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292432), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15576), 24, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S3_Infos, size 20 from DefaultFlash at 292864 to (size 20) L2 at 15696..15715 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292864), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15696), 20, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Constant_model_1_conv_bias, size 192 from DefaultFlash at 284192 to (size 192) L2 at 14976..15167 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 284192), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 14976), 192, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S6_Mul_scale, size 48 from DefaultFlash at 290168 to (size 48) L2 at 15456..15503 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290168), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15456), 48, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S6_Mul_shift, size 48 from DefaultFlash at 290216 to (size 48) L2 at 15504..15551 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 290216), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15504), 48, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S6_Infos, size 20 from DefaultFlash at 292884 to (size 20) L2 at 15716..15735 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292884), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15716), 20, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_4_weights, size 1152 from DefaultFlash at 272640 to (size 1152) L2 at 12672..13823 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 272640), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 12672), 1152, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Constant_model_2_conv_bias, size 96 from DefaultFlash at 288672 to (size 96) L2 at 15264..15359 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 288672), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15264), 96, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S9_Mul_scale, size 24 from DefaultFlash at 292456 to (size 24) L2 at 15600..15623 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292456), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15600), 24, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S9_Mul_shift, size 24 from DefaultFlash at 292480 to (size 24) L2 at 15624..15647 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292480), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15624), 24, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S9_Infos, size 20 from DefaultFlash at 292904 to (size 20) L2 at 15736..15755 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292904), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15736), 20, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_6_weights, size 1152 from DefaultFlash at 273792 to (size 1152) L2 at 13824..14975 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 273792), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 13824), 1152, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Constant_model_3_conv_bias, size 96 from DefaultFlash at 288768 to (size 96) L2 at 15360..15455 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 288768), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15360), 96, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S12_Mul_scale, size 24 from DefaultFlash at 292504 to (size 24) L2 at 15648..15671 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292504), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15648), 24, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S12_Mul_shift, size 24 from DefaultFlash at 292528 to (size 24) L2 at 15672..15695 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292528), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15672), 24, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S12_Infos, size 20 from DefaultFlash at 292924 to (size 20) L2 at 15756..15775 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 292924), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15756), 20, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving S24_Mul_scale, size 32 from DefaultFlash at 291768 to (size 32) L2 at 125600..125631 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 291768), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 125600), 32, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_16_weights, size 1024 from DefaultFlash at 278400 to (size 1024) L2 at 124576..125599 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 278400), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 124576), 1024, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_25_weights, size 5120 from DefaultFlash at 228224 to (size 5120) L2 at 119456..124575 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 228224), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 119456), 5120, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_32_weights, size 17280 from DefaultFlash at 69120 to (size 17280) L2 at 84896..102175 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 69120), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 84896), 17280, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_34_weights, size 17280 from DefaultFlash at 86400 to (size 17280) L2 at 102176..119455 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 86400), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 102176), 17280, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_63_weights, size 20736 from DefaultFlash at 27648 to (size 20736) L2 at 43424..64159 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 27648), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 43424), 20736, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_65_weights, size 20736 from DefaultFlash at 48384 to (size 20736) L2 at 64160..84895 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 48384), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 64160), 20736, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_77_weights, size 9216 from DefaultFlash at 176256 to (size 9216) L2 at 0..9215 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 176256), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 0), 9216, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	/* Static Moving Conv_97_weights, size 27648 from DefaultFlash at 0 to (size 27648) L2 at 15776..43423 */
	AT_DEFAULTFLASH_FS_FC_COPY(&DefaultFlash, ((AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE) best_L3_Flash + 0), ((AT_DEFAULTFLASH_FS_INT_ADDR_TYPE) best_L2_Memory + 15776), 27648, 0, UchanHF1);
	AT_DEFAULTFLASH_FS_FC_WAIT(&DefaultFlash, UchanHF1);
	return AT_NO_ERROR;
}
void bestCNN_ConstructCluster()

{
}
int  bestCNN_Destruct()

{
	AT_DEFAULTRAM_FREE(&DefaultRam, best_L3_Memory, 174816);
	AT_DEFAULTRAM_FREE(&DefaultRam, best_L3_Memory_Dyn, 226560);
	AT_L2_FREE(0, best_L2_Memory_Dyn, 874368);
	AT_L2_FREE(0, best_L2_Memory, 125632);
	AT_L1_FREE(0, best_L1_Memory, 115688);
	AT_DEFAULTRAM_CLOSE(&DefaultRam);
	AT_DEFAULTFLASH_FS_CLOSE(&DefaultFlash);
	return 0;
}
int bestCNN_Memory(AT_MEM_TYPE Which)

{
	switch (Which) {
		case AT_L1_MEM:     return 115688; /* L1 Memory */
		case AT_L2_MEM:     return 125632; /* L2 Memory, permanent */
		case AT_L2_DYN_MEM: return 874368; /* L2 Memory, dynamic */
		case AT_L3_MEM:     return 174816; /* L3 Memory, permanent */
		case AT_L3_DYN_MEM: return 226560; /* L3 Memory, dynamic */
		default:            return 0;
	}
}
unsigned int AT_GraphPerf[85];
unsigned int AT_GraphPerf_CNN_Total = 0;
unsigned int AT_GraphOperInfosNames[85] = {
	13762560,
	53329920,
	6021120,
	6021120,
	122880,
	26664960,
	122880,
	26664960,
	491520,
	15933440,
	1351680,
	1351680,
	40960,
	11837440,
	40960,
	11837440,
	163840,
	6604800,
	51200,
	524800,
	524800,
	12800,
	4620800,
	12800,
	4620800,
	51200,
	2060800,
	524800,
	524800,
	12800,
	320000,
	12800,
	1036800,
	12800,
	2163200,
	12800,
	12800,
	51200,
	2060800,
	25600,
	1036800,
	314880,
	7680,
	30720,
	30720,
	12800,
	1259520,
	61440,
	3010560,
	3010560,
	61440,
	26603520,
	61440,
	26603520,
	245760,
	11857920,
	5542400,
	25600,
	829440,
	829440,
	10240,
	2959360,
	10240,
	2959360,
	40960,
	1320960,
	554880,
	32000,
	32000,
	1280,
	185600,
	1280,
	185600,
	5120,
	83200,
	278400,
	1920,
	34560,
	4439040,
	15360,
	276480,
	35471360,
	81920,
	1474560,
	0,
};
char *AT_GraphNodeNames[85] = {
	"S3_Conv_0_fusion",
	"S6_Conv_2_fusion",
	"S9_Conv_4_fusion",
	"S12_Conv_6_fusion",
	"S13_Conv_6_fusion_qout0",
	"S16_Conv_8_fusion",
	"S17_Conv_8_fusion_qout0",
	"S20_Conv_10_fusion",
	"S21_Concat_12",
	"S24_Conv_13_fusion",
	"S27_Conv_16_fusion",
	"S30_Conv_18_fusion",
	"S31_Conv_18_fusion_qout0",
	"S34_Conv_20_fusion",
	"S35_Conv_20_fusion_qout0",
	"S38_Conv_22_fusion",
	"S39_Concat_24",
	"S42_Conv_25_fusion",
	"S43_MaxPool_27",
	"S46_Conv_28_fusion",
	"S49_Conv_30_fusion",
	"S50_Conv_30_fusion_qout0",
	"S53_Conv_32_fusion",
	"S54_Conv_32_fusion_qout0",
	"S57_Conv_34_fusion",
	"S58_Concat_36",
	"S61_Conv_37_fusion",
	"S64_Conv_39_fusion",
	"S67_Conv_41_fusion",
	"S68_Conv_41_fusion_qout0",
	"S69_MaxPool_43",
	"S70_MaxPool_43_qout0",
	"S71_MaxPool_44",
	"S72_MaxPool_44_qout0",
	"S73_MaxPool_45",
	"S74_MaxPool_45_qout0",
	"S75_Conv_41_fusion_qout0_0",
	"S76_Concat_46",
	"S79_Conv_47_fusion",
	"S80_Concat_49",
	"S83_Conv_50_fusion",
	"S87_Conv_52_fusion",
	"S88_Conv_52_fusion_trans_out0",
	"S89_Resize_55",
	"S90_Resize_55_trans",
	"S84_Conv_50_fusion_qout0",
	"S93_Conv_56_fusion",
	"S94_Concat_58",
	"S97_Conv_59_fusion",
	"S100_Conv_61_fusion",
	"S101_Conv_61_fusion_qout0",
	"S104_Conv_63_fusion",
	"S105_Conv_63_fusion_qout0",
	"S108_Conv_65_fusion",
	"S109_Concat_67",
	"S112_Conv_68_fusion",
	"S115_Conv_70_fusion",
	"S116_Concat_72",
	"S119_Conv_73_fusion",
	"S122_Conv_75_fusion",
	"S123_Conv_75_fusion_qout0",
	"S126_Conv_77_fusion",
	"S127_Conv_77_fusion_qout0",
	"S130_Conv_79_fusion",
	"S131_Concat_81",
	"S134_Conv_82_fusion",
	"S137_Conv_84_fusion",
	"S140_Conv_86_fusion",
	"S143_Conv_88_fusion",
	"S144_Conv_88_fusion_qout0",
	"S147_Conv_90_fusion",
	"S148_Conv_90_fusion_qout0",
	"S151_Conv_92_fusion",
	"S152_Concat_94",
	"S155_Conv_95_fusion",
	"S164_Conv_101_fusion",
	"S182_expr_2",
	"S186_Conv_114",
	"S161_Conv_99_fusion",
	"S174_expr_1",
	"S178_Conv_109",
	"S158_Conv_97_fusion",
	"S166_expr_0",
	"S170_Conv_104",
	"IO_Wait",
};
int  bestCNN(
		unsigned char * __restrict__ Input_1,
		unsigned char * __restrict__ Output_1,
		unsigned char * __restrict__ Output_2,
		unsigned char * __restrict__ Output_3)

{
	unsigned int Start_IO;
	AT_GraphPerf_CNN_Total = gap_cl_readhwtimer();
	AT_DEFAULTRAM_CL_EVENT _UchanHR0, *UchanHR0 = &_UchanHR0;
	AT_DEFAULTRAM_CL_EVENT _UchanHR1, *UchanHR1 = &_UchanHR1;
	AT_DEFAULTRAM_CL_EVENT _UchanHR2, *UchanHR2 = &_UchanHR2;
	AT_DEFAULTRAM_CL_EVENT _UchanHR3, *UchanHR3 = &_UchanHR3;
	AT_DEFAULTRAM_CL_EVENT _UchanHR4, *UchanHR4 = &_UchanHR4;
	AT_DEFAULTRAM_CL_EVENT _UchanHR5, *UchanHR5 = &_UchanHR5;
	AT_DEFAULTRAM_CL_EVENT _UchanHR6, *UchanHR6 = &_UchanHR6;
	AT_DEFAULTRAM_CL_EVENT _UchanHR7, *UchanHR7 = &_UchanHR7;
	AT_DEFAULTRAM_CL_EVENT _UchanHR8, *UchanHR8 = &_UchanHR8;
	AT_DEFAULTRAM_CL_EVENT _UchanHR9, *UchanHR9 = &_UchanHR9;
	AT_DEFAULTRAM_CL_EVENT _UchanHR10, *UchanHR10 = &_UchanHR10;
	AT_DEFAULTRAM_CL_EVENT _UchanHR11, *UchanHR11 = &_UchanHR11;
	AT_DEFAULTRAM_CL_EVENT _UchanHR12, *UchanHR12 = &_UchanHR12;
	AT_DEFAULTRAM_CL_EVENT _UchanHR13, *UchanHR13 = &_UchanHR13;
	AT_DEFAULTRAM_CL_EVENT _UchanHR14, *UchanHR14 = &_UchanHR14;
	AT_DEFAULTRAM_CL_EVENT _UchanHR15, *UchanHR15 = &_UchanHR15;
	AT_DEFAULTRAM_CL_EVENT _UchanHR16, *UchanHR16 = &_UchanHR16;
	AT_DEFAULTRAM_CL_EVENT _UchanHR17, *UchanHR17 = &_UchanHR17;
	AT_DEFAULTRAM_CL_EVENT _UchanHR18, *UchanHR18 = &_UchanHR18;
	AT_DEFAULTRAM_CL_EVENT _UchanHR19, *UchanHR19 = &_UchanHR19;
	AT_DEFAULTRAM_CL_EVENT _UchanHR20, *UchanHR20 = &_UchanHR20;
	AT_DEFAULTRAM_CL_EVENT _UchanHR21, *UchanHR21 = &_UchanHR21;
	/* Moving Conv_2_weights (1/1), size 13824 from DefaultRam at 17280 to (size 13824) L2 at 862912 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 17280), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 737280), 13824, 0, UchanHR0);
	AT_GraphPerf[0] = gap_cl_readhwtimer();
	AT_GraphPerf[84] = 0;
	S3_Conv_0_fusion(
		((unsigned char * __restrict__) Input_1), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+9216)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory+15168)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory+15552)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory+15576)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory+15696)) /* Infos */
	);
	AT_GraphPerf[0] = gap_cl_readhwtimer() - AT_GraphPerf[0];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_2_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	AT_GraphPerf[1] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[1] - Start_IO;
	S6_Conv_2_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+737280)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory+14976)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+491520)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory+15456)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory+15504)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory+15716)) /* Infos */
	);
	AT_GraphPerf[1] = gap_cl_readhwtimer() - AT_GraphPerf[1];
	/* Moving S13_Infos (1/1), size 8 from DefaultRam at 174672 to (size 8) L2 at 248512 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174672), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 122880), 8, 0, UchanHR0);
	/* Moving Conv_8_weights (1/1), size 6912 from DefaultRam at 81792 to (size 6912) L2 at 371392 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 81792), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 245760), 6912, 0, UchanHR1);
	/* Moving Constant_model_4_conv_bias (1/1), size 96 from DefaultRam at 169728 to (size 96) L2 at 378304 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169728), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 252672), 96, 0, UchanHR2);
	/* Moving S16_Mul_scale (1/1), size 24 from DefaultRam at 173176 to (size 24) L2 at 378400 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173176), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 252768), 24, 0, UchanHR3);
	/* Moving S16_Mul_shift (1/1), size 24 from DefaultRam at 173200 to (size 24) L2 at 378424 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173200), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 252792), 24, 0, UchanHR4);
	/* Moving S16_Infos (1/1), size 20 from DefaultRam at 173488 to (size 20) L2 at 378448 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173488), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 252816), 20, 0, UchanHR5);
	/* Moving S17_Infos (1/1), size 8 from DefaultRam at 174680 to (size 8) L2 at 378468 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174680), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 252836), 8, 0, UchanHR6);
	AT_GraphPerf[2] = gap_cl_readhwtimer();
	S9_Conv_4_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+491520)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+12672)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory+15264)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+737280)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory+15600)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory+15624)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory+15736)) /* Infos */
	);
	AT_GraphPerf[2] = gap_cl_readhwtimer() - AT_GraphPerf[2];
	AT_GraphPerf[3] = gap_cl_readhwtimer();
	S12_Conv_6_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+491520)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+13824)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory+15360)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory+15648)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory+15672)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory+15756)) /* Infos */
	);
	AT_GraphPerf[3] = gap_cl_readhwtimer() - AT_GraphPerf[3];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S13_Infos using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	AT_GraphPerf[4] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[4] - Start_IO;
	S13_Conv_6_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+614400)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+122880)) /* Infos */
	);
	AT_GraphPerf[4] = gap_cl_readhwtimer() - AT_GraphPerf[4];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_8_weights using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of Constant_model_4_conv_bias using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S16_Mul_scale using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S16_Mul_shift using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	/* Waiting completion of transfer of S16_Infos using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	AT_GraphPerf[5] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[5] - Start_IO;
	S16_Conv_8_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+245760)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+252672)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+122880)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+252768)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+252792)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+252816)) /* Infos */
	);
	AT_GraphPerf[5] = gap_cl_readhwtimer() - AT_GraphPerf[5];
	/* Moving Conv_10_weights (1/1), size 6912 from DefaultRam at 88704 to (size 6912) L2 at 371392 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 88704), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 245760), 6912, 0, UchanHR0);
	/* Moving Constant_model_5_conv_bias (1/1), size 96 from DefaultRam at 169824 to (size 96) L2 at 378304 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169824), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 252672), 96, 0, UchanHR1);
	/* Moving S20_Mul_scale (1/1), size 24 from DefaultRam at 173224 to (size 24) L2 at 378400 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173224), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 252768), 24, 0, UchanHR2);
	/* Moving S20_Mul_shift (1/1), size 24 from DefaultRam at 173248 to (size 24) L2 at 378424 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173248), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 252792), 24, 0, UchanHR3);
	/* Moving S20_Infos (1/1), size 20 from DefaultRam at 173508 to (size 20) L2 at 378448 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173508), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 252816), 20, 0, UchanHR4);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S17_Infos using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	AT_GraphPerf[6] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[6] - Start_IO;
	S17_Conv_8_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+122880)), /* In */
		((unsigned char * __restrict__) (best_L3_Memory_Dyn+0)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+252836)) /* Infos */
	);
	AT_GraphPerf[6] = gap_cl_readhwtimer() - AT_GraphPerf[6];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_10_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_5_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S20_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S20_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S20_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[7] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[7] - Start_IO;
	S20_Conv_10_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+122880)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+245760)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+252672)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+252768)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+252792)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+252816)) /* Infos */
	);
	AT_GraphPerf[7] = gap_cl_readhwtimer() - AT_GraphPerf[7];
	AT_GraphPerf[8] = gap_cl_readhwtimer();
	S21_Concat_12(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In1 */
		((unsigned char * __restrict__) (best_L3_Memory_Dyn+0)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+614400)), /* In3 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+737280)), /* In4 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+122880)) /* Out */
	);
	AT_GraphPerf[8] = gap_cl_readhwtimer() - AT_GraphPerf[8];
	/* Moving Conv_13_weights (1/1), size 3072 from DefaultRam at 131200 to (size 3072) L2 at 125632 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 131200), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), 3072, 0, UchanHR0);
	/* Moving Constant_model_7_conv_bias (1/1), size 128 from DefaultRam at 168448 to (size 128) L2 at 129728 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168448), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4096), 128, 0, UchanHR1);
	/* Moving S24_Mul_shift (1/1), size 32 from DefaultRam at 172568 to (size 32) L2 at 130016 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172568), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4384), 32, 0, UchanHR2);
	/* Moving S24_Infos (1/1), size 20 from DefaultRam at 173528 to (size 20) L2 at 130112 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173528), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4480), 20, 0, UchanHR3);
	/* Moving Constant_model_9_conv_bias (1/1), size 128 from DefaultRam at 168576 to (size 128) L2 at 129856 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168576), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4224), 128, 0, UchanHR4);
	/* Moving S27_Mul_scale (1/1), size 32 from DefaultRam at 172600 to (size 32) L2 at 130048 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172600), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4416), 32, 0, UchanHR5);
	/* Moving S27_Mul_shift (1/1), size 32 from DefaultRam at 172632 to (size 32) L2 at 130080 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172632), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4448), 32, 0, UchanHR6);
	/* Moving S27_Infos (1/1), size 20 from DefaultRam at 173548 to (size 20) L2 at 130132 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173548), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4500), 20, 0, UchanHR7);
	/* Moving Conv_18_weights (1/1), size 1024 from DefaultRam at 160768 to (size 1024) L2 at 207552 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 160768), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 81920), 1024, 0, UchanHR8);
	/* Moving Constant_model_10_conv_bias (1/1), size 128 from DefaultRam at 168704 to (size 128) L2 at 208576 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168704), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 82944), 128, 0, UchanHR9);
	/* Moving S30_Mul_scale (1/1), size 32 from DefaultRam at 172664 to (size 32) L2 at 208704 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172664), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 83072), 32, 0, UchanHR10);
	/* Moving S30_Mul_shift (1/1), size 32 from DefaultRam at 172696 to (size 32) L2 at 208736 using event 11 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172696), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 83104), 32, 0, UchanHR11);
	/* Moving S30_Infos (1/1), size 20 from DefaultRam at 173568 to (size 20) L2 at 208768 using event 12 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173568), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 83136), 20, 0, UchanHR12);
	/* Moving S31_Infos (1/1), size 8 from DefaultRam at 174688 to (size 8) L2 at 216980 using event 13 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174688), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91348), 8, 0, UchanHR13);
	/* Moving Constant_model_11_conv_bias (1/1), size 128 from DefaultRam at 168832 to (size 128) L2 at 216768 using event 14 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168832), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91136), 128, 0, UchanHR14);
	/* Moving S34_Mul_scale (1/1), size 32 from DefaultRam at 172728 to (size 32) L2 at 216896 using event 15 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172728), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91264), 32, 0, UchanHR15);
	/* Moving S34_Mul_shift (1/1), size 32 from DefaultRam at 172760 to (size 32) L2 at 216928 using event 16 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172760), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91296), 32, 0, UchanHR16);
	/* Moving S34_Infos (1/1), size 20 from DefaultRam at 173588 to (size 20) L2 at 216960 using event 17 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173588), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91328), 20, 0, UchanHR17);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_13_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_7_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S24_Mul_shift using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S24_Infos using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	AT_GraphPerf[9] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[9] - Start_IO;
	S24_Conv_13_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+122880)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+4096)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+40960)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory+125600)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+4384)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+4480)) /* Infos */
	);
	AT_GraphPerf[9] = gap_cl_readhwtimer() - AT_GraphPerf[9];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_9_conv_bias using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	/* Waiting completion of transfer of S27_Mul_scale using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of S27_Mul_shift using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S27_Infos using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	AT_GraphPerf[10] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[10] - Start_IO;
	S27_Conv_16_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+40960)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+124576)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+4224)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+204800)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+4416)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+4448)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+4500)) /* Infos */
	);
	AT_GraphPerf[10] = gap_cl_readhwtimer() - AT_GraphPerf[10];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_18_weights using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of Constant_model_10_conv_bias using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	/* Waiting completion of transfer of S30_Mul_scale using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	/* Waiting completion of transfer of S30_Mul_shift using event 11 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR11);
	/* Waiting completion of transfer of S30_Infos using event 12 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR12);
	AT_GraphPerf[11] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[11] - Start_IO;
	S30_Conv_18_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+40960)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+81920)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+82944)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+83072)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+83104)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+83136)) /* Infos */
	);
	AT_GraphPerf[11] = gap_cl_readhwtimer() - AT_GraphPerf[11];
	/* Moving Conv_20_weights (1/1), size 9216 from DefaultRam at 44928 to (size 9216) L2 at 207552 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 44928), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 81920), 9216, 0, UchanHR0);
	/* Moving Constant_model_14_conv_bias (1/1), size 160 from DefaultRam at 166688 to (size 160) L2 at 458432 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166688), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 332800), 160, 0, UchanHR1);
	/* Moving S42_Mul_scale (1/1), size 40 from DefaultRam at 171656 to (size 40) L2 at 458592 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171656), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 332960), 40, 0, UchanHR2);
	/* Moving S42_Mul_shift (1/1), size 40 from DefaultRam at 171696 to (size 40) L2 at 458632 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171696), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 333000), 40, 0, UchanHR3);
	/* Moving S42_Infos (1/1), size 20 from DefaultRam at 173628 to (size 20) L2 at 458672 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173628), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 333040), 20, 0, UchanHR4);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S31_Infos using event 13 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR13);
	AT_GraphPerf[12] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[12] - Start_IO;
	S31_Conv_18_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+245760)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+91348)) /* Infos */
	);
	AT_GraphPerf[12] = gap_cl_readhwtimer() - AT_GraphPerf[12];
	/* Moving S35_Infos (1/1), size 8 from DefaultRam at 174696 to (size 8) L2 at 216980 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174696), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91348), 8, 0, UchanHR5);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_20_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_11_conv_bias using event 14 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR14);
	/* Waiting completion of transfer of S34_Mul_scale using event 15 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR15);
	/* Waiting completion of transfer of S34_Mul_shift using event 16 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR16);
	/* Waiting completion of transfer of S34_Infos using event 17 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR17);
	AT_GraphPerf[13] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[13] - Start_IO;
	S34_Conv_20_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+81920)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+91136)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+40960)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+91264)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+91296)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+91328)) /* Infos */
	);
	AT_GraphPerf[13] = gap_cl_readhwtimer() - AT_GraphPerf[13];
	/* Moving Conv_22_weights (1/1), size 9216 from DefaultRam at 54144 to (size 9216) L2 at 207552 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 54144), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 81920), 9216, 0, UchanHR0);
	/* Moving Constant_model_12_conv_bias (1/1), size 128 from DefaultRam at 168960 to (size 128) L2 at 216768 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168960), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91136), 128, 0, UchanHR6);
	/* Moving S38_Mul_scale (1/1), size 32 from DefaultRam at 172792 to (size 32) L2 at 216896 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172792), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91264), 32, 0, UchanHR7);
	/* Moving S38_Mul_shift (1/1), size 32 from DefaultRam at 172824 to (size 32) L2 at 216928 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172824), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91296), 32, 0, UchanHR8);
	/* Moving S38_Infos (1/1), size 20 from DefaultRam at 173608 to (size 20) L2 at 216960 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173608), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 91328), 20, 0, UchanHR9);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S35_Infos using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	AT_GraphPerf[14] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[14] - Start_IO;
	S35_Conv_20_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+40960)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+286720)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+91348)) /* Infos */
	);
	AT_GraphPerf[14] = gap_cl_readhwtimer() - AT_GraphPerf[14];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_22_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_12_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S38_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S38_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S38_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[15] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[15] - Start_IO;
	S38_Conv_22_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+40960)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+81920)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+91136)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+91264)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+91296)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+91328)) /* Infos */
	);
	AT_GraphPerf[15] = gap_cl_readhwtimer() - AT_GraphPerf[15];
	AT_GraphPerf[16] = gap_cl_readhwtimer();
	S39_Concat_24(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+286720)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+245760)), /* In3 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+204800)), /* In4 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+40960)) /* Out */
	);
	AT_GraphPerf[16] = gap_cl_readhwtimer() - AT_GraphPerf[16];
	/* Moving S43_Infos (1/1), size 13 from DefaultRam at 174448 to (size 13) L2 at 140612 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174448), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 14980), 13, 0, UchanHR0);
	/* Moving Conv_28_weights (1/1), size 1920 from DefaultRam at 148608 to (size 1920) L2 at 138432 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 148608), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 12800), 1920, 0, UchanHR5);
	/* Moving Constant_model_16_conv_bias (1/1), size 160 from DefaultRam at 166848 to (size 160) L2 at 140352 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166848), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 14720), 160, 0, UchanHR6);
	/* Moving S46_Mul_scale (1/1), size 40 from DefaultRam at 171736 to (size 40) L2 at 140512 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171736), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 14880), 40, 0, UchanHR7);
	/* Moving S46_Mul_shift (1/1), size 40 from DefaultRam at 171776 to (size 40) L2 at 140552 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171776), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 14920), 40, 0, UchanHR8);
	/* Moving S46_Infos (1/1), size 20 from DefaultRam at 173648 to (size 20) L2 at 140592 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173648), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 14960), 20, 0, UchanHR9);
	/* Moving Conv_30_weights (1/1), size 1920 from DefaultRam at 150528 to (size 1920) L2 at 151232 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 150528), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 25600), 1920, 0, UchanHR10);
	/* Moving Constant_model_17_conv_bias (1/1), size 160 from DefaultRam at 167008 to (size 160) L2 at 153152 using event 11 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167008), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 27520), 160, 0, UchanHR11);
	/* Moving S49_Mul_scale (1/1), size 40 from DefaultRam at 171816 to (size 40) L2 at 153312 using event 12 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171816), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 27680), 40, 0, UchanHR12);
	/* Moving S49_Mul_shift (1/1), size 40 from DefaultRam at 171856 to (size 40) L2 at 153352 using event 13 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171856), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 27720), 40, 0, UchanHR13);
	/* Moving S49_Infos (1/1), size 20 from DefaultRam at 173668 to (size 20) L2 at 153392 using event 14 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173668), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 27760), 20, 0, UchanHR14);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_14_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S42_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S42_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S42_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[17] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[17] - Start_IO;
	S42_Conv_25_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+40960)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+119456)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+332800)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+204800)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+332960)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+333000)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+333040)) /* Infos */
	);
	AT_GraphPerf[17] = gap_cl_readhwtimer() - AT_GraphPerf[17];
	/* Moving S50_Infos (1/1), size 8 from DefaultRam at 174704 to (size 8) L2 at 168772 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174704), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43140), 8, 0, UchanHR1);
	/* Moving Constant_model_18_conv_bias (1/1), size 160 from DefaultRam at 167168 to (size 160) L2 at 168512 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167168), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 42880), 160, 0, UchanHR2);
	/* Moving S53_Mul_scale (1/1), size 40 from DefaultRam at 171896 to (size 40) L2 at 168672 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171896), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43040), 40, 0, UchanHR3);
	/* Moving S53_Mul_shift (1/1), size 40 from DefaultRam at 171936 to (size 40) L2 at 168712 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171936), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43080), 40, 0, UchanHR4);
	/* Moving S53_Infos (1/1), size 20 from DefaultRam at 173688 to (size 20) L2 at 168752 using event 15 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173688), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43120), 20, 0, UchanHR15);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S43_Infos using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	AT_GraphPerf[18] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[18] - Start_IO;
	S43_MaxPool_27(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+204800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+14980)) /* Infos */
	);
	AT_GraphPerf[18] = gap_cl_readhwtimer() - AT_GraphPerf[18];
	/* Moving Constant_model_19_conv_bias (1/1), size 160 from DefaultRam at 167328 to (size 160) L2 at 155712 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167328), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 30080), 160, 0, UchanHR0);
	/* Moving S57_Mul_scale (1/1), size 40 from DefaultRam at 171976 to (size 40) L2 at 155872 using event 16 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171976), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 30240), 40, 0, UchanHR16);
	/* Moving S57_Mul_shift (1/1), size 40 from DefaultRam at 172016 to (size 40) L2 at 155912 using event 17 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172016), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 30280), 40, 0, UchanHR17);
	/* Moving S57_Infos (1/1), size 20 from DefaultRam at 173708 to (size 20) L2 at 155952 using event 18 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173708), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 30320), 20, 0, UchanHR18);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_28_weights using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of Constant_model_16_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S46_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S46_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S46_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[19] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[19] - Start_IO;
	S46_Conv_28_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+14720)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+64000)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+14880)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+14920)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+14960)) /* Infos */
	);
	AT_GraphPerf[19] = gap_cl_readhwtimer() - AT_GraphPerf[19];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_30_weights using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	/* Waiting completion of transfer of Constant_model_17_conv_bias using event 11 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR11);
	/* Waiting completion of transfer of S49_Mul_scale using event 12 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR12);
	/* Waiting completion of transfer of S49_Mul_shift using event 13 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR13);
	/* Waiting completion of transfer of S49_Infos using event 14 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR14);
	AT_GraphPerf[20] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[20] - Start_IO;
	S49_Conv_30_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+25600)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+27520)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+27680)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+27720)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+27760)) /* Infos */
	);
	AT_GraphPerf[20] = gap_cl_readhwtimer() - AT_GraphPerf[20];
	/* Moving Conv_37_weights (1/1), size 6400 from DefaultRam at 102528 to (size 6400) L2 at 228032 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 102528), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 102400), 6400, 0, UchanHR5);
	/* Moving Constant_model_21_conv_bias (1/1), size 160 from DefaultRam at 167488 to (size 160) L2 at 234432 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167488), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 108800), 160, 0, UchanHR6);
	/* Moving S61_Mul_scale (1/1), size 40 from DefaultRam at 172056 to (size 40) L2 at 234592 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172056), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 108960), 40, 0, UchanHR7);
	/* Moving S61_Mul_shift (1/1), size 40 from DefaultRam at 172096 to (size 40) L2 at 234632 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172096), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 109000), 40, 0, UchanHR8);
	/* Moving S61_Infos (1/1), size 20 from DefaultRam at 173728 to (size 20) L2 at 234672 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173728), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 109040), 20, 0, UchanHR9);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S50_Infos using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	AT_GraphPerf[21] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[21] - Start_IO;
	S50_Conv_30_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+76800)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+43140)) /* Infos */
	);
	AT_GraphPerf[21] = gap_cl_readhwtimer() - AT_GraphPerf[21];
	/* Moving S54_Infos (1/1), size 8 from DefaultRam at 174712 to (size 8) L2 at 168772 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174712), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43140), 8, 0, UchanHR1);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_18_conv_bias using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S53_Mul_scale using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S53_Mul_shift using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	/* Waiting completion of transfer of S53_Infos using event 15 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR15);
	AT_GraphPerf[22] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[22] - Start_IO;
	S53_Conv_32_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+84896)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+42880)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+43040)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+43080)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+43120)) /* Infos */
	);
	AT_GraphPerf[22] = gap_cl_readhwtimer() - AT_GraphPerf[22];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S54_Infos using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	AT_GraphPerf[23] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[23] - Start_IO;
	S54_Conv_32_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+89600)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+43140)) /* Infos */
	);
	AT_GraphPerf[23] = gap_cl_readhwtimer() - AT_GraphPerf[23];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_19_conv_bias using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of S57_Mul_scale using event 16 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR16);
	/* Waiting completion of transfer of S57_Mul_shift using event 17 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR17);
	/* Waiting completion of transfer of S57_Infos using event 18 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR18);
	AT_GraphPerf[24] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[24] - Start_IO;
	S57_Conv_34_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+102176)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+30080)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+30240)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+30280)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+30320)) /* Infos */
	);
	AT_GraphPerf[24] = gap_cl_readhwtimer() - AT_GraphPerf[24];
	AT_GraphPerf[25] = gap_cl_readhwtimer();
	S58_Concat_36(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* In1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+89600)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+76800)), /* In3 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+64000)), /* In4 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)) /* Out */
	);
	AT_GraphPerf[25] = gap_cl_readhwtimer() - AT_GraphPerf[25];
	/* Moving Conv_39_weights (1/1), size 1920 from DefaultRam at 152448 to (size 1920) L2 at 202432 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 152448), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 76800), 1920, 0, UchanHR0);
	/* Moving Constant_model_22_conv_bias (1/1), size 160 from DefaultRam at 167648 to (size 160) L2 at 204352 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167648), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 78720), 160, 0, UchanHR1);
	/* Moving S64_Mul_scale (1/1), size 40 from DefaultRam at 172136 to (size 40) L2 at 204512 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172136), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 78880), 40, 0, UchanHR2);
	/* Moving S64_Mul_shift (1/1), size 40 from DefaultRam at 172176 to (size 40) L2 at 204552 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172176), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 78920), 40, 0, UchanHR3);
	/* Moving S64_Infos (1/1), size 20 from DefaultRam at 173748 to (size 20) L2 at 204592 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173748), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 78960), 20, 0, UchanHR4);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_37_weights using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of Constant_model_21_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S61_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S61_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S61_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[26] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[26] - Start_IO;
	S61_Conv_37_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+102400)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+108800)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+108960)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+109000)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+109040)) /* Infos */
	);
	AT_GraphPerf[26] = gap_cl_readhwtimer() - AT_GraphPerf[26];
	/* Moving Conv_41_weights (1/1), size 1920 from DefaultRam at 154368 to (size 1920) L2 at 125632 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 154368), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 0), 1920, 0, UchanHR5);
	/* Moving Constant_model_23_conv_bias (1/1), size 160 from DefaultRam at 167808 to (size 160) L2 at 127552 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167808), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 1920), 160, 0, UchanHR6);
	/* Moving S67_Mul_scale (1/1), size 40 from DefaultRam at 172216 to (size 40) L2 at 127712 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172216), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 2080), 40, 0, UchanHR7);
	/* Moving S67_Mul_shift (1/1), size 40 from DefaultRam at 172256 to (size 40) L2 at 127752 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172256), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 2120), 40, 0, UchanHR8);
	/* Moving S67_Infos (1/1), size 20 from DefaultRam at 173768 to (size 20) L2 at 127792 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173768), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 2160), 20, 0, UchanHR9);
	/* Moving S68_Infos (1/1), size 8 from DefaultRam at 174720 to (size 8) L2 at 151232 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174720), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 25600), 8, 0, UchanHR10);
	/* Moving S69_Infos (1/1), size 13 from DefaultRam at 174464 to (size 13) L2 at 164032 using event 11 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174464), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38400), 13, 0, UchanHR11);
	/* Moving S70_Infos (1/1), size 8 from DefaultRam at 174728 to (size 8) L2 at 164048 using event 12 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174728), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38416), 8, 0, UchanHR12);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_39_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_22_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S64_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S64_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S64_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[27] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[27] - Start_IO;
	S64_Conv_39_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+76800)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+78720)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+64000)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+78880)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+78920)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+78960)) /* Infos */
	);
	AT_GraphPerf[27] = gap_cl_readhwtimer() - AT_GraphPerf[27];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_41_weights using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of Constant_model_23_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S67_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S67_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S67_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[28] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[28] - Start_IO;
	S67_Conv_41_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+1920)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+2080)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+2120)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+2160)) /* Infos */
	);
	AT_GraphPerf[28] = gap_cl_readhwtimer() - AT_GraphPerf[28];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S68_Infos using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	AT_GraphPerf[29] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[29] - Start_IO;
	S68_Conv_41_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+25600)) /* Infos */
	);
	AT_GraphPerf[29] = gap_cl_readhwtimer() - AT_GraphPerf[29];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S69_Infos using event 11 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR11);
	AT_GraphPerf[30] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[30] - Start_IO;
	S69_MaxPool_43(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+25600)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+38400)) /* Infos */
	);
	AT_GraphPerf[30] = gap_cl_readhwtimer() - AT_GraphPerf[30];
	/* Moving S71_Infos (1/1), size 13 from DefaultRam at 174480 to (size 13) L2 at 164032 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174480), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38400), 13, 0, UchanHR0);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S70_Infos using event 12 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR12);
	AT_GraphPerf[31] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[31] - Start_IO;
	S70_MaxPool_43_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+25600)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+102400)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+38416)) /* Infos */
	);
	AT_GraphPerf[31] = gap_cl_readhwtimer() - AT_GraphPerf[31];
	/* Moving S72_Infos (1/1), size 8 from DefaultRam at 174736 to (size 8) L2 at 164048 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174736), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38416), 8, 0, UchanHR1);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S71_Infos using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	AT_GraphPerf[32] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[32] - Start_IO;
	S71_MaxPool_44(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+25600)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+38400)) /* Infos */
	);
	AT_GraphPerf[32] = gap_cl_readhwtimer() - AT_GraphPerf[32];
	/* Moving S73_Infos (1/1), size 13 from DefaultRam at 174496 to (size 13) L2 at 164032 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174496), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38400), 13, 0, UchanHR0);
	/* Moving Conv_47_weights (1/1), size 6400 from DefaultRam at 108928 to (size 6400) L2 at 240832 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 108928), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 115200), 6400, 0, UchanHR2);
	/* Moving Constant_model_28_conv_bias (1/1), size 160 from DefaultRam at 167968 to (size 160) L2 at 247232 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 167968), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 121600), 160, 0, UchanHR3);
	/* Moving S79_Mul_scale (1/1), size 40 from DefaultRam at 172296 to (size 40) L2 at 247392 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172296), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 121760), 40, 0, UchanHR4);
	/* Moving S79_Mul_shift (1/1), size 40 from DefaultRam at 172336 to (size 40) L2 at 247432 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172336), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 121800), 40, 0, UchanHR5);
	/* Moving S79_Infos (1/1), size 20 from DefaultRam at 173788 to (size 20) L2 at 247472 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173788), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 121840), 20, 0, UchanHR6);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S72_Infos using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	AT_GraphPerf[33] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[33] - Start_IO;
	S72_MaxPool_44_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+25600)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+89600)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+38416)) /* Infos */
	);
	AT_GraphPerf[33] = gap_cl_readhwtimer() - AT_GraphPerf[33];
	/* Moving S74_Infos (1/1), size 8 from DefaultRam at 174744 to (size 8) L2 at 164048 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174744), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38416), 8, 0, UchanHR1);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S73_Infos using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	AT_GraphPerf[34] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[34] - Start_IO;
	S73_MaxPool_45(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+25600)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+38400)) /* Infos */
	);
	AT_GraphPerf[34] = gap_cl_readhwtimer() - AT_GraphPerf[34];
	/* Moving S75_Infos (1/1), size 8 from DefaultRam at 174752 to (size 8) L2 at 164032 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174752), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38400), 8, 0, UchanHR0);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S74_Infos using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	AT_GraphPerf[35] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[35] - Start_IO;
	S74_MaxPool_45_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+25600)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+76800)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+38416)) /* Infos */
	);
	AT_GraphPerf[35] = gap_cl_readhwtimer() - AT_GraphPerf[35];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S75_Infos using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	AT_GraphPerf[36] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[36] - Start_IO;
	S75_Conv_41_fusion_qout0_0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+38400)) /* Infos */
	);
	AT_GraphPerf[36] = gap_cl_readhwtimer() - AT_GraphPerf[36];
	AT_GraphPerf[37] = gap_cl_readhwtimer();
	S76_Concat_46(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+76800)), /* In1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+89600)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+102400)), /* In3 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In4 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)) /* Out */
	);
	AT_GraphPerf[37] = gap_cl_readhwtimer() - AT_GraphPerf[37];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_47_weights using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of Constant_model_28_conv_bias using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S79_Mul_scale using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	/* Waiting completion of transfer of S79_Mul_shift using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of S79_Infos using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	AT_GraphPerf[38] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[38] - Start_IO;
	S79_Conv_47_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+115200)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+121600)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+121760)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+121800)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+121840)) /* Infos */
	);
	AT_GraphPerf[38] = gap_cl_readhwtimer() - AT_GraphPerf[38];
	/* Moving Conv_50_weights (1/1), size 3200 from DefaultRam at 128000 to (size 3200) L2 at 164032 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 128000), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38400), 3200, 0, UchanHR0);
	/* Moving Constant_model_30_conv_bias (1/1), size 160 from DefaultRam at 168128 to (size 160) L2 at 168384 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168128), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 42752), 160, 0, UchanHR1);
	/* Moving S83_Mul_scale (1/1), size 40 from DefaultRam at 172376 to (size 40) L2 at 168640 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172376), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43008), 40, 0, UchanHR2);
	/* Moving S83_Mul_shift (1/1), size 40 from DefaultRam at 172416 to (size 40) L2 at 168680 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172416), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43048), 40, 0, UchanHR3);
	/* Moving S83_Infos (1/1), size 20 from DefaultRam at 173808 to (size 20) L2 at 168768 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173808), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43136), 20, 0, UchanHR4);
	/* Moving Conv_52_weights (1/1), size 1152 from DefaultRam at 156288 to (size 1152) L2 at 167232 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 156288), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 41600), 1152, 0, UchanHR5);
	/* Moving Constant_model_31_conv_bias (1/1), size 96 from DefaultRam at 169920 to (size 96) L2 at 168544 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169920), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 42912), 96, 0, UchanHR6);
	/* Moving S87_Mul_scale (1/1), size 24 from DefaultRam at 173272 to (size 24) L2 at 168720 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173272), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43088), 24, 0, UchanHR7);
	/* Moving S87_Mul_shift (1/1), size 24 from DefaultRam at 173296 to (size 24) L2 at 168744 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173296), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43112), 24, 0, UchanHR8);
	/* Moving S87_Infos (1/1), size 20 from DefaultRam at 173828 to (size 20) L2 at 168788 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173828), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43156), 20, 0, UchanHR9);
	AT_GraphPerf[39] = gap_cl_readhwtimer();
	S80_Concat_49(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+64000)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)) /* Out */
	);
	AT_GraphPerf[39] = gap_cl_readhwtimer() - AT_GraphPerf[39];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_50_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_30_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S83_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S83_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S83_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[40] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[40] - Start_IO;
	S83_Conv_50_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+38400)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+42752)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+43008)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+43048)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+43136)) /* Infos */
	);
	AT_GraphPerf[40] = gap_cl_readhwtimer() - AT_GraphPerf[40];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_52_weights using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of Constant_model_31_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S87_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S87_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S87_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[41] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[41] - Start_IO;
	S87_Conv_52_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+41600)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+42912)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+43088)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+43112)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+43156)) /* Infos */
	);
	AT_GraphPerf[41] = gap_cl_readhwtimer() - AT_GraphPerf[41];
	AT_GraphPerf[42] = gap_cl_readhwtimer();
	S88_Conv_52_fusion_trans_out0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+43520)) /* Out */
	);
	AT_GraphPerf[42] = gap_cl_readhwtimer() - AT_GraphPerf[42];
	AT_GraphPerf[43] = gap_cl_readhwtimer();
	S89_Resize_55(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+43520)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)) /* Out */
	);
	AT_GraphPerf[43] = gap_cl_readhwtimer() - AT_GraphPerf[43];
	/* Moving S84_Infos (1/1), size 8 from DefaultRam at 174760 to (size 8) L2 at 169152 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174760), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 43520), 8, 0, UchanHR0);
	AT_GraphPerf[44] = gap_cl_readhwtimer();
	S90_Resize_55_trans(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+122880)) /* Out */
	);
	AT_GraphPerf[44] = gap_cl_readhwtimer() - AT_GraphPerf[44];
	/* Moving Conv_56_weights (1/1), size 1152 from DefaultRam at 157440 to (size 1152) L2 at 156352 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 157440), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 30720), 1152, 0, UchanHR1);
	/* Moving Constant_model_33_conv_bias (1/1), size 96 from DefaultRam at 170016 to (size 96) L2 at 157504 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170016), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 31872), 96, 0, UchanHR2);
	/* Moving S93_Mul_scale (1/1), size 24 from DefaultRam at 173320 to (size 24) L2 at 157600 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173320), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 31968), 24, 0, UchanHR3);
	/* Moving S93_Mul_shift (1/1), size 24 from DefaultRam at 173344 to (size 24) L2 at 157624 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173344), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 31992), 24, 0, UchanHR4);
	/* Moving S93_Infos (1/1), size 20 from DefaultRam at 173848 to (size 20) L2 at 157648 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173848), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 32016), 20, 0, UchanHR5);
	/* Moving Constant_model_35_conv_bias (1/1), size 192 from DefaultRam at 165536 to (size 192) L2 at 158656 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 165536), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 33024), 192, 0, UchanHR6);
	/* Moving S97_Mul_scale (1/1), size 48 from DefaultRam at 171032 to (size 48) L2 at 158848 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171032), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 33216), 48, 0, UchanHR7);
	/* Moving S97_Mul_shift (1/1), size 48 from DefaultRam at 171080 to (size 48) L2 at 158896 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171080), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 33264), 48, 0, UchanHR8);
	/* Moving S97_Infos (1/1), size 20 from DefaultRam at 173868 to (size 20) L2 at 158944 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173868), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 33312), 20, 0, UchanHR9);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S84_Infos using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	AT_GraphPerf[45] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[45] - Start_IO;
	S84_Conv_50_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+307200)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+43520)) /* Infos */
	);
	AT_GraphPerf[45] = gap_cl_readhwtimer() - AT_GraphPerf[45];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_56_weights using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of Constant_model_33_conv_bias using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S93_Mul_scale using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S93_Mul_shift using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	/* Waiting completion of transfer of S93_Infos using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	AT_GraphPerf[46] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[46] - Start_IO;
	S93_Conv_56_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+204800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+30720)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+31872)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+31968)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+31992)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+32016)) /* Infos */
	);
	AT_GraphPerf[46] = gap_cl_readhwtimer() - AT_GraphPerf[46];
	/* Moving Conv_59_weights (1/1), size 2304 from DefaultRam at 139392 to (size 2304) L2 at 156352 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 139392), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 30720), 2304, 0, UchanHR0);
	AT_GraphPerf[47] = gap_cl_readhwtimer();
	S94_Concat_58(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+122880)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+61440)) /* Out */
	);
	AT_GraphPerf[47] = gap_cl_readhwtimer() - AT_GraphPerf[47];
	/* Moving Conv_61_weights (1/1), size 2304 from DefaultRam at 141696 to (size 2304) L2 at 248512 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 141696), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 122880), 2304, 0, UchanHR1);
	/* Moving Constant_model_36_conv_bias (1/1), size 192 from DefaultRam at 165728 to (size 192) L2 at 250816 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 165728), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 125184), 192, 0, UchanHR2);
	/* Moving S100_Mul_scale (1/1), size 48 from DefaultRam at 171128 to (size 48) L2 at 251008 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171128), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 125376), 48, 0, UchanHR3);
	/* Moving S100_Mul_shift (1/1), size 48 from DefaultRam at 171176 to (size 48) L2 at 251056 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171176), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 125424), 48, 0, UchanHR4);
	/* Moving S100_Infos (1/1), size 20 from DefaultRam at 173888 to (size 20) L2 at 251104 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173888), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 125472), 20, 0, UchanHR5);
	/* Moving S101_Infos (1/1), size 8 from DefaultRam at 174768 to (size 8) L2 at 269556 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174768), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 143924), 8, 0, UchanHR10);
	/* Moving Constant_model_37_conv_bias (1/1), size 192 from DefaultRam at 165920 to (size 192) L2 at 269248 using event 11 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 165920), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 143616), 192, 0, UchanHR11);
	/* Moving S104_Mul_scale (1/1), size 48 from DefaultRam at 171224 to (size 48) L2 at 269440 using event 12 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171224), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 143808), 48, 0, UchanHR12);
	/* Moving S104_Mul_shift (1/1), size 48 from DefaultRam at 171272 to (size 48) L2 at 269488 using event 13 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171272), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 143856), 48, 0, UchanHR13);
	/* Moving S104_Infos (1/1), size 20 from DefaultRam at 173908 to (size 20) L2 at 269536 using event 14 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173908), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 143904), 20, 0, UchanHR14);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_59_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_35_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S97_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S97_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S97_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[48] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[48] - Start_IO;
	S97_Conv_59_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+61440)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+30720)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+33024)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+320000)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+33216)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+33264)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+33312)) /* Infos */
	);
	AT_GraphPerf[48] = gap_cl_readhwtimer() - AT_GraphPerf[48];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_61_weights using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of Constant_model_36_conv_bias using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S100_Mul_scale using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S100_Mul_shift using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	/* Waiting completion of transfer of S100_Infos using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	AT_GraphPerf[49] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[49] - Start_IO;
	S100_Conv_61_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+61440)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+122880)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+125184)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+125376)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+125424)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+125472)) /* Infos */
	);
	AT_GraphPerf[49] = gap_cl_readhwtimer() - AT_GraphPerf[49];
	/* Moving Conv_68_weights (1/1), size 9216 from DefaultRam at 63360 to (size 9216) L2 at 629952 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 63360), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 504320), 9216, 0, UchanHR0);
	/* Moving Constant_model_40_conv_bias (1/1), size 192 from DefaultRam at 166304 to (size 192) L2 at 639168 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166304), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 513536), 192, 0, UchanHR1);
	/* Moving S112_Mul_scale (1/1), size 48 from DefaultRam at 171416 to (size 48) L2 at 639360 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171416), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 513728), 48, 0, UchanHR2);
	/* Moving S112_Mul_shift (1/1), size 48 from DefaultRam at 171464 to (size 48) L2 at 639408 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171464), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 513776), 48, 0, UchanHR3);
	/* Moving S112_Infos (1/1), size 20 from DefaultRam at 173948 to (size 20) L2 at 639456 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173948), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 513824), 20, 0, UchanHR4);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S101_Infos using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	AT_GraphPerf[50] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[50] - Start_IO;
	S101_Conv_61_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+381440)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+143924)) /* Infos */
	);
	AT_GraphPerf[50] = gap_cl_readhwtimer() - AT_GraphPerf[50];
	/* Moving S105_Infos (1/1), size 8 from DefaultRam at 174776 to (size 8) L2 at 269556 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174776), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 143924), 8, 0, UchanHR5);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_37_conv_bias using event 11 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR11);
	/* Waiting completion of transfer of S104_Mul_scale using event 12 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR12);
	/* Waiting completion of transfer of S104_Mul_shift using event 13 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR13);
	/* Waiting completion of transfer of S104_Infos using event 14 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR14);
	AT_GraphPerf[51] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[51] - Start_IO;
	S104_Conv_63_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+43424)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+143616)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+61440)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+143808)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+143856)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+143904)) /* Infos */
	);
	AT_GraphPerf[51] = gap_cl_readhwtimer() - AT_GraphPerf[51];
	/* Moving Constant_model_38_conv_bias (1/1), size 192 from DefaultRam at 166112 to (size 192) L2 at 146368 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166112), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 20736), 192, 0, UchanHR6);
	/* Moving S108_Mul_scale (1/1), size 48 from DefaultRam at 171320 to (size 48) L2 at 146560 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171320), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 20928), 48, 0, UchanHR7);
	/* Moving S108_Mul_shift (1/1), size 48 from DefaultRam at 171368 to (size 48) L2 at 146608 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171368), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 20976), 48, 0, UchanHR8);
	/* Moving S108_Infos (1/1), size 20 from DefaultRam at 173928 to (size 20) L2 at 146656 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173928), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 21024), 20, 0, UchanHR9);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S105_Infos using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	AT_GraphPerf[52] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[52] - Start_IO;
	S105_Conv_63_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+61440)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+442880)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+143924)) /* Infos */
	);
	AT_GraphPerf[52] = gap_cl_readhwtimer() - AT_GraphPerf[52];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_38_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S108_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S108_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S108_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[53] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[53] - Start_IO;
	S108_Conv_65_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+61440)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+64160)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+20736)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+245760)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+20928)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+20976)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+21024)) /* Infos */
	);
	AT_GraphPerf[53] = gap_cl_readhwtimer() - AT_GraphPerf[53];
	AT_GraphPerf[54] = gap_cl_readhwtimer();
	S109_Concat_67(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+245760)), /* In1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+442880)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+381440)), /* In3 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+320000)), /* In4 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)) /* Out */
	);
	AT_GraphPerf[54] = gap_cl_readhwtimer() - AT_GraphPerf[54];
	/* Moving Conv_70_weights (1/1), size 17280 from DefaultRam at 0 to (size 17280) L2 at 445632 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 0), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 320000), 17280, 0, UchanHR5);
	/* Moving Constant_model_41_conv_bias (1/1), size 160 from DefaultRam at 168288 to (size 160) L2 at 462912 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 168288), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 337280), 160, 0, UchanHR6);
	/* Moving S115_Mul_scale (1/1), size 40 from DefaultRam at 172456 to (size 40) L2 at 463072 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172456), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 337440), 40, 0, UchanHR7);
	/* Moving S115_Mul_shift (1/1), size 40 from DefaultRam at 172496 to (size 40) L2 at 463112 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172496), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 337480), 40, 0, UchanHR8);
	/* Moving S115_Infos (1/1), size 20 from DefaultRam at 173968 to (size 20) L2 at 463152 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173968), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 337520), 20, 0, UchanHR9);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_68_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_40_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S112_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S112_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S112_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[55] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[55] - Start_IO;
	S112_Conv_68_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+504320)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+513536)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+245760)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+513728)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+513776)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+513824)) /* Infos */
	);
	AT_GraphPerf[55] = gap_cl_readhwtimer() - AT_GraphPerf[55];
	/* Moving Conv_73_weights (1/1), size 2560 from DefaultRam at 134272 to (size 2560) L2 at 164032 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 134272), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38400), 2560, 0, UchanHR0);
	/* Moving Constant_model_43_conv_bias (1/1), size 128 from DefaultRam at 169088 to (size 128) L2 at 166592 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169088), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 40960), 128, 0, UchanHR1);
	/* Moving S119_Mul_scale (1/1), size 32 from DefaultRam at 172856 to (size 32) L2 at 166848 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172856), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 41216), 32, 0, UchanHR2);
	/* Moving S119_Mul_shift (1/1), size 32 from DefaultRam at 172888 to (size 32) L2 at 166880 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172888), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 41248), 32, 0, UchanHR3);
	/* Moving S119_Infos (1/1), size 20 from DefaultRam at 173988 to (size 20) L2 at 166976 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173988), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 41344), 20, 0, UchanHR4);
	/* Moving Constant_model_44_conv_bias (1/1), size 128 from DefaultRam at 169216 to (size 128) L2 at 166720 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169216), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 41088), 128, 0, UchanHR10);
	/* Moving S122_Mul_scale (1/1), size 32 from DefaultRam at 172920 to (size 32) L2 at 166912 using event 11 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172920), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 41280), 32, 0, UchanHR11);
	/* Moving S122_Mul_shift (1/1), size 32 from DefaultRam at 172952 to (size 32) L2 at 166944 using event 12 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172952), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 41312), 32, 0, UchanHR12);
	/* Moving S122_Infos (1/1), size 20 from DefaultRam at 174008 to (size 20) L2 at 166996 using event 13 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174008), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 41364), 20, 0, UchanHR13);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_70_weights using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of Constant_model_41_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S115_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S115_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S115_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[56] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[56] - Start_IO;
	S115_Conv_70_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+245760)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+320000)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+337280)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+337440)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+337480)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+337520)) /* Infos */
	);
	AT_GraphPerf[56] = gap_cl_readhwtimer() - AT_GraphPerf[56];
	AT_GraphPerf[57] = gap_cl_readhwtimer();
	S116_Concat_72(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+307200)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)) /* Out */
	);
	AT_GraphPerf[57] = gap_cl_readhwtimer() - AT_GraphPerf[57];
	/* Moving Conv_75_weights (1/1), size 2560 from DefaultRam at 136832 to (size 2560) L2 at 135872 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 136832), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 10240), 2560, 0, UchanHR5);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_73_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_43_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S119_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S119_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S119_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[58] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[58] - Start_IO;
	S119_Conv_73_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+38400)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+40960)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+41216)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+41248)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+41344)) /* Infos */
	);
	AT_GraphPerf[58] = gap_cl_readhwtimer() - AT_GraphPerf[58];
	/* Moving S123_Infos (1/1), size 8 from DefaultRam at 174784 to (size 8) L2 at 164032 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174784), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 38400), 8, 0, UchanHR0);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_75_weights using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of Constant_model_44_conv_bias using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	/* Waiting completion of transfer of S122_Mul_scale using event 11 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR11);
	/* Waiting completion of transfer of S122_Mul_shift using event 12 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR12);
	/* Waiting completion of transfer of S122_Infos using event 13 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR13);
	AT_GraphPerf[59] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[59] - Start_IO;
	S122_Conv_75_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+12800)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+10240)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+41088)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+41280)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+41312)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+41364)) /* Infos */
	);
	AT_GraphPerf[59] = gap_cl_readhwtimer() - AT_GraphPerf[59];
	/* Moving Constant_model_45_conv_bias (1/1), size 128 from DefaultRam at 169344 to (size 128) L2 at 146112 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169344), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 20480), 128, 0, UchanHR1);
	/* Moving S126_Mul_scale (1/1), size 32 from DefaultRam at 172984 to (size 32) L2 at 146240 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 172984), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 20608), 32, 0, UchanHR2);
	/* Moving S126_Mul_shift (1/1), size 32 from DefaultRam at 173016 to (size 32) L2 at 146272 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173016), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 20640), 32, 0, UchanHR3);
	/* Moving S126_Infos (1/1), size 20 from DefaultRam at 174028 to (size 20) L2 at 146304 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174028), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 20672), 20, 0, UchanHR4);
	/* Moving S127_Infos (1/1), size 8 from DefaultRam at 174792 to (size 8) L2 at 155540 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174792), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 29908), 8, 0, UchanHR5);
	/* Moving Constant_model_46_conv_bias (1/1), size 128 from DefaultRam at 169472 to (size 128) L2 at 155328 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169472), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 29696), 128, 0, UchanHR6);
	/* Moving S130_Mul_scale (1/1), size 32 from DefaultRam at 173048 to (size 32) L2 at 155456 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173048), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 29824), 32, 0, UchanHR7);
	/* Moving S130_Mul_shift (1/1), size 32 from DefaultRam at 173080 to (size 32) L2 at 155488 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173080), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 29856), 32, 0, UchanHR8);
	/* Moving S130_Infos (1/1), size 20 from DefaultRam at 174048 to (size 20) L2 at 155520 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174048), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 29888), 20, 0, UchanHR9);
	/* Moving Conv_82_weights (1/1), size 4096 from DefaultRam at 120448 to (size 4096) L2 at 207552 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 120448), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 81920), 4096, 0, UchanHR10);
	/* Moving Constant_model_48_conv_bias (1/1), size 128 from DefaultRam at 169600 to (size 128) L2 at 211648 using event 11 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 169600), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 86016), 128, 0, UchanHR11);
	/* Moving S134_Mul_scale (1/1), size 32 from DefaultRam at 173112 to (size 32) L2 at 211776 using event 12 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173112), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 86144), 32, 0, UchanHR12);
	/* Moving S134_Mul_shift (1/1), size 32 from DefaultRam at 173144 to (size 32) L2 at 211808 using event 13 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173144), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 86176), 32, 0, UchanHR13);
	/* Moving S134_Infos (1/1), size 20 from DefaultRam at 174068 to (size 20) L2 at 211840 using event 14 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174068), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 86208), 20, 0, UchanHR14);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S123_Infos using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	AT_GraphPerf[60] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[60] - Start_IO;
	S123_Conv_75_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+61440)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+38400)) /* Infos */
	);
	AT_GraphPerf[60] = gap_cl_readhwtimer() - AT_GraphPerf[60];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_45_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S126_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S126_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S126_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[61] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[61] - Start_IO;
	S126_Conv_77_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+0)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+20480)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+10240)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+20608)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+20640)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+20672)) /* Infos */
	);
	AT_GraphPerf[61] = gap_cl_readhwtimer() - AT_GraphPerf[61];
	/* Moving Conv_79_weights (1/1), size 9216 from DefaultRam at 72576 to (size 9216) L2 at 146112 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 72576), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 20480), 9216, 0, UchanHR0);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S127_Infos using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	AT_GraphPerf[62] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[62] - Start_IO;
	S127_Conv_77_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+10240)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+71680)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+29908)) /* Infos */
	);
	AT_GraphPerf[62] = gap_cl_readhwtimer() - AT_GraphPerf[62];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_79_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_46_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S130_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S130_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S130_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[63] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[63] - Start_IO;
	S130_Conv_79_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+10240)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+20480)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+29696)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+29824)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+29856)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+29888)) /* Infos */
	);
	AT_GraphPerf[63] = gap_cl_readhwtimer() - AT_GraphPerf[63];
	AT_GraphPerf[64] = gap_cl_readhwtimer();
	S131_Concat_81(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+71680)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+61440)), /* In3 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* In4 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+10240)) /* Out */
	);
	AT_GraphPerf[64] = gap_cl_readhwtimer() - AT_GraphPerf[64];
	/* Moving Conv_84_weights (1/1), size 6912 from DefaultRam at 95616 to (size 6912) L2 at 127552 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 95616), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 1920), 6912, 0, UchanHR0);
	/* Moving Constant_model_49_conv_bias (1/1), size 96 from DefaultRam at 170112 to (size 96) L2 at 134976 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170112), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9344), 96, 0, UchanHR1);
	/* Moving S137_Mul_scale (1/1), size 24 from DefaultRam at 173368 to (size 24) L2 at 135136 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173368), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9504), 24, 0, UchanHR2);
	/* Moving S137_Mul_shift (1/1), size 24 from DefaultRam at 173392 to (size 24) L2 at 135160 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173392), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9528), 24, 0, UchanHR3);
	/* Moving S137_Infos (1/1), size 20 from DefaultRam at 174088 to (size 20) L2 at 135184 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174088), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9552), 20, 0, UchanHR4);
	/* Moving Conv_86_weights (1/1), size 512 from DefaultRam at 164256 to (size 512) L2 at 134464 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 164256), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 8832), 512, 0, UchanHR5);
	/* Moving Constant_model_50_conv_bias (1/1), size 64 from DefaultRam at 170520 to (size 64) L2 at 135072 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170520), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9440), 64, 0, UchanHR6);
	/* Moving S140_Mul_scale (1/1), size 16 from DefaultRam at 174512 to (size 16) L2 at 135224 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174512), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9592), 16, 0, UchanHR7);
	/* Moving S140_Mul_shift (1/1), size 16 from DefaultRam at 174528 to (size 16) L2 at 135240 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174528), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9608), 16, 0, UchanHR8);
	/* Moving S140_Infos (1/1), size 20 from DefaultRam at 174108 to (size 20) L2 at 135204 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174108), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9572), 20, 0, UchanHR9);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_82_weights using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	/* Waiting completion of transfer of Constant_model_48_conv_bias using event 11 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR11);
	/* Waiting completion of transfer of S134_Mul_scale using event 12 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR12);
	/* Waiting completion of transfer of S134_Mul_shift using event 13 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR13);
	/* Waiting completion of transfer of S134_Infos using event 14 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR14);
	AT_GraphPerf[65] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[65] - Start_IO;
	S134_Conv_82_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+10240)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+81920)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+86016)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+86144)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+86176)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+86208)) /* Infos */
	);
	AT_GraphPerf[65] = gap_cl_readhwtimer() - AT_GraphPerf[65];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_84_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_49_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S137_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S137_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S137_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[66] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[66] - Start_IO;
	S137_Conv_84_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+1920)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+9344)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+9504)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+9528)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+9552)) /* Infos */
	);
	AT_GraphPerf[66] = gap_cl_readhwtimer() - AT_GraphPerf[66];
	/* Moving Conv_88_weights (1/1), size 512 from DefaultRam at 164768 to (size 512) L2 at 128832 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 164768), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3200), 512, 0, UchanHR0);
	/* Moving Constant_model_51_conv_bias (1/1), size 64 from DefaultRam at 170584 to (size 64) L2 at 129344 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170584), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3712), 64, 0, UchanHR1);
	/* Moving S143_Mul_scale (1/1), size 16 from DefaultRam at 174544 to (size 16) L2 at 129428 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174544), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3796), 16, 0, UchanHR2);
	/* Moving S143_Mul_shift (1/1), size 16 from DefaultRam at 174560 to (size 16) L2 at 129444 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174560), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3812), 16, 0, UchanHR3);
	/* Moving S143_Infos (1/1), size 20 from DefaultRam at 174128 to (size 20) L2 at 129408 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174128), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3776), 20, 0, UchanHR4);
	/* Moving S144_Infos (1/1), size 8 from DefaultRam at 174800 to (size 8) L2 at 131136 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174800), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 5504), 8, 0, UchanHR10);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_86_weights using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of Constant_model_50_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S140_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S140_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S140_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[67] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[67] - Start_IO;
	S140_Conv_86_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+8832)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+9440)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+6400)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+9592)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+9608)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+9572)) /* Infos */
	);
	AT_GraphPerf[67] = gap_cl_readhwtimer() - AT_GraphPerf[67];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_88_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_51_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S143_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S143_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S143_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[68] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[68] - Start_IO;
	S143_Conv_88_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+3200)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+3712)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+1920)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+3796)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+3812)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+3776)) /* Infos */
	);
	AT_GraphPerf[68] = gap_cl_readhwtimer() - AT_GraphPerf[68];
	/* Moving Conv_90_weights (1/1), size 2304 from DefaultRam at 144000 to (size 2304) L2 at 128832 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 144000), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3200), 2304, 0, UchanHR0);
	/* Moving Constant_model_52_conv_bias (1/1), size 64 from DefaultRam at 170648 to (size 64) L2 at 126912 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170648), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 1280), 64, 0, UchanHR1);
	/* Moving S147_Mul_scale (1/1), size 16 from DefaultRam at 174576 to (size 16) L2 at 126996 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174576), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 1364), 16, 0, UchanHR2);
	/* Moving S147_Mul_shift (1/1), size 16 from DefaultRam at 174592 to (size 16) L2 at 127012 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174592), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 1380), 16, 0, UchanHR3);
	/* Moving S147_Infos (1/1), size 20 from DefaultRam at 174148 to (size 20) L2 at 126976 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174148), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 1344), 20, 0, UchanHR4);
	/* Moving Conv_95_weights (1/1), size 1024 from DefaultRam at 161792 to (size 1024) L2 at 135872 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 161792), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 10240), 1024, 0, UchanHR5);
	/* Moving Constant_model_55_conv_bias (1/1), size 64 from DefaultRam at 170776 to (size 64) L2 at 136896 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170776), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 11264), 64, 0, UchanHR6);
	/* Moving S155_Mul_scale (1/1), size 16 from DefaultRam at 174640 to (size 16) L2 at 136980 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174640), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 11348), 16, 0, UchanHR7);
	/* Moving S155_Mul_shift (1/1), size 16 from DefaultRam at 174656 to (size 16) L2 at 136996 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174656), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 11364), 16, 0, UchanHR8);
	/* Moving S155_Infos (1/1), size 20 from DefaultRam at 174188 to (size 20) L2 at 136960 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174188), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 11328), 20, 0, UchanHR9);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S144_Infos using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	AT_GraphPerf[69] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[69] - Start_IO;
	S144_Conv_88_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+1920)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+7680)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+5504)) /* Infos */
	);
	AT_GraphPerf[69] = gap_cl_readhwtimer() - AT_GraphPerf[69];
	/* Moving S148_Infos (1/1), size 8 from DefaultRam at 174808 to (size 8) L2 at 131136 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174808), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 5504), 8, 0, UchanHR10);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_90_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_52_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S147_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S147_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S147_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[70] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[70] - Start_IO;
	S147_Conv_90_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+1920)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+3200)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+1280)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+1364)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+1380)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+1344)) /* Infos */
	);
	AT_GraphPerf[70] = gap_cl_readhwtimer() - AT_GraphPerf[70];
	/* Moving Conv_92_weights (1/1), size 2304 from DefaultRam at 146304 to (size 2304) L2 at 126912 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 146304), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 1280), 2304, 0, UchanHR0);
	/* Moving Constant_model_53_conv_bias (1/1), size 64 from DefaultRam at 170712 to (size 64) L2 at 129216 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170712), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3584), 64, 0, UchanHR1);
	/* Moving S151_Mul_scale (1/1), size 16 from DefaultRam at 174608 to (size 16) L2 at 129300 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174608), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3668), 16, 0, UchanHR2);
	/* Moving S151_Mul_shift (1/1), size 16 from DefaultRam at 174624 to (size 16) L2 at 129316 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174624), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3684), 16, 0, UchanHR3);
	/* Moving S151_Infos (1/1), size 20 from DefaultRam at 174168 to (size 20) L2 at 129280 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174168), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3648), 20, 0, UchanHR4);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of S148_Infos using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	AT_GraphPerf[71] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[71] - Start_IO;
	S148_Conv_90_fusion_qout0(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+8960)), /* Out */
		((signed char * __restrict__) (best_L2_Memory_Dyn+5504)) /* Infos */
	);
	AT_GraphPerf[71] = gap_cl_readhwtimer() - AT_GraphPerf[71];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_92_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_53_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S151_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S151_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S151_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[72] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[72] - Start_IO;
	S151_Conv_92_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+1280)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+3584)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+5120)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+3668)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+3684)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+3648)) /* Infos */
	);
	AT_GraphPerf[72] = gap_cl_readhwtimer() - AT_GraphPerf[72];
	/* Moving Conv_99_weights (1/1), size 13824 from DefaultRam at 31104 to (size 13824) L2 at 140992 using event 0 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 31104), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 15360), 13824, 0, UchanHR0);
	/* Moving Constant_model_57_conv_bias (1/1), size 192 from DefaultRam at 166496 to (size 192) L2 at 154816 using event 1 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 166496), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 29184), 192, 0, UchanHR1);
	/* Moving S161_Mul_scale (1/1), size 48 from DefaultRam at 171512 to (size 48) L2 at 155008 using event 2 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171512), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 29376), 48, 0, UchanHR2);
	/* Moving S161_Mul_shift (1/1), size 48 from DefaultRam at 171560 to (size 48) L2 at 155056 using event 3 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171560), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 29424), 48, 0, UchanHR3);
	/* Moving S161_Infos (1/1), size 20 from DefaultRam at 174228 to (size 20) L2 at 155104 using event 4 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174228), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 29472), 20, 0, UchanHR4);
	AT_GraphPerf[73] = gap_cl_readhwtimer();
	S152_Concat_94(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+5120)), /* In1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+8960)), /* In2 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+7680)), /* In3 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+6400)), /* In4 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)) /* Out */
	);
	AT_GraphPerf[73] = gap_cl_readhwtimer() - AT_GraphPerf[73];
	/* Moving Conv_101_weights (1/1), size 3456 from DefaultRam at 124544 to (size 3456) L2 at 132032 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 124544), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 6400), 3456, 0, UchanHR10);
	/* Moving Constant_model_58_conv_bias (1/1), size 96 from DefaultRam at 170208 to (size 96) L2 at 135488 using event 11 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170208), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9856), 96, 0, UchanHR11);
	/* Moving S164_Mul_scale (1/1), size 24 from DefaultRam at 173416 to (size 24) L2 at 135584 using event 12 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173416), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9952), 24, 0, UchanHR12);
	/* Moving S164_Mul_shift (1/1), size 24 from DefaultRam at 173440 to (size 24) L2 at 135608 using event 13 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173440), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 9976), 24, 0, UchanHR13);
	/* Moving S164_Infos (1/1), size 20 from DefaultRam at 174248 to (size 20) L2 at 135632 using event 14 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174248), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 10000), 20, 0, UchanHR14);
	/* Moving Constant_model_59_ia_1_implicit (1/1), size 48 from DefaultRam at 171608 to (size 48) L2 at 157288 using event 15 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 171608), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 31656), 48, 0, UchanHR15);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_95_weights using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of Constant_model_55_conv_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S155_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S155_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S155_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[74] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[74] - Start_IO;
	S155_Conv_95_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+10240)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+11264)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+5120)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+11348)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+11364)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+11328)) /* Infos */
	);
	AT_GraphPerf[74] = gap_cl_readhwtimer() - AT_GraphPerf[74];
	/* Moving Conv_109_weights (1/1), size 864 from DefaultRam at 162816 to (size 864) L2 at 156352 using event 5 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 162816), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 30720), 864, 0, UchanHR5);
	/* Moving Constant_model_59_m_1_bias (1/1), size 72 from DefaultRam at 170376 to (size 72) L2 at 157216 using event 6 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170376), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 31584), 72, 0, UchanHR6);
	/* Moving S178_Mul_scale (1/1), size 18 from DefaultRam at 174328 to (size 18) L2 at 157336 using event 7 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174328), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 31704), 18, 0, UchanHR7);
	/* Moving S178_Mul_shift (1/1), size 18 from DefaultRam at 174348 to (size 18) L2 at 157356 using event 8 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174348), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 31724), 18, 0, UchanHR8);
	/* Moving S178_Infos (1/1), size 20 from DefaultRam at 174368 to (size 20) L2 at 157376 using event 9 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174368), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 31744), 20, 0, UchanHR9);
	/* Moving Constant_model_59_ia_2_implicit (1/1), size 24 from DefaultRam at 173464 to (size 24) L2 at 130120 using event 16 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 173464), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4488), 24, 0, UchanHR16);
	/* Moving Conv_114_weights (1/1), size 576 from DefaultRam at 163680 to (size 576) L2 at 129472 using event 17 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 163680), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 3840), 576, 0, UchanHR17);
	/* Moving Constant_model_59_m_2_bias (1/1), size 72 from DefaultRam at 170448 to (size 72) L2 at 130048 using event 18 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170448), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4416), 72, 0, UchanHR18);
	/* Moving S186_Mul_scale (1/1), size 18 from DefaultRam at 174388 to (size 18) L2 at 130144 using event 19 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174388), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4512), 18, 0, UchanHR19);
	/* Moving S186_Mul_shift (1/1), size 18 from DefaultRam at 174408 to (size 18) L2 at 130164 using event 20 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174408), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4532), 18, 0, UchanHR20);
	/* Moving S186_Infos (1/1), size 20 from DefaultRam at 174428 to (size 20) L2 at 130184 using event 21 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174428), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 4552), 20, 0, UchanHR21);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_101_weights using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	/* Waiting completion of transfer of Constant_model_58_conv_bias using event 11 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR11);
	/* Waiting completion of transfer of S164_Mul_scale using event 12 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR12);
	/* Waiting completion of transfer of S164_Mul_shift using event 13 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR13);
	/* Waiting completion of transfer of S164_Infos using event 14 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR14);
	AT_GraphPerf[75] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[75] - Start_IO;
	S164_Conv_101_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+5120)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+6400)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+9856)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+1920)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+9952)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+9976)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+10000)) /* Infos */
	);
	AT_GraphPerf[75] = gap_cl_readhwtimer() - AT_GraphPerf[75];
	/* Moving Constant_model_56_conv_bias (1/1), size 256 from DefaultRam at 165280 to (size 256) L2 at 235200 using event 10 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 165280), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 109568), 256, 0, UchanHR10);
	/* Moving S158_Mul_scale (1/1), size 64 from DefaultRam at 170840 to (size 64) L2 at 235456 using event 11 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170840), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 109824), 64, 0, UchanHR11);
	/* Moving S158_Mul_shift (1/1), size 64 from DefaultRam at 170904 to (size 64) L2 at 235520 using event 12 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170904), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 109888), 64, 0, UchanHR12);
	/* Moving S158_Infos (1/1), size 20 from DefaultRam at 174208 to (size 20) L2 at 235584 using event 13 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174208), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 109952), 20, 0, UchanHR13);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_59_ia_2_implicit using event 16 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR16);
	AT_GraphPerf[76] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[76] - Start_IO;
	S182_expr_2(
		((signed char * __restrict__) (best_L2_Memory_Dyn+4488)), /* expr_2_in_0 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+1920)), /* expr_2_in_1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)) /* expr_2_out_0 */
	);
	AT_GraphPerf[76] = gap_cl_readhwtimer() - AT_GraphPerf[76];
	/* Moving Constant_model_59_ia_0_implicit (1/1), size 64 from DefaultRam at 170968 to (size 64) L2 at 290696 using event 14 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170968), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 165064), 64, 0, UchanHR14);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_114_weights using event 17 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR17);
	/* Waiting completion of transfer of Constant_model_59_m_2_bias using event 18 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR18);
	/* Waiting completion of transfer of S186_Mul_scale using event 19 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR19);
	/* Waiting completion of transfer of S186_Mul_shift using event 20 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR20);
	/* Waiting completion of transfer of S186_Infos using event 21 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR21);
	AT_GraphPerf[77] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[77] - Start_IO;
	S186_Conv_114(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+3840)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+4416)), /* Bias */
		((unsigned char * __restrict__) Output_3), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+4512)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+4532)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+4552)) /* Infos */
	);
	AT_GraphPerf[77] = gap_cl_readhwtimer() - AT_GraphPerf[77];
	/* Moving Conv_104_weights (1/1), size 1152 from DefaultRam at 158592 to (size 1152) L2 at 289472 using event 16 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 158592), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 163840), 1152, 0, UchanHR16);
	/* Moving Constant_model_59_m_0_bias (1/1), size 72 from DefaultRam at 170304 to (size 72) L2 at 290624 using event 17 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 170304), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 164992), 72, 0, UchanHR17);
	/* Moving S170_Mul_scale (1/1), size 18 from DefaultRam at 174268 to (size 18) L2 at 290760 using event 18 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174268), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 165128), 18, 0, UchanHR18);
	/* Moving S170_Mul_shift (1/1), size 18 from DefaultRam at 174288 to (size 18) L2 at 290780 using event 19 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174288), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 165148), 18, 0, UchanHR19);
	/* Moving S170_Infos (1/1), size 20 from DefaultRam at 174308 to (size 20) L2 at 290800 using event 20 */
	AT_DEFAULTRAM_CL_COPY(&DefaultRam, ((AT_DEFAULTRAM_EXT_ADDR_TYPE) best_L3_Memory + 174308), ((AT_DEFAULTRAM_INT_ADDR_TYPE) best_L2_Memory_Dyn + 165168), 20, 0, UchanHR20);
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_99_weights using event 0 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR0);
	/* Waiting completion of transfer of Constant_model_57_conv_bias using event 1 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR1);
	/* Waiting completion of transfer of S161_Mul_scale using event 2 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR2);
	/* Waiting completion of transfer of S161_Mul_shift using event 3 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR3);
	/* Waiting completion of transfer of S161_Infos using event 4 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR4);
	AT_GraphPerf[78] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[78] - Start_IO;
	S161_Conv_99_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+51200)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+15360)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+29184)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+29376)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+29424)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+29472)) /* Infos */
	);
	AT_GraphPerf[78] = gap_cl_readhwtimer() - AT_GraphPerf[78];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_59_ia_1_implicit using event 15 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR15);
	AT_GraphPerf[79] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[79] - Start_IO;
	S174_expr_1(
		((signed char * __restrict__) (best_L2_Memory_Dyn+31656)), /* expr_1_in_0 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* expr_1_in_1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+15360)) /* expr_1_out_0 */
	);
	AT_GraphPerf[79] = gap_cl_readhwtimer() - AT_GraphPerf[79];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_109_weights using event 5 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR5);
	/* Waiting completion of transfer of Constant_model_59_m_1_bias using event 6 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR6);
	/* Waiting completion of transfer of S178_Mul_scale using event 7 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR7);
	/* Waiting completion of transfer of S178_Mul_shift using event 8 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR8);
	/* Waiting completion of transfer of S178_Infos using event 9 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR9);
	AT_GraphPerf[80] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[80] - Start_IO;
	S178_Conv_109(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+15360)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+30720)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+31584)), /* Bias */
		((unsigned char * __restrict__) Output_2), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+31704)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+31724)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+31744)) /* Infos */
	);
	AT_GraphPerf[80] = gap_cl_readhwtimer() - AT_GraphPerf[80];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_56_conv_bias using event 10 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR10);
	/* Waiting completion of transfer of S158_Mul_scale using event 11 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR11);
	/* Waiting completion of transfer of S158_Mul_shift using event 12 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR12);
	/* Waiting completion of transfer of S158_Infos using event 13 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR13);
	AT_GraphPerf[81] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[81] - Start_IO;
	S158_Conv_97_fusion(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+245760)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory+15776)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+109568)), /* Bias */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+109824)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+109888)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+109952)) /* Infos */
	);
	AT_GraphPerf[81] = gap_cl_readhwtimer() - AT_GraphPerf[81];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Constant_model_59_ia_0_implicit using event 14 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR14);
	AT_GraphPerf[82] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[82] - Start_IO;
	S166_expr_0(
		((signed char * __restrict__) (best_L2_Memory_Dyn+165064)), /* expr_0_in_0 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+0)), /* expr_0_in_1 */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+81920)) /* expr_0_out_0 */
	);
	AT_GraphPerf[82] = gap_cl_readhwtimer() - AT_GraphPerf[82];
	Start_IO = gap_cl_readhwtimer();
	/* Waiting completion of transfer of Conv_104_weights using event 16 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR16);
	/* Waiting completion of transfer of Constant_model_59_m_0_bias using event 17 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR17);
	/* Waiting completion of transfer of S170_Mul_scale using event 18 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR18);
	/* Waiting completion of transfer of S170_Mul_shift using event 19 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR19);
	/* Waiting completion of transfer of S170_Infos using event 20 */
	AT_DEFAULTRAM_CL_WAIT(&DefaultRam, UchanHR20);
	AT_GraphPerf[83] = gap_cl_readhwtimer();
	AT_GraphPerf[84] += AT_GraphPerf[83] - Start_IO;
	S170_Conv_104(
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+81920)), /* In */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+163840)), /* Filter */
		((signed int * __restrict__) (best_L2_Memory_Dyn+164992)), /* Bias */
		((unsigned char * __restrict__) Output_1), /* Out */
		((unsigned char * __restrict__) (best_L2_Memory_Dyn+165128)), /* Scale */
		((signed char * __restrict__) (best_L2_Memory_Dyn+165148)), /* ScaleN */
		((signed char * __restrict__) (best_L2_Memory_Dyn+165168)) /* Infos */
	);
	AT_GraphPerf[83] = gap_cl_readhwtimer() - AT_GraphPerf[83];
	AT_GraphPerf_CNN_Total = gap_cl_readhwtimer() - AT_GraphPerf_CNN_Total;
	return 0;
}
