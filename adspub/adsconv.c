#include <signal.h>
#include <memory.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

#define SUCCESS 1
#define FAILURE 0 

#define FLAG_0E0F_CHINESE_XLATE     2
#define FLAG_NO_CHINESE_XLATE       1
#define FLAG_WITH_CHINESE_XLATE     0

#define BIT0    1
#define BIT1    2
#define BIT2    4
#define BIT3    8
#define BIT4   16
#define BIT5   32
#define BIT6   64
#define BIT7  128

#define CHAR_SPACE     0x40
#define CHAR_SPECIAL   0x0b

void tm001_noop();
void (*signal())(), (*pp)();

/*
static      int chinese_xlate_ind=FLAG_0E0F_CHINESE_XLATE;
static      int chinese_xlate_ind=FLAG_WITH_CHINESE_XLATE;
*/
static      int chinese_xlate_ind=FLAG_WITH_CHINESE_XLATE;

/* range 0x4240 - 0x42f9 */
static unsigned int  gbc_symbol[256] = {
0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe,
0xa2fe, 0xa2fe, 0xa2fe, 0xa3ae, 0xa3bc, 0xa3a8, 0xa3ab, 0xa3fc,
0xa3a6, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa3d0,
0xa2fe, 0xa2fe, 0xa3a1, 0xa3a4, 0xa3aa, 0xa3a9, 0xa3bb, 0xa2fe,
0xa3ad, 0xa3af, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe,
0xa2fe, 0xa2fe, 0xa3fc, 0xa3ac, 0xa3a5, 0xa3df, 0xa3be, 0xa3bf,
0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe,
0xa2fe, 0xa2fe, 0xa3ba, 0xa3a3, 0xa3c0, 0xa3a7, 0xa3bd, 0xa3a2,
0xa2fe, 0xa3e1, 0xa3e2, 0xa3e3, 0xa3e4, 0xa3e5, 0xa3e6, 0xa3e7,
0xa3e8, 0xa3e9, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe,
0xa2fe, 0xa3ea, 0xa3eb, 0xa3ec, 0xa3ed, 0xa3ee, 0xa3ef, 0xa3f0,
0xa3f1, 0xa3f2, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa3df, 0xa2fe, 
0xa2fe, 0xa3fe, 0xa3f3, 0xa3f4, 0xa3f5, 0xa3f6, 0xa3f7, 0xa3f8,
0xa3f9, 0xa3fa, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe,
0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe,
0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe,
0xa3fb, 0xa3c1, 0xa3c2, 0xa3c3, 0xa3c4, 0xa3c5, 0xa3c6, 0xa3c7,
0xa3c8, 0xa3c9, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe,
0xa3fd, 0xa3ca, 0xa3cb, 0xa3cc, 0xa3cd, 0xa3ce, 0xa3cf, 0xa3d0,
0xa3d1, 0xa3d2, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 
0xa1e7, 0xa2fe, 0xa3d3, 0xa3d4, 0xa3d5, 0xa3d6, 0xa3d7, 0xa3d8,
0xa3d9, 0xa3da, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 
0xa3b0, 0xa3b1, 0xa3b2, 0xa3b3, 0xa3b4, 0xa3b5, 0xa3b6, 0xa3b7,
0xa3b8, 0xa3b9, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe, 0xa2fe

      };

