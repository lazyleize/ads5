#Public definitions will be found here
#include ${ESWTDIR}/etc/Custom.defines

LIBDIR=.
LIBINCL=./
ARCMD=ar -rc ${LIBDIR}/$@ $?

LIBOBJS=adsbase64.o adsmd5.o adsdes.o adssha1.o adsbase32.o adstotp.o
ADSENCLIB=libadsenc.a

TARGETS=${LIBOBJS}

all:${TARGETS} ${ADSENCLIB}

${ADSENCLIB}:${LIBOBJS}
	rm -f ${LIBDIR}/$@
	$(ARCMD)
	mv ${LIBDIR}/$@ ${HOME}/lib
	@-rm -f *.o

clean:
	@- rm -f ${LIBOBJS}

.c.o: 
	cc -c -g -I${LIBINCL} $<

