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


/*
 * --format-code- --binary----  --octal-----  --hex-------  --mongo-----   ----integer-----   ----float-------
 *   -    none    11010011      131366        a59eba51      k3VLqsLtn      123456789          123456789.0     
 *   d    dels    1101'0011     131'366       a59e'ba51     k3VL'qsLtn     123,456,789        123,456,789.0   
 *   s    simple  0b11010011    0o131366      0xa59eba51    0zk3VLqsLtn    +123456789         +123456789.0    
 *   f    formal  é11010011     ö131366       õa59eba51     ÿk3VLqsLtn     +123,456,789       +123,456,789.0  
 *   c    clear   b'1101'0011   o'131'366     x'a59e'ba51   z'k3VL'qsLtn   +123,456,789       +123,456,789    
 *   g    greek   é'1101'0011   ö'131'366     õ'a59e'ba51   ÿ'k3VL'qsLtn   (123,456,789)      (123,456,789.0) 
 *   :    colon   é:1101:0011   ö:131:366     õ:a59e:ba51   ÿ:k3VL:qsLtn   +123,456,789       +123,456,789.0  
 *   t    tick    éá1101á0011   öá131á366     õáa59eába51   ÿák3VLáqsLtn   +123,456,789       +123,456,789.0  
 *   #    tech    éá11·1á··11   öá131á366     õáa59eába51   ÿák3VLáqsLtn   123,456,789·+      123,456,789.0·+   
 * 
 *
 *                                                                      123456789-123456789-123456789
 *                                                            none      ·········18446744073709551615
 *                                                            dels      ···18,446,744,073,709,551,615
 *                                                            simple    ········+18446744073709551615
 *                                                            formal    ··+18,446,744,073,709,551,615
 *                                                            greek     ·(18,446,744,073,709,551,615)
 *                                                 colon,tick,clear     +··18,446,744,073,709,551,615
 *                                                            tech      ·18,446,744,073,709,551,615·+
 *
 *
 *
 *        1001110110001010
 *        1··111·11···1·1·
 *        ³··³³³·³³···³·³·
 *        Ï··ÏÏÏ·ÏÏ···Ï·Ï·
 *
 *        1001 1101  1000 1010  1001 1101  1000 1010
 *        1··1 11·1  1··· 1·1·  1··1 11·1  1··· 1·1·
 *        ³··³ ³³·³  ³··· ³·³·  ³··³ ³³·³  ³··· ³·³·
 *        ³--³ ³³-³Š³--- ³-³-  ³--³ ³³-³  ³--- ³-³-
 *        Ï··Ï ÏÏ·Ï  Ï··· Ï·Ï·  Ï··Ï ÏÏ·Ï  Ï··· Ï·Ï·
 *
 *       ³··³Œ³³·³³···Œ³·³·³··³Œ³³·³³···Œ³·³·
 *
 * 
 */



/*====================------------------------------------====================*/
/*===----                 support for number to string                 ----===*/
/*====================------------------------------------====================*/
static void      o___4SUPPORT________________o (void) {;}

