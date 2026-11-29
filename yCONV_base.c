/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "yCONV.h"
#include    "yCONV_priv.h"
/*········´ ´·····················´ ´·········································*/



/*===[[ BEG GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/
/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2026 robert.s.heatherly at balsashrike at gmail dot com"

#define  P_LICENSE     \
   "the only place you could have gotten this code is my github, my website,¦"   \
   "or illegal sharing. given that, you should be aware that this is GPL licensed."

#define  P_COPYLEFT    \
   "the GPL COPYLEFT REQUIREMENT means any modifications or derivative works¦"   \
   "must be released under the same GPL license, i.e, must be free and open."

#define  P_INCLUDE     \
   "the GPL DOCUMENTATION REQUIREMENT means that you must include the original¦" \
   "copyright notice and the full licence text with any resulting anything."

#define  P_AS_IS       \
   "the GPL NO WARRANTY CLAUSE means the software is provided without any¦"      \
   "warranty and the author cannot be held liable for damages."

#define  P_THEFT    \
   "if you knowingly violate the spirit of these ideas, i suspect you might¦"    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
/*===[[ END GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/


static struct {
   char        f_topic;
   char        f_code;
   char        f_desc      [LEN_DESC];
   char        f_sample    [LEN_LABEL];
   char        f_positive  [LEN_DESC];
   char        f_negative  [LEN_TITLE];
} const S_codes [LEN_FULL] = {
   /*-top-   -code-   ---description------------------------------   ---sample------------    ------example·/·positive-value-------    ---negative-value---------------*/
   {  'a'  ,  '<'   ,  "left aligned onto first character"         ,  "test"                ,  "åtest··························æ"    ,  ""                              },
   {  'a'  ,  '|'   ,  "center aligned in entire width"            ,  "test"                ,  "å·············test·············æ"    ,  ""                              },
   {  'a'  ,  '<'   ,  "right aligned within width"                ,  "test"                ,  "å··························testæ"    ,  ""                              },
   {  'a'  ,  '['   ,  "left aligned and bracketed"                ,  "test"                ,  "å[test························]æ"    ,  ""                              },
   {  'a'  ,  '^'   ,  "center aligned and bracketed"              ,  "test"                ,  "å·············test············]æ"    ,  ""                              },
   {  'a'  ,  ']'   ,  "right aligned and bracketed"               ,  "test"                ,  "å[························test]æ"    ,  ""                              },
   {  'a'  ,  '{'   ,  "left indented and bracketed"               ,  "test"                ,  "å[··test······················]æ"    ,  ""                              },
   {  'a'  ,  '}'   ,  "right indented and bracketed"              ,  "test"                ,  "å[······················test··]æ"    ,  ""                              },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'f'  ,  'b'   ,  "binary format, delimited"                  ,  "55139"               ,  "åb'1101'0111'0110'0011·········æ"    ,  ""                              },
   {  'f'  ,  'B'   ,  "binary format, delimited, greek"           ,  "55139"               ,  "åé'1101'0111'0110'0011·········æ"    ,  ""                              },
   {  'f'  ,  'o'   ,  "ocatl format, delimited"                   ,  "55139"               ,  "åo'153'543·····················æ"    ,  ""                              },
   {  'f'  ,  'O'   ,  "octal format, delimited, greek"            ,  "55139"               ,  "åö'153'543·····················æ"    ,  ""                              },
   {  'f'  ,  'u'   ,  "big integer format, delimited"             ,  "55139"               ,  "å··18,446,744,073,709,551,615·uæ"    ,  ""                              },
   {  'f'  ,  'x'   ,  "hex format, delimited"                     ,  "55139"               ,  "åx'd763························æ"    ,  ""                              },
   {  'f'  ,  'X'   ,  "hex format, delimited, greek"              ,  "55139"               ,  "åõ'd763························æ"    ,  ""                              },
   {  'f'  ,  'z'   ,  "base64/mongo format, delimited"            ,  "55139"               ,  "åz'0dtz························æ"    ,  ""                              },
   {  'f'  ,  'Z'   ,  "base64/mongo format, delimited, greek"     ,  "55139"               ,  "åí'0dtz························æ"    ,  ""                              },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'f'  ,  'r'   ,  "roman, lowercase"                          ,  "27"                  ,  "åxxvii·························æ"    ,  ""                              },
   {  'f'  ,  'R'   ,  "roman, uppercase"                          ,  "27"                  ,  "åXXVII·························æ"    ,  ""                              },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'f'  ,  'd'   ,  "date, simple and compact"                  ,  "1752216109"          ,  "å2025-jul-10···················æ"    ,  ""                              },
   {  'f'  ,  't'   ,  "time, simple and compact"                  ,  "1752216109"          ,  "å23:41·························æ"    ,  ""                              },
   {  'f'  ,  'D'   ,  "date, both date and time"                  ,  "1752216109"          ,  "å2025-jul-10 23:41·············æ"    ,  ""                              },
   {  'f'  ,  'T'   ,  "time, full formal timestamp"               ,  "1752216109"          ,  "å2025.07.10.23.41.49.4.27.191.7æ"    ,  ""                              },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'f'  ,  'i'   ,  "integer portion only, without delimiters"  ,  "1234567.890123"      ,  "å·······················1234567æ"    ,  "å················-1234567æ"    },
   {  'f'  ,  'I'   ,  "interer portion only, delimited"           ,  "1234567.890123"      ,  "å·····················1,234,567æ"    ,  "å··············-1,234,567æ"    },
   {  'f'  ,  'f'   ,  "full real number, without delimiters"      ,  "1234567.890123"      ,  "å················1234567.890123æ"    ,  "å·········-1234567.890123æ"    },
   {  'f'  ,  'F'   ,  "full real number, delimited"               ,  "1234567.890123"      ,  "å·············1,234,567.890'123æ"    ,  "å······-1,234,567.890'123æ"    },
   {  'f'  ,  ','   ,  "full real number, delimited (same as 'F')" ,  ""                    ,  ""                                    ,  ""                              },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'f'  ,  'a'   ,  "real number in accounting format"          ,  "1234567.890123"      ,  "å·················1,234,567.89·æ"    ,  "å··········(1,234,567.89)æ"    },
   {  'f'  ,  '$'   ,  "real number in accounting/dollar format"   ,  "1234567.890123"      ,  "å················$1,234,567.89·æ"    ,  "å·········$(1,234,567.89)æ"    },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'f'  ,  's'   ,  "full real number, delimited, and signed"   ,  "1234567.890123"      ,  "å············+1,234,567.890'123æ"    ,  "å······-1,234,567.890'123æ"    },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'f'  ,  '#'   ,  "real number in technical format"           ,  "34567.890123"        ,  "å··············34,567.890'123·+æ"    ,  "å········34,567.890'123·-æ"    },
   {  'f'  ,  'c'   ,  "real number in clear, sig digits format"   ,  "34567.890123"        ,  "å··············34,567890'123·+æ"    ,  "å········34,567890'123·-æ"    },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'f'  ,  'p'   ,  "point or enumeration"                      ,  "23"                  ,  "å··························23)·æ"    ,  "å···················-23)·æ"    },
   {  'f'  ,  'P'   ,  "point or enumeration"                      ,  "23"                  ,  "å··························23´·æ"    ,  "å···················-23´·æ"    },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'f'  ,  'e'   ,  "scientific notation, simple"               ,  "31415.927"           ,  "å·····················3.142Ë-5·æ"    ,  "å··············-3.142Ë-5·æ"    },
   {  'f'  ,  'E'   ,  "scientific notation, formal"               ,  "31415.927"           ,  "å················3.141'593Ë-05·æ"    ,  "å·········-3.141'593Ë-05·æ"    },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'l'  ,  '?'   ,  "do not fill"                               ,  "test"                ,  "å             test            ]æ"    ,  ""                              },
   {  'l'  ,  '.'   ,  "fill empty space with edots"               ,  "test"                ,  "å·············test············]æ"    ,  ""                              },
   {  'l'  ,  '-'   ,  "fill empty space with dashes"              ,  "test"                ,  "å-------------test-------------æ"    ,  ""                              },
   {  'l'  ,  '='   ,  "fill empty space with equal signs"         ,  "test"                ,  "å=============test=============æ"    ,  ""                              },
   {  'l'  ,  '_'   ,  "fill empty space with undesscores"         ,  "test"                ,  "å_____________test_____________æ"    ,  ""                              },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  '\'' ,  '?'   ,  "not set, same as '0'"                      ,  ""                    ,  ""                                    ,  ""                              },
   {  '\'' ,  '0'   ,  "show integer only (blocks for bases)"      ,  "3.1415926535"        ,  "å·····························3æ"    ,  ""                              },
   {  '\'' ,  '1'   ,  "show 1 decimal  (1 block for bases)"       ,  "3.1415926535"        ,  "å···························3.1æ"    ,  ""                              },
   {  '\'' ,  '2'   ,  "show 2 decimals (2 blocks for bases)"      ,  "3.1415926535"        ,  "å··························3.14æ"    ,  ""                              },
   {  '\'' ,  '3'   ,  "show 3 decimals (3 blocks for bases)"      ,  "3.1415926535"        ,  "å·························3.142æ"    ,  ""                              },
   {  '\'' ,  '4'   ,  "show 4 decimals (4 blocks for bases)"      ,  "3.1415926535"        ,  "å·······················3.141'6æ"    ,  ""                              },
   {  '\'' ,  '5'   ,  "show 5 decimals (5 blocks for bases)"      ,  "3.1415926535"        ,  "å······················3.141'59æ"    ,  ""                              },
   {  '\'' ,  '6'   ,  "show 6 decimals (6 blocks for bases)"      ,  "3.1415926535"        ,  "å·····················3.141'593æ"    ,  ""                              },
   {  '\'' ,  '7'   ,  "show 7 decimals (7 blocks for bases)"      ,  "3.1415926535"        ,  "å···················3.141'592'6æ"    ,  ""                              },
   {  '\'' ,  '8'   ,  "show 8 decimals (8 blocks for bases)"      ,  "3.1415926535"        ,  "å··················3.141'592'65æ"    ,  ""                              },
   {  '\'' ,  '9'   ,  "show 9 decimals (9 blocks for bases)"      ,  "3.1415926535"        ,  "å·················3.141'592'654æ"    ,  ""                              },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'S'  ,  '?'   ,  "not set, same as '0'"                      ,  ""                    ,  ""                                    ,  ""                              },
   {  'S'  ,  '0'   ,  "show all sigificant digits (default)"      ,  "4323.1415926535"     ,  "å···············4,323141'593 +æ"    ,  ""                              },
   {  'S'  ,  '1'   ,  "show all sigificant digits"                ,  "4323.1415926535"     ,  "å···············4,······'··· +æ"    ,  ""                              },
   {  'S'  ,  '2'   ,  "show all sigificant digits"                ,  "4323.1415926535"     ,  "å···············4,3·····'··· +æ"    ,  ""                              },
   {  'S'  ,  '3'   ,  "show all sigificant digits"                ,  "4323.1415926535"     ,  "å···············4,32····'··· +æ"    ,  ""                              },
   {  'S'  ,  '4'   ,  "show all sigificant digits"                ,  "4323.1415926535"     ,  "å···············4,323···'··· +æ"    ,  ""                              },
   {  'S'  ,  '5'   ,  "show all sigificant digits"                ,  "4323.1415926535"     ,  "å···············4,3231··'··· +æ"    ,  ""                              },
   {  'S'  ,  '6'   ,  "show all sigificant digits"                ,  "4323.1415926535"     ,  "å···············4,32314·'··· +æ"    ,  ""                              },
   {  'S'  ,  '7'   ,  "show all sigificant digits"                ,  "4323.1415926535"     ,  "å···············4,323141'··· +æ"    ,  ""                              },
   {  'S'  ,  '8'   ,  "show all sigificant digits"                ,  "4323.1415926535"     ,  "å···············4,323141'5·· +æ"    ,  ""                              },
   {  'S'  ,  '9'   ,  "show all sigificant digits"                ,  "4323.1415926535"     ,  "å···············4,323141'59· +æ"    ,  ""                              },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {  'C'  ,  '?'   ,  "not set, same as '-'"                      ,  ""                    ,  ""                                    ,  ""                              },
   {  'C'  ,  '-'   ,  "zeros and values shown naturally"          ,  "0, 0.0, 0Ë0"         ,  "å·····························0æ"    ,  "å·······················0æ"    },
   {  'C'  ,  'z'   ,  "zero values replaced fully by '´'"         ,  "0, 0.0, 0Ë0"         ,  "å·····························´æ"    ,  "å·······················´æ"    },
   {  'C'  ,  'n'   ,  "negative values replaced fully by '<'"     ,  "652"                 ,  "å···························652æ"    ,  "å·······················<æ"    },
   {  'C'  ,  'b'   ,  "both z/n settings"                         ,  ""                    ,  ""                                    ,  ""                              },
   /*-top-   -code-   ---description-----------------------------------------------------*/
   {   0   ,   0    ,  "end-of-table"                                                     }
};


