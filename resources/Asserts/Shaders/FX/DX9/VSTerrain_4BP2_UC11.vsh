//	$Revision$		$Author$ 	$DateTime$
//------------------------------------------------------------------------------------------------
//
//  *****************   FIRAXIS GAME ENGINE   ********************
//
//  FILE:    VSTerrain_4BP2_11.vsh
//
//  AUTHOR:  Bart Muzzin - 19/03/2004
//
//  PURPOSE: 2nd pass of a terrain shader that does four texture blends
//
//------------------------------------------------------------------------------------------------
//  Copyright (c) 2004 Firaxis Games, Inc. All rights reserved.
//------------------------------------------------------------------------------------------------

#define ALPHA_REG	v5
#define COLOR_REG	dcl_color2
#define TEXTURE_1
#define TEXTURE_2
#define TEXTURE_3
#define TEXTURE_4

vs_1_1

#include "VSTerrain_Base_UC11.vsh"
