/* dater HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* dater manipulation object */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-02-03, David A­D­ Morano
	Originally written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	DATER_INCLUDE
#define	DATER_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/timeb.h>		/* POSIX® |struct timeb| */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<date.h>		/* *local* */


/* object defines */
#define	DATER			struct dater_head
#define	DATER_FL		struct dater_flags
#define	DATER_ZI		struct dater_zinfo
#define	DATER_MAGIC		0x26213711
/* dater-type-strings (DTSes) */
enum datertypes {
    	datertype_std,
	datertype_msg,
	datertype_strdig,
	datertype_logz,
	datertype_gmlogz,
	datertype_overlast,
	datertype_env	= datertype_std,
	datertype_ctime	= datertype_std
} ; /* end enum (datertypes) */

#define	DATER_DTSSTD		datertype_std	/* email envelope */
#define	DATER_DTSMSG		datertype_msg	/* message header */
#define	DATER_DTSSTRDIG		datertype_strdig /* string of digits */
#define	DATER_DTSLOGZ		datertype_logz	/* 'logz' type */
#define	DATER_DTSGMLOGZ		datertype_gmlogz /* 'logz' type for GMT */
#define	DATER_DTSENV		datertype_env	/* email envelope */
#define	DATER_DTSCTIME		datertype_std	/* same as UNIX 'ctime' */

#ifdef	COMMENT
struct timeb {
	time_t		time ; 		/* time, seconds since the epoch */
	ushort 		millitm ;	/* 1000 msec of additional accuracy */
	short		timezone ;	/* timezone, minutes west of GMT */
	short		dstflag ;	/* DST flag */
} ; /* end struct */
#endif /* COMMENT */

struct dater_zinfo {
	int		zoff ;		/* minutes west of GMT */
	int		isdst ;
} ; /* end struct */

struct dater_flags {
	uint		zname:1 ;	/* we have a timezone name string */
	uint		zoff:1 ;	/* we have a timezone offset */
	uint		tzset:1 ;	/* has it been called? */
	uint		cb:1 ;		/* have current time-offset */
	uint		czn:1 ;		/* have current zone-name */
	uint		cyear:1 ;	/* have current year */
} ; /* end struct */

struct dater_head {
	char		*cname ;
	char		*zname ;
	TIMEB		cb ;		/* current */
	TIMEB		b ;
	DATER_FL	fl ;
	uint		magval ;
	int		znamelen ;	/* public variable */
	short		cyear ;		/* current */
} ; /* end struct */

typedef	DATER_FL	dater_fl ;
typedef	DATER_ZI	dater_zi ;