/*====================------------------------------------====================*/
/*===----                         debugging support                    ----===*/
/*====================------------------------------------====================*/
static void      o___DEBUGGING_______________o (void) {;}

char        yCONV_ver     [500];

char*
yCONV_version           (void)
{
   char    t [20] = "";
#if    __TINYC__ > 0
   strlcpy (t, "[tcc built  ]", 15);
#elif  __GNUC__  > 0
   strlcpy (t, "[gnu gcc    ]", 15);
#elif  __HEPH__  > 0
   strncpy (t, "[hephaestus ]", 15);
#else
   strlcpy (t, "[unknown    ]", 15);
#endif
   snprintf (yCONV_ver, 100, "%s   %s : %s", t, P_VERNUM, P_VERTXT);
   return yCONV_ver;
}



/*====================------------------------------------====================*/
/*===----                      validation support                      ----===*/
/*====================------------------------------------====================*/
static void      o___VALIDATION______________o (void) {;}

char
yconv_type_valid        (char a_type, char *r_wid, char *r_range)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char       *x_valid     = "bouxz·rt·fe";
   /*---(default)------------------------*/
   if (r_wid   != NULL)  *r_wid   = 0;
   if (r_range != NULL)  *r_range = '-';
   /*---(defense)------------------------*/
   --rce;  if (a_type == 0)            return rce;
   --rce;  if (a_type == ' ')          return rce;
   --rce;  if (a_type == '·')          return rce;
   /*---(check)--------------------------*/
   if (strchr (x_valid, a_type) == 0)  return rce;
   /*---(save-back)----------------------*/
   if (r_wid != NULL) {
      if      (a_type == 'b')  *r_wid   = LEN_HUND;
      else if (a_type == 'o')  *r_wid   = LEN_DESC;
      else                     *r_wid   = LEN_TITLE;
   }
   /*---(save-back)----------------------*/
   if (r_range != NULL) {
      if      (strchr ("bouxz", a_type) != NULL)  *r_range = 'u';
      else if (strchr ("r"    , a_type) != NULL)  *r_range = 'r';
      else if (strchr ("t"    , a_type) != NULL)  *r_range = 'u';
      else                                        *r_range = 'd';
   }
   /*---(complete)-----------------------*/
   return 0;
}