/* range 0xa3a1 - 0xa3fe */
static unsigned int  nhc_symbol[256] = {
0x425a, 0x427f, 0x427b, 0x425b, 0x426c, 0x4250, 0x427d, 0x424d,
0x425d, 0x425c, 0x424e, 0x426b, 0x4260, 0x424b, 0x4261, 0x42f0,
0x42f1, 0x42f2, 0x42f3, 0x42f4, 0x42f5, 0x42f6, 0x42f7, 0x42f8,
0x42f9, 0x427a, 0x425e, 0x424c, 0x427e, 0x426e, 0x426f, 0x427c,
0x42c1, 0x42c2, 0x42c3, 0x42c4, 0x42c5, 0x42c6, 0x42c7, 0x42c8,
0x42c9, 0x42d1, 0x42d2, 0x42d3, 0x42d4, 0x42d5, 0x42d6, 0x42d7,
0x42d8, 0x42d9, 0x42e2, 0x42e3, 0x42e4, 0x42e5, 0x42e6, 0x42e7,
0x42e8, 0x42e9, 0x4040, 0x4040, 0x4040, 0x4040, 0x426d, 0x4040,
0x4281, 0x4282, 0x4283, 0x4284, 0x4285, 0x4286, 0x4287, 0x4288,
0x4289, 0x4291, 0x4292, 0x4293, 0x4294, 0x4295, 0x4296, 0x4297,
0x4298, 0x4299, 0x42a2, 0x42a3, 0x42a4, 0x42a5, 0x42a6, 0x42a7,
0x42a8, 0x42a9, 0x42c0, 0x424f, 0x42d0, 0x42a1, 0x4040, 0x4040 
                       };

static unsigned char tm001_ascii[256] = {
0x00,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x0d,0x40,0x1c,

0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x1e,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,

0x40,0x5a,0x7f,0x7b,0x5b,0x6c,0x50,0x7d,0x4d,0x5d,0x5c,0x4e,0x6b,0x60,0x4b,0x61,

0xf0,0xf1,0xf2,0xf3,0xf4,0xf5,0xf6,0xf7,0xf8,0xf9,0x7a,0x5e,0x4c,0x7e,0x6e,0x6f,

0x7c,0xc1,0xc2,0xc3,0xc4,0xc5,0xc6,0xc7,0xc8,0xc9,0xd1,0xd2,0xd3,0xd4,0xd5,0xd6,

0xd7,0xd8,0xd9,0xe2,0xe3,0xe4,0xe5,0xe6,0xe7,0xe8,0xe9,0xba,0xe0,0xbb,0xb0,0x6d,

0x79,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x91,0x92,0x93,0x94,0x95,0x96,

0x97,0x98,0x99,0xa2,0xa3,0xa4,0xa5,0xa6,0xa7,0xa8,0xa9,0xc0,0x6a,0xd0,0xa1,0x40,

0x80,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x8a,0x8b,0x8c,0x8d,0x8e,0x8f,

0x90,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x9a,0x4a,0x9c,0x9d,0x9e,0x9f,

0xa0,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x5f,0xab,0xac,0xad,0xae,0xaf,

0xb0,0xb1,0xb2,0x4f,0xb4,0xb5,0xb6,0xb7,0xb8,0xb9,0xba,0xbb,0xbc,0xbd,0xbe,0xbf,

0x40,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0xca,0xcb,0xcc,0xcd,0xce,0xcf,

0x51,0x52,0x53,0x54,0x55,0x56,0x57,0x58,0x59,0x62,0xda,0xdb,0xdc,0xdd,0xde,0xdf,

0x63,0xe1,0x64,0x65,0x66,0x67,0x68,0x69,0x70,0x71,0xea,0xeb,0xec,0xed,0xee,0xef,

0x72,0x73,0x74,0x75,0x76,0x77,0x78,0x9b,0xaa,0xb3,0xfa,0xfb,0xfc,0xfd,0xfe,0xff

                           };

