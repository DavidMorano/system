/* usupport_toxc HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* convert a single character to a given case */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-04-10, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	USUPPORTTOXC_INCLUDE
#define	USUPPORTTOXC_INCLUDE
#ifdef	__cplusplus /* (C++ only) */


#include	<envstandards.h>	/* MUST be first to configure */
#include	<climits>		/* |UCHAR_MAX| */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


namespace libu {
    inline int tobc	(int ch) noex {
	return (ch & UCHAR_MAX) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    extern int tolc	(int ch) noex ;
    extern int touc	(int ch) noex ;
    extern int tofc	(int ch) noex ;
} /* end namespace (libu) */

namespace libu {
    inline int toic	(int ch) noex {
	return touc(ch) ;
    } /* end subroutine */
} /* end namespace (libu) */

namespace libu {
    inline char chtobc	(int ch) noex {
	return char(tobc(ch)) ;
    } /* end subroutine */
    inline char chtolc	(int ch) noex {
	return char(tolc(ch)) ;
    } /* end subroutine */
    inline char chtouc	(int ch) noex {
	return char(touc(ch)) ;
    } /* end subroutine */
    inline char chtofc	(int ch) noex {
	return char(tofc(ch)) ;
    } /* end subroutine */
    inline char chtoic	(int ch) noex {
	return char(touc(ch)) ;
    } /* end subroutine */
} /* end namespace (libu) */


#endif /* __cplusplus (C++ only) */
#endif /* USUPPORTTOXC_INCLUDE */