char
yconv_align_valid     (char a_ali)
{  /*---(design notes)-------------------*/
   /*
    * in gyges, enter these directly into format menu
    *                     or accessed using "fA" (format...align)
    */
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char       *x_valid     = "?··<|>··[^]··{}";
   /*---(defense)------------------------*/
   --rce;  if (a_ali  ==  0 )                    return rce;
   --rce;  if (a_ali  == ' ')                    return rce;
   --rce;  if (a_ali  == '·')                    return rce;
   /*---(check)--------------------------*/
   --rce;  if (strchr (x_valid, a_ali) == NULL)  return rce;
   /*---(complete)-----------------------*/
   return 0;
}

char
yconv_format_valid      (char a_fmt, char *r_range, char *r_type)
{  /*---(design notes)-------------------*/
   /*
    * in gyges, enter these directly into format menu
    *                     or accessed using "f," (format...format)
    */
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char       *x_valid     = "?··bB·oO·u·xX·zZ··rR·tTdD··if·IF·a$·s·c#·p·eE";
   /*---(default)------------------------*/
   if (r_range != NULL)  *r_range = '-';
   if (r_type  != NULL)  *r_type  = '-';
   /*---(defense)------------------------*/
   --rce;  if (a_fmt == 0)           return rce;
   --rce;  if (a_fmt == ' ')         return rce;
   --rce;  if (a_fmt == '·')         return rce;
   /*---(check)--------------------------*/
   if (strchr (x_valid, a_fmt) == 0) return rce;
   /*---(save-back)----------------------*/
   if (r_range != NULL) {
      if      (strchr ("bBoOuxXzZ", a_fmt) != NULL)  *r_range = 'u';
      else if (strchr ("rR"       , a_fmt) != NULL)  *r_range = 'r';
      else if (strchr ("tTdD"     , a_fmt) != NULL)  *r_range = 'u';
      else                                           *r_range = 'd';
   }
   /*---(save-back)----------------------*/
   if (r_type  != NULL) {
      switch (a_fmt) {
      case  'b' : case  'B' :  *r_type = 'b';  break;
      case  'o' : case  'O' :  *r_type = 'o';  break;
      case  'u' :              *r_type = 'u';  break;
      case  'x' : case  'X' :  *r_type = 'x';  break;
      case  'z' : case  'Z' :  *r_type = 'z';  break;
      case  'r' : case  'R' :  *r_type = 'r';  break;
      case  't' : case  'T' :  *r_type = 't';  break;
      case  'd' : case  'D' :  *r_type = 't';  break;
      case  'e' : case  'E' :  *r_type = 'e';  break;
      default   :              *r_type = 'f';  break;
      }
   }
   /*---(complete)-----------------------*/
   return 0;
}

