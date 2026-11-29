#include <algorithm>
                                                                                                                                        #include <array>
#include <cerrno>
                                                                                                                                        #include <charconv>
#include <chrono>
                                                                                                                                        #include <cstddef>
#include <cstdio>
                                                                                                                                        #include <cstring>
#include <limits>
                                                                                                                                        #include <optional>
#include <random>
                                                                                                                                        #include <string>
#include <string_view>
                                                                                                                                        #include <system_error>
#include <vector>
                                                                                                                                        #ifdef _WIN32
#include <io.h>
                                                                                                                                        #define W _write
#define B _setmode(1,0x8000)
                                                                                                                                        #else
#include <unistd.h>
                                                                                                                                        #define W write
#define B ((void)0)
                                                                                                                                        #endif
namespace    {    using    u64   =                                                                                                      std    ::    uint64_t    ;   using
Clock   =   std   ::   chrono   ::                                                                                                      steady_clock      ;      constexpr
std         ::         string_view                                                                                                      kVersion      =      "1.0.0"     ;
constexpr     std     ::    size_t                                                                                                      kBufferSize   =   1u   <<   20   ;
constexpr     u64     kU64Max    =                                                                                                      std     ::     numeric_limits    <
u64    >    ::    max    (   )   ;                                                                                                      constexpr    std    ::   array   <
std   ::   string_view   ,   9   >                                                                                                      kMoods       {       "none"      ,
"excited"     ,     "polite"     ,                                                                                                      "sarcastic"     ,    "sleepy"    ,
                                  "existential"    ,    "pirate"   ,                                  "shy"     ,     "chaos"     }    ;
                                  constexpr    std    ::   array   <                                  std   ::   string_view   ,   11  >
                                  kChaosSuffixes     {     "!"     ,                                  "!!"    ,    "!!!"    ,   "?!"   ,
                                  "???"     ,     " (trust me)"    ,                                  " (source: trust me bro)"
                                  ,         ", allegedly."         ,                                  ", or not."                      ,
                                  " (probably)"                    ,                                  " ¯\\_(ツ)_/¯"          }         ;
                                  constexpr    std    ::   array   <                                  std   ::   string_view   ,   6   >
                                  kColors     {     "\x1b[31m"     ,                                  "\x1b[32m"    ,    "\x1b[33m"    ,
                                  "\x1b[34m"    ,    "\x1b[35m"    ,                                  "\x1b[36m"     }    ;    constexpr
                                  std   ::   string_view   kHelp   =                                  "Usage: yyes [OPTION]... [STRING]"
                                  "...\n"                                                             "Repeatedly output a line with al"
                                  "l specified STRING(s), or 'y'.\n"                                  "\n"             "Core options:\n"
                                  "  -n, --lines=N            outpu"                                  "t N lines, then stop\n"
                                  "  -c, --bytes=N            outpu"                                  "t at most N bytes, then stop\n"
                                  "  -S, --separator=STR      use S"                                  "TR as the line separator (defaul"
                                  "t: newline)\n"                                                     "  -z, --zero-terminated    use N"
                                                                    "UL as the line separator\n"
                                                                    "  -e, --escapes            inter"
                                                                    "pret backslash escapes in STRING"
                                                                    " and separator\n"
                                                                    "                           (\\n "
                                                                    "\\t \\r \\0 \\xHH \\NNN \\e ...)"
                                                                    "\n"
                                                                    "      --stats              print"
                                                                    " line/byte/throughput statistics"
                                                                    " on exit\n"                  "\n"
                                                                    "Fun options:\n"
                                                                    "  -m, --mood=NAME          excit"
                                                                    "ed, polite, sarcastic, sleepy, e"
                                                                    "xistential,\n"
                                                                    "                           pirat"
                                                                    "e, shy, chaos\n"
                                                                    "      --yell               SHOUT"
                                                                    " EVERY LINE!!!\n"
                                                                    "      --stutter            s-s-s"
                                                                    "tutter the first letter\n"
                                                                    "      --rainbow            color"
                                                                    " each line with cycling ANSI col"
                                                                    "ors\n"
                                                                    "      --seed=N             seed "
                                                                    "for chaos randomness (reproducib"
                                                                    "le)\n"                       "\n"
                                                                    "Other options:\n"
                                                                    "  -h, --help               displ"
                                                                    "ay this help and exit\n"
                                                                    "  -V, --version            outpu"
                                                                    "t version information and exit\n"
                                                                    "\n"                 "Examples:\n"
                                                                    "  yyes                      y, f"
                                                                    "orever\n"
                                                                    "  yyes -n 3 i agree         i ag"
                                                                    "ree, three times\n"
                                                                    "  yyes -m pirate -n 2       aye,"
                                                                    " y! / aye, y, yarr!\n"
                                                                    "  yyes -m chaos --seed 42 -n 5\n"
                                                                    "  yyes -n 100000 | wc -l    1000"
                                                                    "00\n"    ;   struct   Options   {
                                                                    std    ::   string   separator   {
                                                                    "\n"   }   ;   std   ::  vector  <
                                                                    std    ::   string   >   words   ;
                                                                    std    ::   optional   <   u64   >
                                                                    max_lines       ;      std      ::
                                                                    optional   <   u64   >   max_bytes
                                                                    ;   std   ::   optional  <  u64  >
                                                                    seed   ;   std   ::   string  mood
                                                                    {   "none"   }   ;   bool  escapes
                                                                    =        false        ;       bool
                                                                    zero_terminated    =    false    ;
                                                                    bool   yell   =   false   ;   bool
                                                                    stutter    =    false    ;    bool
                                                                    rainbow    =    false    ;    bool
                                                                    stats   =   false   ;   }  ;  enum
                                                                    class         ParseStatus        {
                                                                    Proceed     ,     ExitSuccess    ,
                                                                    Error   }   ;   void   usage_error
                                                                    (    const   std   ::   string   &
                                                                    message   )   {   std  ::  fprintf
                                                                    (    stderr   ,   "yyes: %s\n"   ,
                                                                    message   .   c_str   (   )   )  ;
                                                                    std        ::        fputs       (
































"Try 'yyes --help' for more infor"                                                                                                      "mation.\n"   ,   stderr   )  ;  }
void   print_help   (   )   {  std                                                                                                      ::   fwrite   (  kHelp  .  data  (
)  ,  1  ,  kHelp  .  size  (  ) ,                                                                                                      stdout      )     ;     }     void
print_version   (   )   {  std  ::                                                                                                      printf                           (
"yyes %s\nC++20 clean-room reimpl"                                                                                                      "ementation of GNU yes, now with "
"feelings.\n"    ,    kVersion   .                                                                                                      data    (    )    )   ;   }   bool
is_valid_mood     (     std     ::                                                                                                      string_view      mood      )     {
return    std    ::    any_of    (                                                                                                      kMoods    .    begin    (    )   ,
kMoods   .   end  (  )  ,  [  mood                                                                                                      ]    (    std    ::    string_view
candidate      )      {     return                                                                                                      candidate   ==   mood   ;  }  )  ;
}   std   ::   optional  <  u64  >                                                                                                      to_u64        (       std       ::
string_view   text   )   {   if  (                                                                                                      text   .   empty   (  )  )  return
std   ::   nullopt   ;  u64  value                                                                                                      =   0   ;   const  auto  [  end  ,
error      ]      =     std     ::                                                                                                      from_chars   (   text   .  data  (
)  ,  text  .  data  (  )  +  text                                                                                                      .   size  (  )  ,  value  )  ;  if
(   error  !=  std  ::  errc  {  }                                                                                                      ||   end   !=  text  .  data  (  )
+   text  .  size  (  )  )  return                                                                                                      std    ::    nullopt    ;   return
value   ;   }   int   hex_digit  (                                                                                                      char   c   )  {  if  (  c  >=  '0'
&&   c   <=   '9'  )  return  c  -                                                                                                      '0'   ;   if  (  c  >=  'a'  &&  c
<=   'f'   )  return  c  -  'a'  +                                                                                                      10  ;  if  (  c  >=  'A'  &&  c <=
'F'   )   return  c  -  'A'  +  10                                                                                                      ;   return   -   1   ;  }  std  ::
string       decode_escapes      (                                                                                                      std   ::   string_view   input   )
{   std   ::   string   output   ;                                                                                                      output   .   reserve   (  input  .
size   (  )  )  ;  for  (  std  ::                                                                                                      size_t  i  =  0  ;  i  <  input  .
size   (  )  ;  ++  i  )  {  if  (                                                                                                      input  [  i  ]  !=  '\\'  ||  i  +
1   >=  input  .  size  (  )  )  {                                                                                                      output   .   push_back   (   input
[   i   ]   )   ;   continue  ;  }                                                                                                      const   char   escaped   =   input
[    ++    i    ]   ;   switch   (                                                                                                      escaped    )    {   case   'n'   :
output    .   push_back   (   '\n'                                                                                                      )   ;   break   ;   case   't'   :
output    .   push_back   (   '\t'                                                                                                      )   ;   break   ;   case   'r'   :
output    .   push_back   (   '\r'                                                                                                      )   ;   break   ;   case   'a'   :
output    .   push_back   (   '\a'                                                                                                      )   ;   break   ;   case   'b'   :
                                  output    .   push_back   (   '\b'                                  )   ;   break   ;   case   'f'   :
                                  output    .   push_back   (   '\f'                                  )   ;   break   ;   case   'v'   :
                                  output    .   push_back   (   '\v'                                  )   ;   break   ;   case   'e'   :
                                  output      .      push_back     (                                  '\x1b'    )   ;   break   ;   case
                                  '\\'    :   output   .   push_back                                  (   '\\'   )   ;   break   ;  case
                                  'x'   :   {   int   value  =  0  ;                                  int   digits   =   0   ;  while  (
                                  digits   <   2   &&   i   +   1  <                                  input   .  size  (  )  )  {  const
                                  int    digit    =    hex_digit   (                                  input   [  i  +  1  ]  )  ;  if  (
                                  digit  <  0  )  break  ;  ++  i  ;                                  value   =   value  *  16  +  digit
                                  ;    ++    digits   ;   }   if   (                                  digits   ==   0   )   {  output  .
                                  push_back     (     '\\'    )    ;                                  output   .   push_back   (  'x'  )
                                  ;    }    else    {    output    .                                  push_back    (    static_cast    <
                                  char   >   (   value   )   )  ;  }                                  break   ;   }   default   :  if  (
                                  escaped    >=   '0'   &&   escaped                                  <=   '7'   )   {   int   value   =
                                  escaped   -   '0'   ;  int  digits                                  =   1   ;   while  (  digits  <  3
                                  &&   i  +  1  <  input  .  size  (                                  )   &&   input   [  i  +  1  ]  >=
                                                                    '0'   &&  input  [  i  +  1  ]  <=
                                                                    '7'   )   {   ++   i   ;  value  =
                                                                    value   *  8  +  (  input  [  i  ]
                                                                    -   '0'   )   ;   ++  digits  ;  }
                                                                    output      .      push_back     (
                                                                    static_cast    <    char    >    (
                                                                    value   &   0xFF  )  )  ;  }  else
                                                                    {    output    .    push_back    (
                                                                    '\\'      )     ;     output     .
                                                                    push_back   (   escaped   )   ;  }
                                                                    break   ;   }   }   return  output
                                                                    ;    }    template    <   std   ::
                                                                    size_t      N     >     std     ::
                                                                    string_view     pick    (    const
                                                                    std    ::    array    <   std   ::
                                                                    string_view   ,   N  >  &  pool  ,
                                                                    std   ::   mt19937_64   &   rng  )
                                                                    {              std              ::
                                                                    uniform_int_distribution         <
                                                                    std        ::       size_t       >
                                                                    distribution   (  0  ,  N  -  1  )
                                                                    ;        return       pool       [
                                                                    distribution   (   rng  )  ]  ;  }
                                                                    class    Styler    {    public   :
                                                                    Styler    (    const   Options   &
                                                                    options    ,    const    std    ::
                                                                    string   &   base   )  :  base_  (
                                                                    base   )   ,  mood_  (  options  .
                                                                    mood   )   ,  yell_  (  options  .
                                                                    yell     )     ,     stutter_    (
                                                                    options     .    stutter    )    ,
                                                                    rainbow_      (      options     .
                                                                    rainbow   )   ,   rng_  (  options
                                                                    .   seed   .  value_or  (  std  ::
                                                                    random_device   {   }   (  )  )  )
                                                                    {    }    void    render   (   u64
                                                                    index    ,   std   ::   string   &
                                                                    out   )   {  std  ::  string  text
                                                                    =   base_   ;   if  (  stutter_  )
                                                                    text   =   stutterize   (  text  )
                                                                    ;    apply_mood    (    index    ,
                                                                    text   )   ;   if   (  yell_  )  {
                                                                    ascii_upper    (    text    )    ;
                                                                    text        .       append       (
                                                                    static_cast      <      std     ::
                                                                    size_t  >  (  index  %  3  )  +  1
                                                                    ,   '!'   )  ;  }  if  (  rainbow_
                                                                    )   {   out  .  append  (  kColors
                                                                    [   index   %  kColors  .  size  (
                                                                    )   ]   )   ;   out   .  append  (
                                                                    text   )   ;   out   .   append  (
                                                                    "\x1b[0m"   )   ;  }  else  {  out
                                                                    .   append   (   text   )  ;  }  }
                                                                    private    :    static    std   ::
                                                                    string    stutterize    (    const
                                                                    std   ::   string   &   text  )  {
                                                                    if   (   text   .   empty  (  )  )
                                                                    return    text    ;   const   char
                                                                    first   =  text  [  0  ]  ;  const
                                                                    bool   letter   =   (   first   >=
                                                                    'a'   &&  first  <=  'z'  )  ||  (
                                                                    first   >=   'A'   &&   first   <=
                                                                    'Z'   )   ;   if   (  !  letter  )
                                                                    return     text     ;    std    ::
































string   out   ;   out   .   reserve   (  text  .  size  (  )  +  4  )  ;  out  .  push_back  (  first  )  ;  out  .  push_back  (  '-'  )  ;  out  .  push_back  (  first
)   ;   out   .   push_back   (   '-'   )  ;  out  .  append  (  text  )  ;  return  out  ;  }  static  void  ascii_upper  (  std  ::  string  &  text  )  {  for  (  char
&   c   :   text   )   {   if  (  c  >=  'a'  &&  c  <=  'z'  )  c  =  static_cast  <  char  >  (  c  -  'a'  +  'A'  )  ;  }  }  void  random_case  (  std  ::  string  &
text  )  {  for  (  char  &  c  :  text  )  {  if  (  c  >=  'A'  &&  c  <=  'Z'  )  {  if  (  rng_  (  )  &  1  )  c  =  static_cast  <  char  >  (  c  -  'A'  + 'a' ) ;
}  else  if  (  c  >=  'a'  &&  c  <=  'z'  )  {  if  (  rng_  (  )  &  1  )  c  =  static_cast  <  char  >  (  c  -  'a'  +  'A'  )  ;  }  }  }  void  apply_mood  (  u64
index   ,   std   ::   string   &   text  )  {  if  (  mood_  ==  "excited"  )  {  text  .  append  (  static_cast  <  std  ::  size_t  >  (  index  %  3  )  +  1  ,  '!'
)   ;   }   else   if   (   mood_   ==   "polite"   )   {   static   constexpr   std   ::   array   <   std   ::   string_view   ,   5   >   kSuffixes   {  ", please."  ,
", thank you."   ,   ", if you don't mind."   ,   ", kind sir."   ,   ", madam."   }   ;   text   .   append   (   kSuffixes   [   index   %   kSuffixes   .   size   (  )
]   )   ;   }   else   if   (   mood_   ==   "sarcastic"   )   {   static   constexpr   std   ::  array  <  std  ::  string_view  ,  5  >  kSuffixes  {  ", obviously."  ,
", sure, whatever."    ,    ". shocking."    ,    ", oh, absolutely."    ,    ", no doubt at all."   }   ;   text   .   append   (   kSuffixes   [   index   %   kSuffixes
.   size   (   )   ]   )   ;   }   else   if   (   mood_   ==  "sleepy"  )  {  static  constexpr  std  ::  array  <  std  ::  string_view  ,  5  >  kSuffixes  {  "..."  ,
"... (yawn)"   ,   "... zzz"   ,   "... five more minutes..."   ,   "..."   }   ;   text   .   append   (   kSuffixes   [   index  %  kSuffixes  .  size  (  )  ]  )  ;  }
else     if     (    mood_    ==    "existential"    )    {    static    constexpr    std    ::    array    <    std    ::    string_view    ,    4    >    kSuffixes    {
", but does it even matter?"     ,     "... what is \"y\", really?"    ,    " (probably)."    ,    ", in this economy?"    }    ;    text    .    append    (    kSuffixes
[   index   %   kSuffixes   .   size   (   )  ]  )  ;  }  else  if  (  mood_  ==  "pirate"  )  {  text  .  insert  (  0  ,  "aye, "  )  ;  text  .  append  (  index  %  2
==   0   ?   "!"   :   ", yarr!"   )   ;   }   else   if   (   mood_   ==   "shy"  )  {  static  constexpr  std  ::  array  <  std  ::  string_view  ,  4  >  kSuffixes  {
", um..."    ,    "... sorry."   ,
", i guess..."    ,    "?"   }   ;
text    .   append   (   kSuffixes
[   index   %   kSuffixes  .  size
(   )   ]   )   ;   }  else  if  (
mood_     ==     "chaos"    )    {
random_case    (    text    )    ;
text    .    append   (   pick   (
kChaosSuffixes    ,   rng_   )   )
;   }   }   std  ::  string  base_
;    std   ::   string   mood_   ;
bool   yell_   ;   bool   stutter_
;   bool   rainbow_   ;   std   ::
mt19937_64   rng_   ;   }  ;  bool
write_all    (    const   char   *
data   ,   std   ::   size_t  size
)   {   while   (   size   >  0  )  {  const  unsigned  int  chunk  =  static_cast  <  unsigned  int  >  (  size  >  (  1u  <<  30  )  ?
(   1u   <<   30  )  :  size  )  ;  const  long  long  written  =  static_cast  <  long  long  >  (  W  (  1  ,  data  ,  chunk  )  )  ;
if   (   written   <   0   )   {   if  (  errno  ==  EINTR  )  continue  ;  return  false  ;  }  if  (  written  ==  0  )  return  false
;   data   +=   written   ;   size   -=   static_cast   <   std   ::   size_t   >   (   written   )   ;   }   return   true   ;   }  int
report_write_error   (   )   {   const   int   error   =   errno   ;   std   ::   fprintf   (   stderr   ,  "yyes: write error: %s\n"  ,
std   ::   strerror   (   error   )   )   ;   return   1   ;   }   void   print_stats   (   u64   lines   ,   u64   bytes   ,  Clock  ::
time_point   started   )   {   const   double   seconds   =   std   ::   max  (  1e-9  ,  std  ::  chrono  ::  duration  <  double  >  (
Clock   ::   now   (   )   -   started   )  .  count  (  )  )  ;  const  double  mebibytes  =  static_cast  <  double  >  (  bytes  )  /
(      1024.0      *      1024.0      )      ;      std     ::     fprintf     (     stderr     ,     "yyes: %llu lines, %llu bytes (%."
"2f MiB) in %.3f s (%.2f MiB/s)\n"    ,    static_cast    <    unsigned    long    long    >    (    lines    )    ,    static_cast    <
unsigned   long   long   >   (   bytes   )   ,   mebibytes   ,   seconds   ,   mebibytes   /   seconds   )  ;  }  u64  lines_to_bytes  (
u64   lines   ,   std   ::   size_t   record_size   )   {   const   u64   record  =  static_cast  <  u64  >  (  record_size  )  ;  if  (
record   !=   0   &&   lines   >   kU64Max   /   record   )   return   kU64Max   ;   return   lines   *   record  ;  }  int  run_fast  (
const   Options   &   options   ,   const   std   ::   string   &   record   ,   Clock   ::   time_point   started  )  {  const  std  ::
size_t   record_size   =   record   .   size   (   )   ;   if   (  record_size  ==  0  )  {  if  (  options  .  stats  )  print_stats  (
0   ,   0   ,   started   )   ;   return   0  ;  }  const  std  ::  size_t  repetitions  =  std  ::  max  <  std  ::  size_t  >  (  1  ,
kBufferSize      /     record_size
)   ;   std   ::  string  block  (
repetitions      *     record_size
,   '\0'  )  ;  std  ::  memcpy  (
block   .   data   (  )  ,  record
.   data   (  )  ,  record_size  )
;   std   ::   size_t   filled   =
record_size      ;     while     (
filled   <   block   .  size  (  )
)    {   const   std   ::   size_t
chunk    =    std    ::    min   (
filled   ,   block   .  size  (  )
-   filled   )  ;  std  ::  memcpy
(    block    .   data   (   )   +
filled   ,   block   .  data  (  )
,    chunk    )    ;   filled   +=
chunk   ;   }   u64  bytes_done  =
0   ;   u64   lines_done   =  0  ;
for  (  ;  ;  )  {  if  (  options
.    max_lines    &&    lines_done
>=   *   options   .  max_lines  )
break   ;   u64   chunk   =  block
.   size   (  )  ;  if  (  options
.   max_bytes   )   {   const  u64
remaining    =    *    options   .
max_bytes     -    bytes_done    ;
if    (    remaining    ==   0   )
break   ;   chunk  =  std  ::  min
<     u64     >    (    chunk    ,
remaining    )    ;    }    if   (
options    .    max_lines    )   {
const      u64     remaining_lines
=   *   options   .   max_lines  -
lines_done    ;    chunk   =   std
::   min   <   u64  >  (  chunk  ,
lines_to_bytes                   (
remaining_lines                  ,
record_size   )   )   ;   }  if  (
chunk   ==   0  )  break  ;  if  (
!   write_all   (   block  .  data
(   )   ,  static_cast  <  std  ::
size_t   >   (   chunk  )  )  )  {
return          report_write_error
(    )    ;    }   bytes_done   +=
chunk      ;      lines_done     =
bytes_done    /    record_size   ;
if   (   chunk   <  block  .  size
(   )   )   break   ;   }   if   (
options   .   stats   )   print_stats   (   lines_done   ,   bytes_done   ,   started   )   ;   return   0   ;   }   int  run_fun  (  const  Options  &  options  ,  const
std   ::   string   &   base   ,   const   std   ::   string   &   separator   ,  Clock  ::  time_point  started  )  {  Styler  styler  (  options  ,  base  )  ;  std  ::
string   buffer   ;   buffer   .   reserve   (   kBufferSize   +   8192   )   ;  u64  lines_done  =  0  ;  u64  bytes_done  =  0  ;  auto  flush  =  [  &  buffer  ]  (  )
->   bool   {   if   (   buffer   .   empty   (  )  )  return  true  ;  const  bool  ok  =  write_all  (  buffer  .  data  (  )  ,  buffer  .  size  (  )  )  ;  buffer  .
clear   (   )   ;   return   ok   ;   }  ;  for  (  ;  ;  )  {  if  (  options  .  max_lines  &&  lines_done  >=  *  options  .  max_lines  )  break  ;  if  (  options  .
max_bytes   &&   bytes_done   >=   *   options   .   max_bytes   )   break   ;   std   ::   string   line   ;   styler   .  render  (  lines_done  ,  line  )  ;  line  +=
separator   ;   if   (   line   .   empty   (   )   )   break   ;   if   (  options  .  max_bytes  )  {  const  u64  remaining  =  *  options  .  max_bytes  -  bytes_done
;   if   (   line   .   size   (   )   >   remaining   )   {   buffer   .   append   (   line  .  data  (  )  ,  static_cast  <  std  ::  size_t  >  (  remaining  )  )  ;
bytes_done   +=   remaining   ;   if   (   !   flush   (   )   )   return   report_write_error   (   )   ;   break   ;  }  }  buffer  +=  line  ;  bytes_done  +=  line  .
size   (   )   ;   ++   lines_done   ;  if  (  buffer  .  size  (  )  >=  kBufferSize  )  {  if  (  !  flush  (  )  )  return  report_write_error  (  )  ;  }  }  if  (  !
flush   (   )   )   return   report_write_error   (   )   ;   if   (   options   .   stats   )   print_stats  (  lines_done  ,  bytes_done  ,  started  )  ;  return  0  ;
}   int   run   (   Options   options   )   {   B   ;   const   Clock   ::   time_point   started  =  Clock  ::  now  (  )  ;  std  ::  string  base  ;  if  (  options  .
words   .  empty  (  )  )  {  base  =  "y"  ;  }  else  {  for  (  std  ::  size_t  i  =  0  ;  i  <  options  .  words  .  size  (  )  ;  ++  i  )  {  if  (  i  !=  0  )
base   .   push_back   (   ' '   )   ;   base   +=  options  .  words  [  i  ]  ;  }  }  if  (  options  .  escapes  )  {  base  =  decode_escapes  (  base  )  ;  options
.   separator   =   decode_escapes   (   options   .   separator   )   ;   }   if   (   options   .   zero_terminated   )  options  .  separator  .  assign  (  1  ,  '\0'
)   ;   const   bool   fun   =   options   .   mood   !=   "none"   ||   options   .   yell   ||   options   .  stutter  ||  options  .  rainbow  ;  if  (  fun  )  return
































                                  run_fun   (   options   ,   base   ,   options   .   separator   ,   started   )   ;   std   ::   string  record  =  base  ;  record  +=
                                  options   .   separator   ;   return   run_fast   (   options   ,   record   ,   started  )  ;  }  bool  take_value  (  int  &  index  ,
                                  int    argc    ,    char   *   *   argv   ,   std   ::   string_view   inline_value   ,   bool   has_inline   ,   std   ::   string_view
                                  option_name   ,   std   ::   string   &   out   )   {   if   (  has_inline  )  {  out  .  assign  (  inline_value  )  ;  return  true  ;
                                  }   if   (   index   +   1   <  argc  )  {  out  =  argv  [  ++  index  ]  ;  return  true  ;  }  usage_error  (  "option '"  +  std  ::
                                  string   (   option_name   )   +   "' requires an argument"   )   ;   return   false   ;   }   ParseStatus   parse_args   (   int   argc
                                  ,   char   *   *   argv  ,  Options  &  options  )  {  bool  options_done  =  false  ;  for  (  int  i  =  1  ;  i  <  argc  ;  ++  i  )
                                  {   const   std   ::   string_view   argument   =   argv   [   i   ]   ;   if   (   !   options_done   &&   argument   ==   "--"   )   {
                                  options_done   =   true   ;   continue   ;   }   if   (   !   options_done  &&  argument  .  size  (  )  >  2  &&  argument  [  0  ]  ==
                                  '-'   &&   argument   [   1   ]   ==   '-'   )   {   const   std   ::   string_view   body   =  argument  .  substr  (  2  )  ;  std  ::
                                  string_view   name   =   body   ;   std   ::   string_view   inline_value   ;   bool   has_inline   =   false   ;  if  (  const  std  ::
                                  size_t   equals   =   body   .   find   (   '='   )  ;  equals  !=  std  ::  string_view  ::  npos  )  {  name  =  body  .  substr  (  0
                                  ,   equals   )   ;   inline_value   =   body   .   substr  (  equals  +  1  )  ;  has_inline  =  true  ;  }  auto  reject_value  =  [  &
                                  name   ]   (   )   {   usage_error   (   "option '--"   +   std   ::   string   (   name   )   +   "' doesn't allow an argument"   )   ;
                                  return   ParseStatus   ::   Error   ;   }   ;   if   (   name   ==   "help"   )   {  if  (  has_inline  )  return  reject_value  (  )  ;
                                  print_help   (   )   ;   return   ParseStatus   ::   ExitSuccess   ;   }   if   (   name   ==   "version"   )   {   if  (  has_inline  )
return    reject_value   (   )   ;
print_version   (   )   ;   return
ParseStatus     ::     ExitSuccess
;   }  if  (  name  ==  "stats"  )
{   if   (   has_inline  )  return
reject_value   (   )   ;   options
.   stats   =   true   ;  continue
;   }   if  (  name  ==  "yell"  )
{   if   (   has_inline  )  return
reject_value   (   )   ;   options
.   yell   =  true  ;  continue  ;
}   if   (  name  ==  "stutter"  )
{   if   (   has_inline  )  return
reject_value   (   )   ;   options
.     stutter     =     true     ;
continue   ;   }   if  (  name  ==
"rainbow"     )     {     if     (
has_inline         )        return
reject_value   (   )   ;   options
.     rainbow     =     true     ;
continue   ;   }   if  (  name  ==
"escapes"     )     {     if     (
has_inline         )        return
reject_value   (   )   ;   options
.     escapes     =     true     ;
continue   ;   }   if  (  name  ==
"zero-terminated"   )   {   if   (
has_inline         )        return
reject_value   (   )   ;   options
.   zero_terminated   =   true   ;
continue   ;   }   std  ::  string
value    ;    if    (    name   ==
                                  "lines"   ||   name   ==   "bytes"   ||   name   ==   "seed"   ||  name  ==  "separator"  ||  name  ==
                                  "mood"   )   {   if   (   !   take_value   (   i   ,  argc  ,  argv  ,  inline_value  ,  has_inline  ,
                                  "--"   +   std   ::   string   (   name  )  ,  value  )  )  {  return  ParseStatus  ::  Error  ;  }  }
                                  if   (   name   ==   "lines"   )   {  const  std  ::  optional  <  u64  >  parsed  =  to_u64  (  value
                                  )   ;   if   (   !   parsed   )   {   usage_error   (   "invalid number of lines: '"  +  value  +  "'"
                                  )   ;   return   ParseStatus   ::   Error   ;   }  options  .  max_lines  =  *  parsed  ;  }  else  if
                                  (   name   ==   "bytes"   )   {   const   std  ::  optional  <  u64  >  parsed  =  to_u64  (  value  )
                                  ;   if   (   !   parsed   )   {   usage_error   (   "invalid number of bytes: '"   +  value  +  "'"  )
                                  ;   return   ParseStatus   ::   Error   ;   }   options  .  max_bytes  =  *  parsed  ;  }  else  if  (
                                  name   ==   "seed"   )   {   const   std   ::   optional  <  u64  >  parsed  =  to_u64  (  value  )  ;
                                  if   (   !   parsed   )   {   usage_error   (   "invalid seed: '"   +   value   +   "'"   )  ;  return
                                  ParseStatus   ::   Error   ;   }   options   .   seed   =   *   parsed   ;   }   else  if  (  name  ==
                                  "separator"   )   {   options   .   separator   =   value   ;   }  else  if  (  name  ==  "mood"  )  {
                                  if   (   !   is_valid_mood   (   value   )   )   {   usage_error   (   "unknown mood: '"   +  value  +
                                  "'"   )   ;   return   ParseStatus   ::   Error   ;   }   options   .   mood   =  value  ;  }  else  {
                                  usage_error    (    "unrecognized option '--"   +   std   ::   string   (   name   )   +   "'"   )   ;
                                                                                                                                        return        ParseStatus       ::
                                                                                                                                        Error   ;   }   continue  ;  }  if
                                                                                                                                        (      !      options_done      &&
                                                                                                                                        argument   .  size  (  )  >  1  &&
                                                                                                                                        argument   [   0  ]  ==  '-'  )  {
                                                                                                                                        for   (   std  ::  size_t  k  =  1
                                                                                                                                        ;   k   <  argument  .  size  (  )
                                                                                                                                        ;    ++   k   )   {   const   char
                                                                                                                                        option   =   argument   [  k  ]  ;
                                                                                                                                        if   (   option   ==   'h'   )   {
                                                                                                                                        print_help    (    )    ;   return
                                                                                                                                        ParseStatus     ::     ExitSuccess
                                                                                                                                        ;  }  if  (  option  ==  'V'  )  {
                                                                                                                                        print_version   (   )   ;   return
                                                                                                                                        ParseStatus     ::     ExitSuccess
                                                                                                                                        ;  }  if  (  option  ==  'e'  )  {
                                                                                                                                        options   .   escapes   =  true  ;
                                                                                                                                        continue   ;   }   if   (   option
                                                                                                                                        ==    'z'    )    {    options   .
                                                                                                                                        zero_terminated     =    true    ;
                                                                                                                                        continue   ;   }   if   (   option
                                                                                                                                        !=   'n'   &&  option  !=  'c'  &&
                                                                                                                                        option   !=   'S'   &&  option  !=
                                                                                                                                        'm'   )   {   usage_error   (  std
                                                                                                                                        ::             string            (
                                                                                                                                        "invalid option -- '"      )     +
                                                                                                                                        option    +   "'"   )   ;   return
                                                                                                                                        ParseStatus    ::    Error   ;   }
                                                                                                                                        std   ::   string  value  ;  if  (
                                                                                                                                        k   +   1  <  argument  .  size  (
                                                                                                                                        )   )   {   value   .   assign   (
                                                                                                                                        argument   .   substr   (  k  +  1
)   )   ;   k   =   argument   .   size   (   )   ;   }  else  if  (  i  +  1  <  argc  )  {  value  =  argv  [  ++  i  ]  ;  }  else  {
usage_error    (    std   ::   string   (   "option requires an argument -- '"   )   +   option   +   "'"   )   ;   return   ParseStatus
::   Error   ;   }   switch   (   option   )  {  case  'n'  :  {  const  std  ::  optional  <  u64  >  parsed  =  to_u64  (  value  )  ;
if    (    !   parsed   )   {   usage_error   (   "invalid number of lines: '"   +   value   +   "'"   )   ;   return   ParseStatus   ::
Error   ;   }   options   .   max_lines   =   *  parsed  ;  break  ;  }  case  'c'  :  {  const  std  ::  optional  <  u64  >  parsed  =
to_u64   (   value   )   ;   if   (   !   parsed   )   {   usage_error   (  "invalid number of bytes: '"  +  value  +  "'"  )  ;  return
ParseStatus   ::   Error   ;   }   options   .   max_bytes   =   *   parsed   ;   break   ;   }   case  'S'  :  options  .  separator  =
value   ;   break   ;   case   'm'   :   if   (   !   is_valid_mood   (   value  )  )  {  usage_error  (  "unknown mood: '"  +  value  +
"'"   )   ;   return   ParseStatus   ::   Error   ;   }   options   .  mood  =  value  ;  break  ;  default  :  break  ;  }  }  continue
;   }   options   .   words   .   emplace_back   (   argument   )   ;   options_done   =   true   ;  }  return  ParseStatus  ::  Proceed
;   }   }   int   main   (   int   argc   ,   char   *  *  argv  )  {  Options  options  ;  const  ParseStatus  status  =  parse_args  (
argc   ,   argv   ,   options   )   ;   if   (   status  ==  ParseStatus  ::  Error  )  return  1  ;  if  (  status  ==  ParseStatus  ::
ExitSuccess      )      return      0      ;      return     run     (     std     ::     move     (     options     )     )     ;     }



