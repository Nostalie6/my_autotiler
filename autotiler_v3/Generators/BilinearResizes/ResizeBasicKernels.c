/*
 * Copyright (C) 2017, 2022 GreenWaves Technologies
 * All rights reserved.
 *
 * This software may be modified and distributed under the terms
 * of the BSD license.  See the LICENSE file for details.
 *
 */

#include <stdio.h>
#include <math.h>
#include "ResizeBasicKernels.h"

#define __NCORE__ gap_ncore()

static inline unsigned int __attribute__((always_inline)) ChunkSize(unsigned int X)

{
	unsigned int NCore;
	unsigned int Log2Core;
	unsigned int Chunk;

	NCore = __NCORE__;
	Log2Core = gap_fl1(NCore);
	Chunk = (X>>Log2Core) + ((X&(NCore-1))!=0);
	return Chunk;
}

#define RESIZE_NEAREST_NEIGHBOUR(__TYPE, __N_CHANNELS)                                \
        __TYPE * __restrict__ In    = (__TYPE * __restrict__)  Arg->In;               \
        unsigned int Win            = Arg->Win;                                       \
        unsigned int Hin            = Arg->Hin;                                       \
        __TYPE * __restrict__ Out   = (__TYPE * __restrict__) Arg->Out;               \
        unsigned int Wout           = Arg->Wout;                                      \
        unsigned int HTileOut       = Arg->HTileOut;                                  \
        unsigned int HTileInIndex   = Arg->HTileInIndex;                              \
        unsigned int HTileOutIndex  = Arg->HTileOutIndex;                             \
        unsigned int Channels       = __N_CHANNELS;                                   \
                                                                                      \
        unsigned int CoreId = gap_coreid();                                           \
        unsigned int ChunkCell = ChunkSize(Wout);                                     \
        unsigned int First = CoreId*ChunkCell, Last  = Min(Wout, First+ChunkCell);    \
                                                                                      \
        unsigned int WStep = Arg->WStep;                                              \
        unsigned int HStep = Arg->HStep;                                              \
                                                                                      \
        unsigned int x, y, c;                                                         \
        unsigned int hCoeff = HStep*HTileOutIndex;                                    \
        for (y = 0 ; y < HTileOut ; y++) {                                            \
                unsigned int h_rounded = gap_roundnormu(hCoeff, 16) - HTileInIndex;   \
                unsigned int wCoeff = First*WStep;                                    \
                for (x = First ; x < Last ; x++) {                                    \
                        unsigned int w_rounded = gap_roundnormu(wCoeff, 16);          \
                        for (c = 0 ; c < Channels ; c++) {                            \
                                Out[(y*Wout + x) * Channels + c] =                    \
                                      In[(h_rounded*Win + w_rounded) * Channels + c]; \
                        }                                                             \
                        wCoeff += WStep;                                              \
                }                                                                     \
                hCoeff += HStep;                                                      \
        }                                                                             \
        gap_waitbarrier(0);

#define RESIZE_NEAREST_NEIGHBOUR_1D(__TYPE, __N_CHANNELS)                             \
        __TYPE * __restrict__ In    = (__TYPE * __restrict__) Arg->In;                \
        unsigned int Hin            = Arg->Hin;                                       \
        __TYPE * __restrict__ Out   = (__TYPE * __restrict__) Arg->Out;               \
        unsigned int HTileOut       = Arg->HTileOut;                                  \
        unsigned int HTileInIndex   = Arg->HTileInIndex;                              \
        unsigned int HTileOutIndex  = Arg->HTileOutIndex;                             \
        unsigned int Channels          = __N_CHANNELS;                                \
                                                                                      \
        unsigned int CoreId = gap_coreid();                                           \
        unsigned int ChunkCell = ChunkSize(HTileOut);                                 \
        unsigned int First = CoreId*ChunkCell, Last  = Min(HTileOut, First+ChunkCell);\
                                                                                      \
        unsigned int HStep = Arg->HStep;                                              \
                                                                                      \
        unsigned int y, c;                                                            \
        unsigned int hCoeff = HStep*(HTileOutIndex + First);                          \
        for (y = First ; y < Last ; y++) {                                            \
                unsigned int h_rounded = gap_roundnormu(hCoeff, 16) - HTileInIndex;   \
                for (c = 0 ; c < Channels ; c++) {                                    \
                        Out[y*Channels + c] = In[h_rounded*Channels + c];             \
                }                                                                     \
                hCoeff += HStep;                                                      \
        }                                                                             \
        gap_waitbarrier(0);

