/* ucgetpid HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* slightly tuned UNIX® look-alike for |getpid(2)| */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-01, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	UCGETPID_INCLUDE
#define	UCGETPID_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int	uc_getpid() noex ;
    extern int	uc_setpid(pid_t) noex ;
EXTERNC_end

#ifdef	__cplusplus
namespace libuc {
    struct ucpider {
    	operator int () noex ;
	int operator () () noex {
	    return operator int () ;
	} ; /* end */
    } ; /* end struct (ucpider) */
    struct ucsider {
    	operator int () noex ;
	int operator () () noex {
	    return operator int () ;
	} ; /* end */
    } ; /* end struct (ucsider) */
} /* end namespace (libuc) */
#endif /* __cplusplus */

#ifdef	__cplusplus
    extern libuc::ucpider	ucpid ;
    extern libuc::ucsider	ucsid ;
#endif /* __cplusplus */


#endif /* UCGETPID_INCLUDE */


