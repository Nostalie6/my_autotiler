/*
 * Copyright (C) 2023 GreenWaves Technologies
 * All rights reserved.
 *
 * This software may be modified and distributed under the terms
 * of the BSD license.  See the LICENSE file for details.
 *
 */

#include <stdio.h>
#include <math.h>
#include "DeMosaicBasicKernels.h"


#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wextra"
#pragma GCC diagnostic ignored "-Wpointer-sign"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wswitch"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"


static inline unsigned int __attribute__((always_inline)) ChunkSize(unsigned int X)

{
	unsigned int NCore;
	unsigned int Log2Core;
	unsigned int Chunk;

	NCore = gap_ncore();
	Log2Core = gap_fl1(NCore);
	Chunk = (X>>Log2Core) + ((X&(NCore-1))!=0);
	return Chunk;
}

static inline unsigned int __attribute__((always_inline)) Mod2ChunkSize(unsigned int X)

{
	unsigned int NCore;
	unsigned int Log2Core;
	unsigned int Chunk;

	NCore = gap_ncore();
	Log2Core = gap_fl1(NCore);
	Chunk = (X>>Log2Core) + ((X&(NCore-1))!=0);
	if(Chunk%2!=0) Chunk++;
	return Chunk;
}


/*static int FirstDefinedOutput(int F, int Pad, int Stride)

{
	// k*S - (F-1)/2 >=0 => k >= (((F-1)/2) + S-1)/S

	return ((Pad+Stride-1)/Stride);
}

static int LastDefinedOutput(int DimIn, int F, int PadL, int Stride)

{
	// k*S + ((F-1)/2 - PadL + F/2) < Dim  => k < (Dim-((F-1)/2 - PadL + (F/2)) + S-1)/S

	return ((DimIn - ((F-1)/2 - PadL + (F/2)) + Stride-1)/Stride);
}


static void __attribute__ ((noinline)) KerConv3x3Stride1_Body_fps(
	signed char *__restrict__ In,
	signed char *__restrict__ Out,
	signed char *__restrict__ Filter,
	int W,
	int H,
	int Wo,
	int Wo_F,
	int Wo_L,
	int Ho,
	int Ho_F,
	int Ho_L,
	v4s Pad,
	int Norm
	)

{
	v4s C0 = *((v4s *) &Filter[0]), C1 = *((v4s *) &Filter[3]), C2 = *((v4s *) &Filter[6]);
	v4s V0, V1, V2;
	unsigned short int StrideX = 1;
	unsigned short int StrideY = 1;
	unsigned short int PadL = Pad[0], PadT = Pad[2];
	signed char *PtO1 = Out+Wo*Ho_F+Wo_F;
	C0[3]=0; C1[3]=0; C2[3]=0;

	for (unsigned int w=Wo_F; w<Wo_L; w++) {
		v4s *PtI = (v4s *) (In + (Ho_F*StrideY-PadT)*W + (w*StrideX-PadL));
		signed char *PtO = PtO1;
		V0 = *PtI; PtI = (v4s*) ((signed char *)PtI+W);
		V1 = *PtI; PtI = (v4s*) ((signed char *)PtI+W);
		for (unsigned int h=Ho_F; h<Ho_L; h++) {
			int Acc = *PtO<<Norm;
			V2 = *PtI; PtI = (v4s*) ((signed char *)PtI+W);
			Acc = gap_sumdotp4(V0, C0, Acc); Acc = gap_sumdotp4(V1, C1, Acc); Acc = gap_sumdotp4(V2, C2, Acc);
			Acc = gap_clip(AT_NORM(Acc, Norm), 7);
			V0 = V1; V1 = V2;
			*PtO = Acc; PtO+=Wo;
		}
		PtO1++;
	}
}


void KerConv3x3Stride1_fps(KerConv_fps_T *Arg)

{
	unsigned int FS=3, S=1;
	signed char * __restrict__ In = Arg->In;
	unsigned int W = Arg->W;
	unsigned int H = Arg->H;
	signed char * __restrict__ Filter = Arg->Filter;
	signed char * __restrict__ Out = Arg->Out;
	unsigned int Norm = Arg->Norm;
	v4s PadIn = Arg->Pad;
	int Wo = (Arg->UsedW-FS+PadIn[0]+PadIn[1])/S + 1;
	int Wo_F = Min(Wo, FirstDefinedOutput(FS, PadIn[0], S)), Wo_L = Max(Wo_F, LastDefinedOutput(Arg->UsedW, FS, PadIn[0], S));
	int Ho = (Arg->UsedH-FS+PadIn[2]+PadIn[3])/S + 1;
	int Ho_F = Min(Ho, FirstDefinedOutput(FS, PadIn[2], S)), Ho_L = Max(Ho_F, LastDefinedOutput(Arg->UsedH, FS, PadIn[2], S));
	unsigned int CoreId = gap_coreid();
	v4s PadOrg = PadIn;
	unsigned int Chunk, First, Last;

	
	Chunk = ChunkSize(Wo); First = Chunk*CoreId; Last = Min(First+Chunk, Wo);
	PadIn[0] *= (First==0); PadIn[1] *= (Last==Wo);
	Wo_F = Max(First, Wo_F); Wo_L = Min(Last, Wo_L);
	
	if (First<Last) {
		KerConv3x3Stride1_Body_fps(In, Out, Filter, W, H, Wo, Wo_F, Wo_L, Ho, Ho_F, Ho_L, PadOrg, Norm);
		if ((int)PadIn) KerConv3x3BorderStride1_fps(In, Out, Filter, W, H, Wo, Wo_F, Wo_L, Ho, Ho_F, Ho_L, PadIn, PadOrg, Norm);
	}
	gap_waitbarrier(0);
}
*/


