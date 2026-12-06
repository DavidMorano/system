/* mkdirlist HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* create a list of the newsgroup directories */
/* version %I% last-modified %G% */


/* revision history:

	= 1994-04-13, David A­D­ Morano
	This is new so that we can track directory visits for
	duplicates.


*/

/* Copyright © 1994 David A­D­ Morano.  All rights reserved. */
/* Use is subject to license terms. */

#ifndef	MKDIRLIST_INCLUDE
#define	MKDIRLIST_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<sys/types.h>		/* POSIX® |mode_t| */
#include	<sys/stat.h>		/* POSIX® |dev_t| + |ino_t| */
#include	<time.h>		/* CSTD |time_t| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<monthname.h>		/* LIBUC */
#include	<vechand.h>		/* LIBUC */


#define	MKDIRLIST		struct mkdirlist_head
#define	MKDIRLIST_EFL		struct mkdirlist_eflags
#define	MKDIRLIST_ENT		struct mkdirlist_entry
#define	MKDIRLIST_MAGIC		0x8987372A


struct mkdirlist_head {
	vechand		*dlp ;		/* Directory-List-Pointer */
	uint		magval ;
} ; /* end struct */

struct mkdirlist_eflags {
	uint		excl:3 ;	/* ??? */
	uint		options:1 ;	/* directory has options file */
	uint		subscribe:1 ;	/* subscribed in user file? */
	uint		seen:1 ;	/* already written out to user file */
	uint		show:1 ;	/* display to user */
	uint		link:1 ;	/* has been linked to another */
} ; /* end struct */

struct mkdirlist_entry {
	cchar		*name ;
	MKDIRLIST_ENT	*link ;
	ino_t		ino ;
	time_t		mtime ;
	time_t		utime ;
	dev_t		dev ;
	MKDIRLIST_EFL	fl ;
	int		nlen ;
	int		narticles ;
	int		order ;
	mode_t		mode ;
} ; /* end struct */

typedef MKDIRLIST	mkdirlist ;
typedef MKDIRLIST_EFL	mkdirlist_efl ;
typedef MKDIRLIST_ENT	mkdirlist_ent ;

EXTERNC_begin
    extern int mkdirlist_start		(mkdirlist *,cchar *,cchar *) noex ;
    extern int mkdirlist_link		(mkdirlist *) noex ;
    extern int mkdirlist_defshow	(mkdirlist *) noex ;
    extern int mkdirlist_sort		(mkdirlist *) noex ;
    extern int mkdirlist_get		(mkdirlist *,int,
	    					mkdirlist_ent **) noex ;
    extern int mkdirlist_ung		(mkdirlist *,cchar *,time_t,
	    					int,int) noex ;
    extern int mkdirlist_showdef	(mkdirlist *) noex ;
    extern int mkdirlist_show		(mkdirlist *,cchar *,int) noex ;
    extern int mkdirlist_audit		(mkdirlist *) noex ;
    extern int mkdirlist_finish		(mkdirlist *) noex ;
EXTERNC_end


#endif /* MKDIRLIST_INCLUDE */


