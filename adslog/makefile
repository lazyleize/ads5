#-----------------------------------------
#导入公共处理
#-----------------------------------------
include $(COMMIT_DIR)/makefile.inc

#-----------------------------------------
#标准设置
#-----------------------------------------
SH_FILE=$(NOTHING)
SRC_FILE=adslog.c
TARGET_PGM=adslog
TARGET_LIB=$(NOTHING)
CUR_DIR=adslog

#-----------------------------------------
#本地设置
#-----------------------------------------
all:$(TARGET_PGM)

clean:
	@rm -rf $(TARGET_LIB) $(TARGET_PGM)

adslog: adslog.o
	$(CC) $(OFLAGS) $(INCLDIR) $(LIBPATH) $^ $(LIBS) -lpthread -lutil -lfn -ldbc -ladsxml -ladstcp
	mv $@ ../../bin/.
#	rm -rf $(TARGET_LIB) $(TARGET_PGM) *.o *.lis
