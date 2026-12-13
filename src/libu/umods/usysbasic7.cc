/* usysbasic7 MODULE (implementation) */
/* charset=ISO8859-1 */
/* lang=C++20 */

/* retrieve and store the working directory at load time */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-07-01, David A­D­ Morano
	This code was originally written.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	Name:
	uloadwd

	Description:
	Retrieve and store the working directory at load time.

	Synopsis:
	int uloadwd(char *rbuf,int rlen) noex

	Arguments:
	rbuf		result buffer pointer
	rlen		result buffer length

	Returns:
	>=0		number-bytes in result buffer
	<0		error (system-return)

*******************************************************************************/

module ;

#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/param.h>		/* POSIX® */
#include	<climits>		/* CSTD */
#include	<cstddef>		/* CSTD */
#include	<cstdlib>		/* CSTD */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<usyscalls.h>		/* LIBU */
#include	<localmisc.h>		/* LIBU */

module usysbasic ;

/* local defines */

#define	MAXPATH		MAX((4 * 1024),MAXPATHLEN)


/* imported namespaces */


/* local typenames */


/* external subroutines */


/* external variables */


/* local structures */

namespace {
    struct storer {
	charp		wdbuf ;
	int		wdlen ;
	int		prs ;
	uint		fvoid:1 ;
	storer() noex ;
	int		start() noex ;
	int		init() noex ;
	void dtor	() noex ;
	operator int	() noex ;
	destruct storer() {
	    if (wdbuf) dtor() ;
	} ; /* end destruct */
    } ; /* end struct (storer) */
} /* end namespace */


/* forward references */


/* local variables */

static storer		data ;
cint			tlen = MAXPATH ;


/* exported variables */


/* exported subroutines */

int uloadwd(charp wdbuf,int wdlen) noex {
    	int		rs = SR_FAULT ;
	if (wdbuf) ylikely {
	    if ((rs = data) >= 0) {
		rs = sncpy(wdbuf,wdlen,data.wdbuf) ;
	    } /* end if (new-char) */
	} /* end if (non-null) */
	return rs ;
} /* end subroutine (uloadwd) */


/* local subroutines */

storer::operator int () noex {
	return init() ;
} /* end method (storer::operator) */

int storer::init() noex {
    	int		rs ;
	if (static cint rsi = start() ; (rs = rsi) >= 0) {
	    rs = wdlen ;
	} /* end if (valid) */
	return rs ;
} /* end method (storer::init) */

int storer::start() noex {
    	cnullptr	np{} ;
	cnothrow	nt{} ;
	int		rs = SR_OK ;
	if (wdbuf == np) {
	    rs = SR_NOMEM ;
	    if (charp tbuf = new(nt) char[tlen + 1]) ylikely {
		if ((rs = ugetpwd(tbuf,tlen)) >= 0) {
		    wdlen = rs ;
		    rs = SR_NOMEM ;
		    if (wdbuf = new(nt) char[wdlen + 1] ; wdbuf) {
			strcpyw(wdbuf,tbuf,wdlen) ;
			rs = SR_OK ;
		    } /* end if (new-char) */
		} /* end if (ugetpwd) */
		delete [] tbuf ;
	    } /* end if (m-a-f) */
	} else {
	    rs = wdlen ;
	} /* end if (needed) */
	return rs ;
} /* end method (storer::init) */

storer::storer() noex {
    	init() ;
} /* end ctor */

void storer::dtor() noex {
    	if (wdbuf) {
	    delete [] wdbuf ;
	    wdbuf	= nullptr ;
	    wdlen	= 0 ;
	    prs		= SR_NOTOPEN ;
	    fvoid	= true ;
	} /* end */
} /* end method (stoter::dtor) */