void KerWB_hist_prolog_HWC(KerWB_hist_prolog_HWC_ArgT *Arg){

	unsigned int * __restrict__ r_hist  = Arg->R_hist;
	unsigned int * __restrict__ g_hist  = Arg->G_hist;
	unsigned int * __restrict__ b_hist  = Arg->B_hist;

	unsigned int CoreId = gap_coreid();
	//unsigned int ChunkCell = Mod2ChunkSize(256);
	//unsigned int First = CoreId*ChunkCell, Last  = Min(256, First+ChunkCell);

	for(int i=0;i<256;i++){
		r_hist[(CoreId*256)+i]=0;
		g_hist[(CoreId*256)+i]=0;
		b_hist[(CoreId*256)+i]=0;
	}
	
}


void KerWB_hist_HWC(KerWB_hist_HWC_ArgT* Arg){

	unsigned char * __restrict__ img   = Arg->In;
	unsigned int W                     = Arg->W;
	unsigned int H                     = Arg->H;
	unsigned int* __restrict__  r_hist = Arg->R_hist;
    unsigned int* __restrict__  g_hist = Arg->G_hist;
    unsigned int* __restrict__  b_hist = Arg->B_hist;
    
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

	for(uint32_t j=0;j<H;j++){
        for(uint32_t i=First;i<Last;i++){
            
            uint8_t r_i = img[3  *(j*W+i)];
            uint8_t g_i = img[1+3*(j*W+i)];
            uint8_t b_i = img[2+3*(j*W+i)];

            r_hist[(CoreId*256)+r_i]++;
            g_hist[(CoreId*256)+g_i]++;
            b_hist[(CoreId*256)+b_i]++;
        }
    }
    gap_waitbarrier(0);
}