#define RESIZE_BILINEAR(__TYPE, _SUM_TYPE, __N_CHANNELS)                                                     \
        __TYPE * __restrict__ In  = (__TYPE * __restrict__) Arg->In;                                         \
        unsigned int Win               = Arg->Win;                                                           \
        unsigned int Hin               = Arg->Hin;                                                           \
        __TYPE * __restrict__ Out = (__TYPE * __restrict__) Arg->Out;                                        \
        unsigned int Wout              = Arg->Wout;                                                          \
        unsigned int HTileIn           = Arg->HTileIn;                                                       \
        unsigned int HTileOut          = Arg->HTileOut;                                                      \
        unsigned int HTileInIndex      = Arg->HTileInIndex;                                                  \
        unsigned int HTileOutIndex     = Arg->HTileOutIndex;                                                 \
        unsigned int Channels          = __N_CHANNELS;                                                       \
                                                                                                             \
        unsigned int CoreId = gap_coreid();                                                                  \
        unsigned int ChunkCell = ChunkSize(Wout);                                                            \
        unsigned int First = CoreId*ChunkCell, Last  = Min(Wout, First+ChunkCell);                           \
                                                                                                             \
        unsigned int WStep = Arg->WStep;                                                                     \
        unsigned int HStep = Arg->HStep;                                                                     \
                                                                                                             \
        unsigned int x, y, c;                                                                                \
        unsigned int hCoeff = HStep*HTileOutIndex;                                                           \
        for (y = 0 ; y < HTileOut && First < Last ; y++) {                                                   \
                unsigned int offsetYfloor = (hCoeff >> 16) - HTileInIndex;                                   \
                unsigned int offsetYceil  = gap_min(offsetYfloor+1, HTileIn);                                \
                unsigned int hc2 = (hCoeff >> 9) & 127;                                                      \
                unsigned int hc1 = 128 - hc2;                                                                \
                unsigned int wCoeff = First*WStep;                                                           \
                                                                                                             \
                for (x = First ; x < Last ; x++) {                                                           \
                        unsigned int offsetXfloor = (wCoeff >> 16);                                          \
                        unsigned int offsetXceil =  gap_min(offsetXfloor+1, Win);                            \
                        unsigned int wc2 = (wCoeff >> 9) & 127;                                              \
                        unsigned int wc1 = 128 - wc2;                                                        \
                        for (c = 0 ; c < Channels ; c++) {                                                   \
                                _SUM_TYPE P1 = In[(offsetYfloor * Win + offsetXfloor) * Channels + c];       \
                                _SUM_TYPE P2 = In[(offsetYceil  * Win + offsetXfloor) * Channels + c];       \
                                _SUM_TYPE P3 = In[(offsetYfloor * Win + offsetXceil)  * Channels + c];       \
                                _SUM_TYPE P4 = In[(offsetYceil  * Win + offsetXceil)  * Channels + c];       \
                                                                                                             \
                                Out[(y*Wout + x) * Channels + c] =                                           \
                                        ((P1*hc1 + P2*hc2)*wc1 + (P3*hc1 + P4*hc2)*wc2) >> 14;               \
                        }                                                                                    \
                        wCoeff += WStep;                                                                     \
                }                                                                                            \
                hCoeff += HStep;                                                                             \
        }                                                                                                    \
        gap_waitbarrier(0);

