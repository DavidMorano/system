/* fsdir HEADER (Darwin) */
/* charset=ISO8859-1 */
/* lang=C20 */

/* UNIX® file system dirextory operations */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Object:
	fsdir

	Description:
	Traverse a directory and read out the entries.

	Implementation-note:
	I employ a sub-object (named |posixdir(3u)|) to actually
	implement the whole "fsdir" functionality.

*******************************************************************************/

#ifndef	FSDIR_INCLUDE
#define	FSDIR_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/types.h>		/* POSIX® system types */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


#define	FSDIR		struct fsdir_head
#define	FSDIR_FL	struct fsdir_flags
#define	FSDIR_ENT	struct fsdir_entry
#define	FSDIR_MAGIC	0x31415926


struct fsdir_entry {
	char		*name ;		/* name of file */
	ino_t		ino ;		/* UNIX® "inode number" of entry */
	ushort		nlen ;		/* length of this record */
	ushort		type ;		/* some systems support this */
} ; /* end struct */

struct fsdir_flags {
	uint		descname:1 ;	/* name was really a descriptor */
} ; /* end struct */

struct fsdir_head {
	void		*posixp ;	/* pointer to POSIX® adapater */
	dev_t		dev ;
	FSDIR_FL	fl ;
	uint		magval ;
} ; /* end struct */

typedef	FSDIR_FL	fsdir_fl ;
typedef	FSDIR_ENT	fsdir_ent ;

#ifdef	__cplusplus
enum fsdirmems {
	fsdirmem_tell,
	fsdirmem_rewind,
	fsdirmem_audit,
	fsdirmem_close,
	fsdirmem_overlast
} ; /* end enum (fsdirmems) */
struct fsdir ;
struct fsdir_opener {
	fsdir		*op = nullptr ;
	cchar		*name = nullptr ;
	void operator () (fsdir *p,cchar *n) noex {
	    op = p ;
	    name = n ;
	} ; /* end */
	operator int () noex ;
	int operator () (cchar * = nullptr) noex ;
} ; /* end struct (fsdir_opener) */
struct fsdir_te {
	fsdir		*op = nullptr ;
	int		w = -1 ;
	void operator () (fsdir *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	int operator () (off_t * = nullptr) noex ;
	operator int () noex {
	    return operator () () ;
	} ; /* end */
} ; /* end struct (fsdir_te) */
struct fsdir_co {
	fsdir		*op = nullptr ;
	int		w = -1 ;
	void operator () (fsdir *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	operator int () noex ;
	int operator () () noex { 
	    return operator int () ;
	} ; /* end */
} ; /* end struct (fsdir_co) */
struct fsdir : fsdir_head {
	FSDIR_ENT	ent ;
	fsdir_opener	open ;
	fsdir_te	tell ;
	fsdir_co	rewind ;
	fsdir_co	audit ;
	fsdir_co	close ;
	fsdir(cchar *n = nullptr) noex {
	    open	(this,n) ;
	    tell	(this,fsdirmem_tell) ;
	    rewind	(this,fsdirmem_rewind) ;
	    audit	(this,fsdirmem_audit) ;
	    close	(this,fsdirmem_close) ;
	    magval	= 0 ;
	} ; /* end ctor */
	fsdir(const fsdir &) = delete ;
	fsdir &operator = (const fsdir &) = delete ;
	int read	(fsdir_ent *,char *,int) noex ;
	int seek	(off_t = 0z) noex ;
	void dtor() noex ;
	destruct fsdir() {
	    if (posixp || magval) dtor() ;
	} ; /* end */
	int isdir(cchar *) noex ;
} ; /* end struct (fsdir) */
#else	/* __cplusplus */
typedef FSDIR		fsdir ;
#endif /* __cplusplus */

EXTERNC_beg
    extern int	fsdir_open	(fsdir *,cchar *) noex ;
    extern int	fsdir_read	(fsdir *,fsdir_ent *,char *,int) noex ;
    extern int	fsdir_tell	(fsdir *,off_t *) noex ;
    extern int	fsdir_seek	(fsdir *,off_t) noex ;
    extern int	fsdir_rewind	(fsdir *) noex ;
    extern int	fsdir_audit	(fsdir *) noex ;
    extern int	fsdir_close	(fsdir *) noex ;
EXTERNC_end


#endif /* FSDIR_INCLUDE */


