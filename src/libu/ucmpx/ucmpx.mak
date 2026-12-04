# MAKEFILE (ucmpx)

T= ucmpx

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

INCS += ucmpx.h

MODS +=

LIBS +=


DEPS= cmporders.h
DEPSV= cmpstr.o

OBJ00= cmporders.o
OBJ01= cmptimeval.o cmptimespec.o 
OBJ02= cmpitimer.o
OBJ03= cmpstr.o 
OBJ04= cmpstrx.o cmpstrn.o cmpstrw.o 
OBJ05= cmpstrk.o cmpstrkn.o cmpstrkw.o
OBJ06= cmpstrv.o cmpstrvn.o cmpstrvw.o
OBJ07= 

OBJ08= cmpstrkey.o cmpstrkeyn.o cmpstrkeyw.o
OBJ09= cmpstrval.o cmpstrvaln.o cmpstrvalw.o
OBJ10=
OBJ11=

OBJ12= cmpvstrx.o
OBJ13= cmpvstr.o cmpvstrk.o
OBJ14= cmpmem.o
OBJ15= cmpval.o

OBJA= obj00.o obj01.o obj02.o obj03.o
OBJB= obj04.o obj05.o obj06.o
OBJC= obj08.o obj09.o
OBJD= obj12.o obj13.o obj14.o obj15.o

OBJ= obja.o objb.o objc.o objd.o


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


obj00.o:		$(OBJ00)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj01.o:		$(OBJ01)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj02.o:		$(OBJ02)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj03.o:		$(OBJ03)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj04.o:		$(OBJ04)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj05.o:		$(OBJ05)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj06.o:		$(OBJ06)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj07.o:		$(OBJ07)
	$(LD) -r $(LDFLAGS) -o $@ $^


obj08.o:		$(OBJ08)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj09.o:		$(OBJ09)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj10.o:		$(OBJ10)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj11.o:		$(OBJ11)
	$(LD) -r $(LDFLAGS) -o $@ $^


obj12.o:		$(OBJ12)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj13.o:		$(OBJ13)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj14.o:		$(OBJ14)
	$(LD) -r $(LDFLAGS) -o $@ $^

obj15.o:		$(OBJ15)
	$(LD) -r $(LDFLAGS) -o $@ $^


obja.o:			$(OBJA)
	$(LD) -r $(LDFLAGS) -o $@ $^

objb.o:			$(OBJB)
	$(LD) -r $(LDFLAGS) -o $@ $^

objc.o:			$(OBJC)
	$(LD) -r $(LDFLAGS) -o $@ $^

objd.o:			$(OBJD)
	$(LD) -r $(LDFLAGS) -o $@ $^


obj.o:			$(OBJ)
	$(LD) -r $(LDFLAGS) -o $@ $^


cmporders.o:		cmporders.cc	cmporders.h			$(INCS)

cmpmem.o:		cmpmem.cc	cmpmem.h		$(DEPS)	$(INCS)
cmpitimer.o:		cmpitimer.cc	cmpitimer.h		$(DEPS)	$(INCS)
cmptimeval.o:		cmptimeval.cc	cmptimeval.h		$(DEPS)	$(INCS)
cmptimespec.o:		cmptimespec.cc	cmptimespec.h		$(DEPS)	$(INCS)

cmpval.o:		cmpval.dir	cmpval.hh		$(DEPS)	$(INCS)
cmpval.dir:
	makesubdir $@

cmpstr.o:		cmpstr.cc	cmpstr.h		$(DEPS)	$(INCS)

cmpstrn.o:		cmpstrn.cc	cmpstrn.h		$(DEPS)	$(INCS)
cmpstrw.o:		cmpstrw.cc	cmpstrw.h		$(DEPS)	$(INCS)
cmpstrx.o:		cmpstrx.cc	cmpstrx.h		$(DEPS)	$(INCS)

cmpstrk.o:		cmpstrk.cc	cmpstrk.h		$(DEPS)	$(INCS)
cmpstrkn.o:		cmpstrkn.cc	cmpstrkn.h		$(DEPS)	$(INCS)
cmpstrkw.o:		cmpstrkw.cc	cmpstrkw.h		$(DEPS)	$(INCS)

cmpstrv.o:		cmpstrv.cc	cmpstrv.h		$(DEPS)	$(INCS)
cmpstrvn.o:		cmpstrvn.cc	cmpstrvn.h		$(DEPS)	$(INCS)
cmpstrvw.o:		cmpstrvw.cc	cmpstrvw.h		$(DEPS)	$(INCS)

cmpstrkey.o:		cmpstrkey.cc	cmpstrkey.h		$(DEPS)	$(INCS)
cmpstrkeyn.o:		cmpstrkeyn.cc	cmpstrkeyn.h		$(DEPS)	$(INCS)
cmpstrkeyw.o:		cmpstrkeyw.cc	cmpstrkeyw.h		$(DEPS)	$(INCS)

cmpstrval.o:		cmpstrval.cc	cmpstrval.h		$(DEPS)	$(INCS)
cmpstrvaln.o:		cmpstrvaln.cc	cmpstrvaln.h		$(DEPS)	$(INCS)
cmpstrvalw.o:		cmpstrvalw.cc	cmpstrvalw.h		$(DEPS)	$(INCS)

cmpvstrx.o:		cmpvstrx.cc	cmpvstrx.h	$(DEPSV)	$(INCS)
cmpvstr.o:		cmpvstr.cc	cmpvstr.h	$(DEPSV)	$(INCS)
cmpvstrk.o:		cmpvstrk.cc	cmpvstrk.h	$(DEPSV)	$(INCS)