#define RESIZE_LINEAR(__TYPE, _SUM_TYPE, __N_CHANNELS)                                                       \
        __TYPE * __restrict__ In  = (__TYPE * __restrict__) Arg->In;                                         \
        unsigned int Hin               = Arg->Hin;                                                           \
        __TYPE * __restrict__ Out = (__TYPE * __restrict__) Arg->Out;                                        \
        unsigned int HTileIn           = Arg->HTileIn;                                                       \
        unsigned int HTileOut          = Arg->HTileOut;                                                      \
        unsigned int HTileInIndex      = Arg->HTileInIndex;                                                  \
        unsigned int HTileOutIndex     = Arg->HTileOutIndex;                                                 \
        unsigned int Channels          = __N_CHANNELS;                                                       \
                                                                                                             \
        unsigned int CoreId = gap_coreid();                                                                  \
        unsigned int ChunkCell = ChunkSize(HTileOut);                                                        \
        unsigned int First = CoreId*ChunkCell, Last  = Min(HTileOut, First+ChunkCell);                       \
                                                                                                             \
        unsigned int HStep = Arg->HStep;                                                                     \
                                                                                                             \
        unsigned int y, c;                                                                                   \
        unsigned int hCoeff = HStep*(HTileOutIndex + First);                                                 \
        for (y = First ; y < Last ; y++) {                                                                   \
                unsigned int offsetYfloor = (hCoeff >> 16) - HTileInIndex;                                   \
                unsigned int offsetYceil  = gap_min(offsetYfloor+1, HTileIn);                                \
                unsigned int hc2 = (hCoeff >> 9) & 127;                                                      \
                unsigned int hc1 = 128 - hc2;                                                                \
                                                                                                             \
                for (c = 0 ; c < Channels ; c++) {                                                           \
                        _SUM_TYPE P1 = In[offsetYfloor*Channels + c];                                        \
                        _SUM_TYPE P2 = In[offsetYceil*Channels + c];                                         \
                                                                                                             \
                        Out[y*Channels + c] = (P1*hc1 + P2*hc2) >> 7;                                        \
                }                                                                                            \
                                                                                                             \
                hCoeff += HStep;                                                                             \
        }                                                                                                    \
        gap_waitbarrier(0);

void KerResizeBilinear(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR(unsigned char, unsigned int, 1)
}

void KerResizeLinear(KerResize_ArgT *Arg) {
        RESIZE_LINEAR(unsigned char, unsigned int, 1)
}

void KerResizeNearestNeighbor(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(unsigned char, 1)
}

void KerResizeNearestNeighbor1D(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(unsigned char, 1)
}

void KerResizeBilinearSigned(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR(signed char, signed int, 1)
}

void KerResizeLinearSigned(KerResize_ArgT *Arg) {
        RESIZE_LINEAR(signed char, signed int, 1)
}

void KerResizeNearestNeighborSigned(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(signed char, 1)
}

void KerResizeNearestNeighbor1DSigned(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(signed char, 1)
}

void KerResizeBilinearSigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR(signed short, signed int, 1)
}

void KerResizeLinearSigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_LINEAR(signed short, signed int, 1)
}

void KerResizeNearestNeighborSigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(signed short, 1)
}

void KerResizeNearestNeighbor1DSigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(signed short, 1)
}

void KerResizeBilinearUnsigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR(unsigned short, unsigned int, 1)
}

void KerResizeLinearUnsigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_LINEAR(unsigned short, unsigned int, 1)
}

void KerResizeNearestNeighborUnsigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(unsigned short, 1)
}

void KerResizeNearestNeighbor1DUnsigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(unsigned short, 1)
}

/* HWC */
void KerResizeHWCBilinear(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR(unsigned char, unsigned int, Arg->Channels)
}

void KerResizeHWCLinear(KerResize_ArgT *Arg) {
        RESIZE_LINEAR(unsigned char, unsigned int, Arg->Channels)
}

void KerResizeHWCNearestNeighbor(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(unsigned char, Arg->Channels)
}

void KerResizeHWCNearestNeighbor1D(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(unsigned char, Arg->Channels)
}

void KerResizeHWCBilinearSigned(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR(signed char, signed int, Arg->Channels)
}

void KerResizeHWCLinearSigned(KerResize_ArgT *Arg) {
        RESIZE_LINEAR(signed char, signed int, Arg->Channels)
}

void KerResizeHWCNearestNeighborSigned(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(signed char, Arg->Channels)
}

void KerResizeHWCNearestNeighbor1DSigned(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(signed char, Arg->Channels)
}

void KerResizeHWCBilinearSigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR(signed short, signed int, Arg->Channels)
}

void KerResizeHWCLinearSigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_LINEAR(signed short, signed int, Arg->Channels)
}

void KerResizeHWCNearestNeighborSigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(signed short, Arg->Channels)
}

void KerResizeHWCNearestNeighbor1DSigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(signed short, Arg->Channels)
}

void KerResizeHWCBilinearUnsigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR(unsigned short, unsigned int, Arg->Channels)
}

void KerResizeHWCLinearUnsigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_LINEAR(unsigned short, unsigned int, Arg->Channels)
}

void KerResizeHWCNearestNeighborUnsigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(unsigned short, Arg->Channels)
}

void KerResizeHWCNearestNeighbor1DUnsigned_Q16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(unsigned short, Arg->Channels)
}

/* Float16 */
#define RESIZE_BILINEAR_F16(__N_CHANNELS)                                                       \
        F16 * __restrict__ In       = (F16 * __restrict__) Arg->In;                             \
        unsigned int Win            = Arg->Win;                                                 \
        unsigned int Hin            = Arg->Hin;                                                 \
        F16 * __restrict__ Out      = (F16 * __restrict__) Arg->Out;                            \
        unsigned int Wout           = Arg->Wout;                                                \
        unsigned int HTileIn        = Arg->HTileIn;                                             \
        unsigned int HTileOut       = Arg->HTileOut;                                            \
        unsigned int HTileInIndex   = Arg->HTileInIndex;                                        \
        unsigned int HTileOutIndex  = Arg->HTileOutIndex;                                       \
        unsigned int Channels       = __N_CHANNELS;                                             \
                                                                                                \
        unsigned int CoreId = gap_coreid();                                                     \
        unsigned int ChunkCell = ChunkSize(Wout);                                               \
        unsigned int First = CoreId*ChunkCell, Last  = Min(Wout, First+ChunkCell);              \
                                                                                                \
        unsigned int WStep = Arg->WStep;                                                        \
        unsigned int HStep = Arg->HStep;                                                        \
                                                                                                \
        unsigned int x, y, c;                                                                   \
        unsigned int hCoeff = HStep*HTileOutIndex;                                              \
        for (y = 0 ; y < HTileOut && First < Last ; y++) {                                      \
                unsigned int offsetYfloor = (hCoeff >> 16) - HTileInIndex;                      \
                unsigned int hCoeffFrac = hCoeff & 0xffff;                                      \
                unsigned int offsetYceil = gap_min(offsetYfloor+1, HTileIn - 1);                \
                unsigned int wCoeff = First*WStep;                                              \
                F16 hFacFloor = hCoeffFrac * (F16) (1.0f / (1 << 16));                          \
                F16 hFacCeil = (F16)1.0f - hFacFloor;                                           \
                for (x = First ; x < Last ; x++) {                                              \
                        unsigned int offsetXfloor = wCoeff >> 16;                               \
                        unsigned int wCoeffFrac = wCoeff & 0xffff;                              \
                        unsigned int offsetXceil = gap_min(offsetXfloor+1, Win - 1);            \
                        F16 wFacFloor = wCoeffFrac * (F16) (1.0f / (1 << 16));                  \
                        F16 wFacCeil  = (F16)1.0f - wFacFloor;                                  \
                                                                                                \
                        for (c = 0 ; c < Channels ; c++) {                                      \
                                F16 P1 = In[(offsetYfloor * Win  + offsetXfloor) * Channels + c]; \
                                F16 P2 = In[(offsetYfloor * Win  + offsetXceil)  * Channels + c]; \
                                F16 P3 = In[(offsetYceil  * Win  + offsetXfloor) * Channels + c]; \
                                F16 P4 = In[(offsetYceil  * Win  + offsetXceil)  * Channels + c]; \
                                                                                                \
                                Out[(y*Wout + x) * Channels + c] = P1 * wFacCeil * hFacCeil +   \
                                        P2 * wFacFloor * hFacCeil +                             \
                                        P3 * wFacCeil  * hFacFloor +                            \
                                        P4 * wFacFloor * hFacFloor;                             \
                        }                                                                       \
                        wCoeff += WStep;                                                        \
                }                                                                               \
                hCoeff += HStep;                                                                \
        }                                                                                       \
        gap_waitbarrier(0);                                                                     \