void KerWB_hist_epilog_HWC(KerWB_hist_epilog_HWC_ArgT* Arg){
	unsigned int* __restrict__  r_hist = Arg->R_hist;
    unsigned int* __restrict__  g_hist = Arg->G_hist;
    unsigned int* __restrict__  b_hist = Arg->B_hist;
	unsigned char* r_bin= Arg->R_norm;
    unsigned char* g_bin= Arg->G_norm;
    unsigned char* b_bin= Arg->B_norm;
    unsigned char Percentile = Arg->Percentile;
    unsigned int IMG_W=Arg->IMG_W;
    unsigned int IMG_H=Arg->IMG_H;


    int32_t px = (int32_t)IMG_W*IMG_H;
    int32_t px_thres = (px*Percentile)/100;

    int32_t r_count=0;
    int32_t g_count=0;
    int32_t b_count=0;

    for(uint32_t j=0;j<256;j++){
    	for(uint32_t i=1;i<8;i++){
    		r_hist[j]+=r_hist[(i*256)+j];
    		g_hist[j]+=g_hist[(i*256)+j];
    		b_hist[j]+=b_hist[(i*256)+j];
    	}
    }
	
    for(int a=0;a<256;a++){
    	if(r_count<=px_thres){ r_count+=r_hist[a]; *r_bin=a;}
        if(g_count<=px_thres){ g_count+=g_hist[a]; *g_bin=a;}
        if(b_count<=px_thres){ b_count+=b_hist[a]; *b_bin=a;}
    }

}

void KerWB_norm_HWC(KerWB_norm_HWC_ArgT* Arg){

	unsigned char * __restrict__  img    = Arg->In;
    unsigned int                  W      = Arg->W;
    unsigned int                  H      = Arg->H;
    unsigned char                r_bin  = *(Arg->R_norm);
    unsigned char                g_bin  = *(Arg->G_norm);
    unsigned char                b_bin  = *(Arg->B_norm);

    unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);
	uint16_t r_value,g_value,b_value;

    for(uint32_t j=0;j<H;j++){
        for(uint32_t i=First;i<Last;i++){
            
            // R
            r_value = ((img[3  *(j*W+i)])*255)/(r_bin);
            if(r_value>255)r_value=255;
            img[3  *(j*W+i)]= (uint8_t)r_value;
            // G
            g_value = ((img[1+3  *(j*W+i)])*255)/(g_bin);
            if(g_value>255)g_value=255;
            img[1+3  *(j*W+i)]= (uint8_t)g_value;
            
            // B
            b_value = ((img[2+3  *(j*W+i)])*255)/(b_bin);
            if(b_value>255)b_value=255;
            img[2+3  *(j*W+i)]= (uint8_t)b_value;
        }
    }
}


//.................   ____ _   ___        __  .................
//.................  / ___| | | \ \      / /  .................
//................. | |   | |_| |\ \ /\ / /   .................
//................. | |___|  _  | \ V  V /    .................
//.................  \____|_| |_|  \_/\_/     .................
//.................                           .................

void KerDeMosaic_CHW_BGGR(KerDeMosaic_CHW_ArgT *Arg)

{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int W                   = Arg->W;
	unsigned int H                   = Arg->H;
	unsigned char * __restrict__ R = Arg->Out0;
	unsigned char * __restrict__ G = Arg->Out1;
	unsigned char * __restrict__ B = Arg->Out2;
	unsigned int isFirstTile = Arg->isTileFirst;
	unsigned int isLastTile = Arg->isTileLast;
	
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

	for(int j=0;j<H;j+=2){
		for(int i=First;i<Last;i+=2){
			//R
			R[(j*W+i)]      = In[j*W+i+W+1];
			R[(j*W+i+1)]    = In[j*W+i+W+1];
			R[(j*W+i+W)]    = In[j*W+i+W+1];
			R[(j*W+i+W+1)]  = In[j*W+i+W+1];

			G[(j*W+i)]      = (In[j*W+i+1]+In[j*W+i+W])>>1;
			G[(j*W+i+1)]    = (In[j*W+i+1]+In[j*W+i+W])>>1;
			G[(j*W+i+W)]    = (In[j*W+i+1]+In[j*W+i+W])>>1;
			G[(j*W+i+W+1)]  = (In[j*W+i+1]+In[j*W+i+W])>>1;

			B[(j*W+i)]      = In[j*W+i];
			B[(j*W+i+1)]    = In[j*W+i];
			B[(j*W+i+W)]    = In[j*W+i];
			B[(j*W+i+W+1)]  = In[j*W+i];
		}
	}
}

