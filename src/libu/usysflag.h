/* usysflag HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* version %I% last-modified %G% */
/* operating system flag */


/* revision history:

	= 1998-03-21, David A­D­ Morano
	This module was originally written.

*/

/* Copyright © 1998,2017 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

	This file defines preprocessor symbols that express which
	operating syustem is being compiled.

*******************************************************************************/

#ifndef	USYSFLAG_INCLUDE
#define	USYSFLAG_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */


#if defined(OSNAME_SunOS) && (OSNAME_SunOS > 0)
#define	F_SUNOS		1
#else
#define	F_SUNOS		0
#endif
#if defined(OSNAME_Darwin) && (OSNAME_Darwin > 0)
#define	F_DARWIN	1
#else
#define	F_DARWIN	0
#endif
#if defined(OSNAME_Linux) && (OSNAME_Linux > 0)
#define	F_LINUX		1
#else
#define	F_LINUX		0
#endif
#if defined(OSNAME_Irix) && (OSNAME_Irix > 0)
#define	F_IRIX		1
#else
#define	F_IRIX		0
#endif


#ifdef	__cplusplus
struct usysflags {
    	static const bool	sunos ;
    	static const bool	darwin ;
    	static const bool	linux ;
    	static const bool	irix ;
} ; /* end struct (usysflags) */
#endif /* __cplusplus */

#ifdef	__cplusplus
    extern const usysflags	usysflag ;
#endif /* __cplusplus */


#endif /* USYSFLAG_INCLUDE */