char
yconv_count_valid       (char a_cnt, char *r_cnt)
{  /*---(design notes)-------------------*/
   /*
    * in gyges, enter '0' - '9' directly into format menu
    *                     or accessed using "f'" (format...decimals)
    */
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   /*---(default)------------------------*/
   if (r_cnt  != NULL)  *r_cnt  = 0;
   /*---(check)--------------------------*/
   if (a_cnt == '?')   a_cnt = '0';
   --rce;  if (a_cnt < '0')  return rce;
   --rce;  if (a_cnt > '9')  return rce;
   /*---(save-back)----------------------*/
   if (r_cnt  != NULL)  *r_cnt  = a_cnt - '0';
   /*---(complete)-----------------------*/
   return 0;
}

char
yconv_uom_valid         (char a_uom)
{  /*---(design notes)-------------------*/
   /*
    * in gyges, this menu is accessed using "fU" (format...uom)
    */
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char       *x_valid     = "?··-YZEPTGMKHD··.··dcmunpfazy";
   /*---(defense)------------------------*/
   if (a_uom == '?')   a_uom = '-';
   --rce;  if (a_uom == 0)                       return rce;
   --rce;  if (a_uom == ' ')                     return rce;
   --rce;  if (a_uom == '·')                     return rce;
   /*---(check)--------------------------*/
   --rce;  if (strchr (x_valid, a_uom) == NULL)  return rce;
   /*---(complete)-----------------------*/
   return 0;
}

