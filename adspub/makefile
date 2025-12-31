#adspub/Makefile

#-----------------------------------------
#导入公共处理
#-----------------------------------------
include $(COMMIT_DIR)/makefile.inc

#-----------------------------------------
#标准设置
#-----------------------------------------
SH_FILE=$(NOTHING)
SRC_FILE=adserror.c utility.c rsparameter.c adsstruct.c initpacket.c sndmid.c iso8583fun.c \
         iso8583api1.c iso8583api2.c iso8583api3.c adsxmlapi1.c adsdivapi1.c adsdivapi2.c
TARGET_PGM=$(NOTHING)
#TARGET_LIB=libutil.a libsndmid.a lib8583.a 
TARGET_LIB=libutil.a libsndmid.a 
CUR_DIR=adspub

#-----------------------------------------
#本地设置
#-----------------------------------------
all:$(TARGET_LIB)

clean:
	@rm -f $(TARGET_LIB) *.o
#	-rm *.o

#UTILOBJ=utility.o adserror.o rsparameter.o adsstruct.o initpacket.o  adsxmlapi1.o adsdivapi1.o adsdivapi2.o
#libutil.a: $(UTILOBJ)
#	${AR} -rv $@ $(UTILOBJ)
#	@mv libutil.a ../../lib/.
#
8583: adsstruct.c initpacket.c iso8583fun.c iso8583api1.c iso8583api2.c iso8583api3.c
	$(CC) $(CFLAGS) adsstruct.o adsstruct.c 
	$(CC) $(CFLAGS) -DISO8583 initpacket.c 
	$(CC) $(CFLAGS) iso8583fun.c
	$(CC) $(CFLAGS) iso8583api1.c
	$(CC) $(CFLAGS) iso8583api2.c
	$(CC) $(CFLAGS) iso8583api3.c

#8583OBJ=adsstruct.o initpacket.o iso8583fun.o iso8583api1.o iso8583api2.o iso8583api3.o
#lib8583.a: $(8583OBJ)
#	${AR} -rv $@ $(8583OBJ)
#	@rm -f iso8583fun.o iso8583api1.o iso8583api2.o iso8583api3.o
#	@mv lib8583.a ../../lib/.
UTILOBJ=utility.o adserror.o rsparameter.o adsstruct.o initpacket.o  adsxmlapi1.o adsdivapi1.o adsdivapi2.o iso8583fun.o iso8583api1.o iso8583api2.o iso8583api3.o
libutil.a: $(UTILOBJ)
	${AR} -rv $@ $(UTILOBJ)
	@mv libutil.a ../../lib/.

libsndmid.a: sndmid.o
	${AR} -rv $@ sndmid.o
	@rm -f sndmid.o
	@mv libsndmid.a ../../lib/.

xml: adsstruct.c initpacket.c adsxmlapi1.c
	$(CC) $(CFLAGS) -DXMLCPI adsstruct.c 
	$(CC) $(CFLAGS) -DXMLCPI initpacket.c 
	$(CC) $(CFLAGS) adsxmlapi1.c
	${AR} -rv libutil.a $(UTILOBJ) adsxmlapi1.o
	@mv libutil.a ../../lib/.
	@rm -f *.o 

xmlOBJ=adsstruct.o initpacket.o adsxmlapi1.o 
libxmlapi.a: $(xmlOBJ)
	${AR} -rv $@ $(xmlOBJ)
	@rm -f $(xmlOBJ)
	@mv libxmlapi.a ../../lib/.

cpa:
	-cp  *.a  ../../lib
