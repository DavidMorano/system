/* pcsuser_config HEADER */
/* charset=ISO8859-1 */
/* lang=C++20 (conformance reviewed) */

/* PCSUSER program */
/* version %I% last-modified %G% */


/* revision history:

	= 2000-05-14, David A­D­ Morano
	Originally written for Rightcore Network Services.

*/

/* Copyright © 2000 David A­D­ Morano.  All rights reserved. */

#ifdef	PCSUSERCONFIG_INCLUDE
#define	PCSUSERCONFIG_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbse.h>		/* LIBU */


#define	VERSION		"0"
#define	WHATINFO	"@(#)pcsuser "
#define	BANNER		"PCS User Information"
#define	SEARCHNAME	"pcsuser"
#define	VARPRNAME	"PCS"

#ifndef	PROGRAMROOT
#define	PROGRAMROOT	"/usr/add-on/pcs"
#endif

#define	VARPROGRAMROOT1	"PCSUSER_PROGRAMROOT"
#define	VARPROGRAMROOT2	VARPRNAME
#define	VARPROGRAMROOT3	"PROGRAMROOT"

#define	VARBANNER	"PCSUSER_BANNER"
#define	VARSEARCHNAME	"PCSUSER_NAME"
#define	VAROPTS		"PCSUSER_OPTS"
#define	VARFILEROOT	"PCSUSER_FILEROOT"
#define	VARLOGTAB	"PCSUSER_LOGTAB"
#define	VARMSFNAME	"PCSUSER_MSFILE"
#define	VARUTFNAME	"PCSUSER_UTFILE"
#define	VARAFNAME	"PCSUSER_AF"
#define	VAREFNAME	"PCSUSER_EF"

#define	VARDEBUGFNAME	"PCSUSER_DEBUGFILE"
#define	VARDEBUGFD1	"PCSUSER_DEBUGFD"
#define	VARDEBUGFD2	"DEBUGFD"

#define	VARNODE		"NODE"
#define	VARSYSNAME	"SYSNAME"
#define	VARRELEASE	"RELEASE"
#define	VARMACHINE	"MACHINE"
#define	VARARCHITECTURE	"ARCHITECTURE"
#define	VARCLUSTER	"CLUSTER"
#define	VARSYSTEM	"SYSTEM"
#define	VARNISDOMAIN	"NISDOMAIN"
#define	VARPRINTER	"PRINTER"

#define	VARTMPDNAME	"TMPDIR"

#define	VARPRLOCAL	"LOCAL"
#define	VARPRPCS	"PCS"

#define	TMPDNAME	"/tmp"
#define	WORKDNAME	"/tmp"
#define	LOGCNAME	"log"

#define	DEFINITFNAME	"/etc/default/init"
#define	DEFLOGFNAME	"/etc/default/login"
#define	NISDOMAINNAME	"/etc/defaultdomain"

#define	CONFIGFNAME	"conf"
#define	ENVFNAME	"environ"
#define	PATHSFNAME	"paths"
#define	HELPFNAME	"help"
#define	NAMEFNAME	".name"
#define	FULLNAMEFNAME	".fullname"

#define	PIDFNAME	"run/pcsuser"		/* mutex PID file */
#define	LOGFNAME	"log/pcsuser"		/* activity log */
#define	LOCKFNAME	"spool/locks/pcsuser"	/* lock mutex file */

#define	LOGSIZE		(80*1024)

#define	DEFRUNINT	60
#define	DEFPOLLINT	8
#define	DEFNODES	50

#define	TO_CACHE	2


#endif /* PCSUSERCONFIG_INCLUDE */