char
yconv_filler_valid      (char a_fil)
{  /*---(design notes)-------------------*/
   /*
    * in gyges, enter these directly into format menu
    *                     or accessed using "f-" (format...filler)
    */
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char       *x_valid     = "?··!··.-=_";
   /*---(defense)------------------------*/
   --rce;  if (a_fil ==  0 )                     return rce;
   --rce;  if (a_fil == ' ')                     return rce;
   --rce;  if (a_fil == '·')                     return rce;
   /*---(check)--------------------------*/
   --rce;  if (strchr (x_valid, a_fil) == NULL)  return rce;
   /*---(complete)-----------------------*/
   return 0;
}

char
yconv_clear_valid       (char a_clr, char *r_zer, char *r_neg)
{  /*---(design notes)-------------------*/
   /*
    * in gyges, this menu is accessed using "fC" (format...clear)
    *
    *  ?  not set, same as -
    *  -  all numbers shown exactly as created
    *  z  0, 0.0, 0Ë0, etc all replaced with '´'
    *  n  all negative numbers replaced with '<'
    *  b  both z and n options
    */
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char       *x_valid     = "?··zn··b";
   /*---(defaults)-----------------------*/
   if (r_zer  != NULL)  *r_zer = '-';
   if (r_neg  != NULL)  *r_neg = '-';
   /*---(defense)------------------------*/
   --rce;  if (a_clr ==  0 )                     return rce;
   --rce;  if (a_clr == ' ')                     return rce;
   --rce;  if (a_clr == '·')                     return rce;
   /*---(check)--------------------------*/
   --rce;  if (strchr (x_valid, a_clr) == NULL)  return rce;
   /*---(save-back)----------------------*/
   if (r_zer  != NULL && strchr ("zb", a_clr) != NULL)  *r_zer = '´';
   if (r_neg  != NULL && strchr ("nb", a_clr) != NULL)  *r_neg = '<';
   /*---(complete)-----------------------*/
   return 0;
}

char
yconv_sigs_valid        (char a_sig, char *r_sig)
{  /*---(design notes)-------------------*/
   /*
    * in gyges, this menu is accessed using "fS" (format...sigs)
    */
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   /*---(default)------------------------*/
   if (r_sig  != NULL)  *r_sig  = 0;
   /*---(check)--------------------------*/
   if (a_sig == '?')   a_sig = '0';
   --rce;  if (a_sig < '0')  return rce;
   --rce;  if (a_sig > '9')  return rce;
   /*---(save-back)----------------------*/
   if (r_sig  != NULL)  *r_sig  = a_sig - '0';
   /*---(complete)-----------------------*/
   return 0;
}



/*===[[ END ]]================================================================*/
