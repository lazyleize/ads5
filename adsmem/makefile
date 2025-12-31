#adsmem/Makefile

#-----------------------------------------
#导入公共处理
#-----------------------------------------
include $(COMMIT_DIR)/makefile.inc

#-----------------------------------------
#标准设置
#-----------------------------------------
SH_FILE=$(NOTHING)
SRC_FILE=dbini.ec adsmem.ec
TARGET_PGM=adsmem 
TARGET_LIB=libdbs.a
CUR_DIR=adsmem

#-----------------------------------------
#本地设置  LINUX-ORACLE
#-----------------------------------------
all:$(TARGET_LIB) $(TARGET_PGM)
lib: libdbs.a

clean:
	@rm -rf $(TARGET_LIB) $(TARGET_PGM) *.o 

libdbs.a:dbini.o
	${AR} -rv libdbs.a $^
	cp libdbs.a ../../lib

adsmem:adsmem.o dbpub.o
	$(CC) $(OFLAGS) $(INCLDIR) $^ $(LIBS) -lpthread -lutil -lfn $(LIBPATH) $(ENCRY_LIB) -ldbs -lmbase -lmemcached -ladsxml -ladstcp -ladsenc -lm  -ldl -pthread -lstdc++
	mv adsmem ../../bin/.
#	rm -rf $(TARGET_LIB) $(TARGET_PGM) *.o 

