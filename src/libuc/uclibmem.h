/* uclibmem HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* memory allocation facility (for library use) */
/* version %I% last-modified %G% */


/* revision history:

	= 1998-03-05, David A­D­ Morano
	This subroutine was written for Rightcore Network Services.

*/

/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

/*******************************************************************************

  	Group:
	lm

	Synopsis:
	inline int lm_strw	(cchar *sp,int sl,cchar **rpp) noex
	inline int lm_item	(cvoid *sp,int sl,void **rpp) noex
	inline int lm_mall	(int sz,void *vp) noex
	inline int lm_vall	(int sz,void *vp) noex
	inline int lm_call	(int ne,int esz,void *vp) noex
	inline int lm_rall	(void *cp,int nsz,void *vp) noex
	inline int lm_free	(void *vp) oex
	inline int lm_rsfree	(int rs,void *vp) noex

	Description:
	This is the low-level component of the MEMALLOC facility.
	These subroutines need to be able to be interposed upon,
	so they have to be in their own compilation (object) image.

*******************************************************************************/

#ifndef	UCLIBMEM_INCLUDE
#define	UCLIBMEM_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int uc_libmemallocstrw(cchar *,int,cchar **) noex ;
    extern int uc_libmemallocitem(cvoid *,int,voidpp) noex ;
    extern int uc_libmemalloc(int,void *) noex ;
    extern int uc_libmemvalloc(int,void *) noex ;
    extern int uc_libmemcalloc(int,int,void *) noex ;
    extern int uc_libmemrealloc(void *,int,void *) noex ;
    extern int uc_libmemfree(void *) noex ;
    extern int uc_libmemrsfree(int,void *) noex ;
EXTERNC_end

#ifdef	__cplusplus
namespace libuc {
    struct libmems {
	int strw	(cchar *,int,cchar **) noex ;
	int item	(cvoid *,int,voidpp) noex ;
	int mall	(int,void *) noex ;
	int vall	(int,void *) noex ;
	int call	(int,int,void *) noex ;
	int rall	(void *,int,void *) noex ;
	int free	(void *) noex ;
	int ps		(char **) noex ;
	int ma		(char **) noex ;
	int ml		(char **) noex ;
	int mn		(char **) noex ;
	int mp		(char **) noex ;
	int mm		(char **) noex ;	/* name system node */
	int nn		(char **) noex ;	/* name system node */
	int un		(char **) noex ;	/* name system user */
	int gn		(char **) noex ;	/* name system group */
	int pn		(char **) noex ;	/* name system project */
	int protname	(char **) noex ;	/* name network prot */
	int hostname	(char **) noex ;	/* name network host */
	int servname	(char **) noex ;	/* name network serv */
	int pw		(char **) noex ;
	int sp		(char **) noex ;
	int ua		(char **) noex ;
	int gr		(char **) noex ;
	int pj		(char **) noex ;
	int pr		(char **) noex ;
	int nw		(char **) noex ;
	int ho		(char **) noex ;
	int sv		(char **) noex ;
	int fs		(char **) noex ;	/* name file-system */
	int sn		(char **) noex ;	/* name symbol */
	int zn		(char **) noex ;	/* name zone (abbreviation) */
	int zi		(char **) noex ;	/* name zone-info */
	int ad		(char **) noex ;	/* buffer mail-address */
	int rsfree	(int,void *) noex ;
    } ; /* end struct (libmems) */
    extern libmems	libmem ;
} /* end namespace (libuc) */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int lm_strw	(cchar *sp,int sl,cchar **rpp) noex {
    	return libuc::libmem.strw(sp,sl,rpp) ;
    } /* end */
    inline int lm_item	(cvoid *sp,int sl,void **rpp) noex {
    	return libuc::libmem.item(sp,sl,rpp) ;
    } /* end */
    inline int lm_mall	(int sz,void *vp) noex {
    	return libuc::libmem.mall(sz,vp) ;
    } /* end */
    inline int lm_vall	(int sz,void *vp) noex {
    	return libuc::libmem.vall(sz,vp) ;
    } /* end */
    inline int lm_call	(int ne,int esz,void *vp) noex {
    	return libuc::libmem.call(ne,esz,vp) ;
    } /* end */
    inline int lm_rall	(void *cp,int nsz,void *vp) noex {
    	return libuc::libmem.rall(cp,nsz,vp) ;
    } /* end */
    inline int lm_free	(void *vp) noex {
    	return libuc::libmem.free(vp) ;
    } /* end */
    inline int lm_rsfree	(int rs,void *vp) noex {
    	return libuc::libmem.rsfree(rs,vp) ;
    } /* end */
#endif /* __cplusplus */

EXTERNC_beg
    extern int lm_ps(char **) noex ;	/* PS pagesize */
    extern int lm_ma(char **) noex ;	/* MA max-args */
    extern int lm_ml(char **) noex ;	/* ML max-line */
    extern int lm_mn(char **) noex ;	/* MN max-name */
    extern int lm_mp(char **) noex ;	/* MP max-path */
    extern int lm_mm(char **) noex ;	/* ML max-message */
    extern int lm_nn(char **) noex ;	/* NN node-name */
    extern int lm_un(char **) noex ;	/* UN user-name */
    extern int lm_gn(char **) noex ;	/* GN group-name */
    extern int lm_pn(char **) noex ;	/* PN project-name */
    extern int lm_protname(char **) noex ;	/* network prot-name */
    extern int lm_hostname(char **) noex ;	/* network host-name */
    extern int lm_servname(char **) noex ;	/* network serv-name */
    extern int lm_pw(char **) noex ;	/* PW entry object */
    extern int lm_sp(char **) noex ;	/* SP entry object */
    extern int lm_ua(char **) noex ;	/* UA entry object */
    extern int lm_gr(char **) noex ;	/* GR entry object */
    extern int lm_pj(char **) noex ;	/* PJ entry object */
    extern int lm_pr(char **) noex ;	/* PR entry object */
    extern int lm_nw(char **) noex ;	/* NW entry object */
    extern int lm_ho(char **) noex ;	/* HO entry object */
    extern int lm_sv(char **) noex ;	/* SV entry object */
    extern int lm_fs(char **) noex ;	/* FS type */
    extern int lm_sn(char **) noex ;	/* SN symbol-name */
    extern int lm_zn(char **) noex ;	/* ZN time-zone-name abbreviation */
    extern int lm_zi(char **) noex ;	/* ZI zone-info-name (Zone-Info) */
    extern int lm_ad(char **) noex ;	/* AD mail-addr */
EXTERNC_end


#endif /* UCLIBMEM_INCLUDE */