void KerDeMosaic_CHW_RGGB(KerDeMosaic_CHW_ArgT *Arg)

{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int W                   = Arg->W;
	unsigned int H                   = Arg->H;
	unsigned char * __restrict__ R = Arg->Out0;
	unsigned char * __restrict__ G = Arg->Out1;
	unsigned char * __restrict__ B = Arg->Out2;
	unsigned int isFirstTile = Arg->isTileFirst;
	unsigned int isLastTile = Arg->isTileLast;
	
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

	for(int j=0;j<H;j+=2){
		for(int i=First;i<Last;i+=2){
			//R
			R[(j*W+i)]      = In[j*W+i];
			R[(j*W+i+1)]    = In[j*W+i];
			R[(j*W+i+W)]    = In[j*W+i];
			R[(j*W+i+W+1)]  = In[j*W+i];

			G[(j*W+i)]      = (In[j*W+i+1]+In[j*W+i+W])>>1;
			G[(j*W+i+1)]    = (In[j*W+i+1]+In[j*W+i+W])>>1;
			G[(j*W+i+W)]    = (In[j*W+i+1]+In[j*W+i+W])>>1;
			G[(j*W+i+W+1)]  = (In[j*W+i+1]+In[j*W+i+W])>>1;

			B[(j*W+i)]      = In[j*W+i+W+1];
			B[(j*W+i+1)]    = In[j*W+i+W+1];
			B[(j*W+i+W)]    = In[j*W+i+W+1];
			B[(j*W+i+W+1)]  = In[j*W+i+W+1];
		}
	}
}

void KerDeMosaic_CHW_GBRG(KerDeMosaic_CHW_ArgT *Arg)

{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int W                   = Arg->W;
	unsigned int H                   = Arg->H;
	unsigned char * __restrict__ R = Arg->Out0;
	unsigned char * __restrict__ G = Arg->Out1;
	unsigned char * __restrict__ B = Arg->Out2;
	unsigned int isFirstTile = Arg->isTileFirst;
	unsigned int isLastTile = Arg->isTileLast;
	
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

	for(int j=0;j<H;j+=2){
		for(int i=First;i<Last;i+=2){
			//R
			R[(j*W+i)]      = In[j*W+i+W];
			R[(j*W+i+1)]    = In[j*W+i+W];
			R[(j*W+i+W)]    = In[j*W+i+W];
			R[(j*W+i+W+1)]  = In[j*W+i+W];

			G[(j*W+i)]      = (In[j*W+i]+In[j*W+i+W+1])>>1;
			G[(j*W+i+1)]    = (In[j*W+i]+In[j*W+i+W+1])>>1;
			G[(j*W+i+W)]    = (In[j*W+i]+In[j*W+i+W+1])>>1;
			G[(j*W+i+W+1)]  = (In[j*W+i]+In[j*W+i+W+1])>>1;

			B[(j*W+i)]      = In[j*W+i+1];
			B[(j*W+i+1)]    = In[j*W+i+1];
			B[(j*W+i+W)]    = In[j*W+i+1];
			B[(j*W+i+W+1)]  = In[j*W+i+1];
		}
	}
}

void KerDeMosaic_CHW_GRBG(KerDeMosaic_CHW_ArgT *Arg)

{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int W                   = Arg->W;
	unsigned int H                   = Arg->H;
	unsigned char * __restrict__ R = Arg->Out0;
	unsigned char * __restrict__ G = Arg->Out1;
	unsigned char * __restrict__ B = Arg->Out2;
	unsigned int isFirstTile = Arg->isTileFirst;
	unsigned int isLastTile = Arg->isTileLast;
	
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

	for(int j=0;j<H;j+=2){
		for(int i=First;i<Last;i+=2){
			//R
			R[(j*W+i)]      = In[j*W+i+1];
			R[(j*W+i+1)]    = In[j*W+i+1];
			R[(j*W+i+W)]    = In[j*W+i+1];
			R[(j*W+i+W+1)]  = In[j*W+i+1];

			G[(j*W+i)]      = (In[j*W+i]+In[j*W+i+W+1])>>1;
			G[(j*W+i+1)]    = (In[j*W+i]+In[j*W+i+W+1])>>1;
			G[(j*W+i+W)]    = (In[j*W+i]+In[j*W+i+W+1])>>1;
			G[(j*W+i+W+1)]  = (In[j*W+i]+In[j*W+i+W+1])>>1;

			B[(j*W+i)]      = In[j*W+i+W];
			B[(j*W+i+1)]    = In[j*W+i+W];
			B[(j*W+i+W)]    = In[j*W+i+W];
			B[(j*W+i+W+1)]  = In[j*W+i+W];
		}
	}
}

