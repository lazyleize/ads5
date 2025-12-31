#commsrc/makefile
#-----------------------------------------
#导入公共处理
#-----------------------------------------
include $(COMMIT_DIR)/makefile.inc

#-----------------------------------------
#标准设置
#-----------------------------------------
SH_FILE=$(NOTHING)
SRC_FILE=identsvr.c 
TARGET_PGM=identsvr
TARGET_LIB=$(NOTHING)

#-----------------------------------------
#本地设置
#-----------------------------------------
all:$(TARGET_PGM)
lib:NULL

identsvr: identsvr.o
	$(CC) $(OFLAGS) $(INCLDIR) $(LIBPATH) $^ $(LIBS) -lpthread $(ADSLIBS) $(SOCKET_LIB)
	mv $@ ../../bin/.
	rm -rf $(TARGET_LIB) $(TARGET_PGM) *.o *.lis

clean:
	@-rm -f *.o *.lis $(TARGET_PGM)

