#ifndef _iso8583_h
#define _iso8583_h

#include "packet.h"
struct isoBITMAP
{
    char BIT_001;                        /*Bit Map Extended*/
    char BIT_002;
    char BIT_003;
    char BIT_004;
    char BIT_005;
    char BIT_006;
    char BIT_007;
    char BIT_008;
    char BIT_009;
    char BIT_010;
    char BIT_011;
    char BIT_012;
    char BIT_013;
    char BIT_014;
    char BIT_015;
    char BIT_016;
    char BIT_017;
    char BIT_018;
    char BIT_019;
    char BIT_020;
    char BIT_021;
    char BIT_022;
    char BIT_023;
    char BIT_024;
    char BIT_025;
    char BIT_026;
    char BIT_027;
    char BIT_028;
    char BIT_029;
    char BIT_030;
    char BIT_031;
    char BIT_032;
    char BIT_033;
    char BIT_034;
    char BIT_035;
    char BIT_036;
    char BIT_037;
    char BIT_038;
    char BIT_039;
    char BIT_040;
    char BIT_041;
    char BIT_042;
    char BIT_043;
    char BIT_044;
    char BIT_045;
    char BIT_046;
    char BIT_047;
    char BIT_048;
    char BIT_049;
    char BIT_050;
    char BIT_051;
    char BIT_052;
    char BIT_053;
    char BIT_054;
    char BIT_055;
    char BIT_056;
    char BIT_057;
    char BIT_058;
    char BIT_059;
    char BIT_060;
    char BIT_061;
    char BIT_062;
    char BIT_063;
    char BIT_064;
    char BIT_065;
    char BIT_066;
    char BIT_067;
    char BIT_068;
    char BIT_069;
    char BIT_070;
    char BIT_071;
    char BIT_072;
    char BIT_073;
    char BIT_074;
    char BIT_075;
    char BIT_076;
    char BIT_077;
    char BIT_078;
    char BIT_079;
    char BIT_080;
    char BIT_081;
    char BIT_082;
    char BIT_083;
    char BIT_084;
    char BIT_085;
    char BIT_086;
    char BIT_087;
    char BIT_088;
    char BIT_089;
    char BIT_090;
    char BIT_091;
    char BIT_092;
    char BIT_093;
    char BIT_094;
    char BIT_095;
    char BIT_096;
    char BIT_097;
    char BIT_098;
    char BIT_099;
    char BIT_100;
    char BIT_101;
    char BIT_102;
    char BIT_103;
    char BIT_104;
    char BIT_105;
    char BIT_106;
    char BIT_107;
    char BIT_108;
    char BIT_109;
    char BIT_110;
    char BIT_111;
    char BIT_112;
    char BIT_113;
    char BIT_114;
    char BIT_115;
    char BIT_116;
    char BIT_117;
    char BIT_118;
    char BIT_119;
    char BIT_120;
    char BIT_121;
    char BIT_122;
    char BIT_123;
    char BIT_124;
    char BIT_125;
    char BIT_126;
    char BIT_127;
    char BIT_128;
}    isoBITMAP;