//.................  _   ___        ______  .................
//................. | | | \ \      / / ___| .................
//................. | |_| |\ \ /\ / | |     .................
//................. |  _  | \ V  V /| |___  .................
//................. |_| |_|  \_/\_/  \____| .................
//.................                         .................

void KerDeMosaic_HWC_BGGR(KerDeMosaic_HWC_ArgT *Arg)
{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int W                   = Arg->W;
	unsigned int H                   = Arg->H;
	unsigned char * __restrict__ Out = Arg->Out;
	
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

	for(int j=0;j<H;j+=2){
		for(int i=First;i<Last;i+=2){
			//R
			Out[3*(j*W+i)]      = In[j*W+i+W+1];
			Out[3*(j*W+i+1)]    = In[j*W+i+W+1];
			Out[3*(j*W+i+W)]    = In[j*W+i+W+1];
			Out[3*(j*W+i+W+1)]  = In[j*W+i+W+1];
			//G
			Out[1+3*(j*W+i)]      = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
			Out[1+3*(j*W+i+1)]    = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
			Out[1+3*(j*W+i+W)]    = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
			Out[1+3*(j*W+i+W+1)]  = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
			//B
			Out[2+3*(j*W+i)]      = In[j*W+i];
			Out[2+3*(j*W+i+1)]    = In[j*W+i];
			Out[2+3*(j*W+i+W)]    = In[j*W+i];
			Out[2+3*(j*W+i+W+1)]  = In[j*W+i];
		}
	}
}

// void KerWB_HWC(KerWB_HWC_ArgT *Arg)
// {
// 	unsigned char * __restrict__ In  = Arg->In;
// 	unsigned int W                   = Arg->W;
// 	unsigned int H                   = Arg->H;
// 	unsigned char * __restrict__ Out = Arg->Out;
	
// 	unsigned int CoreId = gap_coreid();
// 	unsigned int ChunkCell = Mod2ChunkSize(W);
// 	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

// 	for(int j=0;j<H;j+=2){
// 		for(int i=First;i<Last;i+=2){
// 			//R
// 			Out[3*(j*W+i)]      = In[j*W+i+W+1];
// 			Out[3*(j*W+i+1)]    = In[j*W+i+W+1];
// 			Out[3*(j*W+i+W)]    = In[j*W+i+W+1];
// 			Out[3*(j*W+i+W+1)]  = In[j*W+i+W+1];
// 			//G
// 			Out[1+3*(j*W+i)]      = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
// 			Out[1+3*(j*W+i+1)]    = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
// 			Out[1+3*(j*W+i+W)]    = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
// 			Out[1+3*(j*W+i+W+1)]  = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
// 			//B
// 			Out[2+3*(j*W+i)]      = In[j*W+i];
// 			Out[2+3*(j*W+i+1)]    = In[j*W+i];
// 			Out[2+3*(j*W+i+W)]    = In[j*W+i];
// 			Out[2+3*(j*W+i+W+1)]  = In[j*W+i];
// 		}
// 	}
// }