static unsigned char tm001_ebcdic[300] = {
0x00,0x20,0x20,0x20,0x20,0x04,0x20,0x20,0x03,0x20,0x20,0x20,0x20,0x0d,0x20,0x20,

0x20,0x02,0x06,0x03,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x0f,0x01,0x17,0x20,

0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x07,0x08,0x20,0x20,0x09,0x20,0x20,0x20,

0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x05,0x20,0x20,0x20,

0x20,0xc1,0xc2,0xc3,0xc4,0xc5,0xc6,0xc7,0xc8,0xc9,0x9b,0x2e,0x3c,0x28,0x2b,0xb3,

0x26,0xd0,0xd1,0xd2,0xd3,0xd4,0xd5,0xd6,0xd7,0xd8,0x21,0x24,0x2a,0x29,0x3b,0xaa,

0x2d,0x2f,0xd9,0xe0,0xe2,0xe3,0xe4,0xe5,0xe6,0xe7,0x7c,0x2c,0x25,0x5f,0x3e,0x3f,

0xe8,0xe9,0xf0,0xf1,0xf2,0xf3,0xf4,0xf5,0xf6,0x60,0x3a,0x23,0x40,0x27,0x3d,0x22,

0x80,0x61,0x62,0x63,0x64,0x65,0x66,0x67,0x68,0x69,0x8a,0x8b,0x8c,0x8d,0x8e,0x8f,

0x90,0x6a,0x6b,0x6c,0x6d,0x6e,0x6f,0x70,0x71,0x72,0x9a,0xf7,0x9c,0x9d,0x9e,0x9f,

0xa0,0x7e,0x73,0x74,0x75,0x76,0x77,0x78,0x79,0x7a,0xf8,0xab,0xac,0xad,0xae,0xaf,

0x5e,0xb1,0xb2,0xf9,0xb4,0xb5,0xb6,0xb7,0xb8,0xb9,0x5b,0x5d,0xbc,0xbd,0xbe,0xbf,

0x7b,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0xca,0xcb,0xcc,0xcd,0xce,0xcf,

0x7d,0x4a,0x4b,0x4c,0x4d,0x4e,0x4f,0x50,0x51,0x52,0xda,0xdb,0xdc,0xdd,0xde,0xdf,

0x5c,0xe1,0x53,0x54,0x55,0x56,0x57,0x58,0x59,0x5a,0xea,0xeb,0xec,0xed,0xee,0xef,

0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0xfa,0xfb,0xfc,0xfd,0xfe,0xff
 
                            };

static unsigned char chinese_attr[3072];


chinese_to_as400()
{
	chinese_xlate_ind=FLAG_WITH_CHINESE_XLATE;
}
chinese_from_as400()
{
	chinese_xlate_ind=FLAG_0E0F_CHINESE_XLATE;
}


int tm001_ascii_attr(ascii_str, attr_str, ascii_len)
unsigned char *ascii_str;
unsigned char *attr_str;
int           ascii_len;
{
   int i;
   int is_chinese=0, chinese_start=0;
   int ch;

   if (chinese_xlate_ind == FLAG_NO_CHINESE_XLATE)
   {
      for (i=0; i<ascii_len; i++)
      {
         attr_str[i] = 0;
      } /* for loop */
      return(SUCCESS);
   };

   if (chinese_xlate_ind == FLAG_0E0F_CHINESE_XLATE)
   {
      for (i=0; i<ascii_len; i++)
      {
         attr_str[i] = 0;
         ch = ascii_str[i];
         if (ch == 0x0e)
         {
            chinese_start = 1;
            attr_str[i] = 0x0e;
            continue;
         }
         if (ch == 0x0f)
         {
            chinese_start = 0;
            attr_str[i] = 0x0f;
            continue; 
         }
         if (chinese_start == 0)
            attr_str[i] = 0; 
         else
            attr_str[i] = 1;
  
      } /* for loop */
      return(SUCCESS);
   };

   /* FLAG_WITH_CHINESE_XLATE */
   for (i=0; i<ascii_len; i++)
   {
      attr_str[i] = 0;
      ch = ascii_str[i];
      /* check whether first byte is chinese */
      if (is_chinese == 0)
      {
         if (ch > 128)
         {
            is_chinese = 1;
            attr_str[i] = 1;
            if (chinese_start == 0)
            {
               if (i > 0)
               {
                  attr_str[i-1] = 0x0e;
                  chinese_start = 1;
               }
            }
         }
         else
         {
            if (i > 0)
            {
               if (attr_str[i-1] == 1)
               {
                  attr_str[i] = 0x0f;
                  chinese_start = 0;
               }
            }
         }
      }
      else
      {
         attr_str[i] = 1;
         is_chinese = 0;
      }
   } /* for loop */
   return(SUCCESS);

} /* tm001_ascii_attr */

