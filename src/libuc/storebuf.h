/* storebuf HEADER */
/* charset=ISO8859-1 */
/* lang=C20 */

/* storage buffer manipulation subroutines */
/* version %I% last-modified %G% */


/* Copyright © 1998 David A­D­ Morano.  All rights reserved. */

#ifndef	STOREBUF_INCLUDE
#define	STOREBUF_INCLUDE


#include	<envstandards.h>	/* ordered first to configure */
#include	<clanguage.h>		/* LIBU */
#include	<usysbase.h>		/* LIBU */


EXTERNC_beg
    extern int storebuf_buf	(char *,int,int,cchar *,int)	noex ;
    extern int storebuf_strw	(char *,int,int,cchar *,int)	noex ;
    extern int storebuf_chr	(char *,int,int,int)		noex ;
    extern int storebuf_chrs	(char *,int,int,int,int)	noex ;
    extern int storebuf_addslash(char *,int,int)		noex ;
    extern int storebuf_checknul(char *)			noex ;
EXTERNC_end

EXTERNC_beg
    extern int storebuf_bini	(char *,int,int,int)		noex ;
    extern int storebuf_binl	(char *,int,int,long)		noex ;
    extern int storebuf_binll	(char *,int,int,longlong)	noex ;
    extern int storebuf_binui	(char *,int,int,uint)		noex ;
    extern int storebuf_binul	(char *,int,int,ulong)		noex ;
    extern int storebuf_binull	(char *,int,int,ulonglong)	noex ;
EXTERNC_end

EXTERNC_beg
    extern int storebuf_octi	(char *,int,int,int)		noex ;
    extern int storebuf_octl	(char *,int,int,long)		noex ;
    extern int storebuf_octll	(char *,int,int,longlong)	noex ;
    extern int storebuf_octui	(char *,int,int,uint)		noex ;
    extern int storebuf_octul	(char *,int,int,ulong)		noex ;
    extern int storebuf_octull	(char *,int,int,ulonglong)	noex ;
EXTERNC_end

EXTERNC_beg
    extern int storebuf_deci	(char *,int,int,int)		noex ;
    extern int storebuf_decl	(char *,int,int,long)		noex ;
    extern int storebuf_decll	(char *,int,int,longlong)	noex ;
    extern int storebuf_decui	(char *,int,int,uint)		noex ;
    extern int storebuf_decul	(char *,int,int,ulong)		noex ;
    extern int storebuf_decull	(char *,int,int,ulonglong)	noex ;
EXTERNC_end

EXTERNC_beg
    extern int storebuf_hexi	(char *,int,int,int)		noex ;
    extern int storebuf_hexl	(char *,int,int,long)		noex ;
    extern int storebuf_hexll	(char *,int,int,longlong)	noex ;
    extern int storebuf_hexui	(char *,int,int,uint)		noex ;
    extern int storebuf_hexul	(char *,int,int,ulong)		noex ;
    extern int storebuf_hexull	(char *,int,int,ulonglong)	noex ;
EXTERNC_end

EXTERNC_beg
    local inline int storebuf_str(char *bp,int bl,int i,cchar *sp)	noex {
	return storebuf_strw(bp,bl,i,sp,-1) ;
    } /* end */
    local inline int storebuf_char(char *bp,int bl,int i,int ch)	noex {
	return storebuf_chr(bp,bl,i,ch) ;
    } /* end */
    local inline int storebuf_blanks(char *bp,int bl,int i,int n)	noex {
	return storebuf_chrs(bp,bl,i,' ',n) ;
    } /* end */
EXTERNC_end

