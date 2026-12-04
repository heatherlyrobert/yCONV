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
   char        u_uom;                     /* symbol of unit       */
   char        u_pow;                     /* power                */
   double      u_scale;                   /* multiplier           */
   char        u_name      [LEN_TERSE];   /* prefix               */
   char        u_sci       [LEN_SHORT];   /* scientific notation  */
   char        u_english   [LEN_LABEL];   /* scientific notation  */
} const S_scale [LEN_TITLE] = {
   /*---   pow   ---scale---------------------   --name--   -sci-   ----english---- */
   { '?' ,   0 ,  1.0                          , "def"   , "----" , ""              },
   /*---   pow   ---scale---------------------   --name--   -sci-   ----english---- */
   { 'Y' , +24 ,  1000000000000000000000000.0  , "yotta" , "Ë+24" , "septillion"    },
   { 'Z' , +21 ,  1000000000000000000000.0     , "zetta" , "Ë+21" , "sextillion"    },
   { 'E' , +18 ,  1000000000000000000.0        , "exa"   , "Ë+18" , "quintillion"   },
   { 'P' , +15 ,  1000000000000000.0           , "peta"  , "Ë+15" , "quadrillion"   },
   { 'T' , +12 ,  1000000000000.0              , "tera"  , "Ë+12" , "trillion"      },
   { 'G' ,  +9 ,  1000000000.0                 , "giga"  , "Ë+09" , "billion"       },
   { 'M' ,  +6 ,  1000000.0                    , "mega"  , "Ë+06" , "million"       },
   { 'K' ,  +3 ,  1000.0                       , "kilo"  , "Ë+03" , "thousand"      },
   { 'H' ,  +2 ,  100.0                        , "hecto" , "Ë+02" , "hundred"       },
   { 'D' ,  +1 ,  10.0                         , "deca"  , "Ë+01" , "ten"           },
   /*---   pow   ---scale---------------------   --name--   -sci-   ----english---- */
   { '.' ,   0 ,  1.0                          , ""      , "----" , ""              },
   /*---   pow   ---scale---------------------   --name--   -sci-   ----english---- */
   { 'd' ,  -1 ,  0.1                          , "deci"  , "Ë-01" , "tenth"         },
   { 'c' ,  -2 ,  0.01                         , "centa" , "Ë-02" , "hundredth"     },
   { 'm' ,  -3 ,  0.001                        , "milli" , "Ë-03" , "thousandth"    },
   { 'u' ,  -6 ,  0.000001                     , "micro" , "Ë-06" , "millionth"     },
   { 'n' ,  -9 ,  0.000000001                  , "nano"  , "Ë-09" , "billionth"     },
   { 'p' , -12 ,  0.000000000001               , "pico"  , "Ë-12" , "trillionth"    },
   { 'f' , -15 ,  0.000000000000001            , "femto" , "Ë-15" , "quadrillionth" },
   { 'a' , -18 ,  0.000000000000000001         , "atto"  , "Ë-18" , "quintillionth" },
   { 'z' , -21 ,  0.000000000000000000001      , "zepto" , "Ë-21" , "sextillionth"  },
   { 'y' , -24 ,  0.000000000000000000000001   , "yocto" , "Ë-24" , "septillionth"  },
   /*---   pow   ---scale---------------------   --name--   -sci-   ----english---- */
   {  0  ,   0 ,  0.0                          , ""      , ""     , ""              },
   /*---   pow   ---scale---------------------   --name--   -sci-   ----english---- */
};



/*====================------------------------------------====================*/
/*===----                 support for units                            ----===*/
/*====================------------------------------------====================*/
static void      o___SUPPORT_________________o (void) {;}

char
yconv__uoms             (char a_dir, char a_uom, double *b_value, char *r_pow, double *r_scale, char r_name [LEN_TERSE], char r_sci [LEN_SHORT], char r_english [LEN_LABEL])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   int         i           =    0;
   char       *x_valid     = "-YZEPTGMKHD.dcmunpfazy";
   /*---(default)------------------------*/
   if (r_pow     != NULL)  *r_pow    = 0;
   if (r_scale   != NULL)  *r_scale  = 0.0;
   if (r_name    != NULL)  strcpy (r_name   , "");
   if (r_sci     != NULL)  strcpy (r_sci    , "");
   if (r_english != NULL)  strcpy (r_english, "");
   /*---(units up)-----------------------*/
   for (i = 0; i < LEN_TITLE; ++i) {
      /*---(filter)----------------------*/
      if (S_scale [i].u_uom == 0)       break;
      if (S_scale [i].u_uom != a_uom)  continue;
      /*---(handle)----------------------*/
      if (b_value   != NULL) {
         if (a_dir == '>')  *b_value /= S_scale [i].u_scale;
         if (a_dir == '<')  *b_value *= S_scale [i].u_scale;
      }
      /*---(return data)-----------------*/
      if (r_pow     != NULL)  *r_pow    = S_scale [i].u_pow;
      if (r_scale   != NULL)  *r_scale  = S_scale [i].u_scale;
      if (r_name    != NULL)  strlcpy (r_name   , S_scale [i].u_name   , LEN_TERSE);
      if (r_sci     != NULL)  strlcpy (r_sci    , S_scale [i].u_sci    , LEN_SHORT);
      if (r_english != NULL)  strlcpy (r_english, S_scale [i].u_english, LEN_LABEL);
      return 0;
      /*---(done)------------------------*/
   }
   /*---(complete)-----------------------*/
   return rce;
}



/*====================------------------------------------====================*/
/*===----                        drivers                               ----===*/
/*====================------------------------------------====================*/
static void      o___PUBLIC__________________o (void) {;}

