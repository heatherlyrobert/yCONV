/*============================[[    beg-code    ]]============================*/
/*∑∑∑∑∑∑∑∑¥ ¥∑∑∑∑∑∑∑∑∑∑∑∑∑headers∑¥ ¥∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑*/
#include    "yCONV.h"
#include    "yCONV_priv.h"
/*∑∑∑∑∑∑∑∑¥ ¥∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑¥ ¥∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑∑*/



/*===[[ BEG GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/
/*¥¥∑∑∑∑∑∑∑∑∑1∑∑∑∑∑∑∑∑∑2∑∑∑∑∑∑∑∑∑3∑∑∑∑∑∑∑∑∑4∑∑∑∑∑∑∑∑∑5∑∑∑∑∑∑∑∑∑6∑∑∑∑∑∑∑∑∑7∑∑∑∑∑∑∑∑∑8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2026 robert.s.heatherly at balsashrike at gmail dot com"

#define  P_LICENSE     \
   "the only place you could have gotten this code is my github, my website,¶"   \
   "or illegal sharing. given that, you should be aware that this is GPL licensed."

#define  P_COPYLEFT    \
   "the GPL COPYLEFT REQUIREMENT means any modifications or derivative works¶"   \
   "must be released under the same GPL license, i.e, must be free and open."

#define  P_INCLUDE     \
   "the GPL DOCUMENTATION REQUIREMENT means that you must include the original¶" \
   "copyright notice and the full licence text with any resulting anything."

#define  P_AS_IS       \
   "the GPL NO WARRANTY CLAUSE means the software is provided without any¶"      \
   "warranty and the author cannot be held liable for damages."

#define  P_THEFT    \
   "if you knowingly violate the spirit of these ideas, i suspect you might¶"    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*¥¥∑∑∑∑∑∑∑∑∑1∑∑∑∑∑∑∑∑∑2∑∑∑∑∑∑∑∑∑3∑∑∑∑∑∑∑∑∑4∑∑∑∑∑∑∑∑∑5∑∑∑∑∑∑∑∑∑6∑∑∑∑∑∑∑∑∑7∑∑∑∑∑∑∑∑∑8  */