int Astr2Estr(ascii_str, ascii_len, ebcdic_str, ebcdic_len)
unsigned char *ascii_str;
unsigned char *ebcdic_str;
int           ascii_len;
int           *ebcdic_len;
{
   int status = SUCCESS;
   unsigned int   ch;
   int            i, j;
   unsigned int first_byte, second_byte;
   unsigned int nh_code;
   int          is_first_byte=0;

   /* calculate each ascii character's attribute */
   tm001_ascii_attr(ascii_str, chinese_attr, ascii_len);
   for (i=0; i<ascii_len; i++)
   {
      ch = ascii_str[i];

      /* if not chinese, convert to ebcdic */
      if (chinese_attr[i] == 0)
      {
         ebcdic_str[i] = tm001_ascii[ch];
      }
      else if (chinese_attr[i] == 0x0e)
      {
         ebcdic_str[i] = 0x0e;
      }
      else if (chinese_attr[i] == 0x0f)
      {
         ebcdic_str[i] = 0x0f;
      }
      else /* convert to new host code */
      {
         if (is_first_byte == 0)
         {
            first_byte = ch;
            is_first_byte = 1;
         }
         else
         {
            is_first_byte = 0;
            second_byte = ch;
            if (tm001_tonhc_symbol(first_byte, second_byte, &nh_code) == 0)
               to_nhc(first_byte, second_byte, &nh_code);
            first_byte = nh_code / 256;
            second_byte = nh_code % 256;
            ebcdic_str[i] = second_byte;
            ebcdic_str[i-1] = first_byte;
         }
      }
   } /* for loop */

   (*ebcdic_len) = ascii_len;
   return(status);
   
} /* ascii_to_ebcdic */
 
int tm001_togb_symbol(unsigned int first_byte, unsigned int second_byte,
                      unsigned int *gb_symbol)
{
   if ((first_byte == 0x44) && (second_byte == 0x44))
   {
      (*gb_symbol) = 0xa3db;
      return(1);
   }

   if ((first_byte == 0x44) && (second_byte == 0x45))
   {
      (*gb_symbol) = 0xa3dd;
      return(1);
   }
   return(0);

} /* tm001_togb_symbol */

int tm001_tonhc_symbol(unsigned int first_byte, unsigned int second_byte,
                       unsigned int *nhc_symbol)
{
   if ((first_byte == 0xa3) && (second_byte == 0xdb))
   {
      (*nhc_symbol) = 0x4444;
      return(1);
   }
   if ((first_byte == 0xa3) && (second_byte == 0xdd))
   {
      (*nhc_symbol) = 0x4445;
      return(1);
   } 
   return(0);

} /* tm001_tonhc_symbol */

int tm001_ebcdic_attr(ebcdic_str, attr_str, ebcdic_len)
unsigned char *ebcdic_str;
unsigned char *attr_str;
int           ebcdic_len;
{
   int i;
   int ch;
   int chinese_start=0;

   if (chinese_xlate_ind == FLAG_NO_CHINESE_XLATE)
   {
      for (i=0; i<ebcdic_len; i++)
      {
         attr_str[i] = 0;  
      } /* for loop */
      return(SUCCESS);
   }

   if (chinese_xlate_ind == FLAG_0E0F_CHINESE_XLATE)
   {
      for (i=0; i<ebcdic_len; i++)
      {
         attr_str[i] = 0;
         ch = ebcdic_str[i];
         if (ch == 0x0e)
         {
            attr_str[i] = 0x0e;
            chinese_start = 1;
            continue;
         } 
         if (ch == 0x0f)
         {
            attr_str[i] = 0x0f;
            chinese_start = 0;
            continue;
         }
         if (chinese_start == 1)
            attr_str[i] = 1;
         else
            attr_str[i] = 0;

      } /* for loop */
      return(SUCCESS);
   }

   /* FLAG_WITH_CHINESE_XLATE */
   for (i=0; i<ebcdic_len; i++)
   {
      attr_str[i] = 0;
      ch = ebcdic_str[i];
      if (ch == 0x0e)
      {
         attr_str[i] = 0x0e;
         chinese_start = 1;
      }
      else if (ch == 0x0f)
      {
         attr_str[i] = 0x0f;
         chinese_start = 0;
      }
      else
      {
         if (chinese_start == 1)
         {
            attr_str[i] = 1;
         }
         else
         {
            attr_str[i] = 0;
         }  
      }
   } /* for loop */   
   return(SUCCESS);

} /* tm001_ebcdic_attr */