char yconv_uoms   (char a_uom, char *r_pow, double *r_scale, char r_name [LEN_TERSE], char r_sci [LEN_SHORT], char r_english [LEN_LABEL]) { return yconv__uoms ('.', a_uom, NULL, r_pow, r_scale, r_name, r_sci, r_english); }
char yconv_2uom   (char a_uom, double *b_value)   { return yconv__uoms ('>', a_uom, b_value, NULL, NULL, NULL, NULL, NULL); }
char yconv_4uom   (char a_uom, double *b_value)   { return yconv__uoms ('<', a_uom, b_value, NULL, NULL, NULL, NULL, NULL); }



/*====================------------------------------------====================*/
/*===----                        shift data                            ----===*/
/*====================------------------------------------====================*/
static void      o___SHIFTS__________________o (void) {;}

char
yconv_shift             (char a_hrs, int a_min, char *r_nshift, char *r_cshift, char r_name [LEN_LABEL], char r_range [LEN_TERSE], char r_detail [LEN_LABEL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        x_nshift    =   -1;
   char        x_cshift    =  '-';
   char        x_name      [LEN_LABEL] = "";
   char        x_range     [LEN_TERSE] = "";
   char        x_detail    [LEN_LABEL] = "";
   /*---(default)------------------------*/
   if (r_nshift  != NULL)  *r_nshift =   0;
   if (r_cshift  != NULL)  *r_cshift = '-';
   if (r_name    != NULL)  strcpy (r_name  , "");
   if (r_range   != NULL)  strcpy (r_range , "");
   if (r_detail  != NULL)  strcpy (r_detail, "");
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_senter  (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_YCONV   yLOG_sint    (a_hrs);
   --rce;  if (a_hrs < 0 || a_hrs >= 24) {
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_sint    (a_min);
   --rce;  if (a_min < 0 || a_min >= 60) {
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(assign nshift)------------------*/
   switch (a_hrs) {
   case 23 : case  0 : x_nshift = 7;  break;
   case  1 :           if (a_min < 30) x_nshift = 7;  else x_nshift = 0;  break;
   case  2 : case  3 : x_nshift = 0;  break;
   case  4 :           if (a_min < 30) x_nshift = 0;  else x_nshift = 1;  break;
   case  5 : case  6 : x_nshift = 1;  break;
   case  7 :           if (a_min < 30) x_nshift = 1;  else x_nshift = 2;  break;
   case  8 : case  9 : x_nshift = 2;  break;
   case 10 :           if (a_min < 30) x_nshift = 2;  else x_nshift = 3;  break;
   case 11 : case 12 : x_nshift = 3;  break;
   case 13 :           if (a_min < 30) x_nshift = 3;  else x_nshift = 4;  break;
   case 14 : case 15 : x_nshift = 4;  break;
   case 16 :           if (a_min < 30) x_nshift = 4;  else x_nshift = 5;  break;
   case 17 : case 18 : x_nshift = 5;  break;
   case 19 :           if (a_min < 30) x_nshift = 5;  else x_nshift = 6;  break;
   case 20 : case 21 : x_nshift = 6;  break;
   case 22 :           if (a_min < 30) x_nshift = 6;  else x_nshift = 7;  break;
   }
   DEBUG_YCONV   yLOG_sint    (x_nshift);
   if (x_nshift < 0) {
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(assign cshift)------------------*/
   switch (x_nshift) {
   case 7 :  x_cshift = 'i';  strcpy (x_name, "midnight" );  strcpy (x_range, "23-01");  strcpy (x_detail, "22:30 to 01:29");  break;
   case 0 :  x_cshift = 'g';  strcpy (x_name, "graveyard");  strcpy (x_range, "02-04");  strcpy (x_detail, "01:30 to 04:29");  break;
   case 1 :  x_cshift = 'd';  strcpy (x_name, "dawn"     );  strcpy (x_range, "05-07");  strcpy (x_detail, "04:30 to 07:29");  break;
   case 2 :  x_cshift = 'm';  strcpy (x_name, "morning"  );  strcpy (x_range, "08-10");  strcpy (x_detail, "07:30 to 10:29");  break;
   case 3 :  x_cshift = 'o';  strcpy (x_name, "midday"   );  strcpy (x_range, "11-13");  strcpy (x_detail, "10:30 to 13:29");  break;
   case 4 :  x_cshift = 'a';  strcpy (x_name, "afternoon");  strcpy (x_range, "14-16");  strcpy (x_detail, "13:30 to 16:29");  break;
   case 5 :  x_cshift = 'u';  strcpy (x_name, "dusk"     );  strcpy (x_range, "17-19");  strcpy (x_detail, "16:30 to 19:29");  break;
   case 6 :  x_cshift = 'e';  strcpy (x_name, "evening"  );  strcpy (x_range, "20-22");  strcpy (x_detail, "19:30 to 22:29");  break;
   }
   DEBUG_YCONV   yLOG_schar   (x_cshift);
   if (x_cshift == '-') {
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   if (r_nshift  != NULL)  *r_nshift = x_nshift;
   if (r_cshift  != NULL)  *r_cshift = x_cshift;
   if (r_name    != NULL)  ystrlcpy (r_name  , x_name  , LEN_LABEL);
   if (r_range   != NULL)  ystrlcpy (r_range , x_range , LEN_TERSE);
   if (r_detail  != NULL)  ystrlcpy (r_detail, x_detail, LEN_LABEL);
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_sexit   (__FUNCTION__);
   return 0;
}



static void      o___END_OF_CODE_____________o (void) {;}
