/* clanguage_keywords HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* C-language defines */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-15, David A­D­ Morano
	This module was originally written.

	= 2017-08-01, David A­D­ Morano
	Updated for lack of interfaces in MacOS Darwin

*/

/* Copyright © 1998,2017 David A­D­ Morano.  All rights reserved. */

#ifndef	CLANGUAGEKEYWORDS_INCLUDE
#define	CLANGUAGEKEYWORDS_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */


#ifdef	__cplusplus
#ifndef	restrict
#define	restrict		__restrict__
#endif
#endif /* __cplusplus */

#ifndef	noex
#ifdef	__cplusplus
#define	noex			noexcept
#else
#define	noex			/* noexcept */
#endif
#endif /* noex */

#ifndef	over
#ifdef	__cplusplus
#define	over			override
#else
#define	over			/* override */
#endif
#endif /* over */

#ifndef	conex
#ifdef	__cplusplus
#define	conex			constexpr
#else
#define	conex			/* constexpr */
#endif
#endif /* conex */

#ifdef	__cplusplus
#ifndef	typeof
#define	typeof			decltype
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	typealias
#define	typealias		typedef
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	destruct		
#define	destruct		compl
#endif
#endif /* __cplusplus */

#ifndef	repeat
#define repeat			do
#define	until(cond)		while(!(cond))
#endif

#ifndef	forever
#define	forever			for (;;)
#endif

#ifndef	local
#define	local			static
#endif

#ifndef	typealias
#define	typealias		typedef
#endif

#ifndef	falldown
#define	falldown		[[fallthrough]]
#endif

#ifdef	__cplusplus
#ifndef	if_constexpr
#define	if_constexpr		if constexpr
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	if_consteval
#define	if_consteval		if consteval
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	if_conex
#define	if_conex		if constexpr
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	if_conev
#define	if_conev		if consteval
#endif
#endif /* __cplusplus */


#ifdef	__cplusplus
#ifndef	cauto
#define	cauto			const auto
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	asconst
#define	asconst			as_const
#endif
#endif /* __cplusplus */

#ifndef	loc
#define	loc			static
#endif

#ifndef	èxt
#define	èxt			extern
#endif

#ifndef	mut
#define	mut			/* mutable */
#endif

#ifndef	con
#define	con			const
#endif

#ifndef	vol
#define	vol			volatile
#endif

#ifdef	__cplusplus
#ifndef	conv
#define	conv			static_cast
#endif
#endif /* __cplusplus */

#ifndef	once_call
#define	once_call		call_once
#endif

#ifndef	statcon
#define	statcon			static const
#endif

#ifndef	statvol
#define	statvol			static volatile
#endif

#ifndef	statconst
#define	statconst		static const
#endif

#ifdef	__cplusplus
#ifndef	statcexpr
#define	statcexpr		static constexpr
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	statcinit
#define	statcinit		static constinit
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	statceval
#define	statceval		static consteval
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	statconex
#define	statconex		static constexpr
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	statconin
#define	statconin		static constinit
#endif
#endif /* __cplusplus */

#ifdef	__cplusplus
#ifndef	statconev
#define	statconev		static consteval
#endif
#endif /* __cplusplus */

#ifndef	destruct_at
#define	destruct_at		destroy_at
#endif


#endif /* CLANGUAGEKEYWORDS_INCLUDE */


