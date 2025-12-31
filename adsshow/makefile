#adsshow/Makefile

#-----------------------------------------
#导入公共处理
#-----------------------------------------
include $(COMMIT_DIR)/makefile.inc

#-----------------------------------------
#标准设置
#-----------------------------------------
SH_FILE=$(NOTHING)
SRC_FILE=adsshow.ec adsfresh.ec adssys.ec adstran.ec
TARGET_PGM=adsshow adsfresh adssys adstran
TARGET_LIB=$(NOTHING)
CUR_DIR=adsshow

#-----------------------------------------
#本地设置
#-----------------------------------------
all:$(TARGET_PGM)

clean:
#	-@rm -f $(TARGET_PGM)

#adsshow:adsshow.ec
#	$(CC) $(OFLAGS) $@.ec  -lutil -lfn -ldbc -ladsxml -ladstcp $(SOCKET_LIB)
#	cp adsshow ../../bin/.
#	@rm adsshow
#	-@touch $@.ec
adsshow:adsshow.o
	$(CC) $(OFLAGS) $(INCLDIR) $(LIBPATH) $^ $(LIBS) -lpthread $(ADSLIBS) $(SOCKET_LIB)
	mv $@ ../../bin/.
#	rm -rf $(TARGET_LIB) $(TARGET_PGM) *.o *.lis

adsfresh:adsfresh.o
	$(CC) $(OFLAGS) $(INCLDIR) $(LIBPATH) $^ $(LIBS) -lpthread $(ADSLIBS) $(SOCKET_LIB)
	mv $@ ../../bin/.
#	rm -rf $(TARGET_LIB) $(TARGET_PGM) *.o *.lis

adssys:adssys.o
	$(CC) $(OFLAGS) $(INCLDIR) $(LIBPATH) $^ $(LIBS) -lpthread $(ADSLIBS) $(SOCKET_LIB)
	mv $@ ../../bin/.
#	rm -rf $(TARGET_LIB) $(TARGET_PGM) *.o *.lis

adstran:adstran.o
	$(CC) $(OFLAGS) $(INCLDIR) $(LIBPATH) $^ $(LIBS) -lpthread $(ADSLIBS) $(SOCKET_LIB)
	mv $@ ../../bin/.
#	rm -rf $(TARGET_LIB) $(TARGET_PGM) *.o *.lis

