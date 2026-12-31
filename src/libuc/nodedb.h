/* nodedb HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* magement for the NODE-DB file */
/* version %I% last-modified %G% */


/* revision history:

	= 2004-05-25, David A­D­ Morano
	This subroutine was adopted for use as the node-database
	reader.

****/

/* Copyright © 2004,2013 David A­D­ Morano.  All rights reserved. */

#ifndef	NODEDB_INCLUDE
#define	NODEDB_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<time.h>		/* CSTD |time_t| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<vecobj.h>		/* LIBUC */
#include	<hdb.h>			/* LIBUC */


#define	NODEDB			struct nodedb_head
#define	NODEDB_CUR		struct nodedb_cursor
#define	NODEDB_ENT		struct nodedb_entry
#define	NODEDB_MAGIC		0x31415926
#define	NODEDB_NFILES		3
#define	NODEDB_DEFENTS		10
#define	NODEDB_ENTLENMULT	4	/* entry-length multiplier */


struct nodedb_cursor {
	hdb_cur		*ecp ;
	int		i ;
} ; /* end struct (nodedb_cursor) */

struct nodedb_head {
	vecobj		*filep ;		/* files-pointer */
	hdb		*entsp ;		/* entries-pointer */
	time_t		checktime ;
	uint		magval ;
	int		cursors ;
	int		entbuflen ;		/* <- public member */
} ; /* end struct (nodedb_head) */

struct nodedb_entry {
	cchar		*(*keys)[2] ;
	cchar		*svc ;
	cchar		*clu ;
	cchar		*sys ;
	int		nkeys ;
	int		esize ;		/* entry-size */
	int		fi ;		/* file index */
} ; /* end struct (nodedb_entry) */

typedef NODEDB		nodedb ;
typedef NODEDB_CUR	nodedb_cur ;
typedef NODEDB_ENT	nodedb_ent ;

EXTERNC_beg
    extern int nodedb_open(nodedb *,cchar *) noex ;
    extern int nodedb_fileadd(nodedb *,cchar *) noex ;
    extern int nodedb_curbegin(nodedb *,nodedb_cur *) noex ;
    extern int nodedb_curend(nodedb *,nodedb_cur *) noex ;
    extern int nodedb_curenum(nodedb *,nodedb_cur *,nodedb_ent *,
		char *,int) noex ;
    extern int nodedb_fetch(nodedb *,cchar *,nodedb_cur *,
		nodedb_ent *,char *,int) noex ;
    extern int nodedb_check(nodedb *,time_t) noex ;
    extern int nodedb_close(nodedb *) noex ;
EXTERNC_end


#endif /* NODEDB_INCLUDE */


