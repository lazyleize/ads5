LIBDIR=.
LIBINCL=./
ARCMD=ar -rc ${LIBDIR}/$@ $?

LIBOBJS=mbase.o 
ADSLIB=libmbase.a

TARGETS=${LIBOBJS}

all:${TARGETS} ${ADSLIB}

${ADSLIB}:${LIBOBJS}
	rm -f ${LIBDIR}/$@
	$(ARCMD)
	mv ${LIBDIR}/$@ ${HOME}/lib
	@-rm -f *.o

clean:
	@- rm -f ${LIBOBJS}

.c.o: 
	cc -c -g -I${LIBINCL} $<