int Estr2Astr(ebcdic_str, ebcdic_len, ascii_str, ascii_len)
unsigned char *ebcdic_str;
unsigned char *ascii_str;
int           ebcdic_len;
int           *ascii_len;
{
   unsigned int   first_byte, second_byte;
   unsigned int   gb_code;
   int            is_first_byte=0;
   int            ch;
   int            i;
   int            status=SUCCESS;

   tm001_ebcdic_attr(ebcdic_str, chinese_attr, ebcdic_len);
   for (i=0; i<ebcdic_len; i++)
   {
      ch = ebcdic_str[i];
      /* convert ebcdic code to ascii_code */
      if (chinese_attr[i] == 0)
      {
         ascii_str[i] = tm001_ebcdic[ch];
      }
      else if (chinese_attr[i] == 0x0e)
      {
         if (chinese_xlate_ind == FLAG_0E0F_CHINESE_XLATE)
            ascii_str[i] = 0x0e;
         else
            ascii_str[i] = ' ';
      }
      else if (chinese_attr[i] == 0x0f)
      {
         if (chinese_xlate_ind == FLAG_0E0F_CHINESE_XLATE)
            ascii_str[i] = 0x0f;
         else
            ascii_str[i] = ' ';
      }
      else
      {
         if (is_first_byte == 0)
         {
            first_byte = ch;
            is_first_byte = 1; 
         }
         else /* convert to gb code */
         {
            is_first_byte = 0;
            second_byte = ch;
            if (tm001_togb_symbol(first_byte, second_byte, &gb_code) == 0)
               to_gbc(first_byte, second_byte, &gb_code);
            first_byte  = gb_code / 256;
            second_byte = gb_code % 256;
            ascii_str[i] = second_byte;
            ascii_str[i-1] = first_byte;
         }
      }
   } /* for loop */

   (*ascii_len) = ebcdic_len;
   return(status);
 
} /* tm001_ebcdic_to_ascii */

search_nhc_symbol(unsigned int first_byte, unsigned int second_byte,
                  unsigned int *nh_code_ptr)
{
   unsigned int nh_code;
   unsigned int pos;

   /* common symbol */   
   if ((first_byte == 0xa3) &&            
       (second_byte >= 0xa1) && (second_byte <= 0xfe))
   {
      pos = second_byte - 0xa1;
      nh_code = nhc_symbol[pos];
      (*nh_code_ptr) = nh_code;
      return;
   }
   nh_code = 0x4040;
   (*nh_code_ptr) = nh_code;
 
} /* search_nhc_symbol */

