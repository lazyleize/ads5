#adsfn/Makefile

#-----------------------------------------
#导入公共处理
#-----------------------------------------
include $(COMMIT_DIR)/makefile.inc

#-----------------------------------------
#标准设置
#-----------------------------------------
SH_FILE=$(NOTHING)
TARGET_PGM=$(NOTHING)
TARGET_LIB=libfn.a

#-----------------------------------------
#本地设置
#-----------------------------------------
all:$(TARGET_LIB)

clean:
	@rm -f $(TARGET_LIB) *.o *.lis 

FNOBJ=fn_pub.o fn_struct.o comm_adsm.o fn_adsm.o fn_cmq.o fn_auth.o comm_auth.o  common_query.o fn_transmit.o

libfn.a: $(FNOBJ)
	${AR} -rv $@ $(FNOBJ)
	@rm $(FNOBJ)
	@mv libfn.a $(WORK_DIR)/lib/.