#ifdef	__cplusplus
enum datermems {
	datermem_finish,
	datermem_overlast
} ; /* end enum */
struct dater ;
struct dater_co {
	dater		*op = nullptr ;
	int		w = -1 ;
	void operator () (dater *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end */
	operator int () noex ;
	int operator () () noex { 
	    return operator int () ;
	} ; /* end */
} ; /* end struct (dater_co) */
struct dater : dater_head {
	dater_co	finish ;
	dater() noex {
	    finish	(this,datermem_finish) ;
	    magval = 0 ;
	    zname = nullptr ;
	    cname = nullptr ;
	} ; /* end ctor */
	dater(const dater &) = delete ;
	dater &operator = (const dater &) = delete ;
	int start	(TIMEB *,cchar *,int = -1) noex ;
	int startcopy	(dater *) noex ;
	int setcopy	(dater *) noex ;
	int setstd	(cchar *,int) noex ;
	int setmsg	(cchar *,int) noex ;
	int setstrdig	(cchar *,int) noex ;
	int setlogz	(cchar *,int) noex ;
	int settouch	(cchar *,int) noex ;
	int settoucht	(cchar *,int) noex ;
	int settmzon	(TM *,int,cchar *,int = 1) noex ;
	int settmzo	(TM *,int) noex ;
	int settmzn	(TM *,cchar *,int = -1) noex ;
	int settimezn	(time_t,cchar *,int = -1) noex ;
	int settimezon	(time_t,int,cchar *,int = -1) noex ;
	int setzinfo	(dater_zi *,cc *,int = -1) noex ;
	int setkey	(cc *,int,TIMEB *,cc *) noex ;
	int tzinfo	(dater_zi *) noex ;
	int mkdatestr	(datertypes,char *,int) noex ;
	int mkstd	(char *,int) noex ;
	int mkenv	(char *,int) noex ;
	int mkmsg	(char *,int) noex ;
	int mkhdr	(char *,int) noex ;
	int mkstrdig	(char *,int) noex ;
	int mklogz	(char *,int) noex ;
	int mkgmtlogz	(char *,int) noex ;
	int gettime	(time_t *) noex ;
	int getzoneoff	(int *) noex ;
	int getzonename	(char *,int) noex ;
	int zinfoget	(dater_zi *,char *,int) noex ;
	int zinfoset	(dater_zi *,cchar *,int) noex ;
	int diff	(dater *,time_t *) noex ;
	int getdate	(date *) noex ;
	int getbbtime	(cchar *,int,time_t *) noex ;
	void dtor() noex ;
	destruct dater() {
	    if (magval) dtor() ;
	} ; /* end */
} ; /* end struct (dater) */
#else	/* __cplusplus */
typedef DATER		dater ;
#endif /* __cplusplus */

EXTERNC_beg
    extern int dater_start	(dater *,TIMEB *,cchar *,int) noex ;
    extern int dater_startcopy	(dater *,dater *) noex ;
    extern int dater_setcopy	(dater *,dater *) noex ;
    extern int dater_setstd	(dater *,cchar *,int) noex ;
    extern int dater_setmsg	(dater *,cchar *,int) noex ;
    extern int dater_setstrdig	(dater *,cchar *,int) noex ;
    extern int dater_setlogz	(dater *,cchar *,int) noex ;
    extern int dater_settouch	(dater *,cchar *,int) noex ;
    extern int dater_settoucht	(dater *,cchar *,int) noex ;
    extern int dater_settmzon	(dater *,TM *,int,cchar *,int) noex ;
    extern int dater_settmzo	(dater *,TM *,int) noex ;
    extern int dater_settmzn	(dater *,TM *,cchar *,int) noex ;
    extern int dater_settimezn	(dater *,time_t,cchar *,int) noex ;
    extern int dater_settimezon	(dater *,time_t,int,cchar *,int) noex ;
    extern int dater_setzinfo	(dater *,dater_zi *,cc *,int) noex ;
    extern int dater_setkey	(dater *,cc *,int,TIMEB *,cc *) noex ;
    extern int dater_tzinfo	(dater *,dater_zi *) noex ;
    extern int dater_mkdatestr	(dater *,datertypes,char *,int) noex ;
    extern int dater_mkstd	(dater *,char *,int) noex ;
    extern int dater_mkenv	(dater *,char *,int) noex ;
    extern int dater_mkmsg	(dater *,char *,int) noex ;
    extern int dater_mkhdr	(dater *,char *,int) noex ;
    extern int dater_mkstrdig	(dater *,char *,int) noex ;
    extern int dater_mklogz	(dater *,char *,int) noex ;
    extern int dater_mkgmtlogz	(dater *,char *,int) noex ;
    extern int dater_gettime	(dater *,time_t *) noex ;
    extern int dater_getzoneoff	(dater *,int *) noex ;
    extern int dater_getzonename(dater *,char *,int) noex ;
    extern int dater_zinfoget	(dater *,dater_zi *,char *,int) noex ;
    extern int dater_zinfoset	(dater *,dater_zi *,cchar *,int) noex ;
    extern int dater_diff	(dater *,dater *,time_t *) noex ;
    extern int dater_getdate	(dater *,date *) noex ;
    extern int dater_getbbtime	(dater *,cchar *,int,time_t *) noex ;
    extern int dater_finish	(dater *) noex ;
EXTERNC_end

#ifdef	COMMENT
EXTERNC_beg
    extern int dater_nzones(dater *) noex ;
    extern int dater_zinfo(dater *,dater_zi *,int) noex ;
EXTERNC_end
#endif /* COMMENT */


#endif /* DATER_INCLUDE */


