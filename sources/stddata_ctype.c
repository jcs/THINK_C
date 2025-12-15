/*
	Routines for LightspeedCª

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.
*/

#ifndef	_ctypeh_
#include "ctype.h"
#endif

char __ctype[257] =
{
		0,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_|_space_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_, /* 5 */
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_|_space_,
		_cntrl_|_ascii_|_space_,/* 10 */
		_cntrl_|_ascii_|_space_,
		_cntrl_|_ascii_|_space_,
		_cntrl_|_ascii_|_space_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_, /* 15 */
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_, /* 20 */
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_, /* 25 */
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_,
		_cntrl_|_ascii_, /* 30 */
		_cntrl_|_ascii_,
		_space_|_ascii_, /* 32 */
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_, /* 35 */
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_, /* 40 */
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_, /* 45 */
		_ascii_|_punct_,
		_ascii_|_punct_,
		_digit_|_hex_|_octal_|_ascii_, /* 48 '0' */
		_digit_|_hex_|_octal_|_ascii_,
		_digit_|_hex_|_octal_|_ascii_, /* 50 */
		_digit_|_hex_|_octal_|_ascii_,
		_digit_|_hex_|_octal_|_ascii_,
		_digit_|_hex_|_octal_|_ascii_,
		_digit_|_hex_|_octal_|_ascii_,
		_digit_|_hex_|_octal_|_ascii_, /* 55 '7' */
		_digit_|_hex_|_ascii_,
		_digit_|_hex_|_ascii_, /* 57 '9' */
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_, /* 60 */
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_,
		_alpha_|_hex_|_ascii_, /* 65 'A' */
		_alpha_|_hex_|_ascii_,
		_alpha_|_hex_|_ascii_,
		_alpha_|_hex_|_ascii_,
		_alpha_|_hex_|_ascii_,
		_alpha_|_hex_|_ascii_, /* 70 'F' */
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_, /* 75 */
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_, /* 80 */
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_, /* 85 */
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_, /* 90 'Z' */
		_ascii_|_punct_, /* '[' */
		_ascii_|_punct_, /* '\' */
		_ascii_|_punct_, /* ']' */
		_ascii_|_punct_, /* '^' */
		_ascii_|_punct_, /* 95 '_' */
		_ascii_|_punct_,
		_alpha_|_ascii_|_hex_, /* 97 'a' */
		_alpha_|_ascii_|_hex_,
		_alpha_|_ascii_|_hex_,
		_alpha_|_ascii_|_hex_, /* 100 */
		_alpha_|_ascii_|_hex_,
		_alpha_|_ascii_|_hex_, /* 102 'f' */
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_, /* 105 */
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_, /* 110 */
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_, /* 115 */
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_,
		_alpha_|_ascii_, /* 120 */
		_alpha_|_ascii_,
		_alpha_|_ascii_, /* 122 'z' */
		_ascii_|_punct_,
		_ascii_|_punct_,
		_ascii_|_punct_, /* 125 */
		_ascii_|_punct_,
		_cntrl_|_ascii_, /* 127 */
		0, /* _ascii_, 10-Jun-86 */		 /* 128 */
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, /* 144 */
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, /* 160 */
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, /* 176 */
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, /* 192 */
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, /* 208 */
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, /* 224 */
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, /* 240 */
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0	 /* 255 */
};