/*===[[ END GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/



char
yconv_display           (char a_text [LEN_RECD], char a_fmt, char a_fil, int a_max, char r_out [LEN_RECD])
{
   char        rce         =  -10;
   int         l           =    0;
   char        x_out       [LEN_RECD]  = "";
   if (a_text == NULL) {
      snprintf (x_out, a_max + 1, "%s%s", "(null)", YSTR_EDOTS);
   } else if (a_text [0] == '\0') {
      snprintf (x_out, a_max + 1, "%s%s", "¥", YSTR_EDOTS);
   } else {
      l = strlen (a_text);
      snprintf (x_out, a_max + 1, "%s%s", a_text, YSTR_EDOTS);
   }
   ystrldchg (x_out, ' ', '∑', a_max);
   if (l >= a_max)  x_out [a_max - 1] = '>';
   if (r_out != NULL)  strcpy (r_out, x_out);
   return 0;
}

char*
ystrldisp                (char a_txt [LEN_HUND], char a_len, char a_out [LEN_ANY], char a_max)
{
   char        rce         =  -10;
   int         l           =    0;
   --rce;  if (a_out == NULL) {
      return rce;
   }
   --rce;  if (a_txt == NULL) {
      snprintf (a_out, a_max, "(a_out)");
      return rce;
   }
   l = strlen (a_txt);
   if (a_len <= 9) {
      if (l <= a_len)    snprintf  (a_out, a_max, "%1dÂ%.*sÊ", l, a_len, a_txt);
      else               snprintf  (a_out, a_max, "+Â%.*s>"  ,    a_len, a_txt);
   }
   else if (a_len <= 99) {
      if (l <= a_len)    snprintf  (a_out, a_max, "%2dÂ%.*sÊ", l, a_len, a_txt);
      else               snprintf  (a_out, a_max, "++Â%.*s>" ,    a_len, a_txt);
   }
   else {
      strcpy   (a_out, "(too big)");
   }
   return 0;
}

char
yconv_pad               (char a_src [LEN_ANY], char a_wid, char a_ali, char a_fil, char r_out [LEN_ANY])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         x_len       =    0;
   char        x_temp      [200] = "";
   char        x_final     [200] = "";
   char       *x_fore      = YSTR_EMPTY;
   char       *x_back      = YSTR_EMPTY;
   int         i           =    0;
   int         x_npre      =    0;              /* number of prefix fills     */
   char       *x_opre      = NULL;              /* number of prefix fills     */
   int         x_nsuf      =    0;              /* number of suffix fills     */
   char       *x_osuf      = NULL;
   int         x_off       =    0;              /* position of content beg    */
   int         x_adj       =    0;              /* adjusted width             */
   int         x_width     =    0;
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_out  != NULL)   strcpy (r_out, "");
   /*---(defence)------------------------*/
   DEBUG_YCONV   yLOG_point   ("r_out"     , r_out);
   --rce;  if (r_out == NULL) {
      DEBUG_YCONV   yLOG_note    ("r_out null");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_value   ("a_wid"     , a_wid);
   --rce;  if (a_wid < 1) {
      DEBUG_YCONV   yLOG_note    ("a_wid too small");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_point   ("a_src"     , a_src);
   --rce;  if (a_src == NULL) {
      yconv__error (a_wid, "#p/src", r_out);
      DEBUG_YCONV   yLOG_note    ("a_src null");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_info    ("a_src"     , a_src);
   DEBUG_YCONV   yLOG_char    ("a_fil"     , a_fil);
   rce;  if (yconv_filler_valid (a_fil) < 0) {
      yconv__error (a_wid, "#p/fil", r_out);
      DEBUG_YCONV   yLOG_note    ("a_fil illegal");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_char    ("a_ali"     , a_ali);
   --rce;  if (yconv_align_valid (a_ali) < 0) {
      yconv__error (a_wid, "#p/ali", r_out);
      DEBUG_YCONV   yLOG_note    ("a_ali illegal");
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(create blank)-------------------*/
   ystrlcpy (r_out, YSTR_EMPTY, a_wid);
   /*---(prepare)------------------------*/
   if (a_ali == '?')  a_ali = '<';
   x_len  = strlen (a_src);
   DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   /*---(shortcut for exact size)--------*/
   if (x_len == a_wid) {
      DEBUG_YCONV   yLOG_note    ("x_len == a_wid, just copy");
      sprintf (r_out, "%-*.*s", a_wid, a_wid, a_src);
      yLOG_info    ("r_out"     , r_out);
      DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(shortcut for too long)----------*/
   if (x_len >  a_wid) {
      DEBUG_YCONV   yLOG_note    ("x_len > a_wid, must truncate");
      switch (a_ali) {
      case '<' : case '[' : case '{' : case ':' : default :
         DEBUG_YCONV   yLOG_note    ("right side trunc");
         x_adj  = a_wid - 1;
         x_off  = 0;
         sprintf (r_out, "%-*.*s>", x_adj, x_adj, a_src + x_off);
         break;
      case '|' : case '^' :
         DEBUG_YCONV   yLOG_note    ("both side trunc");
         x_adj  = a_wid - 2;
         x_off  = x_len - a_wid - ((x_len - a_wid) / 2) + 1;
         sprintf (r_out, "<%-*.*s>", x_adj, x_adj, a_src + x_off);
         break;
      case '>' : case ']' : case '}' : case '\'' :
         DEBUG_YCONV   yLOG_note    ("left side trunc");
         x_adj  = a_wid - 1;
         x_off  = x_len - a_wid + 1;
         sprintf (r_out, "<%-*.*s", x_adj, x_adj, a_src + x_off);
         break;
      }
      DEBUG_YCONV   yLOG_info    ("r_out"     , r_out);
      DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(set filler)---------------------*/
   switch (a_fil) {
   case '?' : x_fore = x_back = YSTR_EMPTY;                  break;
   case '!' : x_fore = x_back = YSTR_EMPTY;                  break;
   case '.' : x_fore = x_back = YSTR_EDOTS;                  break;
   case '-' : x_fore = x_back = YSTR_DASH;                   break;
   case '=' : x_fore = x_back = YSTR_EQUAL;                  break;
   case '_' : x_fore = x_back = YSTR_UNDER;                  break;
   case '/' : x_fore = x_back = YSTR_WARNING;                break;
   default  : x_fore = x_back = YSTR_EMPTY;                  break;
   }
   DEBUG_YCONV   yLOG_info    ("x_fore"    , x_fore);
   DEBUG_YCONV   yLOG_info    ("x_back"    , x_back);
   /*---(fix formats)--------------------*/
   if (x_len + 2 > a_wid) {
      DEBUG_YCONV   yLOG_note    ("x_len close to a_wid, check align codes");
      switch (a_ali) {
      case '[' : case '{' : case '(' : case 'á' :    a_ali = '<';  break;
      case ']' : case '}' : case ')' : case 'Ü' :    a_ali = '>';  break;
      case '^' : case 'Å' :                          a_ali = '|';  break;
      }
   }
   DEBUG_YCONV   yLOG_char    ("a_ali"     , a_ali);
   /*---(handle bracketed)---------------*/
   switch (a_ali) {
   case '(' : case ')' : case '\'' :
      sprintf (x_temp, "[ %s ]"   , a_src);
      break;
   case '{' :
      sprintf (x_temp, "%2.2s %s ", x_fore, a_src);
      break;
   case '<' :
      sprintf (x_temp, "%s "      , a_src);
      break;
   case '|' : case '^' : case '[' : case ']' :
      sprintf (x_temp, " %s "     , a_src);
      break;
   case '>' :
      sprintf (x_temp, " %s"      , a_src);
      break;
   case '}' :
      sprintf (x_temp, " %s %2.2s", a_src, x_back);
      break;
   case ':' :
      sprintf (x_temp, " %s :"    , a_src);
      break;
   case 'á' : case 'Å' : case 'Ü' :
      strcpy  (x_temp, a_src);
      break;
   }
   DEBUG_YCONV   yLOG_info    ("x_temp"    , x_temp);
   x_len = strlen (x_temp);
   DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   /*---(figure fill spaces)-------------*/
   switch (a_ali) {
   case '<' : case '[' : case '{' : case '(' : case 'á' :
      if (a_ali == '[')  ++x_len;
      x_nsuf = a_wid - x_len;
      x_osuf = x_back + x_len;
      if (a_ali == '[')  --x_nsuf;
      /*> if (a_ali == '{')  { x_npre  = 2; x_nsuf -= 2;  x_opre = x_fore + 1; x_osuf += 2; }   <*/
      break;
   case '|' : case '^' : case 'Å' : case '\'' :
      if (a_ali == '^')  x_len += 2;
      x_nsuf = (a_wid - x_len) / 2;
      x_npre = a_wid - x_len - x_nsuf;
      x_osuf = x_back + x_len + x_npre;
      x_opre = x_fore;
      if (a_ali == '^')  { ++x_osuf; ++x_opre; }
      break;
   case '>' : case ']' : case '}' : case ')' : case 'Ü' : case ':' :
      if (a_ali == ']')  ++x_len;
      x_npre = a_wid - x_len;
      x_opre = x_fore;
      if (a_ali == ']')  { --x_npre; ++x_opre; }
      /*> if (a_ali == '}')  { x_npre -= 2; ++x_opre;  x_nsuf  = 2; x_osuf = x_back + x_len + 3; }   <*/
      break;
   }
   DEBUG_YCONV   yLOG_complex ("sizing"    , "%c  %4d %4d %4d", a_ali, x_npre, x_len, x_nsuf);
   /*---(create)-------------------------*/
   switch (a_ali) {
   case '<' : case '(' :  case '{' :  case 'á' :
      DEBUG_YCONV   yLOG_note    ("create a lefty");
      sprintf (x_final, "%s%.*s"      , x_temp, x_nsuf, x_osuf);
      break;
   case '|' : case '\'' : case 'Å' :
      DEBUG_YCONV   yLOG_note    ("create a centery");
      sprintf (x_final, "%.*s%s%.*s"  , x_npre, x_fore, x_temp, x_nsuf, x_osuf);
      break;
   case '>' : case ')' : case '}' : case 'Ü' : case ':' :
      DEBUG_YCONV   yLOG_note    ("create a righty");
      sprintf (x_final, "%.*s%s"      , x_npre, x_fore, x_temp);
      break;
   case '[' :
      DEBUG_YCONV   yLOG_note    ("create a bracketed lefty");
      sprintf (x_final, "[%s%.*s]"    , x_temp, x_nsuf, x_osuf);
      break;
   case '^' :
      DEBUG_YCONV   yLOG_note    ("create a bracketed centery");
      sprintf (x_final, "[%.*s%s%.*s]", x_npre, x_opre, x_temp, x_nsuf, x_osuf);
      break;
   case ']' :
      DEBUG_YCONV   yLOG_note    ("create a bracketed righty");
      sprintf (x_final, "[%.*s%s]"    , x_npre, x_opre, x_temp);
      break;
   }
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   /*---(check length)-------------------*/
   x_len = strlen (x_final);
   DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   --rce;  if (x_len > a_wid) {
      yconv__error (a_wid, "#p/pad", r_out);
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   ystrlcpy (r_out, x_final, a_wid + 1);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

char*
yconv_pad_direct        (char a_src [LEN_ANY], char a_wid, char a_ali, char a_fil)
{
   static char x_out       [LEN_ANY]   = "";
   yconv_pad (a_src, a_wid, a_ali, a_fil, x_out);
   return x_out;
}

char
yconv_padn              (int a_src, char a_wid, char a_ali, char a_fil, char r_out [LEN_ANY])
{
   return yconv_4fullsome (NULL, a_src, a_wid, a_ali, 'I', '0', '?', a_fil, 'z', '0', r_out);
}

char*
yconv_padn_direct       (char a_src [LEN_ANY], char a_wid, char a_ali, char a_fil)
{
   static char x_out       [LEN_ANY]   = "";
   yconv_padn (a_src, a_wid, a_ali, a_fil, x_out);
   return x_out;
}

char
yconv__space_ints        (char a_every, char a_char, char b_out [LEN_HUND])
{
   char        rce         =  -10;
   int         l           =    0;
   uchar       x_ch        =  '-';
   char        x_pos       =  '-';
   int         i           =    0;               /* iterator -- character     */
   char        c           =    0;
   char        x_mark      [LEN_SHORT] = "";
   /*---(prepare)------------------------*/
   --rce;  if (b_out    == NULL)  return rce;
   l = strlen (b_out);
   --rce;  if (l     <= 0)        return rce;
   x_ch  = a_char;
   --rce;  if (x_ch   < 32 )      return rce;
   --rce;  if (x_ch  == 127)      return rce;
   sprintf (x_mark, "%c", x_ch);
   /*---(walk)---------------------------*/
   for (i = (l - 1) / a_every; i > 0; --i) {
      /*---(open space)------------------*/
      x_pos = l - (i * a_every);
      ystrlins (x_pos, x_mark, LEN_HUND, b_out, &l);
      ++c;
      /*---(done)------------------------*/
   }
   return 0;
}

/*   bit?    Å≥≥≤≥å≤≥≥≥Å≤≥≥≤å≤≤≥≥Å≥≥≤≥å≤≥≥≥Å≥≥≤≥å≤≤≥≥Å≥≥≤≥å≤≥≥≥Å≤≥≥≤å≤≤≥≥Å≥≥≤≥å≤≥≥≥Å≥≤≥≥å≥≤≥≤Å */

char
yconv__space_decs        (char a_every, char a_char, char b_out [LEN_HUND])
{
   int         x_add       =    0;
   int         x_len       =    0;
   int         i           =    0;               /* iterator -- character     */
   /*---(defense)------------------------*/
   x_len = strlen (b_out);
   if (x_len <= a_every)    return 0;
   /*---(add padding)--------------------*/
   x_add = x_len % a_every;
   if (x_add > 0)  x_add = a_every - x_add;
   for (i = 0; i < x_add; ++i)   strcat (b_out, "0");
   yconv__space_ints     (a_every, a_char, b_out);
   x_len = strlen (b_out);
   for (i = 0; i < x_add; ++i)  b_out [--x_len] = '\0';
   return 0;
}

char
yconv_sigs              (char a_charset [LEN_HUND], char a_cover [LEN_LABEL], char a_wid, char a_sigs, char a_mask, char b_out [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         l           =    0;
   int         i           =    0;
   char        x_ch        =  '-';
   char        x_sigs      =    0;
   /*---(header)-------------------------*/
   DEBUG_YCONV   yLOG_enter   (__FUNCTION__);
   /*---(desfense)-----------------------*/
   DEBUG_YCONV   yLOG_point   ("a_charset" , a_charset);
   --rce;  if (a_charset == NULL) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_info    ("a_charset" , a_charset);
   DEBUG_YCONV   yLOG_point   ("a_cover"   , a_cover);
   --rce;  if (a_cover   == NULL) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_info    ("a_cover"   , a_cover);
   DEBUG_YCONV   yLOG_char    ("a_mask"    , a_mask);
   --rce;  if ((uchar) a_mask    <  32 || (uchar) a_mask    == 127) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_point   ("b_out"     , b_out);
   --rce;  if (b_out     == NULL ) {
      DEBUG_YCONV   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YCONV   yLOG_info    ("b_out"     , b_out);
   /*---(range limits)-------------------*/
   DEBUG_YCONV   yLOG_value   ("a_sigs"    , a_sigs);
   if (a_sigs <= 0)  a_sigs = 100;
   /*---(prepare)------------------------*/
   DEBUG_YCONV   yLOG_value   ("a_wid"     , a_wid);
   l = strlen (b_out);
   DEBUG_YCONV   yLOG_value   ("l"         , l);
   if (l > a_wid) {
      l = a_wid;
      DEBUG_YCONV   yLOG_value   ("l"         , l);
   }
   /*---(walk string)--------------------*/
   for (i = 0; i < l; ++i) {
      x_ch = b_out [i];
      DEBUG_YCONV   yLOG_char    ("x_ch"      , x_ch);
      /*---(actual sig)------------------*/
      if (strchr (a_charset, b_out [i]) != NULL) {
         if (x_sigs >= a_sigs) {
            DEBUG_YCONV   yLOG_note    ("found charset element, replace");
            b_out [i] = a_mask;
         } else {
            DEBUG_YCONV   yLOG_note    ("found charset element, continue");
         }
         ++x_sigs;
         continue;
      }
      /*---(cover/delimiters)------------*/
      if (strchr (a_cover  , b_out [i]) != NULL) {
         if (x_sigs >= a_sigs) {
            DEBUG_YCONV   yLOG_note    ("found a cover, replace");
            b_out [i] = a_mask;
         } else {
            DEBUG_YCONV   yLOG_note    ("found a cover, continue");
         }
         continue;
      }
   }
   DEBUG_YCONV   yLOG_value   ("x_sigs"    , x_sigs);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return x_sigs;
}



static void      o___END_OF_CODE_____________o (void) {;}
