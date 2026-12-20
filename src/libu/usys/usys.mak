# MAKEFILE (usys)
#

T= usys

ALL= $(T).o


BINDIR		?= $(REPOROOT)/bin
INCDIR		?= $(REPOROOT)/include
LIBDIR		?= $(REPOROOT)/lib
MANDIR		?= $(REPOROOT)/man
INFODIR		?= $(REPOROOT)/info
HELPDIR		?= $(REPOROOT)/share/help
CRTDIR		?= $(CGS_CRTDIR)
VALDIR		?= $(CGS_VALDIR)
RUNDIR		?= $(CGS_RUNDIR)

CPP		?= cpp
CC		?= gcc
CXX		?= gxx
LD		?= gld
RANLIB		?= granlib
AR		?= gar
NM		?= gnm
COV		?= gcov
LORDER		?= lorder
TSORT		?= tsort
LINT		?= lint
RM		?= rm -f
TOUCH		?= touch
LINT		?= lint


DEFS +=

INCS += usys.h

MODS +=

LIBS +=


OBJ00_USYS= usys_xxx.o
OBJ01_USYS= usys_sunos.o usys_linux.o 
OBJ02_USYS= usys_darwin.o usys_darwinargz.o
OBJ03_USYS= usys_darwinexec.o usys_darwinpath.o 

OBJ04_USYS= usys_pathpid.o usys_project.o usys_task.o
OBJ05_USYS= usys_ttynamerp.o usysargz.o usys_nprocs.o
OBJ06_USYS= usys_stime.o usys_resolvepath.o usys_waitid.o
OBJ07_USYS= usys_sigx.o usys_streams.o usys_getexecname.o

OBJ08_USYS= usys_pipes.o usys_umaxmsglen.o usys_plock.o
OBJ09_USYS= usys_ufcntl.o usys_ugetdents.o usys_ugetnisdom.o
OBJ10_USYS= usys_usendfile.o usys_ufstype.o usys_libstr.o
OBJ11_USYS= usys_mqueue.o usys_gethrtime.o usys_getrandom.o

OBJ12_USYS= usys_shadow.o usys_isaexec.o usys_fdatasync.o
OBJ13_USYS= usys_eaccess.o usys_stat.o usys_xti.o
OBJ14_USYS= usys_environ.o usys_onc.o usys_getnetname.o
OBJ15_USYS= usys_getauid.o usys_atox.o usys_strtox.o

OBJ16_USYS= usys_getprocuid.o usys_sysctl.o
OBJ17_USYS= usys_snwcpy.o usys_snx.o 
OBJ18_USYS= usys_strw.o usys_in4in6addr.o
OBJ19_USYS= usys_execname.o usys_termios.o

OBJ20_USYS= usys_strx.o usys_strxbrk.o usys_strxchr.o
OBJ21_USYS= usys_stpcpy.o usys_stpcpyn.o
OBJ22_USYS= usys_strbcpy.o usys_strsub.o
OBJ23_USYS= usys_lenstr.o usys_hasx.o usys_isnot.o

OBJ24_USYS= usys_cmpx.o
OBJ25_USYS= usys_strnstr.o usys_memx.o usys_six.o
OBJ26_USYS= usys_getxid.o usys_strnx.o
OBJ27_USYS= usys_strxsub.o

OBJA= obj00_usys.o obj01_usys.o obj02_usys.o 
OBJB= obj03_usys.o obj04_usys.o obj05_usys.o
OBJC= obj06_usys.o obj07_usys.o obj08_usys.o
OBJD= obj09_usys.o obj10_usys.o obj11_usys.o 
OBJE= obj12_usys.o obj13_usys.o obj14_usys.o
OBJF= obj15_usys.o obj16_usys.o obj17_usys.o
OBJG= obj18_usys.o obj19_usys.o obj20_usys.o
OBJH= obj21_usys.o obj22_usys.o obj23_usys.o
OBJI= obj24_usys.o obj25_usys.o obj26_usys.o
OBJJ= obj27_usys.o

OBJ_J0= obja.o objb.o objc.o objd.o 
OBJ_J1= obje.o objf.o objg.o objh.o
OBJ_J2= obji.o objj.o

OBJ_USYS = obj_j0.o obj_j1.o obj_j2.o


INCDIRS= -I inc -I /usr/local/include
LIBDIRS= -L lib

RUNINFO= -rpath $(RUNDIR)
LIBINFO= $(LIBDIRS) $(LIBS)

# flag setting
CPPFLAGS	?= $(DEFS) $(INCDIRS) $(MAKECPPFLAGS)
CFLAGS		?= $(MAKECFLAGS)
CXXFLAGS	?= $(MAKECXXFLAGS)
ARFLAGS		?= $(MAKEARFLAGS)
LDFLAGS		?= $(MAKELDFLAGS)


.SUFFIXES:		.hh .ii .iim .ccm


default:		$(T).o

all:			$(ALL)


.c.i:
	$(CPP) $(CPPFLAGS) $< > $(*).i

