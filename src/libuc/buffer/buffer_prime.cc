/* buffer_prime SUPPORT */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* string buffer object */
/* version %I% last-modified %G% */

#define	CF_DEBUG	0		/* debugging */
#define	CF_BUFSTART	0		/* allcate buffer from start */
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
#include	<cstdio>		/* CSTD */
#include	<algorithm>		/* CSTD |min(3c++)| + |max(3c++)| */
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
#ifndef	CF_BUFSTART
#define	CF_BUFSTART	0
#endif
#ifndef	CF_FASTGROW
#define	CF_FASTGROW	0
#endif


/* imported namespaces */

using std::min ;			/* subroutine-template */
using std::max ;			/* subroutine-template */
using buffer_ns::buffer_ext ;		/* subroutine */
using libuc::libmem ;			/* variable */


/* local typedefs */


/* external subroutines */


/* external variables */


/* local structures */


/* forward references */

template<typename ... Args>
local inline int buffer_ctor(buffer *op,Args ... args) noex {
	int		rs = SR_FAULT ;
	if (op && (args && ...)) ylikely {
	    rs = SR_OK ;
	    op->dbuf = nullptr ;
	    op->startlen = 0 ;
	    op->clen = 0 ;
	    op->dlen = 0 ;
	} /* end if (non-null) */
	return rs ;
} /* end method (buffer_ctor) */


/* local variables */


constexpr bool		f_debug		= CF_DEBUG ;
constexpr bool		f_bufstart	= CF_BUFSTART ;


/* exported variables */


/* exported subroutines */

int buffer_start(buffer *op,int startlen) noex {
	int		rs ;
	DPRINTF("ent\n") ;
	if ((rs = buffer_ctor(op)) >= 0) ylikely {
	    op->startlen = max(startlen,BUFFER_STARTLEN) ;
	    if_conex (f_bufstart) {
	        rs = buffer_ext(op,-1) ;
	    } /* end if_conex (f_bufstart) */
	} /* end if (non-null) */
	DPRINTF("ret rs=%d\n",rs) ;
	return rs ;
} /* end subroutine (buffer_start) */

int buffer_finish(buffer *op) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	int		len = 0 ;
	if (op) ylikely {
	    rs = SR_OK ;
	    if (op->dbuf) {
	        rs1 = libmem.free(op->dbuf) ;
	        if (rs >= 0) rs = rs1 ;
	        op->dbuf = nullptr ;
	        op->dlen = 0 ;
	    } /* end if (memory-release) */
	    len = op->clen ;
	    op->startlen = 0 ;
	    op->clen = 0 ;
	} /* end if (non-null) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (buffer_finish) */

int buffer_reset(buffer *op) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    if ((rs = op->clen) > 0) ylikely {
	        op->clen = 0 ;
	    }
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (buffer_reset) */

