/* pcsns HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* PCSNS object-load management */
/* version %I% last-modified %G% */


/* revision history:

	= 2008-10-01, David A­D­ Morano
	Originally written for Rightcore Network Services.

*/

/* Copyright © 2008 David A­D­ Morano.  All rights reserved. */

#ifndef	PCSNS_INCLUDE
#define	PCSNS_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<modload.h>		/* LIBUC */

#include	"pcsnso.h"
#include	"pcsnsreq.h"


#define	PCSNS		struct pcsns_head
#define	PCSNS_CUR	struct pcsns_cursor
#define	PCSNS_CALLS	struct pcsns_callsubs
#define	PCSNS_MAGIC	0x99447244
/* query options */
#define	PCSNS_ONOSERV	PCSNSO_ONOSERV	/* do not call the server */
#define	PCSNS_OPREFIX	PCSNSO_OPREFIX	/* prefix match */


struct pcsns_cursor {
	void		*scp ;		/* SO-cursor pointer */
	uint		magval ;
} ; /* end struct (pcsns_cursor) */

EXTERNC_begin
struct pcsns_callsubs {
	int	(*open)(void *,cchar *) noex ;
	int	(*setopts)(void *,int) noex ;
	int	(*get)(void *,char *,int,cchar *,int) noex ;
	int	(*curbegin)(void *,void *) noex ;
	int	(*enumerate)(void *,void *,char *,int,int) noex ;
	int	(*curend)(void *,void *) noex ;
	int	(*audit)(void *) noex ;
	int	(*close)(void *) noex ;
} ;
EXTERNC_end

struct pcsns_head {
	modload		loader ;
	PCSNS_CALLS	call ;
	void		*obj ;		/* object pointer */
	uint		magval ;
	int		objsz ;		/* object size */
	int		cursz ;		/* cursor size */
} ; /* end struct (pcsns_head) */

typedef	PCSNS		pcsns ;
typedef	PCSNS_CUR	pcsns_cur ;
typedef	PCSNS_CALLS	pcsns_calls ;

EXTERNC_begin
    extern int pcsns_open(pcsns *,cchar *) noex ;
    extern int pcsns_setopts(pcsns *,int) noex ;
    extern int pcsns_get(pcsns *,char *,int,cchar *,int) noex ;
    extern int pcsns_curbegin(pcsns *,pcsns_cur *) noex ;
    extern int pcsns_curenum(pcsns *,pcsns_cur *,char *,int,int) noex ;
    extern int pcsns_curend(pcsns *,pcsns_cur *) noex ;
    extern int pcsns_audit(pcsns *) noex ;
    extern int pcsns_close(pcsns *) noex ;
EXTERNC_end


#endif /* PCSNS_INCLUDE */


