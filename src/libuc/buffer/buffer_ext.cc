/* buffer_ext SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* string buffer object */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */
#define	CF_FASTGROW	1		/* grow (extend) faster */

/* revision history:

	= 1998-03-24, David A­D­ Morano
	This object module was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Object:
	buffer

	Description:
	This module can be used to construct strings or messages
	in buffers WITHOUT using the 'sprint' subroutine.  This
	module is useful when the user does NOT supply a buffer to
	be used as the working store.  Instead, a dynamically grown
	and managed buffer is maintained within the object.  This
	module uses an object, that must be initialized and eventually
	freed, to track the state of the dynamically used internal
	buffer.  An exponential growth is used for increasing the
	buffer size as needed.

	Arguments:
	- bop		pointer to the buffer object
	- <others>

	Returns:
	>=0		the total length of the filled up buffer so far!
	<0		error (system-return)

	Note:
	This module is not completely protected against calling
	methods when the object has not been initialized already.
	This is a little hit for "performance reasons" but the
	benefits are really questionable given how cheap it is to
	check for an uninitialized object!

*******************************************************************************/

#include	<envstandards.h>	/* ordered first to configure */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<cstdarg>		/* CSTD */
#include	<algorithm>		/* C++STD |min(3c++)| + |max(3c++)| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<stdintx.h>		/* LIBU */
#include	<uclibmem.h>		/* LIBUC */
#include	<fmtstr.h>		/* LIBUC */
#include	<ctbin.h>		/* LIBUC */
#include	<ctoct.h>		/* LIBUC */
#include	<ctdec.h>		/* LIBUC */
#include	<cthex.h>		/* LIBUC */
#include	<mkchar.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU |DIGBUFLEN| */
#include	<dprint.hh>		/* LIBU |DPRINTF(3u)| */

#include	"buffer.h"

#pragma		GCC dependency		"mod/libutil.ccm"

import libutil ;			/* |getlenstr(3u)| */

/* local defines */

#ifndef	CF_DEBUG
#define	CF_DEBUG	0		/* debugging */
#endif
#ifndef	CF_FASTGROW
#define	CF_FASTGROW	0
#endif


/* imported namespaces */

using std::min ;			/* subroutine-template */
using std::max ;			/* subroutine-template */
using libuc::libmem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

local int buffer_newlen(buffer *,int) noex ;


/* local variables */

constexpr bool		f_debug		= CF_DEBUG ;
constexpr bool		f_fastgrow	= CF_FASTGROW ;


/* exported variables */


/* exported subroutines */

namespace buffer_ns {
    int buffer_ext(buffer *op,int req) noex {
	cnullptr	np{} ;
	int		rs ;
	DPRINTF("ent\n") ;
	if (req < 0) req = op->startlen ;
	if ((rs = op->clen) >= 0) {
	    int		nlen ; /* used-multiple */
	    charp	nbuf{} ; /* used-multiple */
	    if (op->dbuf == np) {
	        nlen = max(op->startlen,req) ;
	        if ((rs = libmem.mall((nlen + 1),&nbuf)) >= 0) {
		    nbuf[0] = eos ;
	            op->dbuf = nbuf ;
		    op->dlen = nlen ;
	        } else {
	            op->clen = rs ; /* <- permanent error */
	        } /* end if */
	    } else if (req > 0) {
	        nlen = buffer_newlen(op,req) ;
	        if ((rs = libmem.rall(op->dbuf,(nlen + 1),&nbuf)) >= 0) {
	            op->dbuf = nbuf ;
		    op->dlen = nlen ;
	        } else {
	            op->clen = rs ; /* <- permanent error */
		} /* end if */
	    } /* end if */
	} /* end if (extension needed) */
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
    } /* end subroutine (buffer_ext) */
} /* end namespace (buffer_ns) */


/* local subroutines */

local int buffer_newlen(buffer *op,int req) noex {
	int	goal = op->dlen + req ;
	int	nlen = 0 ;
	while (nlen < goal) {
	    if_constexpr (f_fastgrow) {
	        nlen = ((op->dlen + 1) * 2) ;
	    } else {
	        nlen = (op->dlen + BUFFER_STARTLEN) ;
	    } /* end if_conex (f_fastgrow)  */
	} /* end while */
	return nlen ;
} /* end subroutine (buffer_newlen) */