/* convert gb code to new host code */
to_nhc(unsigned int first_byte, unsigned int second_byte, 
       unsigned int *nh_code_ptr)
{
   int      status=SUCCESS;
   unsigned int first, second;
   unsigned int gb_code, nh_code;
   unsigned int ax, ah;

   if ((first_byte == 0x20) && (second_byte == 0x20))
   {
      nh_code = 0x4040;
      (*nh_code_ptr) = nh_code;
      return;  
   }
   if ((first_byte == 0xa1) && (second_byte == 0xa1))
   {
      nh_code = 0x4040;
      (*nh_code_ptr) = nh_code;
      return;
   }
   /* search symbol table 1*/
   if ((first_byte >= 0xa1) && (first_byte <= 0xa7) &&
       (second_byte >= 0xa1) && (second_byte <= 0xfe))
   {
      search_nhc_symbol(first_byte, second_byte, nh_code_ptr);
      return;
   }
   /* search symbol table 2 */
   if ((first_byte >= 0xaa) && (first_byte <= 0xaf) &&
       (second_byte >= 0xa1) && (second_byte <= 0xfe))
   {
      nh_code = 0x4040;
      (*nh_code_ptr) = nh_code;
      return;
   }
   /* user defined area */
   if ((first_byte >= 0xf8) && (first_byte <= 0xfe) &&
       (second_byte >= 0xa1) && (second_byte <= 0xfe))
   {
      nh_code = 0x4040;
      (*nh_code_ptr) = nh_code;
      return;
   }

   first  = first_byte;
   second = second_byte;

   if (second >= 0xa1)
   {
      goto stn_1;
   }

pre_stn_err:
   goto stn_err;

stn_1:
   if (second > 0xfe)
   {
      goto pre_stn_err;
   }

   gb_code = first * 256 + second;
   if (gb_code < 0xa1a1)
   {
      goto pre_stn_err;
   }
   if (gb_code >= 0xb0a1)
   {
      goto stn_is_chinese;
   }
   if (gb_code < 0xaaa1)
   {
      goto stn_is_symbol;
   }
   goto stn_err;

stn_is_symbol:
   if (first < 0xa8)
   {
      goto lookuptbl;
   }
   gb_code = first * 256 + second;
   gb_code = gb_code - 0x6260;
   first   = gb_code / 256;
   second  = gb_code % 256;

   if (first < 0x47)
   {
      goto cnvok010;
   }
   gb_code = gb_code - 0xa0;
   first   = gb_code / 256;
   second  = gb_code % 256;

cnvok010:
   goto stn_ret;

lookuptbl:
   /* xor al,al ???? */
   /* xchg al,dh */
/* second = second 0xa0; */
/* second = second - 1; */

   /* cbw ??? */
   /* look up table ??????? */
   goto stn_exit;

stn_is_chinese:
   gb_code = first * 256 + second;
   if (gb_code <= 0xf7fe)
   {
      goto stnc_1;
   }
   return( usr_pc_nhc(first, second, nh_code_ptr) );

stnc_1:
   first = first - 0xaf;
   if ((first & BIT0) == 0)
   {
      goto stnc_2;
   }
   ax = 1;
   goto stnc_3;

stnc_2:
   ax = 0;

stnc_3:
   /* shr first,1 ??? */
   first  = first >> 1;
   first  = first  + 0x48;
   second = second - 0xa0;
   if (ax == 1)
   {
      goto stnc_4;
   }
   second = second + 0x40;
   if (second < 0x80)
   {
      goto stnc_5;
   }
   second = second + 1;
   goto stnc_5;

stnc_4:
   second = second + 0x9f;

stnc_5:
   goto stn_ret;

stn_err:
   nh_code = 0x4040;
   first   = nh_code / 256;
   second  = nh_code % 256;
   ah = 1;
   status = FAILURE;
   goto stn_x;

stn_exit:
   nh_code = first * 256 + second;
   if (nh_code != 0xfdfe)
   {
      goto stn_ret;
   }
   goto stn_err;
  
stn_ret:
   ah = 0;

stn_x:
   nh_code = first * 256 + second;
   (*nh_code_ptr) = nh_code;
   return(status);

} /* to_nhc */

usr_pc_nhc(unsigned int first_byte, unsigned int second_byte,
           unsigned int *nh_code_ptr)
{
   int      status=SUCCESS;
   unsigned int first, second;
   unsigned int gb_code, nh_code;

   first  = first_byte;
   second = second_byte;
   if (first >= 0xe9)
   {
      goto pc_1;
   }
   gb_code = first * 256 + second;
   gb_code = gb_code + 0x0c01;
   first  = gb_code / 256;
   second = gb_code % 256;
   goto pc_ok;

pc_1:
   gb_code = first * 256 + second;
   gb_code = gb_code - 0x18ff;
   first   = gb_code / 256;
   second  = gb_code % 256;

pc_ok:
   nh_code = first * 256 + second;
   (*nh_code_ptr) = nh_code;
   return(status);
   
} /* usr_pc_nhc */

search_gbc_symbol(unsigned int first_byte, unsigned int second_byte,
                  unsigned int *gb_code_ptr)
{
   unsigned int pos;
   unsigned int gb_code;

   pos = second_byte - 0x40;
   gb_code = gbc_symbol[pos];
   (*gb_code_ptr) = gb_code;

} /* search_gbc_symbol */

