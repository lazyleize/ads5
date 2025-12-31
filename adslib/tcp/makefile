LIBDIR=.
LIBINCL=./
ARCMD=ar -rc ${LIBDIR}/$@ $?
#ARCMD=ar -X64 -rc ${LIBDIR}/$@ $?

STATICLIB=libadstcp.a

IPCOBJS=adsbase.o adslog.o adsocket.o socket.o adssem.o adsapi.o

TARGETS=${STATICLIB} 

all:${TARGETS}

clean:
	@-rm -f *.o ${TARGETS}

${STATICLIB}: ${IPCOBJS}
	rm -f ${LIBDIR}/$@
	$(ARCMD)
	mv ${LIBDIR}/$@ ${HOME}/lib
	@-rm -f *.o 

.c.o: 
	cc -DHAVE_MSGHDR_MSG_CONTROL -DLINUX -c -g -I${LIBINCL}  $<
