/* usupport_cmpstrkw HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* c-string comparisons w/ maximum length and case variations */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-09-10, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	USUPPORTCMPSTRKW_INCLUDE
#define	USUPPORTCMPSTRKW_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


namespace libu {
    extern int	cmpstrkwbc	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkwic	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkwfc	(cchar *,cchar *,int) noex ;
} /* end namespace (libu) */

namespace libu {
    inline int cmpstrkw		(cchar *a,cchar *sp,int sl) noex {
    	return cmpstrkwbc(a,sp,sl) ;
    } /* end */
} /* end namespace (libu) */

namespace libu {
    extern int	cmpstrkwbco	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkwbcr	(cchar *,cchar *,int) noex ;
} /* end namespace (libu) */

namespace libu {
    extern int	cmpstrkwico	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkwicr	(cchar *,cchar *,int) noex ;
} /* end namespace (libu) */

namespace libu {
    extern int	cmpstrkwfco	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkwfcr	(cchar *,cchar *,int) noex ;
} /* end namespace (libu) */

namespace libu {
    extern int	cmpstrkwøbco	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkwøbcr	(cchar *,cchar *,int) noex ;
} /* end namespace (libu) */

namespace libu {
    extern int	cmpstrkwøico	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkwøicr	(cchar *,cchar *,int) noex ;
} /* end namespace (libu) */

namespace libu {
    extern int	cmpstrkwøfco	(cchar *,cchar *,int) noex ;
    extern int	cmpstrkwøfcr	(cchar *,cchar *,int) noex ;
} /* end namespace (libu) */

namespace libu {
    inline int cmpstrkwøbc	(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrkwøbco(s1,s2,n) ;
    } /* end */
    inline int cmpstrkwøic	(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrkwøico(s1,s2,n) ;
    } /* end */
    inline int cmpstrkwøfc	(cchar *s1,cchar *s2,int n) noex {
    	return cmpstrkwøfco(s1,s2,n) ;
    } /* end */
} /* end namespace (libu) */


#endif /* USUPPORTCMPSTRKW_INCLUDE */


