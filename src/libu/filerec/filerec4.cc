/* filerec4 SUPPORT (Module-Implementation-Unit) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* implement a map container of blocks (of a given structure) */
/* version %I% last-modified %G% */


/* revision history:

	= 2011-04-12, David A­D­ Morano
	This code was originally written.  Only the introduction
	of C++11 has allowed this (finally), due to the addition
	(in C++11) of |unordered_map(3c++)|.

*/

/* Copyright © 2011 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	filerec (File-Record)

	Description:
	This object implements a set (an un-ordered set) with a key
	consisting of device and inode numbers.

	Symopsis:
	int filerec_start(int n = 0) noex

	Arguments:
	n		suggested starting length

	Returns:
	>=0		ok
	<0		error (system-return)

*******************************************************************************/

module ;

#include	<envstandards.h>	/* ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<new>			/* C++STD */
#include	<utility>		/* C++STD |pair(3c++)| */
#include	<unordered_set>		/* C++STD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<ulogerror.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

module filerec ;

/* local defines */


/* imported namespaces */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */


/* local variables */


/* exported variables */


/* exported subroutines */


/* local subroutines (methods) */

bool filerec_iter::operator != (const filerec_iter &oit) noex {
    	return (baseit != oit.baseit) ;
} /* end method */

bool filerec_iter::operator == (const filerec_iter &oit) noex {
    	return (baseit == oit.baseit) ;
} /* end method */

filerec_ent filerec_iter::operator * () noex {
    	return *baseit ;
} /* end method */

filerec_iter filerec_iter::operator + (int n) const noex {
    	filerec_iter	it(*this) ;
	for (int i = 0 ; i < n ; i += 1) {
	    ++it.baseit ;
	} /* end for */
	return it ;
} /* end method */

filerec_iter &filerec_iter::operator += (int) noex {
    	return *this ;
} /* end method */

filerec_iter filerec_iter::operator ++ () noex /* pre */ {
    	++baseit ;
	return *this ;
} /* end method */

filerec_iter filerec_iter::operator ++ (int) noex /* post */ {
    	filerec_iter	it(*this) ;
    	++baseit ;
	return it ;
} /* end method */


