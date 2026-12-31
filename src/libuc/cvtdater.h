/* cvtdater HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* date conversion object */
/* version %I% last-modified %G% */


/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	CVTDATER_INCLUDE
#define	CVTDATER_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<time.h>		/* POSIX® |time_t| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define	CVTDATER	struct cvtdater_head


struct cvtdater_head {
	time_t		daytime ;
} ; /* end struct (cvtdater_head) */

#ifdef	__cplusplus
enum cvtdatermems {
	cvtdatermem_finish,
	cvtdatermem_overlast
} ; /* end enum (cvtdatermems) */
struct cvtdater ;
struct cvtdater_co {
	cvtdater	*op = nullptr ;
	int		w = -1 ;
	void operator () (cvtdater *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	operator int () noex ;
	int operator () () noex { 
	    return operator int () ;
	} ; /* end */
} ; /* end struct (cvtdater_co) */
struct cvtdater : cvtdater_head {
	cvtdater_co	finish ;
	cvtdater() noex {
	    finish(this,cvtdatermem_finish) ;
	    daytime = 0 ;
	} ; /* end ctor */
	cvtdater(const cvtdater &) = delete ;
	cvtdater &operator = (const cvtdater &) = delete ;
	int start	(time_t = 0L) noex ;
	int load	(time_t *,cchar *,int = -1) noex ;
	void dtor	() noex ;
	destruct cvtdater() {
	    if (daytime) dtor() ;
	} ; /* end */
} ; /* end struct (cvtdater) */
#else	/* __cplusplus */
typedef CVTDATER	cvtdater ;
#endif /* __cplusplus */

EXTERNC_beg
    extern int	cvtdater_start	(cvtdater *,time_t) noex ;
    extern int	cvtdater_load	(cvtdater *,time_t *,cchar *,int) noex ;
    extern int	cvtdater_finish	(cvtdater *) noex ;
EXTERNC_end


#endif /* CVTDATER_INCLUDE */


