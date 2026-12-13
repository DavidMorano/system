/* usyscalls HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* interface component for UNIX® library-3c */
/* UNIX® system-calls */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

	= 2017-08-01, David A­D­ Morano
	Updated for lack of interfaces in MacOS Darwin

*/

/* Copyright © 1998,2017 David A­D­ Morano.  All rights reserved. */

#ifndef	USYSCALLS_INCLUDE
#define	USYSCALLS_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<usysnative.h>		/* LIBU */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<ubufdefs.h>		/* LIBU */

#include	<aflag.hh>		/* LIBU */
#include	<endian.h>		/* LIBU */

#include	<usys.h>	/* <- auxilllary OS support */
#include	<usysflag.h>
#include	<usysop.h>	/* UNIX® system-operations */
#include	<usysdata.h>	/* UNIX® system-data */
#include	<usysutility.hh>
#include	<usysauxinfo.h>
#include	<usysdata.h>
#include	<usysconf.h>
#include	<usupport.h>

#include	<ustd.h>	/* <- converted system calls */
#include	<uatexit.h>
#include	<ucomposite.h>
#include	<ugetloadavg.h>	/* load-average retrieval |u_getloadavg| */
#include	<um.h>		/* UNIX® memory-management */
#include	<uipc.h>	/* UNIX® System V IPC */
#include	<ustr.h>	/* UNIX® STREAMS® */
#include	<ufdlock.h>
#include	<ufiledesc.h>	/* file-descriptor */
#include	<ufileop.h>	/* file-operations */
#include	<upt.h>
#include	<uproc.h>
#include	<ulogerror.h>
#include	<umem.hh>
#include	<utimeoutdefs.h>
#include	<utimeout.h>
#include	<utimeouts.h>
#include	<uxti.h>
#include	<uchartype.h>
#include	<ustream.hh>
#include	<ucodenames.h>
#include	<ugetx.h>
#include	<utimezone.h>
#include	<ucmpx.h>
#include	<ucomx.h>
#include	<umatx.h>
#include	<ustrx.h>

#include	<baops.h>
#include	<funcodes.h>
#include	<fnm.hh>
#include	<intx.h>
#include	<varnames.hh>
#include	<syswords.hh>
#include	<sysconfcmds.h>
#include	<ptx.h>
#include	<strnul.hh>
#include	<mailvalues.hh>
#include	<mkchar.h>
#include	<timewatch.hh>
#include	<timecount.hh>
#include	<timeval.hh>
#include	<timespec.h>
#include	<itimers.hh>
#include	<itimerval.h>
#include	<itimerspec.h>
#include	<stdfiles.h>
#include	<stdfnames.h>
#include	<stringto.hh>		/* string-to-integer */
#include	<strtox.h>		/* string-to-integer */
#include	<atox.h>		/* string-to-integer */
#include	<stox.hh>		/* string-to-integer */
#include	<xxtostr.h>		/* integer-to-string */
#include	<xidend.hh>

#include	<stdintx.h>
#include	<ccfile.hh>
#include	<readln.hh>
#include	<conintx.hh>
#include	<udiv.hh>
#include	<binchunk.hh>


#endif /* USYSCALLS_INCLUDE */


