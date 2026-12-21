# MAKEFILE (strn)

T= strn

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

INCS += strn.h

MODS += strnwht.o

LIBS +=


OBJ0_STRN= strncpyxc.o strnwcpyx.o strnwcpyxc.o
OBJ1_STRN= strnnlen.o strnset.o strnxxxxsub.o
OBJ2_STRN= strnxchr.o strnxbrk.o strnxsub.o
OBJ3_STRN= strnxterm.o strnwht.o strnchar.o

OBJA= obj0_strn.o obj1_strn.o
OBJB= obj2_strn.o obj3_strn.o

OBJ_STRN= obja.o objb.o


INCDIRS=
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


$(T).o:			$(OBJ_STRN)
	$(LD) -r $(LDFLAGS) -o $@ $^

$(T).nm:		$(T).o
	$(NM) $(NMFLAGS) $(T).o > $(T).nm

again:
	rm -f $(ALL)

clean:
	makeclean $(ALL)

control:
	(uname -n ; date) > Control


obj0_strn.o:	$(OBJ0_STRN)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj1_strn.o:	$(OBJ1_STRN)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj2_strn.o:	$(OBJ2_STRN)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj3_strn.o:	$(OBJ3_STRN)
	$(LD) -r $(LDFLAGS) -o $@ $^


obja.o:			$(OBJA)
	$(LD) -r $(LDFLAGS) -o $@ $^

objb.o:			$(OBJB)
	$(LD) -r $(LDFLAGS) -o $@ $^


objpart.o:		$(OBJPART)
	$(LD) -r $(LDFLAGS) -o $@ $^

objprime.o:		$(OBJPRIME)
	$(LD) -r $(LDFLAGS) -o $@ $^

objimpl.o:		$(OBJIMPL)
	$(LD) -r $(LDFLAGS) -o $@ $^


strnxchr.o:		strnxchr.cc	strnxchr.h	$(INCS)
strnxbrk.o:		strnxbrk.cc	strnxbrk.h	$(INCS)
strnxsub.o:		strnxsub.cc	strnxsub.h	$(INCS)
strnxterm.o:		strnxterm.cc	strnxterm.h	$(INCS)
strnchar.o:		strnchar.cc	strnchar.h	$(INCS)
strnxxxxsub.o:		strnxxxxsub.cc	strnxxxxsub.h	$(INCS)

strnnlen.o:		strnnlen.cc			$(INCS)
strnset.o:		strnset.cc			$(INCS)
strncpyxc.o:		strncpyxc.cc	strncpyxc.h	$(INCS)
strnwcpyx.o:		strnwcpyx.cc	strnwcpyx.h	$(INCS)
strnwcpyxc.o:		strnwcpyxc.cc	strnwcpyxc.h	$(INCS)

mods.o:			$(MODS)

# STRNWHY
strnwht.o:		strnwht0.o strnwht1.o
	$(LD) -r $(LDFLAGS) -o $@ $^


# module primary
strnwht0.o:		strnwht.ccm			$(INCS)
	gxx -c -x c++ -o $@ $(CPPFLAGS) $(CXXFLAGS) $<

# module implementation
strnwht1.o:		strnwht1.cc strnwht0.o		$(INCS)
	$(COMPILE.cc) $<


