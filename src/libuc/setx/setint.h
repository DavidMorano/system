/* setint HEADER */
/* charset=ISO8859-1 */
/* lang=C++11 */

/* unordered set of integers */
/* version %I% last-modified %G% */


/* Copyright © 2013 David A­D­ Morano.  All rights reserved. */

#ifndef	SETINT_INCLUDE
#define	SETINT_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define	SETINT		struct setint_head
#define	SETINT_CUR	struct setint_cursor


struct setint_cursor {
	void		*interp ;
} ; /* end struct */

struct setint_head {
	void		*setp ;
} ; /* end struct */

typedef SETINT		setint ;
typedef SETINT_CUR	setint_cur ;

EXTERNC_beg
    extern int setint_start	(setint *) noex ;
    extern int setint_finish	(setint *) noex ;
    extern int setint_addval	(setint *,int) noex ;
    extern int setint_delval	(setint *,int) noex ;
    extern int setint_count	(setint *) noex ;
    extern int setint_mkvec	(setint *,int *) noex ;
    extern int setint_extent	(setint *) noex ;
    extern int setint_curbegin	(setint *,setint_cur *) noex ;
    extern int setint_curenum	(setint *,setint_cur *,int *) noex ;
    extern int setint_curend	(setint *,setint_cur *) noex ;
    extern int setint_find	(setint *,int) noex ;
EXTERNC_end


#endif /* SETINT_INCLUDE */