void KerDeMosaic_HWC_RGGB(KerDeMosaic_HWC_ArgT *Arg)
{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int W                   = Arg->W;
	unsigned int H                   = Arg->H;
	unsigned char * __restrict__ Out = Arg->Out;
	
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

	for(int j=0;j<H;j+=2){
		for(int i=First;i<Last;i+=2){
			//R
			Out[3*(j*W+i)]        = In[j*W+i];
			Out[3*(j*W+i+1)]      = In[j*W+i];
			Out[3*(j*W+i+W)]      = In[j*W+i];
			Out[3*(j*W+i+W+1)]    = In[j*W+i];
			//G
			Out[1+3*(j*W+i)]      = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
			Out[1+3*(j*W+i+1)]    = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
			Out[1+3*(j*W+i+W)]    = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
			Out[1+3*(j*W+i+W+1)]  = ((In[j*W+i+W])+(In[j*W+i+1]))>>1 ;
			//B
			Out[2+3*(j*W+i)]      = In[j*W+i+W+1];
			Out[2+3*(j*W+i+1)]    = In[j*W+i+W+1];
			Out[2+3*(j*W+i+W)]    = In[j*W+i+W+1];
			Out[2+3*(j*W+i+W+1)]  = In[j*W+i+W+1];
		}
	}
}

void KerDeMosaic_HWC_GBRG(KerDeMosaic_HWC_ArgT *Arg)
{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int W                   = Arg->W;
	unsigned int H                   = Arg->H;
	unsigned char * __restrict__ Out = Arg->Out;
	
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

	for(int j=0;j<H;j+=2){
		for(int i=First;i<Last;i+=2){
			//R
			Out[3*(j*W+i)]        = In[j*W+i+W];
			Out[3*(j*W+i+1)]      = In[j*W+i+W];
			Out[3*(j*W+i+W)]      = In[j*W+i+W];
			Out[3*(j*W+i+W+1)]    = In[j*W+i+W];
			//G
			Out[1+3*(j*W+i)]      = ((In[j*W+i])+(In[j*W+i+W+1]))>>1 ;
			Out[1+3*(j*W+i+1)]    = ((In[j*W+i])+(In[j*W+i+W+1]))>>1 ;
			Out[1+3*(j*W+i+W)]    = ((In[j*W+i])+(In[j*W+i+W+1]))>>1 ;
			Out[1+3*(j*W+i+W+1)]  = ((In[j*W+i])+(In[j*W+i+W+1]))>>1 ;
			//B
			Out[2+3*(j*W+i)]      = In[j*W+i+1];
			Out[2+3*(j*W+i+1)]    = In[j*W+i+1];
			Out[2+3*(j*W+i+W)]    = In[j*W+i+1];
			Out[2+3*(j*W+i+W+1)]  = In[j*W+i+1];
		}
	}
}

void KerDeMosaic_HWC_GRBG(KerDeMosaic_HWC_ArgT *Arg)
{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int W                   = Arg->W;
	unsigned int H                   = Arg->H;
	unsigned char * __restrict__ Out = Arg->Out;
	
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(W);
	unsigned int First = CoreId*ChunkCell, Last  = Min(W, First+ChunkCell);

	for(int j=0;j<H;j+=2){
		for(int i=First;i<Last;i+=2){
			//R
			Out[3*(j*W+i)]        = In[j*W+i+1];
			Out[3*(j*W+i+1)]      = In[j*W+i+1];
			Out[3*(j*W+i+W)]      = In[j*W+i+1];
			Out[3*(j*W+i+W+1)]    = In[j*W+i+1];
			//G
			Out[1+3*(j*W+i)]      = ((In[j*W+i])+(In[j*W+i+W+1]))>>1 ;
			Out[1+3*(j*W+i+1)]    = ((In[j*W+i])+(In[j*W+i+W+1]))>>1 ;
			Out[1+3*(j*W+i+W)]    = ((In[j*W+i])+(In[j*W+i+W+1]))>>1 ;
			Out[1+3*(j*W+i+W+1)]  = ((In[j*W+i])+(In[j*W+i+W+1]))>>1 ;
			//B
			Out[2+3*(j*W+i)]      = In[j*W+i+W];
			Out[2+3*(j*W+i+1)]    = In[j*W+i+W];
			Out[2+3*(j*W+i+W)]    = In[j*W+i+W];
			Out[2+3*(j*W+i+W+1)]  = In[j*W+i+W];
		}
	}
}



