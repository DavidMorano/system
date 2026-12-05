/* ucpwcache HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* UNIX® password entry fetching */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-01, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	UCPWCACHE_INCLUDE
#define	UCPWCACHE_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/types.h>		/* POSIX® system types */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<ucentpw.h>		/* LIBUC */


#define	UCPWCACHE_ST		struct ucpwcache_stats
#define	UCPWCACHE_MAX		120	/* max cache entries */
#define	UCPWCACHE_TTL		(20*60)	/* entry time-out in seconds */
#define	UCPWCACHE_TOLOCK	5


struct ucpwcache_stats {
	uint		nmax ;		/* maximum number of entries */
	uint		ttl ;		/* time-to-live */
	uint		nent ;
	uint		acc ;
	uint		phit, nhit ;
	uint		pmis, nmis ;
} ; /* end struct (ucpwcache_stats) */

typedef UCPWCACHE_ST	ucpwcache_st ;

EXTERNC_beg
    extern int ucpwcache_init() noex ;
    extern int ucpwcache_name(ucentpw *,char *,int,cchar *) noex ;
    extern int ucpwcache_uid(ucentpw *,char *,int,uid_t) noex ;
    extern int ucpwcache_getstat(ucpwcache_st *) noex ;
    extern int ucpwcache_setparam(int,int) noex ;
    extern int ucpwcache_fini() noex ;
EXTERNC_end


#endif /* UCPWCACHE_INCLUDE */


