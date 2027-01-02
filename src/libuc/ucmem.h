/* ucmem HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* memory allocation facility */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-05, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	UCMEM_INCLUDE
#define	UCMEM_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define	UCMEM_CUR	struct ucmem_cursor
#define	UCMEM_ENT	struct ucmem_entry
#define	UCMEM_STATS	struct ucmem_status


struct ucmem_cursor {
	void		*mcp ;		/* Mall-Cursor-Pointer */
} ; /* end struct (ucmem_cursor) */

struct ucmem_entry {
	caddr_t		addr ;
	size_t		asize ;
} ; /* end struct (ucmem_entry) */

enum ucmallsets {
	ucmallset_off,
	ucmallset_on,
	ucmallset_overlast
} ; /* end enum (ucmallsets) */

struct ucmem_status {
	ulong		err_underflow ;
	ulong		err_overflow ;
	ulong		err_noalloc ;
	ulong		err_nofree ;
	ulong		num_allocs ;
	ulong		num_malloc ;
	ulong		num_valloc ;
	ulong		num_calloc ;
	ulong		num_realloc ;
	ulong		num_frees ;
	ulong		num_outmax ;
	ulong		out_size ;
	ulong		out_sizemax ;
	int		err_rs ;
} ; /* end structure (ucmem_stats) */

typedef	UCMEM_STATS	ucmem_stats ;
typedef	UCMEM_CUR	ucmem_cur ;
typedef	UCMEM_ENT	ucmem_ent ;

EXTERNC_beg
    extern int uc_malloc	(int,void *) noex ;
    extern int uc_valloc	(int,void *) noex ;
    extern int uc_calloc	(int,int,void *) noex ;
    extern int uc_realloc	(void *,int,void *) noex ;
    extern int uc_free		(void *) noex ;
    extern int uc_mallset	(int) noex ;
    extern int uc_mallcount	(ulong *) noex ;
    extern int uc_mallout	(ulong *) noex ;
    extern int uc_mallstats	(ucmem_stats *) noex ;
    extern int uc_mallpresent	(cvoid *) noex ;
    extern int uc_mincoreset	(void *,size_t,char *) noex ;
EXTERNC_end

EXTERNC_beg
    extern int mem_strw		(cchar *,int,cchar **) noex ;
    extern int mem_mall		(int,void *) noex ;
    extern int mem_vall		(int,void *) noex ;
    extern int mem_call		(int,int,void *) noex ;
    extern int mem_rall		(void *,int,void *) noex ;
    extern int mem_free		(void *) noex ;
    extern int ucmem_curbeg	(ucmem_cur *) noex ;
    extern int ucmem_curend	(ucmem_cur *) noex ;
    extern int ucmem_curenum	(ucmem_cur *,ucmem_ent *) noex ;
EXTERNC_end
    
#ifdef	__cplusplus
namespace libuc {
    struct mems {
	int strw	(cchar *,int,cchar **) noex ;
	int mall	(int,void *) noex ;
	int vall	(int,void *) noex ;
	int call	(int,int,void *) noex ;
	int rall	(void *,int,void *) noex ;
	int free	(void *) noex ;
	int sysbuf	(int,void *) noex ;
	int ps		(void *) noex ;
	int ma		(void *) noex ;
	int ml		(char **) noex ;
	int mn		(char **) noex ;
	int mp		(char **) noex ;
	int nn		(char **) noex ;	/* name system node */
	int un		(char **) noex ;	/* name system user */
	int gn		(char **) noex ;	/* name system group */
	int pn		(char **) noex ;	/* name system project */
	int protname	(char **) noex ;	/* name network prot */
	int netwname	(char **) noex ;	/* name network netw */
	int hostname	(char **) noex ;	/* name network host */
	int servname	(char **) noex ;	/* name network serv */
	int ut		(void *) noex ;		/* entry */
	int pw		(void *) noex ;		/* entry */
	int sp		(void *) noex ;		/* entry */
	int ua		(void *) noex ;		/* entry */
	int gr		(void *) noex ;		/* entry */
	int pj		(void *) noex ;		/* entry */
	int pr		(void *) noex ;		/* entry */
	int nw		(void *) noex ;		/* entry */
	int ho		(void *) noex ;		/* entry */
	int sv		(void *) noex ;		/* entry */
	int fs		(char **) noex ;	/* name system file-system */
	int sn		(char **) noex ;	/* name system symbol */
	int zn		(char **) noex ;	/* name zone (abbreviation) */
	int zi		(char **) noex ;	/* name zone-info */
	int ad		(char **) noex ;	/* buffer (mail-address) */
	int mailaddr	(char **) noex ;	/* buffer (mail-address) */
	int mallset	(int) noex ;
	int mallcount	(ulong *) noex ;
	int mallout	(ulong *) noex ;
	int mallstats	(ucmem_stats *) noex ;
	int mallpresent	(cvoid *) noex ;
        int curbeg	(ucmem_cur *) noex ;
        int curend	(ucmem_cur *) noex ;
        int curenum	(ucmem_cur *,ucmem_ent *) noex ;
    } ; /* end struct (mems) */
    extern mems		mem ;
} /* end namespace (libuc) */
#endif /* __cplusplus */


#endif /* UCMEM_INCLUDE */


