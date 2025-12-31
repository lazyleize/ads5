#Public definitions will be found here
#include ${ESWTDIR}/etc/Custom.defines

LIBDIR=.
LIBINCL=./
LIBINCLALL=${HOME}/src/include
ARCMD=ar -rc ${LIBDIR}/$@ $?

LIBOBJS=httpfunc.o 
ALLOBJS=httpfunc.o
HCLI=hcli
HTTPLIB=libadshttp.a

TARGETS=${ALLOBJS}

all:${TARGETS} ${HTTPLIB}
${HCLI}: hcli.o httpfunc.o
	${CC} -o $@ hcli.o httpfunc.o -L${HOME}/lib ${LIBOPTS} 

${HTTPLIB}:${LIBOBJS}
	rm -f ${LIBDIR}/$@
	$(ARCMD)
	mv ${LIBDIR}/$@ ${HOME}/lib
	@-rm -f *.o

clean:
	@- rm -f ${LIBOBJS}

.c.o: 
	cc -c -g -I${LIBINCL} -I${LIBINCLALL}  $<

