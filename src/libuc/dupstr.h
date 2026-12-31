/* dupstr HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* create a (writable) duplicate of a string */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-01, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	DUPSTR_INCLUDE
#define	DUPSTR_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define	DUPSTR		struct dupstr_head
#define	DUPSTR_SHORTLEN	32


struct dupstr_head {
	char		*as ;	/* allocated string */
	char		buf[DUPSTR_SHORTLEN+1] ;
} ; /* end struct */

#ifdef	__cplusplus
enum dupstrmems {
	dupstrmem_finish,
	dupstrmem_overlast
} ; /* end enum */
struct dupstr ;
struct dupstr_co {
	dupstr		*op = nullptr ;
	int		w = -1 ;
	void operator () (dupstr *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	operator int () noex ;
	int operator () () noex { 
	    return operator int () ;
	} ; /* end */
} ; /* end struct (dupstr_co) */
struct dupstr : dupstr_head {
	dupstr_co	finish ;
	dupstr() noex {
	    finish(this,dupstrmem_finish) ;
	    as = nullptr ;
	} ; /* end ctor */
	dupstr(const dupstr &) = delete ;
	dupstr &operator = (const dupstr &) = delete ;
	int start	(cchar *,int,char **) noex ;
	void dtor() noex ;
	destruct dupstr() {
	    if (as) dtor() ;
	} ; /* end destruct */
} ; /* end struct (dupstr) */
#else	/* __cplusplus */
typedef DUPSTR		dupstr ;
#endif /* __cplusplus */

EXTERNC_beg
    extern int	dupstr_start(dupstr *,cchar *,int,char **) noex ;
    extern int	dupstr_finish(dupstr *) noex ;
EXTERNC_end


#endif /* DUPSTR_INCLUDE */