void KerDeMosaicAndResizeGBRG(KerDeMosaicAndResize_ArgT *Arg)

{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int Wout                = Arg->W;
	unsigned int Hout                = Arg->H;
	unsigned char * __restrict__ Out = Arg->Out;

	unsigned int Win                 = Wout*2;
	unsigned int Hin                 = Hout*2;
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(Wout);
	unsigned int First = CoreId*ChunkCell, Last  = Min(Wout, First+ChunkCell);


	for(int j=0;j<Hout;j++){
		for(int i=First;i<Last;i++){
			//R
			Out[(j*Wout+i)*3]  = In[j*2*Win+i*2+Win];
			//G
			Out[(j*Wout+i)*3+1]= (In[j*2*Win+i*2]>>1)+(In[j*2*Win+i*2+Win+1]>>1);
 			//B
 			Out[(j*Wout+i)*3+2]= In[(j*2*Win)+i*2+1];
		}
	}
}

void KerDeMosaicAndResizeGRBG(KerDeMosaicAndResize_ArgT *Arg)

{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int Wout                = Arg->W;
	unsigned int Hout                = Arg->H;
	unsigned char * __restrict__ Out = Arg->Out;

	unsigned int Win                 = Wout*2;
	unsigned int Hin                 = Hout*2;
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(Wout);
	unsigned int First = CoreId*ChunkCell, Last  = Min(Wout, First+ChunkCell);


	for(int j=0;j<Hout;j++){
		for(int i=First;i<Last;i++){
			//R
			Out[(j*Wout+i)*3]  = In[(j*2*Win)+i*2+1];
			//G
			Out[(j*Wout+i)*3+1]= (In[j*2*Win+i*2]>>1)+(In[j*2*Win+i*2+Win+1]>>1);
 			//B
 			Out[(j*Wout+i)*3+2]= In[j*2*Win+i*2+Win];
		}
	}
}


void KerDeMosaicAndResizeBGGR(KerDeMosaicAndResize_ArgT *Arg)

{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int Wout                = Arg->W;
	unsigned int Hout                = Arg->H;
	unsigned char * __restrict__ Out = Arg->Out;

	unsigned int Win                 = Wout*2;
	unsigned int Hin                 = Hout*2;
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(Wout);
	unsigned int First = CoreId*ChunkCell, Last  = Min(Wout, First+ChunkCell);


	for(int j=0;j<Hout;j++){
		for(int i=First;i<Last;i++){
			//R
			Out[(j*Wout+i)*3]  = In[j*2*Win+i*2+Win+1];
			//G
			Out[(j*Wout+i)*3+1]= (In[j*2*Win+i*2+1]>>1)+(In[j*2*Win+i*2+Win]>>1);
 			//B
 			Out[(j*Wout+i)*3+2]= In[j*2*Win+i*2];
		}
	}
}

void KerDeMosaicAndResizeRGGB(KerDeMosaicAndResize_ArgT *Arg)

{
	unsigned char * __restrict__ In  = Arg->In;
	unsigned int Wout                = Arg->W;
	unsigned int Hout                = Arg->H;
	unsigned char * __restrict__ Out = Arg->Out;

	unsigned int Win                 = Wout*2;
	unsigned int Hin                 = Hout*2;
	unsigned int CoreId = gap_coreid();
	unsigned int ChunkCell = Mod2ChunkSize(Wout);
	unsigned int First = CoreId*ChunkCell, Last  = Min(Wout, First+ChunkCell);


	for(int j=0;j<Hout;j++){
		for(int i=First;i<Last;i++){
			//R
			Out[(j*Wout+i)*3]  = In[j*2*Win+i*2];
			//G
			Out[(j*Wout+i)*3+1]= (In[j*2*Win+i*2+1]>>1)+(In[j*2*Win+i*2+Win]>>1);
 			//B
 			Out[(j*Wout+i)*3+2]= In[j*2*Win+i*2+Win+1];
		}
	}
}


#pragma GCC diagnostic pop
