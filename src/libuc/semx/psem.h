/* psem HEADER (POSIX® Semaphore) */
/* charset=ISO8859-1 */
/* lang=C20 */

/* POSIX© unnamed Semaphore (PSEM) */
/* version %I% last-modified %G% */


/* revision history:

	= 1999-07-28, David A-D- Morano
	Originally written for Rightcore Network Services.

*/

/* Copyright © 1999 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Object:
	psem

	Description:
	This obect implements a (real or emulated) "unnamed" POSIX®
	semaphore.

	Notes:
	1. Yes.  Apple-Darwin does not support unnamed POSIX® 
	semaphores.  So when on Apple-Darwin, I substitute my own
	emulated POSIX® semaphores.  On a normal operating system,
	I used real POSIX® semaphores.

*******************************************************************************/

#ifndef	PSEM_INCLUDE
#define	PSEM_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define	PSEM		struct psem_head
#define	PSEM_MAGIC	0x31419879


struct psem_head {
    	void		*subobj ;
} ; /* end struct */

#ifdef	__cplusplus
enum psemmems {
	psemmem_wait,
	psemmem_waiter,
	psemmem_trywait,
	psemmem_post,
	psemmem_count,
    	psemmem_destroy,
	psemmem_overlast
} ; /* end enum */
struct psem ;
struct psem_cr {
	psem		*op = nullptr ;
	void operator () (psem *p) noex {
	    op = p ;
	} ; /* end */
	int operator () (int = 0,int = -1) noex ;
	operator int () noex {
	    return operator () () ;
	} ; /* end */
} ; /* end struct (psem_cr) */
struct psem_co {
	psem		*op = nullptr ;
	int		w = -1 ;
	void operator () (psem *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	int operator () (int = -1) noex ;
	operator int () noex {
	    return operator () () ;
	} ; /* end */
} ; /* end struct (psem_co) */
struct psem : psem_head {
    	psem_cr		create ;
	psem_co		wait ;
	psem_co		waiter ;
	psem_co		trywait ;
	psem_co		post ;
	psem_co		count ;
	psem_co		destroy ;
	psem() noex {
	    create	(this) ;
	    wait	(this,psemmem_wait) ;
	    waiter	(this,psemmem_waiter) ;
	    trywait	(this,psemmem_trywait) ;
	    post	(this,psemmem_post) ;
	    count	(this,psemmem_count) ;
	    destroy	(this,psemmem_destroy) ;
	    subobj	= nullptr ;
	} ; /* end ctor */
	psem(const psem &) = delete ;
	psem &operator = (const psem &) = delete ;
	void dtor	() noex ;
	operator int	() noex ;
	destruct psem() {
	    if (subobj) dtor() ;
	} ; /* end */
} ; /* end struct (psem) */
#else	/* __cplusplus */
typedef PSEM		psem ;
#endif /* __cplusplus */

EXTERNC_beg
    extern int	psem_create	(psem *,int,int) noex ;
    extern int	psem_destroy	(psem *) noex ;
    extern int	psem_wait	(psem *) noex ;
    extern int	psem_waiter	(psem *,int) noex ;
    extern int	psem_trywait	(psem *) noex ;
    extern int	psem_post	(psem *) noex ;
    extern int	psem_count	(psem *) noex ;
EXTERNC_end


#endif /* PSEM_INCLUDE */