#ifdef	__cplusplus
    inline int storebuf_bin(char *bp,int bl,int i,int v)		noex {
	return storebuf_bini(bp,bl,i,v) ;
    } /* end */
    inline int storebuf_bin(char *bp,int bl,int i,long v)		noex {
	return storebuf_binl(bp,bl,i,v) ;
    } /* end */
    inline int storebuf_bin(char *bp,int bl,int i,longlong v)		noex {
	return storebuf_binll(bp,bl,i,v) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int storebuf_bin(char *bp,int bl,int i,uint uv)		noex {
	return storebuf_binui(bp,bl,i,uv) ;
    } /* end */
    inline int storebuf_bin(char *bp,int bl,int i,ulong uv)		noex {
	return storebuf_binul(bp,bl,i,uv) ;
    } /* end */
    inline int storebuf_bin(char *bp,int bl,int i,ulonglong uv)		noex {
	return storebuf_binull(bp,bl,i,uv) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int storebuf_oct(char *bp,int bl,int i,int v)		noex {
	return storebuf_octi(bp,bl,i,v) ;
    } /* end */
    inline int storebuf_oct(char *bp,int bl,int i,long v)		noex {
	return storebuf_octl(bp,bl,i,v) ;
    } /* end */
    inline int storebuf_oct(char *bp,int bl,int i,longlong v)		noex {
	return storebuf_octll(bp,bl,i,v) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int storebuf_oct(char *bp,int bl,int i,uint uv)		noex {
	return storebuf_octui(bp,bl,i,uv) ;
    } /* end */
    inline int storebuf_oct(char *bp,int bl,int i,ulong uv)		noex {
	return storebuf_octul(bp,bl,i,uv) ;
    } /* end */
    inline int storebuf_oct(char *bp,int bl,int i,ulonglong uv)		noex {
	return storebuf_octull(bp,bl,i,uv) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int storebuf_dec(char *bp,int bl,int i,int v)		noex {
	return storebuf_deci(bp,bl,i,v) ;
    } /* end */
    inline int storebuf_dec(char *bp,int bl,int i,long v)		noex {
	return storebuf_decl(bp,bl,i,v) ;
    } /* end */
    inline int storebuf_dec(char *bp,int bl,int i,longlong v)		noex {
	return storebuf_decll(bp,bl,i,v) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int storebuf_dec(char *bp,int bl,int i,uint uv)		noex {
	return storebuf_decui(bp,bl,i,uv) ;
    } /* end */
    inline int storebuf_dec(char *bp,int bl,int i,ulong uv)		noex {
	return storebuf_decul(bp,bl,i,uv) ;
    } /* end */
    inline int storebuf_dec(char *bp,int bl,int i,ulonglong uv)		noex {
	return storebuf_decull(bp,bl,i,uv) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int storebuf_hex(char *bp,int bl,int i,int v)		noex {
	return storebuf_hexi(bp,bl,i,v) ;
    } /* end */
    inline int storebuf_hex(char *bp,int bl,int i,long v)		noex {
	return storebuf_hexl(bp,bl,i,v) ;
    } /* end */
    inline int storebuf_hex(char *bp,int bl,int i,longlong v)		noex {
	return storebuf_hexll(bp,bl,i,v) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
    inline int storebuf_hex(char *bp,int bl,int i,uint uv)		noex {
	return storebuf_hexui(bp,bl,i,uv) ;
    } /* end */
    inline int storebuf_hex(char *bp,int bl,int i,ulong uv)		noex {
	return storebuf_hexul(bp,bl,i,uv) ;
    } /* end */
    inline int storebuf_hex(char *bp,int bl,int i,ulonglong uv)		noex {
	return storebuf_hexull(bp,bl,i,uv) ;
    } /* end */
#endif /* __cplusplus */

#ifdef	__cplusplus
enum storebufmems {
    	storebufmem_addslash,
    	storebufmem_checknul,
    	storebufmem_overlast
} ; /* end enum (storebufmems) */
#endif /* __cplusplus */

#ifdef	__cplusplus
struct storebuf ;
struct storebuf_co {
    	storebuf	*op ;
	int		w ;
	void operator () (storebuf *p,int m) noex {
	    op = p ;
	    w = m ;
	} ; /* end methodd */
	operator int	() noex ;
	int operator ()	() noex {
	    return operator int () ;
	} ; /* end */
} ; /* end struct (storebuf_co) */
struct storebuf {
    	storebuf_co	addslash ;
    	storebuf_co	checknul ;
	charp		bufp ;
	int		bufl ;
	int		idx ;
	storebuf(char *p,int l,int i = 0) noex : bufp(p), bufl(l), idx(i) { 
	    addslash	(this,storebufmem_addslash) ;
	    checknul	(this,storebufmem_checknul) ;
	} ; /* end ctor */
	storebuf() noex : storebuf(nullptr,0,0) { } ;
	int chrs	(int ch,int n) noex ;
	int chr		(int ch) noex ;
	int strw	(cchar *sp,int sl = -1) noex ;
	int str		(cchar *sp) noex ;
	int buf		(cchar *sp,int sl = -1) noex ;
	int blanks	(int n = 1) noex ;
	template<typename T> using ctx_f = int (*)(char *,int,int,T) noex ;
	template<typename T>
	int xxx(ctx_f<T> ctx,T v) noex {
    	    int		rs ;
    	    if ((rs = idx) >= 0) {
	        if ((rs = ctx(bufp,bufl,idx,v)) >= 0) {
                    idx += rs ;
	        } else {
	            idx = rs ;
	        } /* end if */
            } /* end if (ok) */
	    return rs ;
	} ; /* end method (xxx) */
	int bin(auto v) noex {
	    return xxx(storebuf_bin,v) ;
	} ; /* end method (bin) */
	int oct(auto v) noex {
	    return xxx(storebuf_oct,v) ;
	} ; /* end method (oct) */
	int dec(auto v) noex {
	    return xxx(storebuf_dec,v) ;
	} ; /* end method (dec) */
	int hex(auto v) noex {
	    return xxx(storebuf_hex,v) ;
	} ; /* end method (hex) */
	storebuf &operator << (ccharp	sp)	noex ;
	storebuf &operator << (char	ch)	noex ;
	storebuf &operator << (short	v)	noex ;
	storebuf &operator << (int	v)	noex ;
	storebuf &operator << (long	v)	noex ;
	storebuf &operator << (longlong	v)	noex ;
	operator int () noex {
	    return idx ;
	} ; /* end */
} ; /* end struct (storebuf) */
#endif /* __cplusplus */


#endif /* STOREBUF_INCLUDE */