.cc.ii:
	$(CPP) $(CPPFLAGS) $< > $(*).ii

.ccm.iim:
	$(CPP) $(CPPFLAGS) $< > $(*).iim

.c.s:
	$(CC) -S $(CPPFLAGS) $(CFLAGS) $<

.cc.s:
	$(CXX) -S $(CPPFLAGS) $(CXXFLAGS) $<

.c.o:	
	$(COMPILE.c) $<

.cc.o:	
	$(COMPILE.cc) $<

.ccm.o:	
	gxx -c -x c++ -o $@ $(CPPFLAGS) $(CXXFLAGS) $<


$(T).o:				$(OBJ_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

$(T).nm:		$(T).o
	$(NM) $(NMFLAGS) $(T).o > $(T).nm

again:
	rm -f $(ALL)

clean:
	makeclean $(ALL)

control:
	(uname -n ; date) > Control


obj00_usys.o:		$(OBJ00_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj01_usys.o:		$(OBJ01_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj02_usys.o:		$(OBJ02_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj03_usys.o:		$(OBJ03_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj04_usys.o:		$(OBJ04_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj05_usys.o:		$(OBJ05_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj06_usys.o:		$(OBJ06_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj07_usys.o:		$(OBJ07_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj08_usys.o:		$(OBJ08_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj09_usys.o:		$(OBJ09_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj10_usys.o:		$(OBJ10_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj11_usys.o:		$(OBJ11_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^


obj12_usys.o:		$(OBJ12_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj13_usys.o:		$(OBJ13_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj14_usys.o:		$(OBJ14_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj15_usys.o:		$(OBJ15_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^


obj16_usys.o:		$(OBJ16_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj17_usys.o:		$(OBJ17_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj18_usys.o:		$(OBJ18_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj19_usys.o:		$(OBJ19_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^


obj20_usys.o:		$(OBJ20_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj21_usys.o:		$(OBJ21_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj22_usys.o:		$(OBJ22_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj23_usys.o:		$(OBJ23_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^


obj24_usys.o:		$(OBJ24_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj25_usys.o:		$(OBJ25_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj26_usys.o:		$(OBJ26_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj27_usys.o:		$(OBJ27_USYS)
	$(LD) -r $(LDFLAGS) -o $@ $^


obja.o:			$(OBJA)
	$(LD) -r $(LDFLAGS) -o $@ $^

objb.o:			$(OBJB)
	$(LD) -r $(LDFLAGS) -o $@ $^

objc.o:			$(OBJC)
	$(LD) -r $(LDFLAGS) -o $@ $^

objd.o:			$(OBJD)
	$(LD) -r $(LDFLAGS) -o $@ $^

obje.o:			$(OBJE)
	$(LD) -r $(LDFLAGS) -o $@ $^

objf.o:			$(OBJF)
	$(LD) -r $(LDFLAGS) -o $@ $^

objg.o:			$(OBJG)
	$(LD) -r $(LDFLAGS) -o $@ $^

objh.o:			$(OBJH)
	$(LD) -r $(LDFLAGS) -o $@ $^

obji.o:			$(OBJI)
	$(LD) -r $(LDFLAGS) -o $@ $^

objj.o:			$(OBJJ)
	$(LD) -r $(LDFLAGS) -o $@ $^


obj_j0.o:		$(OBJ_J0)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj_j1.o:		$(OBJ_J1)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj_j2.o:		$(OBJ_J2)
	$(LD) -r $(LDFLAGS) -o $@ $^


# operating-system specific
usys_xxx.o:		usys_xxx.cc		usys_xxx.h		$(INCS)
usys_sunos.o:		usys_sunos.cc		usys_sunos.h		$(INCS)
usys_darwin.o:		usys_darwin.cc		usys_darwin.h		$(INCS)
usys_darwinargz.o:	usys_darwinargz.cc	usys_darwinargz.hh	$(INCS)
usys_darwinexec.o:	usys_darwinexec.cc	usys_darwinexec.hh	$(INCS)
usys_darwinepath.o:	usys_darwinpath.cc	usys_darwinpath.hh	$(INCS)
usys_darwinttyname.o:	usys_darwinttyname.cc	usys_darwin.h		$(INCS)
usys_linux.o:		usys_linux.cc		usys_linux.h		$(INCS)

# utilities
usys_hasx.o:		usys_hasx.cc		usys_hasx.h		$(INCS)
usys_isnot.o:		usys_isnot.cc		usys_isnot.hh		$(INCS)
usys_ufcntl.o:		usys_ufcntl.cc		usys_ufcntl.h		$(INCS)
usys_ugetdents.o:	usys_ugetdents.cc	usys_ugetdents.h	$(INCS)
usys_ugetnisdom.o:	usys_ugetnisdom.cc	usys_ugetnisdom.h	$(INCS)
usys_usendfile.o:	usys_usendfile.cc	usys_usendfile.h	$(INCS)
usys_ufstype.o:		usys_ufstype.cc		usys_ufstype.h		$(INCS)
usys_pathpid.o:		usys_pathpid.cc		usys_pathpid.h		$(INCS)
usys_umaxmsglen.o:	usys_umaxmsglen.cc	usys_umaxmsglen.h	$(INCS)
usys_plock.o:		usys_plock.cc		usys_plock.h		$(INCS)
usys_execname.o:	usys_execname.cc	usys_execname.hh	$(INCS)
usys_snwcpy.o:		usys_snwcpy.cc		usys_snwcpy.hh		$(INCS)
usys_snx.o:		usys_snx.cc		usys_snx.hh		$(INCS)
usys_strbcpy.o:		usys_strbcpy.cc		usys_strbcpy.hh		$(INCS)
usys_strw.o:		usys_strw.cc		usys_strw.hh		$(INCS)

# missing operating system calls or facilities
usys_atox.o:		usys_atox.cc		usys_atox.h		$(INCS)
usys_cmpx.o:		usys_cmpx.cc		usys_cmpx.h		$(INCS)
usys_project.o:		usys_project.cc		usys_project.h		$(INCS)
usys_shadow.o:		usys_shadow.cc		usys_shadow.h		$(INCS)
usys_task.o:		usys_task.cc		usys_task.h		$(INCS)
usys_getauid.o:		usys_getauid.cc		usys_getauid.h		$(INCS)
usys_getexecname.o:	usys_getexecname.cc	usys_getexecname.h	$(INCS)
usys_gethrtime.o:	usys_gethrtime.cc	usys_gethrtime.h	$(INCS)
usys_getprocuid.o:	usys_getprocuid.cc	usys_getprocuid.h	$(INCS)
usys_getrandom.o:	usys_getrandom.cc	usys_getrandom.h	$(INCS)
usys_getxid.o:		usys_getxid.cc		usys_getxid.h		$(INCS)
usys_ttynamerp.o:	usys_ttynamerp.cc	usys_ttynamerp.h	$(INCS)
usys_resolvepath.o:	usys_resolvepath.cc	usys_resolvepath.h	$(INCS)
usys_pipes.o:		usys_pipes.cc		usys_pipes.h		$(INCS)
usys_lenstr.o:		usys_lenstr.cc		usys_lenstr.hh		$(INCS)
usys_libstr.o:		usys_libstr.cc		usys_libstr.h		$(INCS)
usys_memx.o:		usys_memx.cc		usys_memx.h		$(INCS)
usys_mqueue.o:		usys_mqueue.cc		usys_mqueue.h		$(INCS)
usys_sigx.o:		usys_sigx.cc		usys_sigx.h		$(INCS)
usys_six.o:		usys_six.cc		usys_six.h		$(INCS)
usys_stat.o:		usys_stat.cc		usys_stat.h		$(INCS)
usys_stime.o:		usys_stime.cc		usys_stime.h		$(INCS)
usys_stpcpy.o:		usys_stpcpy.cc		usys_stpcpy.h		$(INCS)
usys_stpcpyn.o:		usys_stpcpyn.cc		usys_stpcpyn.h		$(INCS)
usys_streams.o:		usys_streams.cc		usys_streams.h		$(INCS)
usys_strnstr.o:		usys_strnstr.cc		usys_strnstr.h		$(INCS)
usys_strnx.o:		usys_strnx.cc		usys_strnx.h		$(INCS)
usys_strsub.o:		usys_strsub.cc		usys_strsub.h		$(INCS)
usys_strtox.o:		usys_strtox.cc		usys_strtox.h		$(INCS)
usys_strx.o:		usys_strx.cc		usys_strx.h		$(INCS)
usys_strxbrk.o:		usys_strxbrk.cc		usys_strxbrk.h		$(INCS)
usys_strxchr.o:		usys_strxchr.cc		usys_strxchr.h		$(INCS)
usys_strxsub.o:		usys_strxsub.cc		usys_strxsub.h		$(INCS)
usys_isaexec.o:		usys_isaexec.cc		usys_isaexec.h		$(INCS)
usys_fatasync.o:	usys_fdatasync.cc	usys_fdatasync.h	$(INCS)
usys_eaccess.o:		usys_eaccess.cc		usys_eaccess.h		$(INCS)
usys_xti.o:		usys_xti.cc		usys_xti.h		$(INCS)
usys_environ.o:		usys_environ.cc		usys_environ.hh		$(INCS)
usys_onc.o:		usys_onc.cc		usys_onc.hh		$(INCS)
usys_nprocs.o:		usys_nprocs.cc		usys_nprocs.h		$(INCS)
usys_in4in6addr.o:	usys_in4in6addr.cc	usys_in4in6addr.h	$(INCS)
usys_timezone.o:	usys_timezone.cc	usys_timezone.h		$(INCS)
usys_sysctl.o:		usys_sysctl.cc		usys_sysctl.h		$(INCS)
usys_termios.o:		usys_termios.cc		usys_termios.h		$(INCS)
usys_waitid.o:		usys_waitid.cc		usys_waitid.h		$(INCS)

# special
usysargz.o:		usysargz.cc		usysargz.hh		$(INCS)


