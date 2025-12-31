/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2012.03.11
 *--------------------------------------------------------------------
 *
 * File Name: iso8583fun.c
 *      Desc: 8583组包及拆包处理,基本API
 *      Auth: JiaYeHui
 *
 *====================================================================*/
#include <string.h>
#include <stdio.h>
#include "iso8583.h"

#define XFILE "ISO-FUN"

#define PRT_FLD(n,m) if(isoBITMAP.BIT_##n)    \
                {    \
                    memset(buffer,0,sizeof(buffer));    \
                    memcpy(buffer,isoFIELD.FLD_##n,sizeof(isoFIELD.FLD_##n)); \
                    printf("FLD_%03d=%s\n",m,buffer);    \
                }

#define GET_FLD(n)    if(isoBITMAP.BIT_##n)    \
                {    \
                    memcpy(isoFIELD.FLD_##n,p,sizeof(isoFIELD.FLD_##n));    \
                    p=p+sizeof(isoFIELD.FLD_##n);    \
                }
#define GET_FLD_VARY(n,m) if(isoBITMAP.BIT_##n)    \
                {    \
                    memset(tmpStr,0,sizeof(tmpStr));    \
                    memcpy(tmpStr,p,m);    \
                    p=p+m;    \
                    j=&(isoBITMAP.BIT_##n)-(char *)(&isoBITMAP)+1;\
                    k=-j;    \
                    j=atoi(tmpStr);    \
                    if(j > sizeof(isoFIELD.FLD_##n))    \
                        return k;    \
                    memcpy(isoFIELD.FLD_##n,p,j);    \
                    p=p+j;    \
                }

#define PUT_FLD(n)    if(isoBITMAP.BIT_##n)    \
                {    \
                    memcpy(p,isoFIELD.FLD_##n,sizeof(isoFIELD.FLD_##n));    \
                    p=p+sizeof(isoFIELD.FLD_##n);    \
                }
#define PUT_FLD_VARY(n,m) if(isoBITMAP.BIT_##n)    \
                {    \
                    memset(tmpStr,0,sizeof(tmpStr));    \
                    memcpy(tmpStr,isoFIELD.FLD_##n,sizeof(isoFIELD.FLD_##n)); \
                    i=strlen(tmpStr);    \
                    if(m == 1)    \
                        sprintf(p,"%01d",i);    \
                    if(m == 2)    \
                        sprintf(p,"%02d",i);    \
                    if(m == 3)    \
                        sprintf(p,"%03d",i);    \
                    if(m == 4)    \
                        sprintf(p,"%04d",i);    \
                    p=p+m;    \
                    memcpy(p,isoFIELD.FLD_##n,i);    \
                    p=p+i;    \
                }

/*-----------------------------------------------------------------
 * Function Name: pack8583
 *            Desc: 生成8583
 *----------------------------------------------------------------*/
int pack8583(char * pOutput)
{
    char *p;
    char tmpStr[1024];
    int i;

    p=pOutput;
    memcpy(p,isoFIELD.FLD_000,4);
    p=p+4;

    if(isoBITMAP.BIT_001)
        p=p+16;
    else
        p=p+8;

    PUT_FLD_VARY(002,2);
    PUT_FLD(003);
    PUT_FLD(004);
    PUT_FLD(005);
    PUT_FLD(006);
    PUT_FLD(007);
    PUT_FLD(008);
    PUT_FLD(009);
    PUT_FLD(010);
    PUT_FLD(011);
    PUT_FLD(012);
    PUT_FLD(013);
    PUT_FLD(014);
    PUT_FLD(015);
    PUT_FLD(016);
    PUT_FLD(017);
    PUT_FLD(018);
    PUT_FLD(019);
    PUT_FLD(020);
    PUT_FLD(021);
    PUT_FLD(022);
    PUT_FLD(023);
    PUT_FLD(024);
    PUT_FLD(025);
    PUT_FLD(026);
    PUT_FLD(027);
    PUT_FLD(028);
    PUT_FLD(029);
    PUT_FLD(030);
    PUT_FLD(031);
    PUT_FLD_VARY(032,2);
    PUT_FLD_VARY(033,2);
    PUT_FLD_VARY(034,2);
    PUT_FLD_VARY(035,2);
    PUT_FLD_VARY(036,3);
    PUT_FLD(037);
    PUT_FLD(038);
    PUT_FLD(039);
    PUT_FLD(040);
    PUT_FLD(041);
    PUT_FLD(042);
    PUT_FLD(043);
    PUT_FLD_VARY(044,2);
    PUT_FLD_VARY(045,2);
    PUT_FLD_VARY(046,3);
    PUT_FLD_VARY(047,3);
    PUT_FLD_VARY(048,3);
    PUT_FLD(049);
    PUT_FLD(050);
    PUT_FLD(051);
    PUT_FLD(052);
    PUT_FLD(053);
    PUT_FLD(054);
    PUT_FLD_VARY(055,3);
    PUT_FLD_VARY(056,3);
    PUT_FLD_VARY(057,3);
    PUT_FLD_VARY(058,3);
    PUT_FLD_VARY(059,3);
    PUT_FLD_VARY(060,1);
    PUT_FLD_VARY(061,3);
    PUT_FLD_VARY(062,3);
    PUT_FLD_VARY(063,3);
    PUT_FLD(064);
    PUT_FLD(065);
    PUT_FLD(066);
    PUT_FLD(067);
    PUT_FLD(068);
    PUT_FLD(069);
    PUT_FLD(070);
    PUT_FLD(071);
    PUT_FLD(072);
    PUT_FLD(073);
    PUT_FLD(074);
    PUT_FLD(075);
    PUT_FLD(076);
    PUT_FLD(077);
    PUT_FLD(078);
    PUT_FLD(079);
    PUT_FLD(080);
    PUT_FLD(081);
    PUT_FLD(082);
    PUT_FLD(083);
    PUT_FLD(084);
    PUT_FLD(085);
    PUT_FLD(086);
    PUT_FLD(087);
    PUT_FLD(088);
    PUT_FLD(089);
    PUT_FLD(090);
    PUT_FLD(091);
    PUT_FLD(092);
    PUT_FLD(093);
    PUT_FLD(094);
    PUT_FLD(095);
    PUT_FLD(096);
    PUT_FLD(097);
    PUT_FLD(098);
    PUT_FLD_VARY(099,2);
    PUT_FLD_VARY(100,2);
    PUT_FLD(101);
    PUT_FLD_VARY(102,2);
    PUT_FLD_VARY(103,2);
    PUT_FLD_VARY(104,3);
    PUT_FLD_VARY(105,3);
    PUT_FLD_VARY(106,3);
    PUT_FLD_VARY(107,3);
    PUT_FLD_VARY(108,3);
    PUT_FLD_VARY(109,3);
    PUT_FLD_VARY(110,3);
    PUT_FLD_VARY(111,3);
    PUT_FLD_VARY(112,3);
    PUT_FLD_VARY(113,2);
    PUT_FLD_VARY(114,3);
    PUT_FLD_VARY(115,3);
    PUT_FLD_VARY(116,3);
    PUT_FLD_VARY(117,3);
    PUT_FLD_VARY(118,3);
    PUT_FLD_VARY(119,3);
    PUT_FLD_VARY(120,3);
    PUT_FLD_VARY(121,3);
    PUT_FLD_VARY(122,3);
    PUT_FLD_VARY(123,3);
    PUT_FLD_VARY(124,3);
    PUT_FLD_VARY(125,3);
    PUT_FLD_VARY(126,3);
    PUT_FLD_VARY(127,3);
    PUT_FLD(128);

    i=pack_bitmap();
    memcpy(pOutput+4,isoFIELD.FLD_001,i);
    return i;
}

/*-----------------------------------------------------------------
 * Function Name: unpack8583
 *            Desc: 解开8583
 *----------------------------------------------------------------*/
int unpack8583(char * pInput)
{
    char *p;
    int i,j,k;
    char tmpStr[1024];

    p=pInput;
    memset(&isoFIELD,0,sizeof(isoFIELD));

    memcpy(isoFIELD.FLD_000,p,4);
    p=p+4;

    i=unpack_bitmap(p);
    if(i==8)
        memcpy(isoFIELD.FLD_001,p,8);
    else
        memcpy(isoFIELD.FLD_001,p,16);
    p=p+i;

    GET_FLD_VARY(002,2);
    GET_FLD(003);
    GET_FLD(004);
    GET_FLD(005);
    GET_FLD(006);
    GET_FLD(007);
    GET_FLD(008);
    GET_FLD(009);
    GET_FLD(010);
    GET_FLD(011);
    GET_FLD(012);
    GET_FLD(013);
    GET_FLD(014);
    GET_FLD(015);
    GET_FLD(016);
    GET_FLD(017);
    GET_FLD(018);
    GET_FLD(019);
    GET_FLD(020);
    GET_FLD(021);
    GET_FLD(022);
    GET_FLD(023);
    GET_FLD(024);
    GET_FLD(025);
    GET_FLD(026);
    GET_FLD(027);
    GET_FLD(028);
    GET_FLD(029);
    GET_FLD(030);
    GET_FLD(031);
    GET_FLD_VARY(032,2);
    GET_FLD_VARY(033,2);
    GET_FLD_VARY(034,2);
    GET_FLD_VARY(035,2);
    GET_FLD_VARY(036,3);
    GET_FLD(037);
    GET_FLD(038);
    GET_FLD(039);
    GET_FLD(040);
    GET_FLD(041);
    GET_FLD(042);
    GET_FLD(043);
    GET_FLD_VARY(044,2);
    GET_FLD_VARY(045,2);
    GET_FLD_VARY(046,3);
    GET_FLD_VARY(047,3);
    GET_FLD_VARY(048,3);
    GET_FLD(049);
    GET_FLD(050);
    GET_FLD(051);
    GET_FLD(052);
    GET_FLD(053);
    GET_FLD(054);
    GET_FLD_VARY(055,3);
    GET_FLD_VARY(056,3);
    GET_FLD_VARY(057,3);
    GET_FLD_VARY(058,3);
    GET_FLD_VARY(059,3);
    GET_FLD_VARY(060,1);
    GET_FLD_VARY(061,3);
    GET_FLD_VARY(062,3);
    GET_FLD_VARY(063,3);
    GET_FLD(064);
    GET_FLD(065);
    GET_FLD(066);
    GET_FLD(067);
    GET_FLD(068);
    GET_FLD(069);
    GET_FLD(070);
    GET_FLD(071);
    GET_FLD(072);
    GET_FLD(073);
    GET_FLD(074);
    GET_FLD(075);
    GET_FLD(076);
    GET_FLD(077);
    GET_FLD(078);
    GET_FLD(079);
    GET_FLD(080);
    GET_FLD(081);
    GET_FLD(082);
    GET_FLD(083);
    GET_FLD(084);
    GET_FLD(085);
    GET_FLD(086);
    GET_FLD(087);
    GET_FLD(088);
    GET_FLD(089);
    GET_FLD(090);
    GET_FLD(091);
    GET_FLD(092);
    GET_FLD(093);
    GET_FLD(094);
    GET_FLD(095);
    GET_FLD(096);
    GET_FLD(097);
    GET_FLD(098);
    GET_FLD_VARY(099,2);
    GET_FLD_VARY(100,2);
    GET_FLD(101);
    GET_FLD_VARY(102,2);
    GET_FLD_VARY(103,2);
    GET_FLD_VARY(104,3);
    GET_FLD_VARY(105,3);
    GET_FLD_VARY(106,3);
    GET_FLD_VARY(107,3);
    GET_FLD_VARY(108,3);
    GET_FLD_VARY(109,3);
    GET_FLD_VARY(110,3);
    GET_FLD_VARY(111,3);
    GET_FLD_VARY(112,3);
    GET_FLD_VARY(113,2);
    GET_FLD_VARY(114,3);
    GET_FLD_VARY(115,3);
    GET_FLD_VARY(116,3);
    GET_FLD_VARY(117,3);
    GET_FLD_VARY(118,3);
    GET_FLD_VARY(119,3);
    GET_FLD_VARY(120,3);
    GET_FLD_VARY(121,3);
    GET_FLD_VARY(122,3);
    GET_FLD_VARY(123,3);
    GET_FLD_VARY(124,3);
    GET_FLD_VARY(125,3);
    GET_FLD_VARY(126,3);
    GET_FLD_VARY(127,3);
    GET_FLD(128);

    return i*8;
}

/*-----------------------------------------------------------------
 * Function Name: set_bit(int n)
 *            Desc: 置位图
 *----------------------------------------------------------------*/
int set_bit(int n)
{
    char *p;

    if((n > 0) && (n < 129))
    {
        p=(char *)&isoBITMAP;
        p[n-1]=1;
        return 1;
    }
    return 0;
}

/*-----------------------------------------------------------------
 * Function Name: unpack_bitmap
 *            Desc: 解开BITMAP
 *----------------------------------------------------------------*/
int unpack_bitmap(char * pInput)
{
    int i,j;
    char c;
    char * p;

    memset(&isoBITMAP,0,sizeof(isoBITMAP));
    p = (char *)&isoBITMAP;
    if(pInput[0] >= 128)
        j=16;
    else
        j=8;
    for(i=0;i<j;i++)
    {
        c=pInput[i];
        if(c >= 128)
        {
            *(p + 8*i + 0) = 1;
            c=c-128;
        }
        if(c >= 64)
        {
            *(p + 8*i + 1) = 1;
            c=c-64;
        }
        if(c >= 32)
        {
            *(p + 8*i + 2) = 1;
            c=c-32;
        }
        if(c >= 16)
        {
            *(p + 8*i + 3) = 1;
            c=c-16;
        }
        if(c >= 8)
        {
            *(p + 8*i + 4) = 1;
            c=c-8;
        }
        if(c >= 4)
        {
            *(p + 8*i + 5) = 1;
            c=c-4;
        }
        if(c >= 2)
        {
            *(p + 8*i + 6) = 1;
            c=c-2;
        }
        if(c >= 1)
        {
            *(p + 8*i + 7) = 1;
        }
    }

    return j;
}

/*-----------------------------------------------------------------
 * Function Name: pack_bitmap
 *            Desc: 生成BITMAP
 *----------------------------------------------------------------*/
int pack_bitmap()
{
    int i,j,k;
    char * p;

    p=(char *)&isoBITMAP;
    memset(isoFIELD.FLD_001,0,sizeof(isoFIELD.FLD_001));
    if((*p) == 1)
        j=16;
    else
        j=8;
    
    for(i=0,k=0;i<j*8;)
    {
        if((int)(*p) == 1)
            isoFIELD.FLD_001[k] += 128;
        i++;
        p++;

        if((int)(*p) == 1)
            isoFIELD.FLD_001[k] += 64;
        i++;
        p++;

        if((int)(*p) == 1)
            isoFIELD.FLD_001[k] += 32;
        i++;
        p++;

        if((int)(*p) == 1)
            isoFIELD.FLD_001[k] += 16;
        i++;
        p++;

        if((int)(*p) == 1)
            isoFIELD.FLD_001[k] += 8;
        i++;
        p++;

        if((int)(*p) == 1)
            isoFIELD.FLD_001[k] += 4;
        i++;
        p++;

        if((int)(*p) == 1)
            isoFIELD.FLD_001[k] += 2;
        i++;
        p++;

        if((int)(*p) == 1)
            isoFIELD.FLD_001[k] += 1;
        i++;
        p++;

        k++;
    }

    return j;
}

/*------------------------------------------------------------------
 * Function Name: find_field
 *        Desc: 获取指定字段的地址
 *-----------------------------------------------------------------*/
char * find_field(int n)
{
    switch(n)
    {
    case 0:     return isoFIELD.FLD_000;
    case 1:     return isoFIELD.FLD_001;
    case 2:     return isoFIELD.FLD_002;
    case 3:     return isoFIELD.FLD_003;
    case 4:     return isoFIELD.FLD_004;
    case 5:     return isoFIELD.FLD_005;
    case 6:     return isoFIELD.FLD_006;
    case 7:     return isoFIELD.FLD_007;
    case 8:     return isoFIELD.FLD_008;
    case 9:     return isoFIELD.FLD_009;
    case 10:    return isoFIELD.FLD_010;
    case 11:    return isoFIELD.FLD_011;
    case 12:    return isoFIELD.FLD_012;
    case 13:    return isoFIELD.FLD_013;
    case 14:    return isoFIELD.FLD_014;
    case 15:    return isoFIELD.FLD_015;
    case 16:    return isoFIELD.FLD_016;
    case 17:    return isoFIELD.FLD_017;
    case 18:    return isoFIELD.FLD_018;
    case 19:    return isoFIELD.FLD_019;
    case 20:    return isoFIELD.FLD_020;
    case 21:    return isoFIELD.FLD_021;
    case 22:    return isoFIELD.FLD_022;
    case 23:    return isoFIELD.FLD_023;
    case 24:    return isoFIELD.FLD_024;
    case 25:    return isoFIELD.FLD_025;
    case 26:    return isoFIELD.FLD_026;
    case 27:    return isoFIELD.FLD_027;
    case 28:    return isoFIELD.FLD_028;
    case 29:    return isoFIELD.FLD_029;
    case 30:    return isoFIELD.FLD_030;
    case 31:    return isoFIELD.FLD_031;
    case 32:    return isoFIELD.FLD_032;
    case 33:    return isoFIELD.FLD_033;
    case 34:    return isoFIELD.FLD_034;
    case 35:    return isoFIELD.FLD_035;
    case 36:    return isoFIELD.FLD_036;
    case 37:    return isoFIELD.FLD_037;
    case 38:    return isoFIELD.FLD_038;
    case 39:    return isoFIELD.FLD_039;
    case 40:    return isoFIELD.FLD_040;
    case 41:    return isoFIELD.FLD_041;
    case 42:    return isoFIELD.FLD_042;
    case 43:    return isoFIELD.FLD_043;
    case 44:    return isoFIELD.FLD_044;
    case 45:    return isoFIELD.FLD_045;
    case 46:    return isoFIELD.FLD_046;
    case 47:    return isoFIELD.FLD_047;
    case 48:    return isoFIELD.FLD_048;
    case 49:    return isoFIELD.FLD_049;
    case 50:    return isoFIELD.FLD_050;
    case 51:    return isoFIELD.FLD_051;
    case 52:    return isoFIELD.FLD_052;
    case 53:    return isoFIELD.FLD_053;
    case 54:    return isoFIELD.FLD_054;
    case 55:    return isoFIELD.FLD_055;
    case 56:    return isoFIELD.FLD_056;
    case 57:    return isoFIELD.FLD_057;
    case 58:    return isoFIELD.FLD_058;
    case 59:    return isoFIELD.FLD_059;
    case 60:    return isoFIELD.FLD_060;
    case 61:    return isoFIELD.FLD_061;
    case 62:    return isoFIELD.FLD_062;
    case 63:    return isoFIELD.FLD_063;
    case 64:    return isoFIELD.FLD_064;
    case 65:    return isoFIELD.FLD_065;
    case 66:    return isoFIELD.FLD_066;
    case 67:    return isoFIELD.FLD_067;
    case 68:    return isoFIELD.FLD_068;
    case 69:    return isoFIELD.FLD_069;
    case 70:    return isoFIELD.FLD_070;
    case 71:    return isoFIELD.FLD_071;
    case 72:    return isoFIELD.FLD_072;
    case 73:    return isoFIELD.FLD_073;
    case 74:    return isoFIELD.FLD_074;
    case 75:    return isoFIELD.FLD_075;
    case 76:    return isoFIELD.FLD_076;
    case 77:    return isoFIELD.FLD_077;
    case 78:    return isoFIELD.FLD_078;
    case 79:    return isoFIELD.FLD_079;
    case 80:    return isoFIELD.FLD_080;
    case 81:    return isoFIELD.FLD_081;
    case 82:    return isoFIELD.FLD_082;
    case 83:    return isoFIELD.FLD_083;
    case 84:    return isoFIELD.FLD_084;
    case 85:    return isoFIELD.FLD_085;
    case 86:    return isoFIELD.FLD_086;
    case 87:    return isoFIELD.FLD_087;
    case 88:    return isoFIELD.FLD_088;
    case 89:    return isoFIELD.FLD_089;
    case 90:    return isoFIELD.FLD_090;
    case 91:    return isoFIELD.FLD_091;
    case 92:    return isoFIELD.FLD_092;
    case 93:    return isoFIELD.FLD_093;
    case 94:    return isoFIELD.FLD_094;
    case 95:    return isoFIELD.FLD_095;
    case 96:    return isoFIELD.FLD_096;
    case 97:    return isoFIELD.FLD_097;
    case 98:    return isoFIELD.FLD_098;
    case 99:    return isoFIELD.FLD_099;
    case 100:   return isoFIELD.FLD_100;
    case 101:   return isoFIELD.FLD_101;
    case 102:   return isoFIELD.FLD_102;
    case 103:   return isoFIELD.FLD_103;
    case 104:   return isoFIELD.FLD_104;
    case 105:   return isoFIELD.FLD_105;
    case 106:   return isoFIELD.FLD_106;
    case 107:   return isoFIELD.FLD_107;
    case 108:   return isoFIELD.FLD_108;
    case 109:   return isoFIELD.FLD_109;
    case 110:   return isoFIELD.FLD_110;
    case 111:   return isoFIELD.FLD_111;
    case 112:   return isoFIELD.FLD_112;
    case 113:   return isoFIELD.FLD_113;
    case 114:   return isoFIELD.FLD_114;
    case 115:   return isoFIELD.FLD_115;
    case 116:   return isoFIELD.FLD_116;
    case 117:   return isoFIELD.FLD_117;
    case 118:   return isoFIELD.FLD_118;
    case 119:   return isoFIELD.FLD_119;
    case 120:   return isoFIELD.FLD_120;
    case 121:   return isoFIELD.FLD_121;
    case 122:   return isoFIELD.FLD_122;
    case 123:   return isoFIELD.FLD_123;
    case 124:   return isoFIELD.FLD_124;
    case 125:   return isoFIELD.FLD_125;
    case 126:   return isoFIELD.FLD_126;
    case 127:   return isoFIELD.FLD_127;
    case 128:   return isoFIELD.FLD_128;

    default:    return NULL;
    }
}

/*------------------------------------------------------------------
 * Function Name: size_field
 *        Desc: 获取指定字段的空间大小
 *-----------------------------------------------------------------*/
int size_field(int n)
{
    char tmpStr[1024];

    switch(n)
    {
    case 1:        return sizeof(isoFIELD.FLD_001);
    case 2:        return sizeof(isoFIELD.FLD_002);
    case 3:        return sizeof(isoFIELD.FLD_003);
    case 4:        return sizeof(isoFIELD.FLD_004);
    case 5:        return sizeof(isoFIELD.FLD_005);
    case 6:        return sizeof(isoFIELD.FLD_006);
    case 7:        return sizeof(isoFIELD.FLD_007);
    case 8:        return sizeof(isoFIELD.FLD_008);
    case 9:        return sizeof(isoFIELD.FLD_009);
    case 10:    return sizeof(isoFIELD.FLD_010);
    case 11:    return sizeof(isoFIELD.FLD_011);
    case 12:    return sizeof(isoFIELD.FLD_012);
    case 13:    return sizeof(isoFIELD.FLD_013);
    case 14:    return sizeof(isoFIELD.FLD_014);
    case 15:    return sizeof(isoFIELD.FLD_015);
    case 16:    return sizeof(isoFIELD.FLD_016);
    case 17:    return sizeof(isoFIELD.FLD_017);
    case 18:    return sizeof(isoFIELD.FLD_018);
    case 19:    return sizeof(isoFIELD.FLD_019);
    case 20:    return sizeof(isoFIELD.FLD_020);
    case 21:    return sizeof(isoFIELD.FLD_021);
    case 22:    return sizeof(isoFIELD.FLD_022);
    case 23:    return sizeof(isoFIELD.FLD_023);
    case 24:    return sizeof(isoFIELD.FLD_024);
    case 25:    return sizeof(isoFIELD.FLD_025);
    case 26:    return sizeof(isoFIELD.FLD_026);
    case 27:    return sizeof(isoFIELD.FLD_027);
    case 28:    return sizeof(isoFIELD.FLD_028);
    case 29:    return sizeof(isoFIELD.FLD_029);
    case 30:    return sizeof(isoFIELD.FLD_030);
    case 31:    return sizeof(isoFIELD.FLD_031);
    case 32:     return sizeof(isoFIELD.FLD_032);
    case 33:    return sizeof(isoFIELD.FLD_033);
    case 34:    return sizeof(isoFIELD.FLD_034);
    case 35:    return sizeof(isoFIELD.FLD_035);
    case 36:    return sizeof(isoFIELD.FLD_036);
    case 37:    return sizeof(isoFIELD.FLD_037);
    case 38:    return sizeof(isoFIELD.FLD_038);
    case 39:    return sizeof(isoFIELD.FLD_039);
    case 40:    return sizeof(isoFIELD.FLD_040);
    case 41:    return sizeof(isoFIELD.FLD_041);
    case 42:    return sizeof(isoFIELD.FLD_042);
    case 43:    return sizeof(isoFIELD.FLD_043);
    case 44:    return sizeof(isoFIELD.FLD_044);
    case 45:    return sizeof(isoFIELD.FLD_045);
    case 46:    return sizeof(isoFIELD.FLD_046);
    case 47:    return sizeof(isoFIELD.FLD_047);
    case 48:    return sizeof(isoFIELD.FLD_048);
    case 49:    return sizeof(isoFIELD.FLD_049);
    case 50:    return sizeof(isoFIELD.FLD_050);
    case 51:    return sizeof(isoFIELD.FLD_051);
    case 52:    return sizeof(isoFIELD.FLD_052);
    case 53:    return sizeof(isoFIELD.FLD_053);
    case 54:    return sizeof(isoFIELD.FLD_054);
    case 55:    return sizeof(isoFIELD.FLD_055);
    case 56:    return sizeof(isoFIELD.FLD_056);
    case 57:    return sizeof(isoFIELD.FLD_057);
    case 58:    return sizeof(isoFIELD.FLD_058);
    case 59:    return sizeof(isoFIELD.FLD_059);
    case 60:    return sizeof(isoFIELD.FLD_060);
    case 61:    return sizeof(isoFIELD.FLD_061);
    case 62:    return sizeof(isoFIELD.FLD_062);
    case 63:    return sizeof(isoFIELD.FLD_063);
    case 64:    return sizeof(isoFIELD.FLD_064);
    case 65:    return sizeof(isoFIELD.FLD_065);
    case 66:    return sizeof(isoFIELD.FLD_066);
    case 67:    return sizeof(isoFIELD.FLD_067);
    case 68:    return sizeof(isoFIELD.FLD_068);
    case 69:    return sizeof(isoFIELD.FLD_069);
    case 70:    return sizeof(isoFIELD.FLD_070);
    case 71:    return sizeof(isoFIELD.FLD_071);
    case 72:    return sizeof(isoFIELD.FLD_072);
    case 73:    return sizeof(isoFIELD.FLD_073);
    case 74:    return sizeof(isoFIELD.FLD_074);
    case 75:    return sizeof(isoFIELD.FLD_075);
    case 76:    return sizeof(isoFIELD.FLD_076);
    case 77:    return sizeof(isoFIELD.FLD_077);
    case 78:    return sizeof(isoFIELD.FLD_078);
    case 79:    return sizeof(isoFIELD.FLD_079);
    case 80:    return sizeof(isoFIELD.FLD_080);
    case 81:    return sizeof(isoFIELD.FLD_081);
    case 82:    return sizeof(isoFIELD.FLD_082);
    case 83:    return sizeof(isoFIELD.FLD_083);
    case 84:    return sizeof(isoFIELD.FLD_084);
    case 85:    return sizeof(isoFIELD.FLD_085);
    case 86:    return sizeof(isoFIELD.FLD_086);
    case 87:    return sizeof(isoFIELD.FLD_087);
    case 88:    return sizeof(isoFIELD.FLD_088);
    case 89:    return sizeof(isoFIELD.FLD_089);
    case 90:    return sizeof(isoFIELD.FLD_090);
    case 91:    return sizeof(isoFIELD.FLD_091);
    case 92:    return sizeof(isoFIELD.FLD_092);
    case 93:    return sizeof(isoFIELD.FLD_093);
    case 94:    return sizeof(isoFIELD.FLD_094);
    case 95:    return sizeof(isoFIELD.FLD_095);
    case 96:    return sizeof(isoFIELD.FLD_096);
    case 97:    return sizeof(isoFIELD.FLD_097);
    case 98:    return sizeof(isoFIELD.FLD_098);
    case 99:    return sizeof(isoFIELD.FLD_099);
    case 100:    return sizeof(isoFIELD.FLD_100);
    case 101:    return sizeof(isoFIELD.FLD_101);
    case 102:    return sizeof(isoFIELD.FLD_102);
    case 103:    return sizeof(isoFIELD.FLD_103);
    case 104:    return sizeof(isoFIELD.FLD_104);
    case 105:    return sizeof(isoFIELD.FLD_105);
    case 106:    return sizeof(isoFIELD.FLD_106);
    case 107:    return sizeof(isoFIELD.FLD_107);
    case 108:    return sizeof(isoFIELD.FLD_108);
    case 109:    return sizeof(isoFIELD.FLD_109);
    case 110:    return sizeof(isoFIELD.FLD_110);
    case 111:    return sizeof(isoFIELD.FLD_111);
    case 112:    return sizeof(isoFIELD.FLD_112);
    case 113:    return sizeof(isoFIELD.FLD_113);
    case 114:    return sizeof(isoFIELD.FLD_114);
    case 115:    return sizeof(isoFIELD.FLD_115);
    case 116:    return sizeof(isoFIELD.FLD_116);
    case 117:    return sizeof(isoFIELD.FLD_117);
    case 118:    return sizeof(isoFIELD.FLD_118);
    case 119:    return sizeof(isoFIELD.FLD_119);
    case 120:    return sizeof(isoFIELD.FLD_120);
    case 121:    return sizeof(isoFIELD.FLD_121);
    case 122:    return sizeof(isoFIELD.FLD_122);
    case 123:    return sizeof(isoFIELD.FLD_123);
    case 124:    return sizeof(isoFIELD.FLD_124);
    case 125:    return sizeof(isoFIELD.FLD_125);
    case 126:    return sizeof(isoFIELD.FLD_126);
    case 127:    return sizeof(isoFIELD.FLD_127);
    case 128:    return sizeof(isoFIELD.FLD_128);

    default:    return -1;
    }
}

/*----------------------------------------------------------
 * Function Name: show8583
 *            Desc: 显示8583位图及各有效字段
 *---------------------------------------------------------*/
int show8583(char *pBuffer)
{
    char buffer[1024];
    char *p;
    int i,j;
    char c;
    int i0,i1,i2,i3,i4,i5,i6,i7;

    p=(char *)&isoBITMAP;    
    /*-------------------------
     *确定BITMAP长度
     *------------------------*/
    if(p[0] == 1)
        j=128;
    else
        j=64;

    /*-------------------------
     *打印BITMAP
     *------------------------*/
    for(i=0;i<j;)
    {
        c=p[i];        i0=c; c=p[i+1];    i1=c;
        c=p[i+2];    i2=c; c=p[i+3];    i3=c;
        c=p[i+4];    i4=c; c=p[i+5];    i5=c;
        c=p[i+6];    i6=c; c=p[i+7];    i7=c;
        printf("BITMAP[%d-%d]\t\t%d  %d  %d  %d  %d  %d  %d  %d\n",i+1,i+8,
            i0,i1,i2,i3,i4,i5,i6,i7);
        i=i+8;
    }

    /*--------------------------
     *打印各字段
     *-------------------------*/
    memset(buffer,0,sizeof(buffer));
    memcpy(buffer,isoFIELD.FLD_000,sizeof(isoFIELD.FLD_000));
    printf("FLD_000=%s\n",buffer);

    PRT_FLD(002,2);
    PRT_FLD(003,3);
    PRT_FLD(004,4);
    PRT_FLD(005,5);
    PRT_FLD(006,6);
    PRT_FLD(007,7);
    PRT_FLD(008,8);
    PRT_FLD(009,9);
    PRT_FLD(010,10);
    PRT_FLD(011,11);
    PRT_FLD(012,12);
    PRT_FLD(013,13);
    PRT_FLD(014,14);
    PRT_FLD(015,15);
    PRT_FLD(016,16);
    PRT_FLD(017,17);
    PRT_FLD(018,18);
    PRT_FLD(019,19);
    PRT_FLD(020,20);
    PRT_FLD(021,21);
    PRT_FLD(022,22);
    PRT_FLD(023,23);
    PRT_FLD(024,24);
    PRT_FLD(025,25);
    PRT_FLD(026,26);
    PRT_FLD(027,27);
    PRT_FLD(028,28);
    PRT_FLD(029,29);
    PRT_FLD(030,30);
    PRT_FLD(031,31);
    PRT_FLD(032,32);
    PRT_FLD(033,33);
    PRT_FLD(034,34);
    PRT_FLD(035,35);
    PRT_FLD(036,36);
    PRT_FLD(037,37);
    PRT_FLD(038,38);
    PRT_FLD(039,39);
    PRT_FLD(040,40);
    PRT_FLD(041,41);
    PRT_FLD(042,42);
    PRT_FLD(043,43);
    PRT_FLD(044,44);
    PRT_FLD(045,45);
    PRT_FLD(046,46);
    PRT_FLD(047,47);
    PRT_FLD(048,48);
    PRT_FLD(049,49);
    PRT_FLD(050,50);
    PRT_FLD(051,51);
    PRT_FLD(052,52);
    PRT_FLD(053,53);
    PRT_FLD(054,54);
    PRT_FLD(055,55);
    PRT_FLD(056,56);
    PRT_FLD(057,57);
    PRT_FLD(058,58);
    PRT_FLD(059,59);
    PRT_FLD(060,60);
    PRT_FLD(061,61);
    PRT_FLD(062,62);
    PRT_FLD(063,63);
    PRT_FLD(064,64);
    PRT_FLD(065,65);
    PRT_FLD(066,66);
    PRT_FLD(067,67);
    PRT_FLD(068,68);
    PRT_FLD(069,69);
    PRT_FLD(070,70);
    PRT_FLD(071,71);
    PRT_FLD(072,72);
    PRT_FLD(073,73);
    PRT_FLD(074,74);
    PRT_FLD(075,75);
    PRT_FLD(076,76);
    PRT_FLD(077,77);
    PRT_FLD(078,78);
    PRT_FLD(079,79);
    PRT_FLD(080,80);
    PRT_FLD(081,81);
    PRT_FLD(082,82);
    PRT_FLD(083,83);
    PRT_FLD(084,84);
    PRT_FLD(085,85);
    PRT_FLD(086,86);
    PRT_FLD(087,87);
    PRT_FLD(088,88);
    PRT_FLD(089,89);
    PRT_FLD(090,90);
    PRT_FLD(091,91);
    PRT_FLD(092,92);
    PRT_FLD(093,93);
    PRT_FLD(094,94);
    PRT_FLD(095,95);
    PRT_FLD(096,96);
    PRT_FLD(097,97);
    PRT_FLD(098,98);
    PRT_FLD(099,99);
    PRT_FLD(100,100);
    PRT_FLD(101,101);
    PRT_FLD(102,102);
    PRT_FLD(103,103);
    PRT_FLD(104,104);
    PRT_FLD(105,105);
    PRT_FLD(106,106);
    PRT_FLD(107,107);
    PRT_FLD(108,108);
    PRT_FLD(109,109);
    PRT_FLD(110,110);
    PRT_FLD(111,111);
    PRT_FLD(112,112);
    PRT_FLD(113,113);
    PRT_FLD(114,114);
    PRT_FLD(115,115);
    PRT_FLD(116,116);
    PRT_FLD(117,117);
    PRT_FLD(118,118);
    PRT_FLD(119,119);
    PRT_FLD(120,100);
    PRT_FLD(121,121);
    PRT_FLD(122,122);
    PRT_FLD(123,123);
    PRT_FLD(124,124);
    PRT_FLD(125,125);
    PRT_FLD(126,126);
    PRT_FLD(127,127);
    PRT_FLD(128,128);

    if(j==64)
        printf("==>%c%c%c%c........%s\n",pBuffer[0],pBuffer[1],pBuffer[2],pBuffer[3],pBuffer+12);
    else
        printf("==>%c%c%c%c................%s\n",pBuffer[0],pBuffer[1],pBuffer[2],pBuffer[3],pBuffer+20);
}