struct isoFIELD
{
    char FLD_000[4];    /*Message number*/
    char FLD_001[16];   /*Bitmap*/
    char FLD_002[19];   /*Primary account Number*/
    char FLD_003[6];    /*Precessing code */    
    char FLD_004[12];   /*Transaction amount*/
    char FLD_005[12];   /*Settlement Amount*/
    char FLD_006[12];   /*Cardholder billing amount*/
    char FLD_007[10];   /*Transmission date&time:mmddhhmmss*/
    char FLD_008[8];    /*Cardholder billing fee amount*/
    char FLD_009[8];    /*Settlement Conversion rate*/
    char FLD_010[8];    /*Cardholder billing conversion rate*/
    char FLD_011[6];    /*Systems trace audit number*/
    char FLD_012[6];    /*Local transaction time:hhmmss*/
    char FLD_013[4];    /*Local transaction date:mmdd*/
    char FLD_014[4];    /*Expiration Date:yymm*/
    char FLD_015[4];    /*Settlement Date:mmdd*/
    char FLD_016[4];    /*Conversion Date:mmdd*/
    char FLD_017[4];    /*Capture Date:mmdd*/
    char FLD_018[4];    /*Merchant type*/
    char FLD_019[3];    /*Contry code of acquiring institution*/
    char FLD_020[3];    /*PAN Extended, country code*/
    char FLD_021[3];    /*Forwarding institution, country code*/
    char FLD_022[3];    /*Point of Service entry mode. PIN/PAN entry mode.Format PPN where PP=Pos entry mode and N=Pin entry mode*/
    char FLD_023[3];    /*Application PAN number. Identifies and differentiates cards with the same PAN*/
    char FLD_024[3];    /*Network International identifier*/
    char FLD_025[2];    /*Point of service condition code. Condition under which the transaction takes place at POS. Various values*/
    char FLD_026[2];    /*Point of service capture code. Maximum number of PIN digits supported*/
    char FLD_027[1];    /*Authorising identification response length*/
    char FLD_028[8];    /*Amount, trasaction fee*/
    char FLD_029[8];    /*Amount, settlement fee*/
    char FLD_030[8];    /*Amount, transaction processing fee*/
    char FLD_031[8];    /*Amount, settlement processing fee*/
    char FLD_032[11];   /*Acquiring institution id code*/
    char FLD_033[11];   /*Forwarding institution id code*/
    char FLD_034[28];   /*Primary account number extended*/
    char FLD_035[37];   /*Track 2 data*/
    char FLD_036[104];  /*Track 3 data*/
    char FLD_037[12];   /*Retrieval reference number. Data for matching original txn Julian date + term sequence*/
    char FLD_038[6];    /*Authorisation id response*/
    char FLD_039[2];    /*Response code. Disposition of message: Approved, incorrect PIN etc*/
    char FLD_040[3];    /*Service restriction code*/
    char FLD_041[8];    /*Card acceptor terminal id*/
    char FLD_042[15];   /*Card acceptor id code*/
    char FLD_043[40];   /*Card acceptor name/location. Full terminal address: 1-23 address 24-36 city 37-38 state 39-40 country*/
    char FLD_044[25];   /*Addtional response date. Used for POS referrals, format errors, or VISA acquired auth responses*/
    char FLD_045[76];   /*Track 1 data*/
    char FLD_046[999];  /*Additional data - ISO*/
    char FLD_047[999];  /*Additional data - National*/
    char FLD_048[999];  /*Additional data - Private*/
    char FLD_049[3];    /*Currency code, transaction*/
    char FLD_050[3];    /*Currency code, settlement*/
    char FLD_051[3];    /*Currency code, cardholder billing*/
    char FLD_052[16];   /*Encrypted PIN block*/
    char FLD_053[18];   /*Security related control information*/
    char FLD_054[120];  /*Additional amounts. Mandatory for txn response. Contains codes for account, amount and currency type and amounts*/
    char FLD_055[999];  /*Reserval ISO*/
    char FLD_056[999];  /*Reserval ISO*/
    char FLD_057[999];  /*Reserval ISO*/
    char FLD_058[999];  /*Reserval ISO*/
    char FLD_059[999];  /*Reserval ISO*/
    char FLD_060[7];    /*Advice/reason code(private reserved*/
    char FLD_061[999];  /*Reserved Private*/
    char FLD_062[999];  /*Reserved Private*/
    char FLD_063[999];  /*Reserved Private*/
    char FLD_064[16];   /*MAC*/
    char FLD_065[16];   /*Bitmap, tertiary. indicating the presence or absence of bits in positions 129-192 in the message being transmitted*/
    char FLD_066[1];    /*Settlement code*/
    char FLD_067[2];    /*Extended payment code*/
    char FLD_068[3];    /*Receiving institution country code*/
    char FLD_069[3];    /*Settlement institution country code*/
    char FLD_070[3];    /*Network management information code*/
    char FLD_071[4];    /*Message number*/
    char FLD_072[4];    /*Message number,last*/
    char FLD_073[6];    /*Date, action:yymmdd*/
    char FLD_074[10];   /*Credits number*/
    char FLD_075[10];   /*Credits reversal number*/
    char FLD_076[10];   /*Debits, number*/
    char FLD_077[10];   /*Debits, reversal number*/
    char FLD_078[10];   /*Transfer, number*/
    char FLD_079[10];   /*Transfer, reversal number*/
    char FLD_080[10];   /*Inquiries number*/
    char FLD_081[10];   /*Authorisation, number*/
    char FLD_082[12];   /*Credits, processing fee amount*/
    char FLD_083[12];   /*Credits, transaction fee amount*/
    char FLD_084[12];   /*Debits, processing fee amount*/
    char FLD_085[12];   /*Debits, transaction fee amount*/
    char FLD_086[15];   /*Credits, amount*/
    char FLD_087[15];   /*Credits reversal amount*/
    char FLD_088[15];   /*Debits, amount*/
    char FLD_089[15];   /*Debits reversal amount*/
    char FLD_090[42];   /*Original data elements. Data elements in a reversal identifying the original txn. These elmements are formatted specifically*/
    char FLD_091[1];    /*File update code, indicating the type of file update operation(1=add 2=change 3=delete 4=enquiry*/
    char FLD_092[2];    /*File security code*/
    char FLD_093[5];    /*Response indicator*/
    char FLD_094[7];    /*Service indicator*/
    char FLD_095[42];   /*Replacement amounts. Acutal amounts dispensed and settled for partial reversals. If not partial both amounts are zero.*/
    char FLD_096[8];    /*Message security code. Password to net management and file Update. Not currently validate by LINK*/
    char FLD_097[16];   /*Amount, net settlement*/
    char FLD_098[25];   /*Payee*/
    char FLD_099[11];   /*Settlement institution id code*/
    char FLD_100[11];   /*Receiving institution id code*/
    char FLD_101[17];   /*File name of being accessed for update*/
    char FLD_102[28];   /*Account id 1. Identifies the 'from' account in a transfer*/
    char FLD_103[28];   /*Account id 2*/
    char FLD_104[100];  /*Transaction description*/
    char FLD_105[999];  /*Reserved for ISO use*/
    char FLD_106[999];  /*Reserved for ISO use*/
    char FLD_107[999];  /*Reserved for ISO use*/
    char FLD_108[999];  /*Reserved for ISO use*/
    char FLD_109[999];  /*Reserved for ISO use*/
    char FLD_110[999];  /*Reserved for ISO use*/
    char FLD_111[999];  /*Reserved for ISO use*/
    char FLD_112[999];  /*Reserved for national use*/
    char FLD_113[11];   /*Authorising agent institution id code*/
    char FLD_114[999];  /*Reserved for national use*/
    char FLD_115[999];  /*Reserved for national use*/
    char FLD_116[999];  /*Reserved for national use*/
    char FLD_117[999];  /*Reserved for national use*/
    char FLD_118[999];  /*Reserved for national use*/
    char FLD_119[999];  /*Reserved for national use*/
    char FLD_120[999];  /*Reserved for national use*/
    char FLD_121[999];  /*Reserved for national use*/
    char FLD_122[999];  /*Reserved for national use*/
    char FLD_123[999];  /*Reserved for national use*/
    char FLD_124[999];  /*Info Text. For file updates, cardholder file maint data, for admin advices the first 255 bytes in error*/
    char FLD_125[999];  /*Network management information: 1-16 working key, 17-20 check value, 21-50 spaces*/
    char FLD_126[999];  /*Issuer trace id*/
    char FLD_127[999];  /*Reserved for private use*/
    char FLD_128[16];   /*MAC*/
}    isoFIELD;

int set_bit(int n);
char * find_field(int n);
int size_filed(int n);
int unpack_bitmap(char * pInput);
int pack_bitmap();
int pack8583(char * pOutput);
int unpack8583(char * pInput);

/*ISO->FIX*/
int tran_8583_1(TransTab * pTran,char ** pBuffer,char * pInput,int iInput,char * pOutput);
/*FIX->ISO*/
int tran_8583_2(TransTab * pTran,char ** pBuffer,char * pInput,int iInput, char * pOutput);
/*ISO->ISO*/
int tran_8583_3(TransTab * pTran,char ** pBuffer,char * pInput,int iInput, char * pOutput);
#endif
