/* strcpyw HEADER (String-Copy-Write) */
/* charset=ISO8859-1 */
/* lang=C20 */

/* copy a counted source c-string to a destination buffer */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-10-13, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STRCPYW_INCLUDE
#define	STRCPYW_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<utypedefs.h>		/* LIBU */
#include	<utypealiases.h>	/* LIBU */
#include	<usysdefs.h>		/* LIBU */

#include	<strcpywc.h>

EXTERNC_beg
    extern char *strcpywx(char *,int,...) noex ;
EXTERNC_end

EXTERNC_beg
    extern char *strcpyw1(char *,ccp,int) noex ;
    extern char *strcpyw2(char *,ccp,ccp,int) noex ;
    extern char *strcpyw3(char *,ccp,ccp,ccp,int) noex ;
    extern char *strcpyw4(char *,ccp,ccp,ccp,ccp,int) noex ;
    extern char *strcpyw5(char *,ccp,ccp,ccp,ccp,ccp,int) noex ;
    extern char *strcpyw6(char *,ccp,ccp,ccp,ccp,ccp,ccp,int) noex ;
EXTERNC_end

#ifdef	__cplusplus
#ifdef	COMMENT
    inline char *strcpyw(char *dp,
		cc *s1) noex {
	return strcpywx(dp,1,s1,-1) ;
    } /* end subroutine */
#endif /* COMMENT */
    inline char *strcpyw(char *dp,
		cc *s1,cc *s2,int sl = -1) noex {
	return strcpywx(dp,2,s1,s2,sl) ;
    } /* end */
    inline char *strcpyw(char *dp,
		cc *s1,cc *s2,cc *s3,int sl = -1) noex {
	return strcpywx(dp,3,s1,s2,s3,sl) ;
    } /* end */
    inline char *strcpyw(char *dp,
		cc *s1,cc *s2,cc *s3,cc *s4,int sl = -1) noex {
	return strcpywx(dp,4,s1,s2,s3,s4,sl) ;
    } /* end */
    inline char *strcpyw(char *dp,
		cc *s1,cc *s2,cc *s3,cc *s4,cc *s5,int sl = -1) noex {
	return strcpywx(dp,5,s1,s2,s3,s4,s5,sl) ;
    } /* end */
    inline char *strcpyw(char *dp,
		cc *s1,cc *s2,cc *s3,cc *s4,cc *s5,cc *s6,int sl = -1) noex {
	return strcpywx(dp,6,s1,s2,s3,s4,s5,s6,sl) ;
    } /* end */
#endif /* __cplusplus */


#endif /* STRCPYW_INCLUDE */


