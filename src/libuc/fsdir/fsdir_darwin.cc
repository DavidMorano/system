/* fsdir_darwin SUPPORT (Darwin) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* object to read directory entries in the UNIX® file system */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-06-16, David A­D­ Morano
	This subroutine was written so that we could use a single
	file-system directory interface due to all of the changes
	in the POSIX® standard and previous UNIX® standards.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Object:
	fsdir

	Description:
	This code module provides a platform independent implementation
	of UNIX® file system directory access.  This module uses
	the system call |getdent(2)| to read the directories and
	to format them into entries.  This is on Solaris® and perhaps
	some others (even some more but in slightly different forms),
	but it is not generally portable.  A portable version of
	this object is located in |fsdirport(3dam)|.  It would have
	been colocated in this file (with appropriate compile-time
	define switches) but it is just way too ugly to look at.
	Besides, depending on platform, it itself is not always
	multi-thread-safe or reentrant.  If you want it you know
	where to find it.

*******************************************************************************/

#include	<envstandards.h>	/* MUST be first to configure */

#if	defined(OSNAME_Darwin) && (OSNAME_Darwin > 0)
#define	F_DARWIN		1
#else /* defined(OSNAME_Darwin) && (OSNAME_Darwin > 0) */
#define	F_DARWIN		0
#endif /* defined(OSNAME_Darwin) && (OSNAME_Darwin > 0) */

#if	F_DARWIN

#include	<sys/dirent.h>		/* POSIX® */
#include	<unistd.h>		/* POSIX® */
#include	<fcntl.h>		/* POSIX® */
#include	<climits>		/* CSTD */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<new>			/* C++STD placement-new */
#include	<memory>		/* C++STD |destroy_at(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<umem.hh>		/* LIBU */
#include	<intsat.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

#include	"fsdir.h"

import posixdir ;

/* local defines */


/* imported namespaces */

using std::destroy_at ;			/* subroutine */
using libu::snwcpy ;			/* subroutine */
using libu::umem ;			/* variable */


/* local typedefs */

typedef posixdir *	posixdirp ;


/* external subroutines */


/* external variables */


/* local structures */


/* forward referecnces */

template<typename ... Args>
local inline int fsdir_magic(fsdir *op,Args ... args) noex {
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = SR_NOTOPEN ;
	    if (op->magval == FSDIR_MAGIC) ylikely {
		if (op->posixp) {
		    rs = SR_OK ;
		}
	    } /* end */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (fsdir_magic) */

local int	fsdir_beg	(fsdir *,cchar *) noex ;
local int	fsdir_end	(fsdir *) noex ;


/* local variables */


/* exported variables */


/* exported subroutines */

int fsdir_open(fsdir *op,cchar *dname) noex {
	int		rs = SR_FAULT ;
	if (op && dname) ylikely {
	    rs = SR_INVALID ;
	    op->magval = 0 ;
	    op->posixp = nullptr ;
	    op->fl = {} ;
	    if (dname[0]) ylikely {
		if ((rs = op->isdir(dname)) >= 0) ylikely {
	            if ((rs = fsdir_beg(op,dname)) >= 0) ylikely {
			op->magval = FSDIR_MAGIC ;
		    } /* end if (fsdir_beg) */
		} /* end if (isdir) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (fsdir_open) */

int fsdir_close(fsdir *op) noex {
	int		rs ;
	int		rs1 ;
	if ((rs = fsdir_magic(op)) >= 0) ylikely {
	    {
	        rs1 = fsdir_end(op) ;
	        if (rs >= 0) rs = rs1 ;
	    }
	    op->magval = 0 ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (fsdir_close) */

#ifdef	COMMENT
typedef struct dirent {
	ino_t		d_ino;		/* "inode number" of entry */
	unsigned short	d_namlen;	/* length of this record */
	uchar		d_type ;	/* type of file */
	char		d_name[1];	/* name of file */
} dirent_t;
#endif /* COMMENT */

int fsdir_read(fsdir *op,fsdir_ent *dep,char *nbuf,int nlen) noex {
	int		rs ;
	if ((rs = fsdir_magic(op,dep,nbuf)) >= 0) ylikely {
	    rs = SR_INVALID ;
	    if (nlen > 0) ylikely {
		posixdir	*objp = posixdirp(op->posixp) ;
		if (dirent_t de ; (rs = objp->read(&de,nbuf,nlen)) >= 0) {
		    dep->ino = de.d_ino ;
		    dep->nlen = de.d_namlen ;
		    dep->name = nbuf ;
		    dep->type = de.d_type ;
		} /* end */
	    } /* end if (valid) */
	} /* end if (magic) */
	return rs ;
} /* end subroutine (fsdir_read) */

int fsdir_tell(fsdir *op,off_t *rp) noex {
	int		rs ;
	if ((rs = fsdir_magic(op)) >= 0) ylikely {
	    posixdir	*objp = posixdirp(op->posixp) ;
	    if (off_t o ; (rs = objp->tell(&o)) >= 0) ylikely {
		csize fo = size_t(o) ;
		if (rp) *rp = o ;
		rs = intsat(fo) ;
	    } /* end */
	} /* end if (magic) */
	return rs ;
} /* end subroutine (fsdir_tell) */

int fsdir_seek(fsdir *op,off_t o) noex {
	int		rs ;
	if ((rs = fsdir_magic(op)) >= 0) ylikely {
	    posixdir	*objp = posixdirp(op->posixp) ;
	    rs = objp->seek(o) ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (fsdir_seek) */

int fsdir_rewind(fsdir *op) noex {
	int		rs ;
	if ((rs = fsdir_magic(op)) >= 0) ylikely {
	    posixdir	*objp = posixdirp(op->posixp) ;
	    rs = objp->rewind ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (fsdir_rewind) */

int fsdir_audit(fsdir *op) noex {
	int		rs ;
	if ((rs = fsdir_magic(op)) >= 0) {
	    rs = 1 ;
	} /* end if (magic) */
	return rs ;
} /* end subroutine (fsdir_audit) */


/* private subroutines */

local int fsdir_beg(fsdir *op,cchar *dname) noex {
	cint		objl = szof(posixdir) ;
	int		rs ;
	if (void *vp ; (rs = umem.mall(objl,&vp)) >= 0) ylikely {
	    rs = SR_NOMEM ;
	    if (posixdir *objp = new(vp) posixdir) ylikely {
		if ((rs = objp->open(dname)) >= 0) {
	            op->posixp = vp ;
		} /* end if (ready) */
		if (rs < 0) {
		    destroy_at(objp) ;
		} /* end if (error) */
	    } /* end if (operator-new) */
	    if (rs < 0) {
		umem.free(vp) ;
	    } /* end if (error) */
	} /* end if (memor-acquire) */
	return rs ;
} /* end subroutine (fsdir_beg) */

local int fsdir_end(fsdir *op) noex {
	int		rs = SR_BUGCHECK ;
	int		rs1 ;
	if (op->posixp) ylikely {
	    posixdir	*objp = posixdirp(op->posixp) ;
	    rs = SR_OK ;
	    {
	        rs1 = objp->close ;
	        if (rs >= 0) rs = rs1 ;
	    } /* end */
	    {
	        destroy_at(objp) ;
	    } /* end */
	    {
		rs1 = umem.free(op->posixp) ;
	        if (rs >= 0) rs = rs1 ;
		op->posixp = nullptr ;
	    } /* end if (memory-release) */
	} /* end if (was allocated) */
	return rs ;
} /* end subroutine (fsdir_end) */


#endif /* F_DARWIN */


