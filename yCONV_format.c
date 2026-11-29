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
yconv_pad             (char a_src [LEN_ANY], char a_wid, char a_ali, char a_fil, char r_out [LEN_ANY])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;               /* return code for errors    */
   int         x_len       =    0;
   char        x_temp      [200] = "";
   char        x_final     [200] = "";
   char       *x_fore      = YSTR_EMPTY;
   char       *x_back      = YSTR_EMPTY;
   int         i           =    0;
   int         x_npre      =    0;              /* number of prefix fills     */
   int         x_nsuf      =    0;              /* number of suffix fills     */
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
   DEBUG_YCONV   yLOG_char    ("a_fil"     , a_ali);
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
   case '.' : x_fore = x_back = YSTR_EDOTS;                  break;
   case '-' : x_fore = x_back = YSTR_DASH;                   break;
   case '=' : x_fore = x_back = YSTR_EQUAL;                  break;
   case '_' : x_fore = x_back = YSTR_UNDER;                  break;
   case '!' : x_fore = x_back = YSTR_COND;                   break;
   case '+' : x_fore = x_back = YSTR_PLUS;                   break;
   case '@' : x_fore = x_back = YSTR_BIGDOT;                 break;
   case '~' : x_fore = x_back = YSTR_RULER;                  break;
   default  : x_fore = x_back = YSTR_EMPTY;                  break;
   }
   DEBUG_YCONV   yLOG_info    ("x_fore"    , x_fore);
   DEBUG_YCONV   yLOG_info    ("x_back"    , x_back);
   /*---(prefix/suffix)------------------*/
   sprintf (x_temp, "%s"     , a_src);
   switch (a_ali) {
   case '{' :
      if (x_len + 4 <= a_wid)  sprintf (x_temp, "%2.2s%s", x_fore + 1, a_src);
      a_ali = '[';
      break;
   case '}' :
      if (x_len + 4 <= a_wid)  sprintf (x_temp, "%s%2.2s", a_src, x_back + a_wid - 3);
      a_ali = ']';
      break;
   }
   DEBUG_YCONV   yLOG_info    ("x_temp"    , x_temp);
   x_len  = strlen (x_temp);
   DEBUG_YCONV   yLOG_value   ("x_len"     , x_len);
   /*---(fix formats)--------------------*/
   if (x_len + 2 > a_wid) {
      DEBUG_YCONV   yLOG_note    ("x_len close to a_wid, check align codes");
      switch (a_ali) {
      case '[' :    a_ali = '<'; break;
      case ']' :    a_ali = '>'; break;
      }
   }
   DEBUG_YCONV   yLOG_char    ("a_ali"     , a_ali);
   /*---(create)-------------------------*/
   x_nsuf  = (a_wid - x_len) / 2;
   DEBUG_YCONV   yLOG_value   ("x_nsuf"    , x_nsuf);
   x_npre  = a_wid - x_len - x_nsuf;
   DEBUG_YCONV   yLOG_value   ("x_npre"    , x_npre);
   switch (a_ali) {
   case '<' : sprintf (x_final, "%s%.*s", x_temp, a_wid - x_len, x_back + x_len);                                     break;
   case ':' : sprintf (x_final, "%s%.*s :", x_temp, a_wid - x_len - 2, x_back + x_len);                                break;
   case '>' : sprintf (x_final, "%.*s%s", a_wid - x_len, x_fore, x_temp);                                             break;
   case '\'': sprintf (x_final, "%.*s%s :", a_wid - x_len - 2, x_fore, x_temp);                                        break;
   case '|' : sprintf (x_final, "%.*s%s%.*s", x_npre, x_fore, x_temp, x_nsuf, x_back + x_len + x_npre);               break;
   case '[' : sprintf (x_final, "[%s%.*s]", x_temp, a_wid - x_len - 2, x_back + x_len + 1);                           break;
   case ']' : sprintf (x_final, "[%.*s%s]", a_wid - x_len - 2, x_fore + 1, x_temp);                                   break;
   case '^' : sprintf (x_final, "[%.*s%s%.*s]", x_npre - 1, x_fore + 1, x_temp, x_nsuf - 1, x_back + x_len + x_npre); break;
   }
   DEBUG_YCONV   yLOG_info    ("x_final"   , x_final);
   /*---(copy)---------------------------*/
   ystrlcpy (r_out, x_final, a_wid + 1);
   /*---(complete)-----------------------*/
   DEBUG_YCONV   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
ystrlpadn                (int   a_src, char a_out [LEN_ANY], char a_fil, char a_ali, int a_max)
{
   char        t           [LEN_LABEL] = "";
   sprintf (t, "%d", a_src);
   return ystrlpad (t, a_out, a_fil, a_ali, a_max);
}

char*
ystrlpadquick           (char a_src [LEN_ANY], char a_ali, char a_fil, int a_max)
{
   static char x_print     [LEN_HUND]  = "";
   if      (a_src [0] == '\0')  ystrlpad ("¥"     , x_print, a_fil, a_ali, a_max);
   else if (a_src != NULL)      ystrlpad (a_src   , x_print, a_fil, a_ali, a_max);
   else                         ystrlpad ("(null)", x_print, a_fil, a_ali, a_max);
   return x_print;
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
yconv_4sigs             (char a_charset [LEN_HUND], char a_dels [LEN_TERSE], char a_sigs, char a_mask, char a_wid, char b_out [LEN_HUND])
{
   char        rce         =  -10;
   int         l           =    0;
   int         i           =    0;
   char        x_sigs      =    0;
   /*---(desfense)-----------------------*/
   --rce;  if (a_charset == NULL)  return rce;
   --rce;  if (a_dels    == NULL)  return rce;
   --rce;  if ((uchar) a_mask    <  32)    return rce;
   --rce;  if ((uchar) a_mask    == 127)   return rce;
   --rce;  if (b_out     == NULL)  return rce;
   /*---(range limits)-------------------*/
   if      (a_sigs <  0)  a_sigs = 100;
   /*---(prepare)------------------------*/
   l = strlen (b_out);
   /*> if (l > a_wid)  l = a_wid;                                                     <*/
   /*---(walk string)--------------------*/
   for (i = 0; i < l; ++i) {
      if (strchr (a_charset, b_out [i]) != NULL) {
         if (i < a_wid && x_sigs >= a_sigs)  b_out [i] = a_mask;
         ++x_sigs;
      }
      if (i < a_wid && x_sigs >= a_sigs && strchr (a_dels, b_out [i]) != NULL)  b_out [i] = a_mask;
   }
   /*---(complete)-----------------------*/
   return x_sigs;
}





