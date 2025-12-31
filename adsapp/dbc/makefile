#adslib/Makefile

#-----------------------------------------
#导入公共处理
#-----------------------------------------
include $(COMMIT_DIR)/makefile.inc

#-----------------------------------------
#标准设置
#-----------------------------------------
SH_FILE=$(NOTHING)
SRC_FILE= adsdbc.c 
TARGET_PGM=$(NOTHING)
TARGET_LIB=libdbc.a 

#-----------------------------------------
#本地设置
#-----------------------------------------
all:$(TARGET_LIB)

clean:
	@rm -f $(TARGET_LIB) *.o

libdbc.a: adsdbc.o
	${AR} -rv $@ adsdbc.o 
	@rm adsdbc.o 
	@mv libdbc.a $(WORK_DIR)/lib/.
