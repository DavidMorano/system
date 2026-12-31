/* hostinfo HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* manipulate host entry structures */
/* version %I% last-modified %G% */


/* Copyright © 2005 David A­D­ Morano.  All rights reserved. */

#ifndef	HOSTINFO_INCLUDE
#define	HOSTINFO_INCLUDE


#include	<envstandards.h>	/* MUST be first to configure */
#include	<sys/types.h>		/* POSIX® */
#include	<sys/param.h>		/* POSIX® */
#include	<sys/socket.h>		/* POSIX® */
#include	<netinet/in.h>		/* POSIX® */
#include	<arpa/inet.h>		/* POSIX® */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */
#include	<vecobj.h>		/* LIBUC */
#include	<uinet.h>		/* LIBU */


#define	HOSTINFO		struct hostinfo_head
#define	HOSTINFO_FL		struct hostinfo_flags
#define	HOSTINFO_ADDR		struct hostinfo_address
#define	HOSTINFO_ARGS		struct hostinfo_arguments
#define	HOSTINFO_CUR		struct hostinfo_cursor
#define	HOSTINFO_MAGIC		0x73625196


struct hostinfo_flags {
	uint		inet4:1 ;
	uint		inet6:1 ;
	uint		addr:1 ;	/* was given an address */
} ; /* end struct (hostinfo_flags) */

struct hostinfo_address {
	cchar		*addr ;
	int		addrlen ;
	int		af ;
} ; /* end struct (hostinfo_address) */

struct hostinfo_arguments {
	cchar		*hostname ;	/* might be allocated */
	int		af ;		/* caller-supplied argument */
	int		hostnamelen ;
	int		f_alloc ;
} ; /* end struct (hostinfo_arguments) */

struct hostinfo_head {
	HOSTINFO_ARGS	arg ;
	HOSTINFO_ADDR	addr ;
	vecobj		*nlp ;
	vecobj		*alp ;
	cchar		*domainname ;	/* dynamically allocated */
	void		*a ;		/* holds allocation for host-bufs */
	char		*ehostname ;	/* allocated on start */
	char		*chostname ;	/* allocated on start */
	HOSTINFO_FL	init ;
	HOSTINFO_FL	fl ;
	uint		magval ;
} ; /* end struct (hostinfo_head) */

struct hostinfo_cursor {
	int		i ;
} ; /* end struct (hostinfo_cursor) */

typedef HOSTINFO		hostinfo ;
typedef HOSTINFO_FL		hostinfo_fl ;
typedef HOSTINFO_ADDR		hostinfo_addr ;
typedef HOSTINFO_ARGS		hostinfo_args ;
typedef HOSTINFO_CUR		hostinfo_cur ;

EXTERNC_beg
    extern int hostinfo_start(hostinfo *,int,cchar *) noex ;
    extern int hostinfo_geteffective(hostinfo *,cchar **) noex ;
    extern int hostinfo_getcanonical(hostinfo *,cchar **) noex ;
    extern int hostinfo_getoffical(hostinfo *,cchar **) noex ;
    extern int hostinfo_curbegin(hostinfo *,hostinfo_cur *) noex ;
    extern int hostinfo_curend(hostinfo *,hostinfo_cur *) noex ;
    extern int hostinfo_curenumname(hostinfo *,hostinfo_cur *,cchar **) noex ;
    extern int hostinfo_curenumaddr(hostinfo *,hostinfo_cur *,cuchar **) noex ;
    extern int hostinfo_finish(hostinfo *) noex ;
EXTERNC_end


#endif /* HOSTINFO_INCLUDE */