#define RESIZE_LINEAR_F16(__N_CHANNELS)                                                         \
        F16 * __restrict__ In       = (F16 * __restrict__) Arg->In;                             \
        unsigned int Hin            = Arg->Hin;                                                 \
        F16 * __restrict__ Out      = (F16 * __restrict__) Arg->Out;                            \
        unsigned int HTileIn        = Arg->HTileIn;                                             \
        unsigned int HTileOut       = Arg->HTileOut;                                            \
        unsigned int HTileInIndex   = Arg->HTileInIndex;                                        \
        unsigned int HTileOutIndex  = Arg->HTileOutIndex;                                       \
        unsigned int Channels       = __N_CHANNELS;                                             \
                                                                                                \
        unsigned int CoreId = gap_coreid();                                                     \
        unsigned int ChunkCell = ChunkSize(HTileOut);                                           \
        unsigned int First = CoreId*ChunkCell, Last  = Min(HTileOut, First+ChunkCell);          \
                                                                                                \
        unsigned int HStep = Arg->HStep;                                                        \
                                                                                                \
        unsigned int y, c;                                                                      \
        unsigned int hCoeff = HStep*(HTileOutIndex + First);                                    \
        for (y = First ; y < Last ; y++) {                                                      \
                unsigned int h_rounded = gap_roundnormu(hCoeff, 16) - HTileInIndex;             \
                unsigned int offsetYfloor = hCoeff >> 16;                                       \
                unsigned int hCoeffFrac = hCoeff & 0xffff;                                      \
                unsigned int offsetYceil = gap_min(offsetYfloor+1, HTileIn - 1);                \
                F16 hFacFloor = hCoeffFrac * (F16) (1.0f / (1 << 16));                          \
                F16 hFacCeil = (F16)1.0f - hFacFloor;                                           \
                for (c = 0 ; c < Channels ; c++) {                                              \
                        F16 P1 = In[offsetYfloor * Channels + c];                               \
                        F16 P2 = In[offsetYceil  * Channels + c];                               \
                        Out[y * Channels + c] = P1 * hFacCeil + P2 * hFacFloor;                 \
                }                                                                               \
                hCoeff += HStep;                                                                \
        }                                                                                       \
        gap_waitbarrier(0);                                                                     \

void KerResizeBilinear_fp16(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR_F16(1)
}

void KerResizeLinear_fp16(KerResize_ArgT *Arg) {
        RESIZE_LINEAR_F16(1)
}

void KerResizeNearestNeighbor_fp16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(signed short, 1);
}

void KerResizeNearestNeighbor1D_fp16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(signed short, 1)
}

void KerResizeHWCBilinear_fp16(KerResize_ArgT *Arg) {
        RESIZE_BILINEAR_F16(Arg->Channels)
}

void KerResizeHWCLinear_fp16(KerResize_ArgT *Arg) {
        RESIZE_LINEAR_F16(Arg->Channels)
}

void KerResizeHWCNearestNeighbor_fp16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR(signed short, Arg->Channels);
}

void KerResizeHWCNearestNeighbor1D_fp16(KerResize_ArgT *Arg) {
        RESIZE_NEAREST_NEIGHBOUR_1D(signed short, Arg->Channels)
}


void KerResizeDilatePar1Dfps(KerResizeDilate1Dfps_ArgT *Arg)

{
        unsigned int Hin                    = Arg->Hin;
        signed   char * __restrict__ In     = Arg->In;
        unsigned int Win                    = Arg->Win;
        signed   char * __restrict__ Out    = Arg->Out;
        unsigned int Pad                    = Arg->Pad;

        unsigned int CoreId = gap_coreid();
        unsigned int ChunkCell = ChunkSize(Hin);
        unsigned int First = CoreId*ChunkCell, Last  = Min(Hin, First+ChunkCell);

        unsigned int chan, i, w;

        In = &In[First * Win];
        Out = &Out[First * (Win * (Pad+1) - (Pad+1) + 1)];
        for (chan = First ; chan < Last  && First<Last; chan++) {
                for (w = 0; w < (Win-1); w++) {
                        *(Out++) = *(In++);
                        for (i = 0; i<Pad/4; i++) {
                                *((int *)Out) = 0;
                                Out += 4;
                        }
                        unsigned int Left = Pad&0x3;
                        for (i = 0; i<Left; i++) *(Out++) = 0;
                }
                // Last spatial has no pad
                *(Out++) = *(In++);
        }
        gap_waitbarrier(0);
}

