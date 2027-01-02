/* uptprime HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* UNIX® POSIX Thread manipulation */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-08-20, David A­D­ Morano
	Originally written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	UPTPRIME_INCLUDE
#define	UPTPRIME_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<pthread.h>		/* POSIX® */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<pta.h>			/* LIBU */


EXTERNC_beg
    typedef int (*uptsub_f)(void *) noex ;
EXTERNC_end

EXTERNC_beg
    extern int uptcreate(pthread_t *,pthread_attr_t *,uptsub_f,void *) noex ;
    extern int uptexit(int) noex ;
    extern int uptonce(pthread_once_t *,void_f) noex ;
    extern int uptjoin(pthread_t,int *) noex ;
    extern int uptdetach(pthread_t) noex ;
    extern int uptcancel(pthread_t) noex ;
    extern int uptkill(pthread_t,int) noex ;
    extern int uptsetschedparam(pthread_t,int,SCHEDPARAM *) noex ;
    extern int uptgetschedparam(pthread_t,int *,SCHEDPARAM *) noex ;
    extern int uptgetconcurrency() noex ;
    extern int uptsetconcurrency(int) noex ;
    extern int uptsetcancelstate(int,int *) noex ;
    extern int uptsetcanceltype(int,int *) noex ;
    extern int upttestcancel() noex ;
    extern int uptequal(pthread_t,pthread_t) noex ;
    extern int uptself(pthread_t *) noex ;
    extern int uptncpus(int) noex ;
EXTERNC_end


#endif /* UPTPRIME_INCLUDE */


