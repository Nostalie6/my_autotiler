/*
 * Copyright (C) 2017 GreenWaves Technologies
 * All rights reserved.
 *
 * This software may be modified and distributed under the terms
 * of the BSD license.  See the LICENSE file for details.
 *
 */

#include <stdint.h>
#include <stdio.h>
#include "AutoTilerLib.h"
#include "DeMosaicGenerator.h"

#define D0	KER_ITER_D0
#define D1	KER_ITER_D1
#define D2	KER_ITER_D2
#define D3	KER_ITER_D3
#define T0	KER_ITER_TILE0
#define T1	KER_ITER_TILE1
#define T2	KER_ITER_TILE2


void LoadDeMosaicLibrary()
{

	LibKernel("KerWB_hist_prolog_HWC", CALL_PARALLEL,
		CArgs(3,
			TCArg("unsigned int * __restrict__", "R_hist"),
			TCArg("unsigned int * __restrict__", "G_hist"),
			TCArg("unsigned int * __restrict__", "B_hist")
			),
		"KerWB_hist_prolog_HWC_ArgT",
		NULL
	); 

	LibKernel("KerWB_hist_HWC", CALL_PARALLEL,
		CArgs(6,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned int* __restrict__", "R_hist"),
			TCArg("unsigned int* __restrict__", "G_hist"),
			TCArg("unsigned int* __restrict__", "B_hist")
			),
		"KerWB_hist_HWC_ArgT",
		NULL
	);

	LibKernel("KerWB_hist_epilog_HWC", CALL_SEQUENTIAL_STRUCT,
		CArgs(9,
			TCArg("unsigned char ", "Percentile"),
			TCArg("unsigned int* __restrict__", "R_hist"),
			TCArg("unsigned int* __restrict__", "G_hist"),
			TCArg("unsigned int* __restrict__", "B_hist"),
			TCArg("unsigned char*", "R_norm"),
			TCArg("unsigned char*", "G_norm"),
			TCArg("unsigned char*", "B_norm"),
			TCArg("unsigned int", "IMG_W"),
			TCArg("unsigned int", "IMG_H")
			),
		"KerWB_hist_epilog_HWC_ArgT",
		NULL
	);



	

	LibKernel("KerWB_norm_HWC", CALL_PARALLEL,
		CArgs(7,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned char * __restrict__", "Out"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned char*", "R_norm"),
			TCArg("unsigned char*", "G_norm"),
			TCArg("unsigned char*", "B_norm")
			),
		"KerWB_norm_HWC_ArgT",
		NULL
	);

	LibKernel("KerDeMosaic_CHW_BGGR", CALL_PARALLEL,
		CArgs(8,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned char * __restrict__", "Out0"),
			TCArg("unsigned char * __restrict__", "Out1"),
			TCArg("unsigned char * __restrict__", "Out2"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned int", "isTileFirst"),
			TCArg("unsigned int", "isTileLast")
			),
		"KerDeMosaic_CHW_ArgT",
		NULL
	);	

	LibKernel("KerDeMosaic_CHW_RGGB", CALL_PARALLEL,
		CArgs(8,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned char * __restrict__", "Out0"),
			TCArg("unsigned char * __restrict__", "Out1"),
			TCArg("unsigned char * __restrict__", "Out2"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned int", "isTileFirst"),
			TCArg("unsigned int", "isTileLast")
			),
		"KerDeMosaic_CHW_ArgT",
		NULL
	);

	LibKernel("KerDeMosaic_CHW_GBRG", CALL_PARALLEL,
		CArgs(8,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned char * __restrict__", "Out0"),
			TCArg("unsigned char * __restrict__", "Out1"),
			TCArg("unsigned char * __restrict__", "Out2"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned int", "isTileFirst"),
			TCArg("unsigned int", "isTileLast")
			),
		"KerDeMosaic_CHW_ArgT",
		NULL
	);

	LibKernel("KerDeMosaic_CHW_GRBG", CALL_PARALLEL,
		CArgs(8,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned char * __restrict__", "Out0"),
			TCArg("unsigned char * __restrict__", "Out1"),
			TCArg("unsigned char * __restrict__", "Out2"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned int", "isTileFirst"),
			TCArg("unsigned int", "isTileLast")
			),
		"KerDeMosaic_CHW_ArgT",
		NULL
	);

	
	LibKernel("KerDeMosaic_HWC_BGGR", CALL_PARALLEL,
		CArgs(4,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned char * __restrict__", "Out")
			),
		"KerDeMosaic_HWC_ArgT",
		NULL
	);

	LibKernel("KerDeMosaic_HWC_RGGB", CALL_PARALLEL,
		CArgs(4,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned char * __restrict__", "Out")
			),
		"KerDeMosaic_HWC_ArgT",
		NULL
	);

	LibKernel("KerDeMosaic_HWC_GBRG", CALL_PARALLEL,
		CArgs(4,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned char * __restrict__", "Out")
			),
		"KerDeMosaic_HWC_ArgT",
		NULL
	);

	LibKernel("KerDeMosaic_HWC_GRBG", CALL_PARALLEL,
		CArgs(4,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned char * __restrict__", "Out")
			),
		"KerDeMosaic_HWC_ArgT",
		NULL
	);

	LibKernel("KerDeMosaicAndResizeGRBG", CALL_PARALLEL,
		CArgs(4,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned char * __restrict__", "Out")
			),
		"KerDeMosaicAndResize_ArgT",
		NULL
	);

	LibKernel("KerDeMosaicAndResizeGBRG", CALL_PARALLEL,
		CArgs(4,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned char * __restrict__", "Out")
			),
		"KerDeMosaicAndResize_ArgT",
		NULL
	);

	LibKernel("KerDeMosaicAndResizeBGGR", CALL_PARALLEL,
		CArgs(4,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned char * __restrict__", "Out")
			),
		"KerDeMosaicAndResize_ArgT",
		NULL
	);

	LibKernel("KerDeMosaicAndResizeRGGB", CALL_PARALLEL,
		CArgs(4,
			TCArg("unsigned char * __restrict__", "In"),
			TCArg("unsigned int", "W"),
			TCArg("unsigned int", "H"),
			TCArg("unsigned char * __restrict__", "Out")
			),
		"KerDeMosaicAndResize_ArgT",
		NULL
	);
}

int GenerateWB_HWC(char *Name, unsigned int Width, unsigned int Height, char InOut_L3){
	
	int in_l=1,out_l=3;

	char *BodyName_ker0 = AppendNames(Name, "Histogram");
	char *BodyName_ker1 = AppendNames(Name, "Norm");
	
	char *KerNameHistogram_prolog = "KerWB_hist_prolog_HWC";
	char *KerNameHistogram        = "KerWB_hist_HWC";
	char *KerNameHistogram_epilog = "KerWB_hist_epilog_HWC";
	char *KerNameNormalization    = "KerWB_norm_HWC";

	//if(In_L3 || Out_L3){ printf("IO in L3 not yet implemented"); return -1;}

	int InOutL3 = InOut_L3?O_L2DB:0;

	int k_idx=0;
	Object_T **PKerArgs_ker0 = AllocateKerArgs(7);
	//RGB norm are at the beginning since they are locals to the two kernels in the group. 
	//Don't move them since they rely on memory addesses to be properly accesed by the two kernels in the group
	PKerArgs_ker0[k_idx++] = KerArg("R_norm",     KerArgSpace(1,T0), O_BUFF | O_NTILED, 1,   1,  1,  0, 0, 0, "");
	PKerArgs_ker0[k_idx++] = KerArg("G_norm",     KerArgSpace(1,T0), O_BUFF | O_NTILED, 1,   1,  1,  0, 0, 0, "");
	PKerArgs_ker0[k_idx++] = KerArg("B_norm",     KerArgSpace(1,T0), O_BUFF | O_NTILED, 1,   1,  1,  0, 0, 0, "");
	PKerArgs_ker0[k_idx++] = KerArg("In",         KerArgSpace(1,T0), O_IN | O_DB | InOutL3 ,  Width, Height, 3,  0, 0, 0, "In");
	PKerArgs_ker0[k_idx++] = KerArg("R_hist",     KerArgSpace(1,T0), O_BUFF | O_NTILED, 8, 256,  4,  0, 0, 0, "");
	PKerArgs_ker0[k_idx++] = KerArg("G_hist",     KerArgSpace(1,T0), O_BUFF | O_NTILED, 8, 256,  4,  0, 0, 0, "");
	PKerArgs_ker0[k_idx++] = KerArg("B_hist",     KerArgSpace(1,T0), O_BUFF | O_NTILED, 8, 256,  4,  0, 0, 0, "");
	
	Object_T **PKerArgs_ker1 = AllocateKerArgs(5);
	k_idx=0;
	//RGB norm are at the beginning since they are locals to the two kernels in the group. 
	PKerArgs_ker1[k_idx++] = KerArg("R_norm",     KerArgSpace(1,T0),  O_BUFF | O_NTILED, 1, 1,  1,  0, 0, 0, "");
	PKerArgs_ker1[k_idx++] = KerArg("G_norm",     KerArgSpace(1,T0),  O_BUFF | O_NTILED, 1, 1,  1,  0, 0, 0, "");
	PKerArgs_ker1[k_idx++] = KerArg("B_norm",     KerArgSpace(1,T0),  O_BUFF | O_NTILED, 1, 1,  1,  0, 0, 0, "");
	PKerArgs_ker1[k_idx++] = KerArg("In",         KerArgSpace(1,T0),   O_IN  | O_DB | InOutL3,  Width, Height, 3,  0, 0, 0, "In");
	//Here ne need to add an aliased argument since O_IN | O_OUT | O_L2DB does not work together
	PKerArgs_ker1[k_idx++] = KerArgAliased("Out", KerArgSpace(1,T0),3, O_OUT | O_DB | InOutL3,  Width, Height, 3,  0, 0, 0, "Out");
	
	OpenKernelGroup(Name);

	UserKernel(BodyName_ker0,
			KernelIterSpace(2, IterTiledSpace(T0),IterParSpace(D0,1,1)),
			TILE_HOR,
			CArgs(2, TCArg(CNN_ArgDataTypeUns(1,1,1),"In"),
					 TCArg(CNN_ArgDataTypeUns(1,0,0),"Percentile")
				 ),
			Calls(3,
				Call(KerNameHistogram_prolog, LOC_LOOP_PROLOG,
					Bindings(3,
						K_Arg("R_hist",    KER_ARG), /* Histogram R buffer */
						K_Arg("G_hist",    KER_ARG), /* Histogram G buffer */
						K_Arg("B_hist",    KER_ARG)	 /* Histogram B buffer */
						)
				    ),
				Call(KerNameHistogram, LOC_LOOP,
					Bindings(6,
						K_Arg("In",    KER_ARG_TILE),	/* Input tile */
						K_Arg("In",  KER_ARG_TILE_W),   /* tile width */
						K_Arg("In",  KER_ARG_TILE_H),	/* tile height */
						K_Arg("R_hist",    KER_ARG),	/* Red   histogram */
						K_Arg("G_hist",    KER_ARG),	/* Green histogram */
						K_Arg("B_hist",    KER_ARG)    /* Blue  histogram */
						)
				    ),
				Call(KerNameHistogram_epilog, LOC_LOOP_EPILOG,
					Bindings(9,
						C_Arg("Percentile"),	        /* Input percentile */
						K_Arg("R_hist",    KER_ARG),	/* Red   histogram */
						K_Arg("G_hist",    KER_ARG),	/* Green histogram */
						K_Arg("B_hist",    KER_ARG),    /* Blue  histogram */
						K_Arg("R_norm",    KER_ARG),	/* Red   normalization value */
						K_Arg("G_norm",    KER_ARG),	/* Green normalization value */
						K_Arg("B_norm",    KER_ARG),	/* Blue  normalization value */
						K_Arg("In",   KER_ARG_W),
						K_Arg("In",   KER_ARG_H)
						)
				    )
			     ),
			PKerArgs_ker0
		  );
	UserKernel(BodyName_ker1,
			KernelIterSpace(1, IterTiledSpace(T0)),
			TILE_HOR,
			CArgs(2, TCArg(CNN_ArgDataTypeUns(1,1,1),"In"),
					 TCArg(CNN_ArgDataTypeUns(1,1,1),"Out")

				),
			Calls(1,
				Call(KerNameNormalization, LOC_LOOP,
					Bindings(7,
						K_Arg("In", KER_ARG_TILE),	     /* Input tile */
						K_Arg("Out", KER_ARG_TILE),	     /* Input tile */
						K_Arg("In",   KER_ARG_TILE_W),   /* tile width */
						K_Arg("In",   KER_ARG_TILE_H),	 /* tile height */
						K_Arg("R_norm", KER_ARG),	 /* Red   channel norm factor */
						K_Arg("G_norm", KER_ARG),	 /* Green channel norm factor */
						K_Arg("B_norm", KER_ARG)	 /* Blue  channel norm factor */
						)
				    )
			    ),
			PKerArgs_ker1
		  );
	
	CloseKernelGroup();
	CKernel_Arg_T **KCArgs = AllocateCArgs(3);
	int Ca=0;
	KCArgs[Ca++] = TCArg(CNN_ArgDataTypeUns(1,1,1), "In");
	KCArgs[Ca++] = TCArg(CNN_ArgDataTypeUns(1,1,1), "Out");
	KCArgs[Ca++] = TCArg(CNN_ArgDataTypeUns(1,0,0), "Percentile");

	Object_T **KArgs = AllocateKerArgs(3);
	int Ka=0;
	KArgs[Ka++] = KerGroupArg("In",  O_IN,  Width*Height,3, "In");
	KArgs[Ka++] = KerGroupArg("Out",  O_OUT,  Width*Height,3, "Out");
	KArgs[Ka++] = KerGroupArg("Percentile",  O_IN ,  1,1, "Percentile");

	UserKernelGroupK(Name,1,
			KCArgs, 0,
			Calls(2,
				UserKernelCall(BodyName_ker0, LOC_GROUP,
					Bindings(2,
						C_Arg("In"),
						C_Arg("Percentile")
						)
					),
				UserKernelCall(BodyName_ker1, LOC_GROUP,
					Bindings(2,
						C_Arg("In"),
						C_Arg("Out")
						)
					)
				),
			KArgs
			);

	return 0;
}


// Types of kernels are based on bayer filter first 4 pixel block:
// 
// IE for KerDeMosaicGRBG:
// *************************
// * Green *  Red  *  ...  *
// *************************
// * Blue  * Green *  ...  *
// *************************
// *  ...  *  ...  *  ...  *


int GenerateDeMosaic_OutCHW(char *Name, unsigned int Width, unsigned int Height, char In_L3,char Out_L3,BayerOrder_t bt){
	
	int in_l=1,out_l=3;
	char *KerName;

	if(Width%2!=0 || Height%2!=0){
		GenTilingError("GenerateDeMosaic_OutCHW needs dimension to be even...\n");
			return -1;
	}

	char *BodyName = AppendNames(Name, "Body");
	switch (bt){
		case BGGR:
			KerName = "KerDeMosaic_CHW_BGGR";
			break;
		case RGGB:
			KerName = "KerDeMosaic_CHW_RGGB";
			break;
		case GBRG:
			KerName = "KerDeMosaic_CHW_GBRG";
			break;
		case GRBG:
			KerName = "KerDeMosaic_CHW_GRBG";
			break;
		default:
			GenTilingError("Demosacing Order not implemented...\n");
			return -1;
	}

	if(In_L3 || Out_L3){ printf("IO in L3 not yet implemented"); return -1;}

	Object_T **PKerArgs = AllocateKerArgs(4);
	PKerArgs[0] = KerArg("In",   KerArgSpace(1,T0), O_IN  | O_DB,  Width, Height, 1,  1, 0, 0, "In"); //Preferred tile size 2
	PKerArgs[1] = KerArg("Out0", KerArgSpace(1,T0), O_OUT | O_DB, Width, Height,  1,  0, 0, 2, "Out0");
	PKerArgs[2] = KerArg("Out1", KerArgSpace(1,T0), O_OUT | O_DB, Width, Height,  1,  0, 0, 0, "Out1");
	PKerArgs[3] = KerArg("Out2", KerArgSpace(1,T0), O_OUT | O_DB, Width, Height,  1,  0, 0, 0, "Out2");
	
	OpenKernelGroup(Name);

	UserKernel(BodyName,
			KernelIterSpace(1, IterTiledSpace(T0)),
			TILE_HOR,
			CArgs(4, TCArg(CNN_ArgDataTypeUns(1,1,1),"In"),
					 TCArg(CNN_ArgDataTypeUns(1,1,1),"Out0"),
					 TCArg(CNN_ArgDataTypeUns(1,1,1),"Out1"),
					 TCArg(CNN_ArgDataTypeUns(1,1,1),"Out2")
				 ),
			Calls(1,
				Call(KerName, LOC_LOOP,
					Bindings(8,
						K_Arg("In", KER_ARG_TILE),	/* Input tile */
						K_Arg("Out0", KER_ARG_TILE),	/* Output tile */
						K_Arg("Out1", KER_ARG_TILE),	/* Output tile */
						K_Arg("Out2", KER_ARG_TILE),	/* Output tile */
						K_Arg("Out0", KER_ARG_TILE_W), /* tile width */
						K_Arg("Out0", KER_ARG_TILE_H),	 /* tile height */
						K_Arg("Out0", KER_ARG_TILELAST ),
						K_Arg("Out0", KER_ARG_TILEFIRST)
						)
				    )
			     ),
			PKerArgs
		  );
	//AddKernelInfos(BodyName, AT_KERINFO_OPER, LayerOp, 0);
	//AddKernelInfos(BodyName, AT_KERINFO_BANDWIDTH, LayerBandwidth, 0);
	AddKernelArgDim(BodyName, "In",   4, 1, Height, Width, 1);
	AddKernelArgDim(BodyName, "Out0", 4, 1, Height, Width, 1);
	AddKernelArgDim(BodyName, "Out1", 4, 1, Height, Width, 1);
	AddKernelArgDim(BodyName, "Out2", 4, 1, Height, Width, 1);
	CloseKernelGroup();
	CKernel_Arg_T **KCArgs = AllocateCArgs(2);
	int Ca=0;
	KCArgs[Ca++] = TCArg(CNN_ArgDataTypeUns(1,1,1), "In");
	KCArgs[Ca++] = TCArg(CNN_ArgDataTypeUns(1,1,1), "Out");
	Object_T **KArgs = AllocateKerArgs(7);
	int Ka=0;
	KArgs[Ka++] = KerGroupArg("In",     O_IN,  Width*Height*1,1, "In");
	KArgs[Ka++] = KerGroupArg("Out",    O_OUT, Width*Height*3,1, "Out");
	UserKernelGroup(Name,
			KCArgs,
			Calls(1,
				UserKernelCall(BodyName, LOC_GROUP,
					Bindings(4,
						C_Arg("In"),
						C_ArgPlusImmOffset("Out", 0),
						C_ArgPlusImmOffset("Out", Height * Width),
						C_ArgPlusImmOffset("Out", Height * Width * 2)

						)
					)
			     )
		       );


	return 0;
}

int GenerateDeMosaic_OutHWC(char *Name, unsigned int Width, unsigned int Height, char In_L3,char Out_L3,BayerOrder_t bt){
	char *KerName;

	if(Width%2!=0 || Height%2!=0){
		GenTilingError("Simple_DeMosaic_Resize needs dimension to be even...\n");
			return -1;
	}

	switch (bt){
		case GRBG:
			KerName = "KerDeMosaic_HWC_GRBG";
			break;
		case GBRG:
			KerName = "KerDeMosaic_HWC_GBRG";
			break;
		case BGGR:
			KerName = "KerDeMosaic_HWC_BGGR";
			break;
		case RGGB:
			KerName = "KerDeMosaic_HWC_RGGB";
			break;
		
		default:
			GenTilingError("Demosacing Order not implemented...\n");
			return -1;
	}

	int InL3 = In_L3?O_L2DB:0;
	int OutL3 = Out_L3?O_L2DB:0;

	UserKernel(Name,
		KernelIterSpace(1, IterTiledSpace(KER_ITER_TILE0)),
		TILE_HOR,
		CArgs(2, 
			TCArg("unsigned char *", "In"), 
			TCArg("unsigned char *", "Out")),
			Calls(1, Call(KerName, LOC_LOOP,
				Bindings(4, K_Arg("In", KER_ARG_TILE),
				        K_Arg("Out", KER_ARG_TILE_W),
				        K_Arg("Out", KER_ARG_TILE_H),
				        K_Arg("Out", KER_ARG_TILE)
				        ))),
		KerArgs(2,
			KerArg("In" , KerArgSpace(1,KER_ITER_TILE0) ,O_IN  | O_DB | InL3,  Width, Height, sizeof(char)  , 1, 0, 2, "In"),
			KerArg("Out", KerArgSpace(1,KER_ITER_TILE0) ,O_OUT | O_DB | OutL3, Width, Height, sizeof(char)*3, 0, 0, 0, "Out")
		)
	);

}

int Simple_DeMosaic_Resize(char *Name, unsigned int Width, unsigned int Height, char In_L3,char Out_L3,BayerOrder_t bt){

	char *KerName;

	if(Width%2!=0 || Height%2!=0){
		GenTilingError("Simple_DeMosaic_Resize needs dimension to be even...\n");
			return -1;
	}

	switch (bt){
		case GRBG:
			KerName = "KerDeMosaicAndResizeGRBG";
			break;
		case GBRG:
			KerName = "KerDeMosaicAndResizeGBRG";
			break;
		case BGGR:
			KerName = "KerDeMosaicAndResizeBGGR";
			break;
		case RGGB:
			KerName = "KerDeMosaicAndResizeRGGB";
			break;
		
		default:
			GenTilingError("Demosacing Order not implemented...\n");
			return -1;
	}

	int InL3 = In_L3?O_L2DB:0;
	int OutL3 = Out_L3?O_L2DB:0;

	UserKernel(Name,
		KernelIterSpace(1, IterTiledSpace(KER_ITER_TILE0)),
		TILE_HOR,
		CArgs(2, 
			TCArg("unsigned char *", "In"), 
			TCArg("unsigned char *", "Out")),
			Calls(1, Call(KerName, LOC_LOOP,
				Bindings(4, K_Arg("In", KER_ARG_TILE),
				        K_Arg("Out", KER_ARG_TILE_W),
				        K_Arg("Out", KER_ARG_TILE_H),
				        K_Arg("Out", KER_ARG_TILE)
				        ))),
		KerArgs(2,
			KerArg("In" , KerArgSpace(1,KER_ITER_TILE0) ,O_IN  | O_DB | InL3,  Width, Height,     sizeof(char)  , 0, 0, 2, "In"),
			KerArg("Out", KerArgSpace(1,KER_ITER_TILE0) ,O_OUT | O_DB | OutL3, Width/2, Height/2, sizeof(char)*3, 0, 0, 0, "Out")
		)
	);
}