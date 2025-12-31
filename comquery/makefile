#commsrc/makefile
#-----------------------------------------
#导入公共处理
#-----------------------------------------
include $(COMMIT_DIR)/makefile.inc

#-----------------------------------------
#标准设置
#-----------------------------------------
SH_FILE=$(NOTHING)
SRC_FILE=comquery.c 
TARGET_PGM=comquery
TARGET_LIB=$(NOTHING)

#-----------------------------------------
#本地设置
#-----------------------------------------
all:$(TARGET_PGM)
lib:NULL

comquery: comquery.o
	$(CC) $(OFLAGS) $(INCLDIR) $(LIBPATH) $^ $(LIBS) $(ADSLIBS) $(SOCKET_LIB) $(ENCRY_LIB)  -ldl -pthread -lstdc++
	mv $@ ../../bin/.
#	rm -rf $(TARGET_LIB) $(TARGET_PGM) *.o *.lis

clean:
	@-rm -f *.o *.lis $(TARGET_PGM)