void KerResizeDilate1Dfps(KerResizeDilate1Dfps_ArgT *Arg)

{
        unsigned int Hin                  = Arg->Hin;
        signed   char * __restrict__ In    = Arg->In;
        unsigned int Win                    = Arg->Win;
        signed   char * __restrict__ Out   = Arg->Out;
        unsigned int Pad                    = Arg->Pad;

        unsigned int CoreId = gap_coreid();
        unsigned int ChunkCell = ChunkSize(Win);
        unsigned int First = CoreId*ChunkCell, Last  = Min(Win - 1, First+ChunkCell);

        unsigned int chan, i, w;

        In += First;
        Out += First * (Pad+1);
        unsigned int InInc = (Win - Last + First);
        unsigned int OutInc = First * (Pad+1) + (Win - Last) * (Pad+1) - (Pad+1) + 1;
        for (chan = 0; chan<Hin && First<Last; chan++) {
                for (w = First; w < Last; w++) {
                        *(Out++) = *(In++);
                        for (i = 0; i<Pad/4; i++) {
                                *((int *)Out) = 0;
                                Out += 4;
                        }
                        unsigned int Left = Pad&0x3;
                        for (i = 0; i<Left; i++) *(Out++) = 0;
                }
                // Last spatial has no pad
                if (Last == (Win - 1)) *Out = *In;
                In += InInc;
                Out += OutInc;
        }
        gap_waitbarrier(0);
}

void KerResizeDilatePar1Dfp(KerResizeDilate1Dfp_ArgT *Arg)

{
        unsigned int Hin                  = Arg->Hin;
        signed   short * __restrict__ In    = Arg->In;
        unsigned int Win                    = Arg->Win;
        signed   short * __restrict__ Out   = Arg->Out;
        unsigned int Pad                    = Arg->Pad;

        unsigned int CoreId = gap_coreid();
        unsigned int ChunkCell = ChunkSize(Hin);
        unsigned int First = CoreId*ChunkCell, Last  = Min(Hin, First+ChunkCell);

        unsigned int chan, i, w;

        In = &In[First * Win];
        Out = &Out[First * (Win * (Pad+1) - (Pad+1) + 1)];
        signed short * SaveIn = In;
        for (chan = First ; chan < Last && First<Last ; chan++) {
                for (w = 0; w < (Win-1); w++) {
                        *(Out++) = *(In++);
                        for (i = 0; i<Pad/2; i++) {
                                *((int *)Out) = 0;
                                Out += 2;
                        }
                        if (Pad&0x1) *(Out++) = 0;
                }
                // Last spatial has no pad
                *(Out++) = *(In++);
        }
        gap_waitbarrier(0);
}

void KerResizeDilate1Dfp(KerResizeDilate1Dfp_ArgT *Arg)

{
        unsigned int Hin                  = Arg->Hin;
        signed   short * __restrict__ In    = Arg->In;
        unsigned int Win                    = Arg->Win;
        signed   short * __restrict__ Out   = Arg->Out;
        unsigned int Pad                    = Arg->Pad;

        unsigned int CoreId = gap_coreid();
        unsigned int ChunkCell = ChunkSize(Win);
        unsigned int First = CoreId*ChunkCell, Last  = Min(Win - 1, First+ChunkCell);

        unsigned int chan, i, w;

        In += First;
        Out += First * (Pad+1);
        unsigned int InInc = (Win - Last + First);
        unsigned int OutInc = First * (Pad+1) + (Win - Last) * (Pad+1) - (Pad+1) + 1;
        for (chan = 0; chan<Hin && First<Last; chan++) {
                for (w = First; w < Last; w++) {
                        *(Out++) = *(In++);
                        for (i = 0; i<Pad/2; i++) {
                                *((int *)Out) = 0;
                                Out += 2;
                        }
                        if (Pad&0x1) *(Out++) = 0;
                }
                // Last spatial has no pad
                if (Last == (Win - 1)) *Out = *In;
                In += InInc;
                Out += OutInc;
        }
        gap_waitbarrier(0);
}
