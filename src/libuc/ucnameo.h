/* ucnameo HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* UNIX® information (a cache for |uname(2)| and sisters) */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-01, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	UCNAMEO_INCLUDE
#define	UCNAMEO_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define	UCNAMEO		struct ucnameo_head


struct ucnameo_head {
	cchar		*sysname ;
	cchar		*nodename ;
	cchar		*release ;
	cchar		*version ;
	cchar		*machine ;
	char		*a ;		/* the memory-allocation */
} ; /* end struct */

#ifdef	__cplusplus
enum ucnameomems {
	ucnameomem_start,
	ucnameomem_finish,
	ucnameomem_overlast
} ; /* end enum (ucnameomems) */
struct ucnameo ;
struct ucnameo_co {
	ucnameo		*op = nullptr ;
	int		w = -1 ;
	void operator () (ucnameo *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	operator int () noex ;
	int operator () () noex { 
	    return operator int () ;
	} ; /* end */
} ; /* end struct (ucnameo_co) */
struct ucnameo : ucnameo_head {
	ucnameo_co	start ;
	ucnameo_co	finish ;
	ucnameo() noex {
	    start	(this,ucnameomem_start) ;
	    finish	(this,ucnameomem_finish) ;
	    a		= nullptr ;
	} ; /* end ctor */
	ucnameo(const ucnameo &) = delete ;
	ucnameo &operator = (const ucnameo &) = delete ;
	void dtor	() noex ;
	destruct ucnameo() {
	    if (a) dtor() ;
	} ; /* end */
} ; /* end struct (ucnameo) */
#else	/* __cplusplus */
typedef UCNAMEO		ucnameo ;
#endif /* __cplusplus */

EXTERNC_beg
    extern int ucnameo_start	(ucnameo *) noex ;
    extern int ucnameo_finish	(ucnameo *) noex ;
EXTERNC_end


#endif /* UCNAMEO_INCLUDE */