/* convert new host code to gb code */
to_gbc(unsigned int first_byte, unsigned int second_byte,
       unsigned int *gb_code_ptr)
{
   unsigned int first, second;
   unsigned int gb_code, nh_code;
   int          ah;

   if ((first_byte == 0x40) && (second_byte == 0x40))
   {
      gb_code = 0x2020;
      (*gb_code_ptr) = gb_code;
      return;
   }

   if ((first_byte == 0x42) &&
       (second_byte >= 0x40) && (second_byte <= 0xf9))
   {
      search_gbc_symbol(first_byte, second_byte, gb_code_ptr);
      return;
   }

   first  = first_byte;
   second = second_byte;

   if (first < 0x41)
   {
      goto nts_1;
   }
   if (second < 0x41)
   {
      goto nts_1;
   }
   nh_code = first * 256 + second;
   if (nh_code > 0x46fe)
   {
      goto nts_2;
   }
   goto nts_is_symbol;

nts_1:
   nh_code = first * 256 + second;
   if (nh_code != 0x4040)
   {
      goto nts_10;
   }
   nh_code = 0xa1a1;
   first   = 0xa1;
   second  = 0xa1;
   goto nts_ret;

nts_10:
   nh_code = 0x2020;
   first   = 0x20;
   second  = 0x20;
   goto nts_ret;

nts_2:
   nh_code = first * 256 + second;
   if (nh_code < 0x48a0)
   {
      goto nts_1;
   }
   if (nh_code > 0x6c9f)
   {
      goto nts_3;
   }
   goto nts_is_chinese;

nts_3:
   nh_code = first * 256 + second;
   if (nh_code < 0x7641)
   {
      goto nts_1;
   }
   if (nh_code > 0x7ffe)
   {
      goto nts_1;
   }
   goto nts_is_user;

nts_is_symbol:
   if (first < 0x46)
   {
      goto lookup_tbl;
   }
   nh_code = first * 256 + second;
   nh_code = nh_code + 0x6260;
   first  = nh_code / 256;
   second = nh_code % 256;

   if (second >= 0xa1)
   {
      goto nr010;
   }
   second = second + 0xa0;

nr010:
   goto  nts_ret;

lookup_tbl:
   nh_code = first * 256 + second;
   nh_code = nh_code - 0x4100;
   /* search table;;;???? */
   goto nts_exit;

nts_is_chinese:
   if (second > 0xfd)
   {
      goto nts_1;
   }
   if (second == 0x80)
   {
      goto nts_1;
   }
   if (second >= 0xa0)
   {
      goto ntsc_2;
   }
   if (second < 0x80)
   {
      goto ntsc_1;
   }
   second = second - 1;

ntsc_1:
   second = second + 0x60;
   first  = first  - 0x49;
   /* ROL first byte 1 ??? */
   first  = first * 2;
   if (first > 0xff)
   {
      first = first - 256;
      first = first | 1;
   }
   first  = first + 0xb1;
   goto nts_exit;

ntsc_2:
   second = second + 1;
   first  = first  - 0x48;
   /* ROL first 1 ???? */
   first = first * 2;
   if (first > 0xff)
   {
      first = first - 256;
      first = first | 1;
   }

   first = first + 0xb0;
   goto nts_exit;

nts_is_user:
   if (second >= 0xa0)
   {
      goto ntsu_2;
   }
   if (second < 0x80)
   {
      goto ntsu_1;
   }
   second = second - 1;

ntsu_1:
   second = second + 0x60;
   first  = first  - 0x76;
   /* ROL first 1 ??? */
   first  = first * 2;
   if (first > 0xff)
   {
      first = first - 256;
      first = first | 0x01;
   } 
   first  = first  + 0xf8;
   goto nts_exit;

ntsu_2:
   second = second + 1;
   first  = first  - 0x76;
   /* ROL first 1 ??? */
   first  = first * 2;
   if (first > 0xff)
   {
      first = first - 256;
      first = first | 0x01;
   }
   first  = first  + 0xf9;
   goto nts_exit;

nts_exit:
   nh_code = first * 256 + second;
   if (nh_code != 0x2020)
   {
      goto nts_ret;
   }
   nh_code = 0xa1a1;
   first   = 0xa1;
   second  = 0xa1;
   first   = 0x1;
   goto nts_x;

nts_ret:
   ah = 0x0;

nts_x:
   gb_code = first * 256 + second;
   (*gb_code_ptr) = gb_code;

} /* to_gbc */

