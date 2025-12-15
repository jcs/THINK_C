/*
	max and min routines for LightspeedCª

	(C) Copyright 1985, 1986. THINK Technologies, Inc.  All rights reserved.
*/

#line 0 min
int	min(v1,v2)
int	v1,v2;
{
	if (v1 < v2) return (v1);
	
	return (v2);
}

#line 0 max
int	max(v1,v2)
int	v1,v2;
{
	if (v1 > v2) return (v1);
	
	return (v2);
}
