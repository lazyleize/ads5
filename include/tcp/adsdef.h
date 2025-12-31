#ifndef __ADSDEF_H_
#define __ADSDEF_H_

#define   E_FAIL         -1
#define   E_OK            0

#define _FL_  __FILE__, __LINE__  

/* String */
#define ADJ_LEFT    'L'
#ifndef MANI_LA
#define MANI_LA         ADJ_LEFT
#endif

#define ADJ_RIGHT   'R'
#ifndef MANI_RA
#define MANI_RA         ADJ_RIGHT
#endif

#define ADJ_CENTER  'C'

/* SOCKET */
#define SS_BROKEN       0X01
#define SS_TIMEDOUT     0X02
#define SS_READABLE     0X03
#define SS_WRITEABLE    0X04

#ifndef IFNAMSIZ
#define IFNAMSIZ        16
#endif

typedef struct __ifinfo {
    char                if_name[IFNAMSIZ];
    struct in_addr      if_iaddr;
    struct in_addr      if_nmask;
} IFINFO;

/* Time */
typedef struct {
    char    year[5];
    char    month[3];
    char    day[3];
    char    hour[3];
    char    minute[3];
    char    second[3];
}tTimeStru;

#endif /* end of __arcbcl.h */
