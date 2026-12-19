# MAKEFILE (strx)

T= strx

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
CXX		?= gpp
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

INCS += strx.h

MODS +=

LIBS +=


OBJ0= straltwchar.o
OBJ1= strabbrsig.o strabbrerr.o
OBJ2= strsub.o strwildsub.o
OBJ3= strwhite.o 

OBJ4= strlinelen.o strlocktype.o
OBJ5= strbasename.o strdirname.o
OBJ6= strabbrexi.o
OBJ7= strabbr.o

OBJA= obj0.o obj1.o obj2.o obj3.o
OBJB= obj4.o obj5.o obj6.o obj7.o

OBJ= $(OBJA) $(OBJB)


INCDIRS +=
LIBDIRS += -L lib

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


$(T).o:			$(OBJ)
	$(LD) -r $(LDFLAGS) -o $@ $^

$(T).nm:		$(T).o
	$(NM) $(NMFLAGS) $(T).o > $(T).nm

again:
	$(RM) $(ALL)

clean:
	makeclean $(ALL)

control:
	(uname -n ; date) > Control


obj0.o:			$(OBJ0)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj1.o:			$(OBJ1)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj2.o:			$(OBJ2)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj3.o:			$(OBJ3)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj4.o:			$(OBJ4)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj5.o:			$(OBJ5)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj6.o:			$(OBJ6)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj7.o:			$(OBJ7)
	$(LD) -r $(LDFLAGS) -o $@ $^


obja.o:			$(OBJA)
	$(LD) -r $(LDFLAGS) -o $@ $^

objb.o:			$(OBJB)
	$(LD) -r $(LDFLAGS) -o $@ $^


strxbrk.o:		strxbrk.cc	strxbrk.h		$(INCS)
strxchr.o:		strxchr.cc	strxchr.h		$(INCS)
strxsub.o:		strxsub.cc	strxsub.h		$(INCS)
strwhite.o:		strwhite.cc	strwhite.h		$(INCS)
strsub.o:		strsub.cc	strsub.h		$(INCS)
strwoldsub.o:		strwildsub.cc	strwildsub.h		$(INCS)
straltwchar.o:		straltwchar.cc	straltwchar.h		$(INCS)
strlinelen.o:		strlinelen.cc	strlinelen.h		$(INCS)
strlocktype.o:		strlocktype.cc	strlocktype.h		$(INCS)

# number-abbreviation group
strabbr.o:		strabbr.cc	strabbr.h		$(INCS)
strabbrerr.o:		strabbrerr.cc	strabbrerr.h		$(INCS)
strabbrsig.o:		strabbrsig.cc	strabbrsig.h		$(INCS)
strabbrexi.o:		strabbrexi.cc	strabbrexi.h		$(INCS)

# these subroutines (below) are very close to retirement!
strbasename.o:		strbasename.cc	strxname.h		$(INCS)
strdirname.o:		strdirname.cc	strxname.h		$(INCS)


