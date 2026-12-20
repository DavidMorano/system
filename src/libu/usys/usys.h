/* usys HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* version %I% last-modified %G% */
/* auxillary operating system support */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

	= 2017-08-01, David A­D­ Morano
	Updated for lack of interfaces in MacOS Darwin

*/

/* Copyright © 1998,2017 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Group:
	usys

	Description:
	This file contains the UNIX® system types that the brain-damaged
	MacOS operating system does NOT have.  We are trying in a very
	small way to make up for some of the immense brain-damage within
	the Apple Darwin operating system.

*******************************************************************************/

#ifndef	USYS_INCLUDE
#define	USYS_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */

/* general */
#include	<usys_typedefs.h>	/* should be ordered first */

/* general particular OS decisions */
#include	<usys_xxx.h>
#include	<usys_sunos.h>
#include	<usys_darwin.h>
#include	<usys_linux.h>

/* utilities */
#include	<usys_execname.hh>
#include	<usys_hasx.h>
#include	<usys_isnot.hh>
#include	<usys_lenstr.hh>
#include	<usys_umaxmsglen.h>
#include	<usys_onc.hh>
#include	<usys_pathpid.h>
#include	<usys_plock.h>		/* defines |usys_plock()| */
#include	<usys_snwcpy.hh>
#include	<usys_snx.hh>
#include	<usys_strbcpy.hh>
#include	<usys_strw.hh>
#include	<usys_ufcntl.h>
#include	<usys_ufstype.h>
#include	<usys_ugetdents.h>
#include	<usys_ugetnisdom.h>
#include	<usys_usendfile.h>

/* missing operating system calls or facilities */
#include	<usys_atox.h>
#include	<usys_eaccess.h>
#include	<usys_cmpx.h>
#include	<usys_environ.hh>
#include	<usys_getauid.h>
#include	<usys_getexecname.h>
#include	<usys_gethrtime.h>
#include	<usys_getprocuid.h>
#include	<usys_getnetname.h>
#include	<usys_getrandom.h>
#include	<usys_getxid.h>
#include	<usys_libstr.h>
#include	<usys_memx.h>
#include	<usys_mqueue.h>
#include	<usys_pipes.h>
#include	<usys_project.h>
#include	<usys_resolvepath.h>
#include	<usys_shadow.h>
#include	<usys_sigx.h>
#include	<usys_six.h>
#include	<usys_stat.h>
#include	<usys_stime.h>
#include	<usys_stpcpy.h>
#include	<usys_stpcpyn.h>
#include	<usys_streams.h>
#include	<usys_strnstr.h>
#include	<usys_strnx.h>
#include	<usys_strsub.h>
#include	<usys_strtox.h>
#include	<usys_strx.h>
#include	<usys_strxbrk.h>
#include	<usys_strxchr.h>
#include	<usys_strxsub.h>
#include	<usys_sysctl.h>
#include	<usys_task.h>
#include	<usys_termios.h>
#include	<usys_timezone.h>
#include	<usys_ttynamerp.h>
#include	<usys_isaexec.h>
#include	<usys_fdatasync.h>
#include	<usys_nprocs.h>
#include	<usys_in4in6addr.h>
#include	<usys_waitid.h>
#include	<usys_xti.h>


#endif /* USYS_INCLUDE */


