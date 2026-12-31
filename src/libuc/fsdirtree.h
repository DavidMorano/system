/* fsdirtree HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* traverse directory tree */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-11-01, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	FSDIRTREE_INCLUDE
#define	FSDIRTREE_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<fsdir.h>		/* LIBUC */
#include	<fifostr.h>		/* LIBUC */
#include	<hdb.h>			/* LIBUC */


#define	FSDIRTREE		struct fsdirtree_head
#define	FSDIRTREE_FL		struct fsdirtree_flags
#define	FSDIRTREE_MAGIC		0x98653217

/* options */
enum fsdirtreeos {
    fsdirtreeo_pipe,
    fsdirtreeo_chr,
    fsdirtreeo_dir,
    fsdirtreeo_name,
    fsdirtreeo_blk,
    fsdirtreeo_reg,
    fsdirtreeo_lnk,
    fsdirtreeo_sock,
    fsdirtreeo_door,
    fsdirtreeo_wht,
    fsdirtreeo_follow,
    fsdirtreeo_noent,
    fsdirtreeo_uniqfile,
    fsdirtreeo_uniqdir,
    fsdirtreeo_igndotfile,
    fsdirtreeo_igndotdir,
    fsdirtreeo_overlast
} ; /* end enum (fsdirtreeos) */

/* masks */
#ifdef	__cplusplus
struct fsdirtreems {
    static constexpr int	pipe		= (1 << fsdirtreeo_pipe) ;
    static constexpr int	chr		= (1 << fsdirtreeo_chr) ;
    static constexpr int	dir		= (1 << fsdirtreeo_dir) ;
    static constexpr int	name		= (1 << fsdirtreeo_name) ;
    static constexpr int	blk		= (1 << fsdirtreeo_blk) ;
    static constexpr int	reg		= (1 << fsdirtreeo_reg) ;
    static constexpr int	lnk		= (1 << fsdirtreeo_lnk) ;
    static constexpr int	sock		= (1 << fsdirtreeo_sock) ;
    static constexpr int	door		= (1 << fsdirtreeo_door) ;
    static constexpr int	wht		= (1 << fsdirtreeo_wht) ;
    static constexpr int	follow		= (1 << fsdirtreeo_follow) ;
    static constexpr int	noent		= (1 << fsdirtreeo_noent) ;
    static constexpr int	uniqfile	= (1 << fsdirtreeo_uniqfile) ;
    static constexpr int	uniqdir		= (1 << fsdirtreeo_uniqdir) ;
    static constexpr int	igndotfile	= (1 << fsdirtreeo_igndotfile) ;
    static constexpr int	igndotdir	= (1 << fsdirtreeo_igndotdir) ;
} ; /* end struct (fsdirtreems) */
#endif /* __cplusplus */

/* options */
#define	FSDIRTREE_MPIPE		(1<<	    fsdirtreeo_pipe)
#define	FSDIRTREE_MCHR		(1<<	    fsdirtreeo_chr)
#define	FSDIRTREE_MDIR		(1<<	    fsdirtreeo_dir)
#define	FSDIRTREE_MNAME		(1<<	    fsdirtreeo_name)
#define	FSDIRTREE_MBLK		(1<<	    fsdirtreeo_blk)
#define	FSDIRTREE_MREG		(1<<	    fsdirtreeo_reg)
#define	FSDIRTREE_MLNK		(1<<	    fsdirtreeo_lnk)
#define	FSDIRTREE_MSOCK		(1<<	    fsdirtreeo_sock)
#define	FSDIRTREE_MDOOR		(1<<	    fsdirtreeo_door)
#define	FSDIRTREE_MWHT		(1<<	    fsdirtreeo_wht)
#define	FSDIRTREE_MFOLLOW	(1<<	    fsdirtreeo_follow)
#define	FSDIRTREE_MNOENT	(1<<	    fsdirtreeo_noent)
#define	FSDIRTREE_MUNIQFILE	(1<<	    fsdirtreeo_uniqfile)
#define	FSDIRTREE_MUNIQDIR	(1<<	    fsdirtreeo_uniqdir)
#define	FSDIRTREE_MIGNDOTFILE	(1<<	    fsdirtreeo_igndotfile)
#define	FSDIRTREE_MIGNDOTDIR	(1<<	    fsdirtreeo_igndotdir)

#define	FSDIRTREE_MFIFO		FSDIRTREE_MPIPE
#define	FSDIRTREE_MCHAR		FSDIRTREE_MCHR
#define	FSDIRTREE_MBLOCK	FSDIRTREE_MBLK
#define	FSDIRTREE_MLINK		FSDIRTREE_MLNK

struct fsdirtree_flags {
	uint		feof:1 ;
	uint		dir:1 ;
	uint		dirids:1 ;	/* dir-id tracking */
} ; /* end struct (fsdirtree_flags) */

struct fsdirtree_head {
	mainv		prunearr ;
	char		*bnbuf ;
	char		*nbuf ;		/* "name" buffer */
	char		*lbuf ;		/* "link" buffer */
	void		*bsp ;		/* Bit-Set-Pointer */
	fifostr		*dqp ;		/* directory-queue-pointer */
	fsdir		*dirp ;		/* directory-pointer */
	hdb		*dip ;		/* directory-id-pointer */
	FSDIRTREE_FL	fl ;
	uint		magval ;
	int		opts ;
	int		bndlen ;
	int		cdnlen ;
	int		bnlen ;
	int		nlen ;		/* "name" length */
	int		llen ;		/* "link" length */
	ushort		selset ;	/* selection-set of DTs */
} ; /* end struct (fsdirtree_head) */

#ifdef	__cplusplus
enum fsdirtreemems {
	fsdirtreemem_close,
	fsdirtreemem_overlast
} ; /* end enum (fsdirtreemems) */
struct fsdirtree ;
struct fsdirtree_co {
	fsdirtree	*op = nullptr ;
	int		w = -1 ;
	void operator () (fsdirtree *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	operator int () noex ;
	int operator () () noex { 
	    return operator int () ;
	} ; /* end */
} ; /* end struct (fsdirtree_co) */
struct fsdirtree : fsdirtree_head {
	fsdirtree_co	close ;
	fsdirtree() noex {
	    close	(this,fsdirtreemem_close) ;
	    magval = 0 ;
	} ; /* end ctor */
	fsdirtree(const fsdirtree &) = delete ;
	fsdirtree &operator = (const fsdirtree &) = delete ;
	int open	(cchar *,int = 0) noex ;
	int prune	(con mainv) noex ;
	int read	(ustat *,char *,int) noex ;
	void dtor	() noex ;
	destruct fsdirtree() {
	    if (magval) dtor() ;
	} ; /* end */
} ; /* end struct (fsdirtree) */
#else	/* __cplusplus */
typedef FSDIRTREE	fsdirtree ;
#endif /* __cplusplus */

typedef	FSDIRTREE_FL	fsdirtree_fl ;

EXTERNC_beg
    extern int fsdirtree_open	(fsdirtree *,cchar *,int) noex ;
    extern int fsdirtree_prune	(fsdirtree *,con mainv) noex ;
    extern int fsdirtree_read	(fsdirtree *,ustat *,char *,int) noex ;
    extern int fsdirtree_close	(fsdirtree *) noex ;
EXTERNC_end

#ifdef	__cplusplus
    extern const fsdirtreems	fsdirtreem ;
#endif /* __cplusplus */


#endif /* FSDIRTREE_INCLUDE */