char
yconv__4values          (char a_type, ullong a_ullong, double a_double, char a_wid, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_input     =  'd';
   char        x_range     =  'd';
   /*---(default)------------------------*/
   if (r_out    != NULL)   strcpy (r_out   , "");
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_senter  (__FUNCTION__);
   /*---(check input type)---------------*/
   DEBUG_YCONV   yLOG_sullong (a_ullong);
   DEBUG_YCONV   yLOG_sdouble (a_double);
   --rce; if (a_ullong != 0 && a_double != 0) {
      DEBUG_YCONV   yLOG_snote   ("a_ullong and a_double can not both be used");
      yconv__error (a_wid, "#p/inp", r_out);
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(get range)----------------------*/
   DEBUG_YCONV   yLOG_schar   (a_type);
   rc = yconv_type_valid (a_type, NULL, &x_range);
   DEBUG_YCONV   yLOG_sint    (rc);
   --rce; if (rc < 0) {
      DEBUG_YCONV   yLOG_snote   ("a_type not valid");
      yconv__error (a_wid, "#p/neg", r_out);
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_schar   (x_range);
   /*---(set input)----------------------*/
   if (a_ullong != 0)  x_input = 'u';
   DEBUG_YCONV   yLOG_schar   (x_input);
   /*---(check double ranges)------------*/
   --rce; if (x_input == 'd') {
      /*---(ullong range)----------------*/
      if (x_range == 'u') {
         /*---(minimum)------------------*/
         if (a_double < 0) {
            DEBUG_YCONV   yLOG_snote   ("a_double in ullong range can not be negative");
            yconv__error (a_wid, "#p/neg", r_out);
            DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
            return rce;
         }
         /*---(maximum)------------------*/
         if (a_double > MAX_DOUBLE) {
            DEBUG_YCONV   yLOG_snote   ("a_double in ullong range is over max");
            yconv__error (a_wid, "#p/ovr", r_out);
            DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
            return rce;
         }
      }
      /*---(roman)-----------------------*/
      else if (x_range == 'r') {
         /*---(minimum)------------------*/
         if (a_double < 0) {
            DEBUG_YCONV   yLOG_snote   ("roman underflow");
            yconv__error (a_wid, "#p/neg", r_out);
            DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
            return rce;
         }
         /*---(maximum)------------------*/
         if (a_double > MAX_ROMAN) {
            DEBUG_YCONV   yLOG_snote   ("roman overflow");
            yconv__error (a_wid, "#p/ovr", r_out);
            DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
            return rce;
         }
      }
      /*---(normal double)---------------*/
      else if (a_type != 'e') {
         if (a_double < -MAX_DOUBLE) {
            DEBUG_YCONV   yLOG_snote   ("general underflow");
            yconv__error (a_wid, "#p/und", r_out);
            DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
            return rce;
         }
         if (a_double > MAX_DOUBLE) {
            DEBUG_YCONV   yLOG_snote   ("general overflow");
            yconv__error (a_wid, "#p/ovr", r_out);
            DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
            return rce;
         }
      }
      /*---(done)------------------------*/
   }
   /*---(check ullong ranges)------------*/
   else {
      if (x_range == 'r' && a_ullong > MAX_ROMAN) {
         DEBUG_YCONV   yLOG_snote   ("roman overflow");
         yconv__error (a_wid, "#p/ovr", r_out);
         DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char
yconv__4prefix          (char a_type, char a_fmt, char r_prefix [LEN_SHORT])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        x_prefix    [LEN_SHORT] = "";
   char        x_greek     = '-';
   /*---(default)------------------------*/
   if (r_prefix != NULL)   strcpy (r_prefix, "");
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_senter  (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_YCONV   yLOG_schar   (a_type);
   --rce;  if  (a_type == 0 || strchr (" ·", a_type) != NULL) {
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return  rce;
   }
   /*---(quick-out)----------------------*/
   if (strchr ("bouxz", a_type) == NULL) {
      DEBUG_YCONV   yLOG_snote   ("not a base type (bouxz)");
      DEBUG_YCONV   yLOG_sexit   (__FUNCTION__);
      return  0;
   }
   /*---(defense)------------------------*/
   DEBUG_YCONV   yLOG_schar   (a_fmt);
   --rce;  if  (a_fmt  == 0 || strchr (" ·", a_fmt ) != NULL) {
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return  rce;
   }
   /*---(prepare)------------------------*/
   switch (a_type) {
   case 'b' : x_greek = 'é';  break;
   case 'o' : x_greek = 'ö';  break;
   case 'x' : x_greek = 'õ';  break;
   case 'z' : x_greek = 'í';  break;
   }
   DEBUG_YCONV   yLOG_schar   (x_greek);
   /*---(normal bases)-------------------*/
   --rce;  if (a_type == 'u') {
      strcpy (x_prefix, "u");
   } else {
      switch (a_fmt) {
      case '-' : case 'd' :                            break;
      case 's' :  sprintf (x_prefix, "0%c", a_type);   break;
      case 'f' :  sprintf (x_prefix, "%c" , x_greek);  break;
      case 'c' :  sprintf (x_prefix, "%c'", a_type);   break;
      case 'g' :  sprintf (x_prefix, "%c'", x_greek);  break;
      case ':' :  sprintf (x_prefix, "%c:", x_greek);  break;
      case 't' :  sprintf (x_prefix, "%cá", x_greek);  break;
      case '#' :  sprintf (x_prefix, "%cá", x_greek);  break;
      default  :  
                  DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
                  return rce;
      }
   }
   DEBUG_YCONV   yLOG_snote   (x_prefix);
   /*---(save-back)----------------------*/
   if (r_prefix != NULL)   ystrlcpy (r_prefix, x_prefix, LEN_SHORT);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char
yconv__4defense         (char a_type, ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char a_uom, char *r_fmt, char *r_cnt, char r_prefix [LEN_SHORT], char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_type      =  '-';
   char        x_fmt       =  '-';
   int         x_len       =    0;
   char        x_1st       =  '-';
   char        x_2nd       =  '-';
   char        x_min       =   -1;               /* first translatable char   */
   char        x_beg       =  '-';
   double      x_max       =  0.0;
   char        x_cnt       =    0;
   char        x_prefix    [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_fmt    != NULL)   *r_fmt   =  '-';
   if (r_cnt    != NULL)   *r_cnt   =    0;
   if (r_cnt    != NULL)   *r_cnt   =    0;
   if (r_prefix != NULL)   strcpy (r_prefix, "");
   if (r_out    != NULL)   strcpy (r_out   , "");
   /*---(defense)------------------------*/
   rc = yconv_all_valid (a_type, a_wid, '?', a_fmt, a_cnt, a_uom, '?', '?', '?', r_out, &x_type, &x_fmt, NULL, NULL, &x_cnt, NULL, NULL, NULL);
   DEBUG_YCONV   yLOG_value   ("all_valid" , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(verify type/format tie)---------*/
   DEBUG_YCONV   yLOG_complex ("type"      , "exp %c vs %c act", a_type, x_type);
   DEBUG_YCONV   yLOG_complex ("fmt"       , "exp %c vs %c act", a_fmt , x_fmt );
   --rce;  if (a_type != x_type) {
      yconv__error (a_wid, "#p/fmt", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check input type)---------------*/
   rc = yconv__4values  (a_type, a_ullong, a_double, a_wid, r_out);
   DEBUG_YCONV   yLOG_value   ("4values"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(assign prefix)------------------*/
   rc = yconv__4prefix (a_type, x_fmt, x_prefix);
   DEBUG_YCONV   yLOG_point   ("4prefix"   , rc);
   --rce;  if (rc < 0) {
      yconv__error (a_wid, "#p/pre", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(default)------------------------*/
   if (r_fmt    != NULL)   *r_fmt   = x_fmt;
   if (r_cnt    != NULL)   *r_cnt   = x_cnt;
   if (r_prefix != NULL)   ystrlcpy (r_prefix, x_prefix, 5);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                  convert number to string                    ----===*/
/*====================------------------------------------====================*/
static void      o___4BASES__________________o (void) {;}

char
yconv_4base             (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char a_spc, char a_prefix [LEN_SHORT], char a_charset [LEN_HUND], char r_out [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         l           =    0;
   char        x_source    =  'd';
   int         x_base      =    0;
   int         i           =    0;
   char        x_digit     =    0;
   ullong      x_place     =    0;
   ullong      x_num       =    0;
   char        c           =    0;
   char        x_revs      [LEN_HUND]  = "";
   char        x_pad       [LEN_TERSE] = "";
   char        x_suffix    [LEN_HUND]  = "";
   int         x_len       =    0;
   char        x_flip      [LEN_HUND]  = "";
   char        x_final     [LEN_HUND]  = "";
   char        n           =    0;
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_out     != NULL)   strcpy (r_out    , "");
   /*---(defense)------------------------*/
   DEBUG_YCONV   yLOG_char    ("a_fmt"     , a_fmt);
   DEBUG_YCONV   yLOG_point   ("a_prefix"  , a_prefix);
   --rce; if (a_prefix   == NULL) {
      DEBUG_YCONV   yLOG_note    ("a_prefix null");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_info    ("a_prefix"  , a_prefix);
   DEBUG_YCONV   yLOG_point   ("a_charset" , a_charset);
   --rce; if (a_charset  == NULL || a_charset [0] == '\0') {
      DEBUG_YCONV   yLOG_note    ("a_charset null/empty");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_info    ("a_charset" , a_charset);
   DEBUG_YCONV   yLOG_point   ("r_out"     , r_out);
   --rce; if (r_out      == NULL) {
      DEBUG_YCONV   yLOG_note    ("r_out null");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check charset)------------------*/
   x_base = strlen (a_charset);
   DEBUG_YCONV   yLOG_value   ("x_base"    , x_base);
   --rce;  if (x_base < 2) {
      DEBUG_YCONV   yLOG_note    ("base too small");
      yconv__error (a_wid, "#p/bas", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (x_base >= LEN_HUND) {
      DEBUG_YCONV   yLOG_note    ("base too large");
      yconv__error (a_wid, "#p/bas", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check inputs)-------------------*/
   DEBUG_YCONV   yLOG_ullong  ("a_ullong"  , a_ullong);
   DEBUG_YCONV   yLOG_double  ("a_double"  , a_double);
   --rce; if (a_ullong != 0 && a_double != 0) {
      DEBUG_YCONV   yLOG_note    ("a_ullong and a_double can not both be used");
      yconv__error (a_wid, "#p/inp", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (x_source == 'd' && a_double < 0.0) {
      DEBUG_YCONV   yLOG_note    ("a_double can not be negative");
      yconv__error (a_wid, "#p/neg", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   if (a_ullong != 0)  x_source = 'l';
   DEBUG_YCONV   yLOG_char    ("x_source"  , x_source);
   /*---(prepare)------------------------*/
   if (x_source == 'd')  x_num = (ullong) a_double;
   else                  x_num = a_ullong;
   DEBUG_YCONV   yLOG_ullong  ("x_num"     , x_num);
   /*---(translate base)-----------------*/
   while (x_num > 0) {
      x_digit = x_num % x_base;
      x_revs [x_place++] = a_charset [x_digit];
      x_revs [x_place  ] = '\0';
      x_num /= x_base;
      ++c;
      DEBUG_YCONV   yLOG_complex ("update"    , "%2dd, %2dc, %llup, %llu", x_digit, c, x_place, x_final);
   }
   DEBUG_YCONV   yLOG_info    ("x_revs"    , x_revs);
   /*---(create pad)---------------------*/
   DEBUG_YCONV   yLOG_value   ("a_spc"     , a_spc);
   sprintf (x_pad, "%*.*s", a_spc, a_spc, "0000000000");
   DEBUG_YCONV   yLOG_info    ("x_pad"     , x_pad);
   /*---(handle zero)--------------------*/
   if (strcmp (x_revs, "") == 0) {
      if (strchr ("u,", a_fmt) == NULL)   strcpy   (x_revs, x_pad);
      else                                strcpy   (x_revs, "0");
      DEBUG_YCONV   yLOG_info    ("x_revs"    , x_revs);
   }
   /*---(pad to spacing)-----------------*/
   x_len = strlen (x_revs);
   DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   if (strchr ("u,", a_fmt) == NULL) {
      n     = x_len % a_spc;
      DEBUG_YCONV   yLOG_value   ("n"         , n);
      if (n > 0) {
         DEBUG_YCONV   yLOG_note    ("padding small value");
         for (i = a_spc; i > n; --i) {
            if (a_fmt != '.')  strcat (x_revs  , "0");
            else               strcat (x_suffix, "0");
         }
         x_len = strlen (x_revs);
         DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
      }
      DEBUG_YCONV   yLOG_info    ("x_revs"    , x_revs);
   }
   /*---(pad to a_cnt)-------------------*/
   DEBUG_YCONV   yLOG_value   ("a_cnt"     , a_cnt);
   if (strchr ("u,", a_fmt) == NULL) {
      for (i = x_len / a_spc; i < a_cnt; ++i) {
         DEBUG_YCONV   yLOG_value   ("i"         , i);
         if (a_fmt != '.')  strcat (x_revs  , x_pad);
         else               strcat (x_suffix, x_pad);
      }
      DEBUG_YCONV   yLOG_info    ("x_revs"    , x_revs);
      x_len = strlen (x_revs);
      DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   }
   /*---(flip)---------------------------*/
   DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   --x_len;
   for (i = x_len; i >= 0; --i)  {
      /*> DEBUG_YCONV   yLOG_complex ("flip"      , "%c %3d>%3d %s", x_revs [i], i, x_len - i, x_flip);   <*/
      x_flip [x_len - i] = x_revs [i];
   }
   x_flip [++x_len] = '\0';
   DEBUG_YCONV   yLOG_info    ("x_flip"    , x_flip);
   if (a_fmt == '.') {
      strcat (x_flip, x_suffix);
      x_len = strlen (x_flip);
      DEBUG_YCONV   yLOG_info    ("x_flip"    , x_flip);
      DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   }
   /*---(add separators)-----------------*/
   DEBUG_YCONV   yLOG_char    ("a_fmt"     , a_fmt);
   switch (a_fmt) {
   case 'd'  :  case 'c'  :  case 'g'  : yconv__space_ints (a_spc, '\'', x_flip); break;
   case ':'  :                           yconv__space_ints (a_spc, ':' , x_flip); break;
   case 't'  :  case '#'  :              yconv__space_ints (a_spc, 'á' , x_flip); break;
   case 'u'  :                           yconv__space_ints (a_spc, ',' , x_flip); break;
   case ','  :                           yconv__space_ints (a_spc, ',' , x_flip); break;
   case '.'  :                           yconv__space_ints (a_spc, '\'', x_flip); break;
   }
   DEBUG_YCONV   yLOG_info    ("x_flip"     , x_flip);
   /*---(tech version)-------------------*/
   if (a_fmt == '#') {
      if      (x_base == 2)  ystrldchg (x_flip, '0', '·', LEN_HUND);
      else if (x_base != 10) {
         x_len = strlen (x_flip);
         for (i = 0; i < x_len; ++i) {
            if (strchr ("':á", x_flip [i]) != NULL)  continue;
            if (x_flip [i] != '0')                   break;;
            x_flip [i] = '·';
         }
      }
   }
   /*---(add prefix)---------------------*/
   if (a_fmt == 'u')  sprintf (x_final, "%s%s", x_flip, a_prefix);
   else               sprintf (x_final, "%s%s", a_prefix, x_flip);
   DEBUG_YCONV   yLOG_info    ("x_final"    , x_final);
   /*---(check length)-------------------*/
   x_len = strlen (x_final);
   DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   --rce;  if (x_len >= a_wid) {
      DEBUG_YCONV   yLOG_note    ("output longer than a_wid");
      yconv__error (a_wid, "#p/max", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   if (r_out   != NULL)  ystrlcpy (r_out, x_final, a_wid);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yconv_4bool              (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;               /* return code for errors    */
   long        x_num       =    0;
   int         x_len       =    0;
   int         i           =    0;               /* iterator -- character     */
   char        x_temp      [200] = "";
   char        x_final     [200] = "";
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_senter  (__FUNCTION__);
   /*---(defence)------------------------*/
   DEBUG_YCONV   yLOG_spoint  (r_out);
   --rce;  if (r_out == NULL) {
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   strcpy (r_out, " ");
   DEBUG_YCONV   yLOG_schar   (a_fmt);
   --rce;  if (strchr ("yY"    , a_fmt) == NULL) {
      yconv__error (a_wid, "#p/fmt", r_out);
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_sint    (a_double);
   /*---(any binary)-----------*/
   if (a_double == 0) {
      switch (a_fmt) {
      case 'Y' :   strcpy  (r_out, "Ú");    break;
      case 'y' :   strcpy  (r_out, "·");    break;
      }
   } else if (a_double < 0) {
      switch (a_fmt) {
      case 'Y' :   strcpy  (r_out, "Û");    break;
      case 'y' :   strcpy  (r_out, "t");    break;
      }
   } else {
      switch (a_fmt) {
      case 'Y' :   strcpy  (r_out, "Û");    break;
      case 'y' :   strcpy  (r_out, "T");    break;
      }
   }
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_sexit   (__FUNCTION__);
   return 0;
}

/*    0000á0011··1000á1101··0111á1110··1010á0100··1100á0110··0111á1111··1111á1111  */
/*    0000á0011··1000á1101··0111á1110··1010á0100··1100á0110··0111á1111··1111á1111  */

char         /*-> format binary numbers to string ---------[ petal  [ 2f---- ]*/
yconv_4bin           (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char r_out [LEN_HUND])
{ 
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_fmt       =  '-';
   char        x_cnt       =    0;
   char        x_prefix    [LEN_SHORT] = "";
   int         l           =    0;
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yconv__4defense  (TYPE_BIN   , a_ullong, a_double, a_wid, a_fmt, a_cnt, '?'  , &x_fmt, &x_cnt, x_prefix, r_out);
   DEBUG_YCONV   yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_cnt *= 2;
   /*---(prepare)------------------------*/
   rc = yconv_4base (a_ullong, a_double, a_wid, x_fmt, x_cnt, 4, x_prefix, YSTR_BINARY, r_out);
   DEBUG_YCONV   yLOG_value   ("yconv4base" , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)------------*/
   DEBUG_YCONV   yLOG_info    ("r_out"     , r_out);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

char         /*-> format octal numbers to string ----------[ petal  [ 2f---- ]*/
yconv_4oct               (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char r_out [LEN_DESC])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;               /* return code for errors    */
   char        rc          =    0;
   char        x_fmt       =  '-';
   char        x_cnt       =    0;
   char        x_prefix    [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yconv__4defense  (TYPE_OCT   , a_ullong, a_double, a_wid, a_fmt, a_cnt, '?'  , &x_fmt, &x_cnt, x_prefix, r_out);
   DEBUG_YCONV   yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(translate base)-------*/
   rc = yconv_4base (a_ullong, a_double, a_wid, x_fmt, x_cnt, 3, x_prefix, YSTR_OCTAL , r_out);
   DEBUG_YCONV   yLOG_value   ("yconv4base" , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)------------*/
   DEBUG_YCONV   yLOG_info    ("r_out"     , r_out);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yconv_4ullong            (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char r_out [LEN_DESC])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;               /* return code for errors    */
   char        rc          =    0;
   char        x_fmt       =  '-';
   char        x_cnt       =    0;
   char        x_prefix    [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yconv__4defense  (TYPE_ULLONG, a_ullong, a_double, a_wid, a_fmt, a_cnt, '?'  , &x_fmt, &x_cnt, x_prefix, r_out);
   DEBUG_YCONV   yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(translate base)-------*/
   rc = yconv_4base (a_ullong, a_double, a_wid, x_fmt, x_cnt, 3, x_prefix, YSTR_NUMBER, r_out);
   DEBUG_YCONV   yLOG_value   ("yconv4base" , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)------------*/
   DEBUG_YCONV   yLOG_info    ("r_out"     , r_out);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

char         /*-> format hexadecimal numbers to string ----[ petal  [ 2f---- ]*/
yconv_4hex           (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;               /* return code for errors    */
   char        rc          =    0;
   char        x_fmt       =  '-';
   char        x_cnt       =    0;
   char        x_prefix    [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yconv__4defense  (TYPE_HEX   , a_ullong, a_double, a_wid, a_fmt, a_cnt, '?'  , &x_fmt, &x_cnt, x_prefix, r_out);
   DEBUG_YCONV   yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(translate base)-------*/
   rc = yconv_4base (a_ullong, a_double, a_wid, x_fmt, x_cnt, 4, x_prefix, YSTR_HEX   , r_out);
   DEBUG_YCONV   yLOG_value   ("yconv4base" , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)------------*/
   DEBUG_YCONV   yLOG_info    ("r_out"     , r_out);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yconv_4mongo         (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_fmt       =  '-';
   char        x_cnt       =    0;
   char        x_prefix    [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yconv__4defense  (TYPE_MONGO , a_ullong, a_double, a_wid, a_fmt, a_cnt, '?'  , &x_fmt, &x_cnt, x_prefix, r_out);
   DEBUG_YCONV   yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare)------------------------*/
   rc = yconv_4base (a_ullong, a_double, a_wid, x_fmt, x_cnt, 4, x_prefix, YSTR_MONGO , r_out);
   DEBUG_YCONV   yLOG_value   ("yconv4base" , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)------------*/
   DEBUG_YCONV   yLOG_info    ("r_out"     , r_out);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                  convert number to string                    ----===*/
/*====================------------------------------------====================*/
static void      o___4SPECIAL________________o (void) {;}

char
yconv_4roman         (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_fmt       =  '-';
   int         x_len       =    0;
   int         x_int       =    0;
   char        x_final     [LEN_TITLE] = "";
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yconv__4defense  (TYPE_ROMAN , a_ullong, a_double, a_wid, a_fmt, a_cnt, '?'  , &x_fmt, NULL  , NULL    , r_out);
   DEBUG_YCONV   yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare)------------------------*/
   if (a_ullong > 0)  x_int = a_ullong;
   else               x_int = (int) a_double;
   DEBUG_YCONV   yLOG_value   ("x_int"     , x_int);
   /*---(quick out for zero)-------------*/
   if (x_int == 0) {
      DEBUG_YCONV   yLOG_note    ("handling zero");
      if (x_fmt == 'r')  ystrlcpy (r_out, "n", a_wid);
      else               ystrlcpy (r_out, "N", a_wid);
      DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(prepare)------------------------*/
   for (i = 0; i < LEN_DESC; ++i) {
      if (S_roman [i].r_wide == 0)   break;
      DEBUG_YCONV   yLOG_value   ("x_int"     , x_int);
      if (x_int - S_roman [i].r_value >= 0) {
         DEBUG_YCONV   yLOG_info    ("found"     , S_roman [i].r_chars);
         ystrlcat (x_final, S_roman [i].r_chars, LEN_TITLE);
         x_int -= S_roman [i].r_value;
      }
   }
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   DEBUG_YCONV   yLOG_value   ("x_int"     , x_int);
   --rce;  if (x_int != 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(overflow)-----------------------*/
   DEBUG_YCONV   yLOG_value   ("a_wid"     , a_wid);
   x_len = strlen (x_final);
   DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   --rce;  if (x_len > a_wid) {
      yconv__error (a_wid, "#p/max", r_out);
      DEBUG_YCONV   yLOG_note    ("too long");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(handgle lower case)-------------*/
   if (x_fmt == 'r') {
      for (i = 0; i < x_len; ++i)  x_final [i] = tolower (x_final [i]);
      DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   }
   /*---(save-back)----------------------*/
   if (r_out  != NULL)  ystrlcpy  (r_out, x_final, a_wid);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

/*
 *   ú:
 *
 *   midnight      23-01    mi     7   i   midn
 *   graveyard     02-04    gr     0   g   grav
 *   dawn          05-07    dw     1   d   dawn
 0   morning       08-10    mo     2   m   morn
 *   noon          11-13    oo     3   o   noon
 *   afternoon     14-16    af     4   a   aftr
 *   dusk          17-19    sk     5   u   dusk
 *   evening       20-22    ev     6   e   evng
 *
 *   yyyy mm dd hh mm ss shft w wy doy
 *   2245.07.04.12.00.00.3/oo.5.26.185
 *
 *   year mo dy hr mi se w wy doy shift-
 *
 *   ú'2245.07.04.12.00.00.5.26.185.3/noon    2245 jul 07 12:00:00 th, 26woy
 *
 *   123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-
 *   2245.07.04.5.12.00.00.3.26.185 § 2245 jul 07 (th) 12:00 (noon), 26woy, 185doy §
 *
 *   2245.07.04.12.00.00.5.26.185.3o
 *   45.07.04.12.00.00.5.26.185
 *
 */

char         /*-> format times into strings ---------------[ petal  [ 2f---- ]*/
yconv_4time          (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;               /* return code for errors    */
   int         x_len       =    0;
   int         x_int       =    0;
   char        x_final     [200] = "";
   int         i           =    0;
   long        x_now       = 0;
   tTIME      *x_time      = NULL;
   char        x_hrs       =    0;
   char        x_min       =    0;
   char        x_shift     =    0;
   char        t           [LEN_TERSE] = "";
   char       *x_shifts    = "gdmoauei";
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_senter  (__FUNCTION__);
   /*---(defence)------------------------*/
   DEBUG_YCONV   yLOG_spoint  (r_out);
   --rce;  if (r_out == NULL) {
      DEBUG_YCONV   yLOG_snote   ("r_out null");
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   ystrlcpy (r_out, YSTR_EMPTY, a_wid);
   DEBUG_YCONV   yLOG_schar   (a_fmt);
   --rce;  if (strchr ("tTdD", a_fmt) == NULL) {
      yconv__error (a_wid, "#p/fmt", r_out);
      DEBUG_YCONV   yLOG_snote   ("format invalid");
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_sint    (a_double);
   --rce;  if (a_double < 0) {
      yconv__error (a_wid, "#p/neg", r_out);
      DEBUG_YCONV   yLOG_snote   ("epoch number negative");
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(handle time/date formats)-------*/
   x_now  = (long) a_double;
   x_time = localtime (&x_now);
   switch (a_fmt) {
   case 'd': strftime (x_final, 50, "%Y-%b-%d", x_time);
             x_final [5] = tolower (x_final [5]);
             break;
   case 't': strftime (x_final, 50, "%H:%M", x_time);
             break;
   case 'D': strftime (x_final, 50, "%Y-%b-%d %H:%M", x_time);
             x_final [5] = tolower (x_final [5]);
             break;
   case 'T': strftime (x_final, 50, "%Y.%m.%d.%H.%M.%S.%u.%W.%j", x_time);
             sprintf (t, "%-2.2s", x_final + 11);
             x_hrs = atoi (t);
             sprintf (t, "%-2.2s", x_final + 14);
             x_min = atoi (t);
             switch (x_hrs) {
             case 23 : case  0 :
                x_shift = 7;  break;
             case  1 :
                if (x_min < 30) x_shift = 7;  else x_shift = 0;  break;
             case  2 : case  3 :
                x_shift = 0;  break;
             case  4 :
                if (x_min < 30) x_shift = 0;  else x_shift = 1;  break;
             case  5 : case  6 :
                x_shift = 1;  break;
             case  7 :
                if (x_min < 30) x_shift = 1;  else x_shift = 2;  break;
             case  8 : case  9 :
                x_shift = 2;  break;
             case 10 :
                if (x_min < 30) x_shift = 2;  else x_shift = 3;  break;
             case 11 : case 12 :
                x_shift = 3;  break;
             case 13 :
                if (x_min < 30) x_shift = 3;  else x_shift = 4;  break;
             case 14 : case 15 :
                x_shift = 4;  break;
             case 16 :
                if (x_min < 30) x_shift = 4;  else x_shift = 5;  break;
             case 17 : case 18 :
                x_shift = 5;  break;
             case 19 :
                if (x_min < 30) x_shift = 5;  else x_shift = 6;  break;
             case 20 : case 21 :
                x_shift = 6;  break;
             case 22 :
                if (x_min < 30) x_shift = 6;  else x_shift = 7;  break;
             }
             sprintf (t, ".%d%c", x_shift, x_shifts [x_shift]);
             strcat  (x_final, t);
             break;

   }
   /*---(create)---------------*/
   x_len = strlen (x_final);
   DEBUG_YCONV   yLOG_sint    (a_wid);
   DEBUG_YCONV   yLOG_sint    (x_len);
   --rce;  if (x_len > a_wid) {
      yconv__error (a_wid, "#p/max", r_out);
      DEBUG_YCONV   yLOG_snote   ("too long");
      DEBUG_YCONV   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   ystrlcpy  (r_out, x_final, a_wid);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_sexit   (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                  convert number to string                    ----===*/
/*====================------------------------------------====================*/
static void      o___4REALS__________________o (void) {;}

char
yconv__4divide            (double a_source, char a_wid, char a_cnt, char a_uom, char *r_sign, llong *r_int, llong *r_dec, llong *r_exp, char r_unit [LEN_SHORT], char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_sign      =    1;
   double      x_scaled    =  0.0;             /* scaled version                 */
   char        x_unit      [LEN_SHORT] = "";
   int         i           =    0;
   llong       x_pow       =    1;             /* exponent to round off          */
   double      x_round     =  0.0;             /* rounded off value              */
   llong       x_int       =    0;             /* integer part                   */
   llong       x_dec       =    0;             /* fractional part                */
   llong       x_exp       =    0;             /* exponent part                  */
   /*---(default)------------------------*/
   if (r_sign  != NULL)  *r_sign = 0;
   if (r_int   != NULL)  *r_int  = 0;
   if (r_dec   != NULL)  *r_dec  = 0;
   if (r_exp   != NULL)  *r_exp  = 0;
   if (r_unit  != NULL)  strcpy (r_unit, "");
   if (r_out   != NULL)  strcpy (r_out , "");
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(set sign)-----------------------*/
   DEBUG_YCONV   yLOG_double  ("a_source"  , a_source);
   if (a_source < 0.0)    x_sign  = -1;
   DEBUG_YCONV   yLOG_value   ("x_sign"    , x_sign);
   /*---(scale full number)--------------*/
   DEBUG_YCONV   yLOG_char    ("a_uom"     , a_uom);
   --rce;  if (a_cnt < 0 || a_cnt > 9) {
      DEBUG_YCONV   yLOG_note    ("a_cnt out of range (0-9)");
      if (r_out != NULL)  yconv__error (a_wid, "#p/dec", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_scaled = a_source;
   rc = yconv_4uom (a_uom, &x_scaled);
   DEBUG_YCONV   yLOG_value   ("units"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_note    ("a_uom not understood");
      if (r_out != NULL)  yconv__error (a_wid, "#p/uom", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save unit)----------------------*/
   if      (a_uom == '?')   strcpy  (x_unit, "");
   else if (a_uom == '.')   sprintf (x_unit, "%c", G_CHAR_BIGDOT);
   else                     sprintf (x_unit, "%c", a_uom);
   DEBUG_YCONV   yLOG_info    ("x_unit"    , x_unit);
   /*---(parse out)----------------------*/
   for (i = 0; i < a_cnt; ++i)  x_pow *= 10;
   DEBUG_YCONV   yLOG_llong   ("x_pow"     , x_pow);
   x_round  = round (x_scaled * x_sign * x_pow);
   DEBUG_YCONV   yLOG_double  ("x_round"   , x_round);
   x_int    = x_round / x_pow;
   DEBUG_YCONV   yLOG_llong   ("x_int"     , x_int);
   x_dec    = x_round - (x_int * x_pow);
   DEBUG_YCONV   yLOG_llong   ("x_dec"     , x_dec);
   /*---(save-back)----------------------*/
   if (r_sign  != NULL)  *r_sign = x_sign;
   if (r_int   != NULL)  *r_int  = x_int;
   if (r_dec   != NULL)  *r_dec  = x_dec;
   if (r_exp   != NULL)  *r_exp  = x_exp;
   if (r_unit  != NULL)  strcpy (r_unit, x_unit);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yconv_4float             (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char a_uom, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_fmt       =  '-';
   char        x_cnt       =    0;
   char        x_scnt      =    0;
   double      x_source    =  0.0;
   char        x_sign      =    0;
   llong       x_int       =    0;             /* integer part                   */
   llong       x_dec       =    0;             /* fractional part                */
   char        x_unit      [LEN_SHORT] = "";
   char        x_left      [LEN_TITLE] = "";
   char        x_right     [LEN_TITLE] = "";
   char        x_final     [LEN_TITLE] = "";
   int         i           =    0;
   int         l           =    0;
   char        x_sigs      =    0;
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yconv__4defense  (TYPE_FLOAT , a_ullong, a_double, a_wid, a_fmt, a_cnt, a_uom, &x_fmt, &x_cnt, NULL    , r_out);
   DEBUG_YCONV   yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_char    ("a_fmt"     , a_fmt);
   /*---(prepare)------------------------*/
   if (a_ullong > 0)  x_source = (double)  a_ullong;
   else               x_source = a_double;
   DEBUG_YCONV   yLOG_double  ("x_source"  , x_source);
   /*---(temporary count)----------------*/
   if (strchr ("iI", a_fmt) != NULL)  x_scnt  = 0;
   else                               x_scnt  = x_cnt;
   DEBUG_YCONV   yLOG_value   ("x_scnt"    , x_scnt);
   /*---(divide)-------------------------*/
   DEBUG_YCONV   yLOG_char    ("a_uom"    , a_uom);
   rc = yconv__4divide (x_source, a_wid, x_scnt, a_uom, &x_sign, &x_int, &x_dec, NULL, x_unit, r_out);
   DEBUG_YCONV   yLOG_value   ("divide"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prefix)-------------------------*/
   if (a_fmt == '$')  ystrlcpy (x_final, "$", LEN_TITLE);
   DEBUG_YCONV   yLOG_info    ("pre-prefix", x_final);
   /*---(pre-sign)-----------------------*/
   if (x_sign < 0) {
      if      (strchr ("iIfFsp", a_fmt) != NULL)  ystrlcat (x_final, "-", LEN_TITLE);
      else if (strchr ("a"     , a_fmt) != NULL)  ystrlcat (x_final, "(", LEN_TITLE);
   } else {
      if      (strchr ("s"     , a_fmt) != NULL)  ystrlcat (x_final, "+", LEN_TITLE);
   }
   DEBUG_YCONV   yLOG_info    ("pre-sign"  , x_final);
   /*---(create left/integer)------------*/
   sprintf (x_left , "%lld", x_int);
   x_sigs += strlen (x_left);
   DEBUG_YCONV   yLOG_value   ("x_sigs"    , x_sigs);
   if  (strchr ("if", a_fmt) == NULL)  yconv__space_ints (3, ',' , x_left);
   ystrlcat (x_final, x_left, LEN_TITLE);
   DEBUG_YCONV   yLOG_info    ("left"      , x_final);
   /*---(add decimal)--------------------*/
   if (strchr ("iI" , a_fmt) == NULL && x_cnt > 0) {
      if (strchr ("cC" , a_fmt) != NULL)  ystrlcat (x_final, "", LEN_TITLE);
      else                                ystrlcat (x_final, ".", LEN_TITLE);
      DEBUG_YCONV   yLOG_info    ("decimal"   , x_final);
   }
   /*---(create right/decimals)----------*/
   DEBUG_YCONV   yLOG_value   ("x_cnt"    , x_cnt);
   if (strchr ("iI" , a_fmt) == NULL && x_cnt > 0) {
      sprintf (x_right, "%lld", x_dec);
      x_sigs += strlen (x_right);
      l      = strlen (x_right);
      for (i = l - 1; i > 0; --i) {
         if (strchr (YSTR_NUMBER, x_right [i]) != NULL)  break;
         --x_sigs;
      }
      if  (strchr ("if", a_fmt) == NULL)  yconv__space_decs (3, '\'', x_right);
      ystrlcat (x_final, x_right, LEN_TITLE);
      DEBUG_YCONV   yLOG_info    ("right"     , x_final);
   }
   /*---(check on sigs)------------------*/
   DEBUG_YCONV   yLOG_value   ("x_sigs"    , x_sigs);
   --rce;  if (x_sigs > 15) {
      DEBUG_YCONV   yLOG_note    ("double overflow");
      if (r_out != NULL)  yconv__error (a_wid, "#p/ovr", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(units)--------------------------*/
   ystrlcat (x_final, x_unit, LEN_TITLE);
   DEBUG_YCONV   yLOG_info    ("units"     , x_final);
   /*---(post-sign)----------------------*/
   if (x_sign < 0) {
      if      (strchr ("a$" , a_fmt) != NULL)  ystrlcat (x_final, ")" , LEN_TITLE);
      else if (strchr ("c#" , a_fmt) != NULL)  ystrlcat (x_final, "·-", LEN_TITLE);
   } else {
      if      (strchr ("a$" , a_fmt) != NULL)  ystrlcat (x_final, "·" , LEN_TITLE);
      else if (strchr ("c#" , a_fmt) != NULL)  ystrlcat (x_final, "·+", LEN_TITLE);
   }
   if      (a_fmt == 'p') ystrlcat (x_final, ")", LEN_TITLE);
   DEBUG_YCONV   yLOG_info    ("post-sign" , x_final);
   /*---(integer suffix padding)---------*/
   if (strchr ("iI" , a_fmt) != NULL) {
      DEBUG_YCONV   yLOG_value   ("x_cnt"     , x_cnt);
      for (i = 0; i <  x_cnt; ++i)    ystrlcat (x_final, "·", LEN_TITLE);
      if (                x_cnt > 0)  ystrlcat (x_final, "·", LEN_TITLE); /* for decimal point */
      if (a_fmt == 'I' && x_cnt > 3)  ystrlcat (x_final, "·", LEN_TITLE);
      if (a_fmt == 'I' && x_cnt > 6)  ystrlcat (x_final, "·", LEN_TITLE);
      DEBUG_YCONV   yLOG_info    ("padded"    , x_final);
   }
   /*---(save-back)----------------------*/
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   if (r_out  != NULL)  ystrlcpy (r_out, x_final, LEN_TITLE);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

char  yconv_4comma   (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char a_uom, char r_out [LEN_TITLE])  { return yconv_4float (a_ullong, a_double, a_wid, a_fmt, a_cnt, a_uom, r_out); }

char
yconv_4sci           (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_fmt       =  '-';
   char        x_cnt       =    0;
   double      x_source    =  0.0;
   char        x_sign      =    1;
   int         x_len       =    0;
   char        x_temp      [LEN_TITLE] = "";
   char        x_decs      [LEN_TITLE] = "";
   char       *f           = NULL;
   char       *e           = NULL;
   char        x_suffix    [LEN_TITLE] = "";
   char        x_final     [LEN_TITLE] = "";
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yconv__4defense  (TYPE_SCI   , a_ullong, a_double, a_wid, a_fmt, a_cnt, '?'  , &x_fmt, &x_cnt, NULL    , r_out);
   DEBUG_YCONV   yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_char    ("a_fmt"     , a_fmt);
   /*---(prepare)------------------------*/
   if (a_ullong > 0)  x_source = (double)  a_ullong;
   else               x_source = a_double;
   DEBUG_YCONV   yLOG_double  ("x_source"  , x_source);
   if (x_source < 0.0)  x_sign = -1;
   else                 x_sign = +1;
   DEBUG_YCONV   yLOG_value   ("x_sign"    , x_sign);
   /*---(prepare)---------------------*/
   strcpy  (x_final, "");
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   /*---(start with the sign)---------*/
   if (x_sign < 0)          strcpy (x_final, "-");
   else if (a_fmt == 'E')   strcpy (x_final, "+");
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   /*---(add number and decimal)------*/
   DEBUG_YCONV   yLOG_value   ("x_cnt"     , x_cnt);
   sprintf (x_temp, "%.*e", x_cnt, x_source * x_sign);
   DEBUG_YCONV   yLOG_info    ("x_temp"    , x_temp);
   if (x_cnt == 0) {  strncat (x_final, x_temp, 1);  f = NULL;       }
   else            {  strncat (x_final, x_temp, 2);  f = x_temp + 2; }
   DEBUG_YCONV   yLOG_info    ("f"         , f);
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   /*---(save exponent/suffix)--------*/
   e = strchr (x_temp, 'e');
   DEBUG_YCONV   yLOG_info    ("e"         , e);
   if (a_fmt == 'E')  sprintf (x_suffix, "Ë%s", e + 1);
   else               sprintf (x_suffix, "Ë%d", atoi (e + 1));
   e [0] = '\0';
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   /*---(parse decimals)--------------*/
   if (f != NULL) {
      strcpy  (x_decs, f);
      yconv__space_decs (3, '\'', x_decs);
      strcat  (x_final, x_decs);
      DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   }
   /*---(contat)----------------------*/
   strcat  (x_final, x_suffix);
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   /*---(create)---------------*/
   x_len = strlen (x_final);
   DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   DEBUG_YCONV   yLOG_value   ("a_wid"     , a_wid);
   --rce;  if (x_len > a_wid) {
      yconv__error (a_wid, "#p/max", r_out);
      DEBUG_YCONV   yLOG_note    ("TOO LONG");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(change marker)--------*/
   /*> ystrldchg (x_final, 'e', 'Ë', a_wid);                                          <*/
   /*> ystrldchg (x_final, 'E', 'Ë', a_wid);                                          <*/
   /*> DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);                            <*/
   /*---(save-back)------------*/
   ystrlcpy  (r_out, x_final, a_wid);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}




/*====================------------------------------------====================*/
/*===----                    number to string driver                   ----===*/
/*====================------------------------------------====================*/
static void      o___4DRIVER_________________o (void) {;}

char
yconv_4main          (ullong a_ullong, double a_double, char a_wid, char a_fmt, char a_cnt, char a_uom, char r_out [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_type      =  '-';
   char        x_fmt       =  '-';
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yconv_all_valid ('*', a_wid, '?', a_fmt, a_cnt, a_uom, '?', '?', '?', r_out, &x_type, &x_fmt, NULL, NULL, NULL, NULL, NULL, NULL);
   DEBUG_YCONV   yLOG_value   ("all_valid" , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_char    ("x_type"    , x_type);
   DEBUG_YCONV   yLOG_char    ("x_fmt"     , x_fmt);
   /*---(call handler)-------------------*/
   --rce;  switch (x_type) {
   case 'y' :
      DEBUG_YCONV   yLOG_note    ("selected boolean");
      rc = yconv_4bool   (a_ullong, a_double, a_wid, x_fmt, a_cnt, r_out);
      break;
   case 'b' :
      DEBUG_YCONV   yLOG_note    ("selected binary");
      rc = yconv_4bin    (a_ullong, a_double, a_wid, x_fmt, a_cnt, r_out);
      break;
   case 'o' :
      DEBUG_YCONV   yLOG_note    ("selected octal");
      rc = yconv_4oct    (a_ullong, a_double, a_wid, x_fmt, a_cnt, r_out);
      break;
   case 'u' :
      DEBUG_YCONV   yLOG_note    ("selected ullong");
      rc = yconv_4ullong (a_ullong, a_double, a_wid, x_fmt, a_cnt, r_out);
      break;
   case 'x' :
      DEBUG_YCONV   yLOG_note    ("selected hexadecimal");
      rc = yconv_4hex    (a_ullong, a_double, a_wid, x_fmt, a_cnt, r_out);
      break;
   case 'z' :
      DEBUG_YCONV   yLOG_note    ("selected base64/mongo");
      rc = yconv_4mongo  (a_ullong, a_double, a_wid, x_fmt, a_cnt, r_out);
      break;
   case 'r' :
      DEBUG_YCONV   yLOG_note    ("selected roman numerals");
      rc = yconv_4roman  (a_ullong, a_double, a_wid, x_fmt, a_cnt, r_out);
      break;
   case 't' :
      DEBUG_YCONV   yLOG_note    ("selected time/date");
      rc = yconv_4time   (a_ullong, a_double, a_wid, x_fmt, a_cnt, r_out);
      break;
   case 'f' :
      DEBUG_YCONV   yLOG_note    ("selected float");
      rc = yconv_4float  (a_ullong, a_double, a_wid, x_fmt, a_cnt, a_uom, r_out);
      break;
   case 'e' :
      DEBUG_YCONV   yLOG_note    ("selected scientific notation");
      rc = yconv_4sci    (a_ullong, a_double, a_wid, x_fmt, a_cnt, r_out);
      break;
   default :
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_value   ("rc"        , rc);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return rc;
}

/*>                                                                                    <* 
 *>    uchar       d_algn;       /+ alignment code                                +/   <* 
 *>    uchar       d_form;       /+ formatting/filler style                       +/   <* 
 *>    uchar       d_decs;       /+ number of decimals to be shown                +/   <* 
 *>    uchar       d_unit;       /+ units for conversion                          +/   <* 
 *>    uchar       d_fill;       /+ filler for empty spaces                       +/   <* 
 *>    uchar       d_zero;       /+ empty/zero replacement                        +/   <* 
 *>    uchar       d_sigs;       /+ significant digits                            +/   <* 
 *>                                                                                    <*/

/* d_zero
 * case 'U'  : a_abbr = '-';  break;
 * case 'q'  : a_abbr = '?';  break;
 * case '-'  : a_abbr = '-';  break;
 * case '´'  : a_abbr = '´';  break;
 *
 *  zero should handle both zero and negative display
 *
 *  -  all normal
 *  z  show zero as '´', in all number formats
 *  n  show negative as '<'
 *  b  both neg and zer are replaces with symbols
 *
 */

char
yconv_4fullsome         (ullong a_ullong, double a_double, char a_wid, char a_ali, char a_fmt, char a_cnt, char a_uom, char a_fil, char a_clr, char a_sig, char r_out [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_out       [LEN_HUND]  = "";
   char        x_zer       =  '-';
   char        x_neg       =  '-';
   char        x_done      =  '-';
   char        x_sig       =    0;
   char        x_final     [LEN_HUND]  = "";
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_out   != NULL)  strcpy (r_out, "");
   /*---(handle zero/neg)----------------*/
   rc = yconv_clear_valid (a_clr, &x_zer, &x_neg);
   DEBUG_YCONV   yLOG_value   ("clear"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_char    ("x_zer"     , x_zer);
   if (x_zer != '-' && (a_ullong == 0 && a_double == 0.0))  {  strcpy (x_out, "´");  x_done = 'y';  }
   DEBUG_YCONV   yLOG_char    ("x_neg"     , x_neg);
   if (x_neg != '-' &&                   a_double <  0.0)   {  strcpy (x_out, "<");  x_done = 'y';  }
   /*---(main)---------------------------*/
   DEBUG_YCONV   yLOG_char    ("x_done"    , x_done);
   --rce;  if (x_done != 'y') {
      DEBUG_YCONV   yLOG_note    ("run the 4main driver");
      rc = yconv_4main     (a_ullong, a_double, a_wid, a_fmt, a_cnt, a_uom, x_out);
      DEBUG_YCONV   yLOG_value   ("4main"     , rc);
      if (rc < 0) {
         if (r_out   != NULL)  ystrlcpy (r_out, x_out, LEN_HUND);
         DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   DEBUG_YCONV   yLOG_info    ("x_out"     , x_out);
   /*---(sigs)---------------------------*/
   --rce;  if (x_done != 'y') {
      DEBUG_YCONV   yLOG_note    ("handle significant digits");
      rc = yconv_sigs_valid (a_sig, &x_sig);
      DEBUG_YCONV   yLOG_value   ("sigs"      , rc);
      if (rc < 0) {
         DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_YCONV   yLOG_value   ("x_sig"     , x_sig);
      yconv_sigs  (YSTR_NUMBER,  ",':á" , a_wid, x_sig, '€', x_out);
      DEBUG_YCONV   yLOG_value   ("4sigs"     , rc);
      if (rc < 0) {
         DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_YCONV   yLOG_info    ("x_out"     , x_out);
   }
   /*---(pad)----------------------------*/
   rc = yconv_pad   (x_out, a_wid, a_ali, a_fil, x_final);
   DEBUG_YCONV   yLOG_value   ("pad"       , rc);
   --rce;  if (rc < 0) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   /*---(save-back)----------------------*/
   if (r_out   != NULL)  ystrlcpy (r_out, x_final, LEN_HUND);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}


char*
yconv_4quick             (double a_double, char a_wid, char a_ali, char a_fmt, char a_cnt, char a_uom, char a_fil, char a_clr, char a_neg)
{
   char        rc          =    0;
   char        t           [LEN_HUND]  = "";
   static char x_print     [LEN_HUND]  = "";
   if      (a_clr != ' ' && a_double == 0.0)  sprintf (t, "%c", a_clr);
   else if (a_neg != ' ' && a_double <  0.0)  sprintf (t, "%c", a_neg);
   else    rc = yconv_4main (0, a_double, a_wid, a_fmt, a_cnt, a_uom, t);
   rc = ystrlpad   (t, x_print, a_fil, a_ali, a_wid);
   return x_print;
}




