#ARCMD=ar -X64 -rc ${LIBDIR}/$@ $?
ARCMD=ar -rc ${LIBDIR}/$@ $?
LIBDIR=.
LIBINCL=./

.SUFFIXES: .c .o

.c.o:
#	${CC} -q cpluscmt -D_TRACE_LOG_ -c  -I${LIBINCL}  $<
#	${CC} -q64 -D_TRACE_LOG_ -c  -I${LIBINCL}  $<
#	xlc -q64 -D_TRACE_LOG_ -c  -I${LIBINCL}  $<
#	cc -D_TRACE_LOG_ -c  -I${LIBINCL}  $<
	cc -c  -I${LIBINCL}  $<
	
#${CC} -D_TRACE_LOG_ -D__XML_TRACE__ -c  -I${LIBINCL}  $<

all : libadsxml.a

#libadsxml.a:xmlnode.o xml.o trace.o xmle.o xmlrel.o
libadsxml.a: xml.o xmle.o xmlrel.o unicode.o
	rm -f ${LIBDIR}/$@
	$(ARCMD)
	@rm -f *.o
	mv ${LIBDIR}/$@ ${HOME}/lib

clear:
	rm -f *.o