int buffer_adv(buffer *op,int advlen) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    if ((rs = op->clen) >= 0) ylikely {
		rs = SR_INVALID ;
	        if (advlen >= 0) ylikely {
	            if ((rs = buffer_ext(op,advlen)) >= 0) ylikely {
	                op->clen += advlen ;
	            }
	        } /* end if (valid) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? advlen : rs ;
} /* end subroutine (buffer_adv) */

int buffer_strw(buffer *op,cchar *sp,int µsl) noex {
	int		rs = SR_FAULT ;
	int		len = 0 ;
	DPRINTF("ent\n") ;
	if (int sl ; op && (sl = getlenstr(sp,µsl)) >= 0) ylikely {
	    if ((rs = op->clen) >= 0) ylikely {
	        if ((rs = buffer_ext(op,sl)) >= 0) ylikely {
	            charp bp = (op->dbuf + op->clen) ;
	            len = intconv(strcpyw(bp,sp,sl) - bp) ;
	            op->clen += len ;
	        } /* end if (buffer_ext) */
	    } /* end if (valid) */
	} /* end if (getlenstr) */
	DPRINTF("ret rs=%d len=%d\n",rs,len) ;
	return (rs >= 0) ? len : rs ;
} /* end subroutine (buffer_strw) */

int buffer_chr(buffer *op,int ch) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    if ((rs = op->clen) >= 0) ylikely {
	        if ((rs = buffer_ext(op,1)) >= 0) ylikely {
	            op->dbuf[(op->clen)++] = char(ch) ;
	            op->dbuf[op->clen] = eos ;
	        } /* end if (buffer_ext) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? 1 : rs ;
} /* end subroutine (buffer_chr) */

int buffer_buf(buffer *op,cchar *sp,int µsl) noex {
	int		rs = SR_FAULT ;
	int		rl = 0 ; /* return-value */
	if (int sl ; op && (sl = getlenstr(sp,µsl)) >= 0) ylikely {
	    if ((rs = op->clen) >= 0) ylikely {
	        if ((rs = buffer_ext(op,sl)) >= 0) ylikely {
	            charp bp = (op->dbuf + op->clen) ;
	            memcopy(bp,sp,sl) ;
	            op->clen += sl ;
	            rl = sl ;
	        } /* end if (buffer_ext) */
	    } /* end if (valid) */
	} /* end if (getlenstr) */
	return (rs >= 0) ? rl : rs ;
} /* end subroutine (buffer_buf) */

int buffer_vprintf(buffer *op,cchar *fmt,va_list ap) noex {
	int		rs = SR_FAULT ;
	int		rs1 ;
	int		rl = 0 ; /* return-value */
	if (op && fmt) ylikely {
	    if ((rs = op->clen) >= 0) ylikely {
	        if (char *lbuf ; (rs = libmem.ml(&lbuf)) >= 0) {
		    cint fo	= fmtoptm.clean ;
		    cint llen	= rs ;
	            if ((rs = fmtstr(lbuf,llen,fo,fmt,ap)) >= 0) ylikely {
	                rs = buffer_strw(op,lbuf,rs) ;
		        rl = rs ;
	            } /* end */
		    rs1 = libmem.free(lbuf) ;
		    if (rs >= 0) rs = rs1 ;
	        } /* end if (m-a-f) */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? rl : rs ;
} /* end subroutine (buffer_vprintf) */

/* PRINTFLIKE2 */
int buffer_printf(buffer *op,cchar *fmt,...) noex {
	va_list		ap ;
	int		rs = SR_FAULT ;
	if (op && fmt) ylikely {
	    va_beg(ap,fmt) ;
	    rs = buffer_vprintf(op,fmt,ap) ;
	    va_end(ap) ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (buffer_printf) */

/* get the address of the byte array from the buffer object */
int buffer_get(buffer *op,cchar **spp) noex {
	int		rs = SR_FAULT ;
	int		len = 0 ;
	if (op) ylikely {
	    if ((rs = op->clen) >= 0) ylikely {
	        len = op->clen ;
	        if (spp) {
	            if ((rs = buffer_ext(op,0)) >= 0) ylikely {
	                *spp = op->dbuf ;
	            } else {
		        *spp = nullptr ;
		    } /* end */
	        } /* end */
	    } /* end if (valid) */
	} /* end if (non-null) */
	return (rs >= 0) ? len : rs ;
} /* end subroutine (buffer_get) */

int buffer_getprev(buffer *op) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    if ((rs = op->clen) > 0) ylikely {
		cint bl = op->clen ;
		char *bp = op->dbuf ;
		rs = mkchar(bp[bl - 1]) ;
	    } /* end if (valid) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (buffer_getprev) */

int buffer_len(buffer *op) noex {
	int		rs = SR_FAULT ;
	if (op) ylikely {
	    rs = op->clen ;
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (buffer_len) */


/* private subroutines */

int buffer::adv(int v) noex {
	return buffer_adv(this,v) ;
} /* end */

int buffer::strw(cchar *sp,int sl) noex {
	return buffer_strw(this,sp,sl) ;
} /* end */

int buffer::chr(int ch) noex {
	return buffer_chr(this,ch) ;
} /* end */

int buffer::buf(cchar *sbuf,int slen) noex {
	return buffer_buf(this,sbuf,slen) ;
} /* end */

int buffer::get(cchar **rpp) noex {
	return buffer_get(this,rpp) ;
} /* end */

void buffer::dtor() noex {
	if (cint rs = finish ; rs < 0) {
	    ulogerror("buffer",rs,"fini-finish") ;
	} /* end */
} /* end method (buffer::dtor) */

int buffer_co::operator () (int v) noex {
	int		rs = SR_BUGCHECK ;
	if (op) ylikely {
	    switch (w) {
	    case buffermem_start:
	        rs = buffer_start(op,v) ;
	        break ;
	    case buffermem_strsize:
	        rs = buffer_get(op,nullptr) ;
	        break ;
	    case buffermem_reset:
	        rs = buffer_reset(op) ;
	        break ;
	    case buffermem_len:
	        rs = buffer_len(op) ;
	        break ;
	    case buffermem_getprev:
	        rs = buffer_getprev(op) ;
	        break ;
	    case buffermem_finish:
	        rs = buffer_finish(op) ;
	        break ;
	    } /* end switch */
	} /* end if (non-null) */
	return rs ;
} /* end method (buffer_co::operator) */


