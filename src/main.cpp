typedef  unsigned  long  long                                                                                           u64  ;  typedef unsigned long
ulong  ; typedef unsigned int                                                                                           uint ; static int sys_write (
int  , const void * , u64 ) ;                                                                                           static long long now_ns ( ) ;
static void platform_init ( )                                                                                           ;  static  void  * mem_copy (
void * dst , const void * src                                                                                           , u64 n ) { char * d = ( char
*  ) dst ; const char * s = (                                                                                           const  char  *  ) src ; for (
u64  i = 0 ; i < n ; ++ i ) d                                                                                           [  i ] = s [ i ] ; return dst
;  } struct View { const char                                                                                           *  p ; u64 n ; } ; static u64
slen ( const char * s ) { u64                                                                                           n  =  0  ; while ( s [ n ] !=
'\0'  )  ++  n ; return n ; }                                                                                           static  bool view_eq ( View v
,  const char * s ) { u64 i =                                                                                           0  ; while ( i < v . n && s [
i ] != '\0' && v . p [ i ] ==                                                                                           s  [ i ] ) ++ i ; return i ==
v  . n && s [ i ] == '\0' ; }                                                                                           static  bool parse_u64 ( View
v  , u64 & out ) { if ( v . n                                                                                           ==  0  )  return  false ; u64
value = 0 ; for ( u64 i = 0 ;                                                                                           i  <  v  . n ; ++ i ) { const
char c = v . p [ i ] ; if ( c                                                                                           <  '0'  ||  c  > '9' ) return
false  ;  const u64 digit = (                                                                                           u64  )  (  c  -  '0' ) ; if (
value           >           (                                                                                           0xFFFFFFFFFFFFFFFFull - digit
) / 10 ) return false ; value                                                                                           =  value * 10 + digit ; } out
=  value  ;  return  true ; }                                                                                           enum  { kBlockSize = 1u << 20
,  kBaseCap  =  1u  <<  22  ,                                                                                           kSepCap = 1u << 17 , kLineCap
= ( 1u << 22 ) + ( 1u << 17 )                                                                                           }  ;  static  char  g_base  [
kBaseCap   ]  ;  static  char                                                                                           g_sep  [  kSepCap  ] ; static
char  g_line  [  kLineCap ] ;                                                                                           static    char    g_block   [
kBlockSize  ]  ;  static  u64                                                                                           g_base_len  =  0 ; static u64
g_sep_len  =  0 ; static long                                                                                           long  g_start_ns = 0 ; static
const   char   kHint  [  ]  =                                                                                           "Try 'yyes --help' for more "
"information.\n"   ;   static                                                                                           const char kVersionText [ ] =
"yyes 1.0.0\n"                                                                                                          "C++20 clean-room "
"reimplementation of GNU "                                                                                              "yes, now"
" with feelings.\n"  ; static                                                                                           const char * const kMoodNames
                              [  9 ] = { "none" , "excited"                               ,  "polite"  ,  "sarcastic" ,
                              "sleepy"  ,  "existential"  ,                               "pirate"  , "shy" , "chaos" }
                              ;  static  const char * const                               kPolite [ 5 ] = { ", please."
                              ,       ", thank you."      ,                               ", if you don't mind."      ,
                              ", kind sir."  , ", madam." }                               ;  static  const char * const
                              kSarcastic   [   5   ]   =  {                               ", obviously."              ,
                              ", sure, whatever."         ,                               ". shocking."               ,
                              ", oh, absolutely."         ,                               ", no doubt at all."    }   ;
                              static  const  char  *  const                               kSleepy  [  5  ]  = { "..." ,
                              "... (yawn)"  ,  "... zzz"  ,                               "... five more minutes..."  ,
                              "..." } ; static const char *                               const  kExistential [ 4 ] = {
                              ", but does it even matter?"                                ,
                              "... what is \"y\", really?"                                ,       " (probably)."      ,
                              ", in this economy?"    }   ;                               static  const  char  *  const
                              kShy  [  4  ] = { ", um..." ,                               "... sorry." , ", i guess..."
                              , "?" } ; static const char *                               const kChaos [ 11 ] = { "!" ,
                              "!!" , "!!!" , "?!" , "???" ,                               " (trust me)"               ,
                              " (source: trust me bro)"   ,                               ", allegedly."  , ", or not."
                              ,       " (probably)"       ,                               " \xC2\xAF\\_(ツ)_/\xC2\xAF" }
                              ;  static  const char * const                               kColors  [ 6 ] = { "\x1b[31m"
                              ,  "\x1b[32m"  , "\x1b[33m" ,                               "\x1b[34m"   ,  "\x1b[35m"  ,
                              "\x1b[36m" } ; struct Options                               {  const  char  *  sep  ; u64
                              sep_len ; u64 max_lines ; u64                               max_bytes  ;  u64  seed ; int
                              mood  ; bool lines_set ; bool                               bytes_set  ;  bool seed_set ;
                              bool     escapes    ;    bool                               zero_terminated ; bool yell ;
                              bool stutter ; bool rainbow ;                               bool stats ; int first_word ;
                              int  argc ; char * * argv ; }                               ;  struct  Out { char * buf ;
                              u64  len  ;  u64  cap  ;  } ;                               static void out_bytes ( Out &
                              o  , const char * s , u64 n )                               {  if ( o . len + n > o . cap
                              )  n  =  o  . cap - o . len ;                               mem_copy  ( o . buf + o . len
                              ,  s , n ) ; o . len += n ; }                               static void out_str ( Out & o
                                                            ,   const   char   *  s  )  {
                                                            out_bytes  ( o , s , slen ( s
                                                            )  ) ; } static void out_char
                                                            (  Out  &  o  ,  char  c  ) {
                                                            out_bytes ( o , & c , 1 ) ; }
                                                            static  int fail ( const char
                                                            * pre , View mid , const char
                                                            * post ) { char buf [ 768 ] ;
                                                            Out  o  {  buf , 0 , sizeof (
                                                            buf  )  }  ;  out_str  (  o ,
                                                            "yyes: "  )  ;  out_str ( o ,
                                                            pre ) ; out_bytes ( o , mid .
                                                            p , mid . n ) ; out_str ( o ,
                                                            post ) ; out_str ( o , "\n" )
                                                            ; sys_write ( 2 , o . buf , o
                                                            .  len  )  ;  sys_write ( 2 ,
                                                            kHint  , sizeof ( kHint ) - 1
                                                            ) ; return 0 ; } static const
                                                            char     kHelp    [    ]    =
                                                            "Usage: yyes [OPTION]... "
                                                            "[STRING]...\n"
                                                            "Repeatedly output a line "
                                                            "with all specified "
                                                            "STRING(s), or 'y'.\n"   "\n"
                                                            "Core options:\n"
                                                            "  -n, --lines=N            "
                                                            "output N lines, then stop\n"
                                                            "  -c, --bytes=N            "
                                                            "output at most N bytes, "
                                                            "then stop\n"
                                                            "  -S, --separator=STR      "
                                                            "use STR as the line "
                                                            "separator (default: "
                                                            "newline)\n"
                                                            "  -z, --zero-terminated    "
                                                            "use NUL as the line "
                                                            "separator\n"
                                                            "  -e, --escapes            "
                                                            "interpret backslash "
                                                            "escapes in STRING and "
                                                            "separator\n"
                                                            "                           "
                                                            "(\\n \\t \\r \\0 \\xHH "
                                                            "\\NNN \\e ...)\n"
                                                            "      --stats              "
                                                            "print line/byte/throughput "
                                                            "statistics on exit\n"   "\n"
                                                            "Fun options:\n"
                                                            "  -m, --mood=NAME          "
                                                            "excited, polite, "
                                                            "sarcastic, sleepy, "
                                                            "existential,\n"
                                                            "                           "
                                                            "pirate, shy, chaos\n"
                                                            "      --yell               "
                                                            "SHOUT EVERY LINE!!!\n"
                                                            "      --stutter            "
                                                            "s-s-stutter the first "
                                                            "letter\n"
                                                            "      --rainbow            "
                                                            "color each line with "
                                                            "cycling ANSI colors\n"
                                                            "      --seed=N             "
















"seed for chaos randomness "                                                                                            "(reproducible)\n"       "\n"
"Other options:\n"                                                                                                      "  -h, --help               "
"display this help and "                                                                                                "exit\n"
"  -V, --version            "                                                                                           "output version information "
"and exit\n"             "\n"                                                                                           "Examples:\n"
"  yyes                     "                                                                                           " y, forever\n"
"  yyes -n 3 i agree        "                                                                                           " i agree, three times\n"
"  yyes -m pirate -n 2      "                                                                                           " aye, y! / aye, y, yarr!\n"
"  yyes -m chaos --seed 42 "                                                                                            "-n 5\n"
"  yyes -n 100000 | wc -l   "                                                                                           " 100000\n"   ;   static  int
hex_val  (  char c ) { if ( c                                                                                           >= '0' && c <= '9' ) return c
- '0' ; if ( c >= 'a' && c <=                                                                                           'f'  )  return c - 'a' + 10 ;
if  (  c >= 'A' && c <= 'F' )                                                                                           return  c - 'A' + 10 ; return
-    1   ;   }   static   u64                                                                                           decode_escapes ( const char *
in  ,  u64 len , char * out ,                                                                                           u64 cap ) { u64 n = 0 ; for (
u64  i = 0 ; i < len ; ++ i )                                                                                           {  const  char c = in [ i ] ;
if  (  c  != '\\' || i + 1 >=                                                                                           len  ) { if ( n < cap ) out [
n  ++  ]  =  c ; continue ; }                                                                                           const  char e = in [ ++ i ] ;
char  simple = 0 ; switch ( e                                                                                           )  { case 'n' : simple = '\n'
; break ; case 't' : simple =                                                                                           '\t'  ;  break  ;  case 'r' :
simple  = '\r' ; break ; case                                                                                           'a' : simple = '\a' ; break ;
case  'b'  :  simple = '\b' ;                                                                                           break  ;  case 'f' : simple =
'\f'  ;  break  ;  case 'v' :                                                                                           simple  = '\v' ; break ; case
'e' : simple = '\x1b' ; break                                                                                           ; case '\\' : simple = '\\' ;
break  ;  default : break ; }                                                                                           if ( simple != 0 ) { if ( n <
cap ) out [ n ++ ] = simple ;                                                                                           continue  ; } if ( e == 'x' )
{  int value = 0 ; int digits                                                                                           = 0 ; while ( digits < 2 && i
+  1  < len ) { const int d =                                                                                           hex_val ( in [ i + 1 ] ) ; if
(  d  <  0  )  break ; ++ i ;                                                                                           value  =  value * 16 + d ; ++
digits ; } if ( digits == 0 )                                                                                           { if ( n < cap ) out [ n ++ ]
= '\\' ; if ( n < cap ) out [                                                                                           n  ++ ] = 'x' ; } else if ( n
                              <  cap  )  { out [ n ++ ] = (                               char ) value ; } continue ; }
                              if ( e >= '0' && e <= '7' ) {                               int  value  =  e  - '0' ; int
                              digits = 1 ; while ( digits <                               3  && i + 1 < len && in [ i +
                              1 ] >= '0' && in [ i + 1 ] <=                               '7'  ) { ++ i ; value = value
                              * 8 + ( in [ i ] - '0' ) ; ++                               digits ; } if ( n < cap ) out
                              [ n ++ ] = ( char ) ( value &                               0xFF  ) ; continue ; } if ( n
                              < cap ) out [ n ++ ] = '\\' ;                               if ( n < cap ) out [ n ++ ] =
                              e ; } return n ; } struct Rng                               { u64 state ; void seed ( u64
                              v  )  {  state  =  v  ==  0 ?                               0x9E3779B97F4A7C15ull : v ; }
                              u64  next  (  )  {  u64 z = (                               state                      +=
                              0x9E3779B97F4A7C15ull ) ; z =                               (  z  ^  (  z  >>  30  )  ) *
                              0xBF58476D1CE4E5B9ull ; z = (                               z   ^   (  z  >>  27  )  )  *
                              0x94D049BB133111EBull       ;                               return  z  ^  ( z >> 31 ) ; }
                              u64  below ( u64 n ) { return                               n == 0 ? 0 : next ( ) % n ; }
                              }  ; static void append_u64 (                               Out  & o , u64 v ) { char tmp
                              [  24  ] ; int n = 0 ; if ( v                               ==  0  ) tmp [ n ++ ] = '0' ;
                              while  ( v > 0 ) { tmp [ n ++                               ]  = ( char ) ( '0' + ( int )
                              (  v  %  10 ) ) ; v /= 10 ; }                               while  ( n > 0 ) out_char ( o
                              ,  tmp  [ -- n ] ) ; } static                               void append_fixed ( Out & o ,
                              double  v  , int decimals ) {                               if  (  ! ( v < 1.0e16 ) ) v =
                              1.0e16  ;  const  u64 scale =                               decimals  == 2 ? 100 : 1000 ;
                              const u64 q = ( u64 ) ( v * (                               double  )  scale  +  0.5  ) ;
                              append_u64  ( o , q / scale )                               ;  out_char ( o , '.' ) ; u64
                              frac  = q % scale ; u64 div =                               scale  / 10 ; while ( div > 0
                              ) { out_char ( o , ( char ) (                               '0'  + ( int ) ( ( frac / div
                              )  % 10 ) ) ) ; div /= 10 ; }                               }  static  void print_stats (
                              u64  lines  ,  u64  bytes ) {                               const double mib = ( double )
                              bytes  /  1048576.0  ; double                               secs  = ( double ) ( now_ns (
                              ) - g_start_ns ) / 1.0e9 ; if                               (  ! ( secs > 1.0e-9 ) ) secs
                              = 1.0e-9 ; char buf [ 256 ] ;                               Out  o  {  buf , 0 , sizeof (
                              buf  )  }  ;  out_str  (  o ,                               "yyes: " ) ; append_u64 ( o ,
                                                            lines  )  ;  out_str  (  o  ,
                                                            " lines, " ) ; append_u64 ( o
                                                            ,  bytes  )  ;  out_str ( o ,
                                                            " bytes (" ) ; append_fixed (
                                                            o , mib , 2 ) ; out_str ( o ,
                                                            " MiB) in "  ) ; append_fixed
                                                            (  o , secs , 3 ) ; out_str (
                                                            o , " s (" ) ; append_fixed (
                                                            o  ,  mib  /  secs  ,  2  ) ;
                                                            out_str ( o , " MiB/s)\n" ) ;
                                                            sys_write ( 2 , o . buf , o .
                                                            len   )   ;   }  static  bool
                                                            is_alpha  ( char c ) { return
                                                            ( c >= 'a' && c <= 'z' ) || (
                                                            c  >=  'A'  && c <= 'Z' ) ; }
                                                            static  Rng  g_rng  ;  static
                                                            const  Options  * g_opt = 0 ;
                                                            static  u64 render_line ( u64
                                                            index ) { const Options & o =
                                                            *  g_opt ; Out w { g_line , 0
                                                            ,  kLineCap } ; if ( o . mood
                                                            ==  6 ) out_str ( w , "aye, "
                                                            )  ;  if  (  o  .  stutter &&
                                                            g_base_len  > 0 && is_alpha (
                                                            g_base [ 0 ] ) ) { const char
                                                            f = g_base [ 0 ] ; out_char (
                                                            w  , f ) ; out_char ( w , '-'
                                                            )  ;  out_char  (  w  , f ) ;
                                                            out_char  (  w  ,  '-'  ) ; }
                                                            out_bytes  (  w  ,  g_base  ,
                                                            g_base_len ) ; const u64 pick
                                                            = index ; switch ( o . mood )
                                                            {  case 1 : { const u64 marks
                                                            =  pick % 3 + 1 ; for ( u64 k
                                                            =  0  ;  k  <  marks ; ++ k )
                                                            out_char  ( w , '!' ) ; break
                                                            ;  }  case  2 : out_str ( w ,
                                                            kPolite  [  pick  %  5  ] ) ;
                                                            break  ; case 3 : out_str ( w
                                                            , kSarcastic [ pick % 5 ] ) ;
                                                            break  ; case 4 : out_str ( w
                                                            ,  kSleepy  [  pick % 5 ] ) ;
                                                            break  ; case 5 : out_str ( w
                                                            , kExistential [ pick % 4 ] )
                                                            ;  break ; case 6 : out_str (
                                                            w  ,  pick  %  2 == 0 ? "!" :
                                                            ", yarr!"  ) ; break ; case 7
                                                            : out_str ( w , kShy [ pick %
                                                            4  ]  )  ; break ; case 8 : {
                                                            for ( u64 k = 0 ; k < w . len
                                                            ; ++ k ) { const char c = w .
                                                            buf  [ k ] ; if ( c >= 'A' &&
                                                            c  <=  'Z'  )  { if ( g_rng .
                                                            next  ( ) & 1 ) w . buf [ k ]
                                                            =  ( char ) ( c - 'A' + 'a' )
                                                            ;  }  else if ( c >= 'a' && c
                                                            <=  'z' ) { if ( g_rng . next
                                                            (  )  & 1 ) w . buf [ k ] = (
                                                            char  ) ( c - 'a' + 'A' ) ; }
                                                            }  out_str  (  w  ,  kChaos [
                                                            g_rng  .  below  ( 11 ) ] ) ;
                                                            break ; } default : break ; }
                                                            if ( o . yell ) { for ( u64 k
















=  0 ; k < w . len ; ++ k ) { if  ( w . buf [ k ] >= 'a' && w  .  buf  [ k ] <= 'z' ) w . buf  [  k  ] = ( char ) ( w . buf  [  k ] - 'a' + 'A' ) ; }
const  u64 marks = pick % 3 + 1  ;  for  (  u64 k = 0 ; k < marks ; ++ k ) out_char ( w , '!'  ) ; } if ( o . rainbow ) {   const   char  *  color  =
kColors  [ pick % 6 ] ; const u64 cl = slen ( color ) ; for (  u64  k = w . len ; k > 0 ; -- k ) w . buf [ k - 1 + cl ] =  w  .  buf  [  k  -  1  ] ;
mem_copy  ( w . buf , color , cl  )  ;  w  .  len  +=  cl ; out_str ( w , "\x1b[0m" ) ; } out_bytes   (  w  ,  g_sep  , g_sep_len  ) ; return w . len
; } static int write_fail ( ) {   const   char   m  [  ]  = "yyes: write error\n"       ; sys_write  ( 2 , m , sizeof ( m  )  -  1  )  ; return 1 ; }
static  u64  lines_to_bytes (
u64 lines , u64 record ) { if
(  record  !=  0  &&  lines >
0xFFFFFFFFFFFFFFFFull       /
record     )     {     return
0xFFFFFFFFFFFFFFFFull   ;   }
return  lines  *  record  ; }
static  int  run_fast  (  u64
record_len  ) { const Options
&   o   =  *  g_opt  ;  if  (
record_len  == 0 ) { if ( o .
stats ) print_stats ( 0 , 0 )
;  return  0  ;  } mem_copy (
g_line  , g_base , g_base_len
)   ;  mem_copy  (  g_line  +
g_base_len    ,    g_sep    ,
g_sep_len ) ; u64 block_len =
record_len  ;  const  char  *
block   =   g_line   ;  if  (
record_len  <= kBlockSize ) {
const u64 reps = kBlockSize /
record_len ; block_len = reps
*  record_len  ;  mem_copy  (
g_block , g_line , record_len
) ; u64 filled = record_len ;
while  ( filled < block_len )
{  u64  chunk  =  block_len -
filled  ; if ( chunk > filled
) chunk = filled ; mem_copy (
g_block  + filled , g_block ,
chunk ) ; filled += chunk ; }
block   =  g_block  ;  }  u64
bytes_done    =   0   ;   u64
lines_done  = 0 ; for ( ; ; )
{  if  (  o  .  lines_set  &&
lines_done >= o . max_lines )
break ; u64 chunk = block_len
; if ( o . bytes_set ) { if (
bytes_done >= o . max_bytes )
break ; const u64 remaining =
o  . max_bytes - bytes_done ;
if  (  chunk  >  remaining  )
chunk  = remaining ; } if ( o
. lines_set ) { const u64 cap
=   lines_to_bytes   (   o  .
max_lines   -   lines_done  ,
record_len  )  ; if ( chunk >
cap  )  chunk  = cap ; } if (
chunk  ==  0 ) break ; if ( !
sys_write ( 1 , block , chunk
)  )  return write_fail ( ) ;
bytes_done    +=    chunk   ;
lines_done   =  bytes_done  /
record_len  ;  if  (  chunk <
block_len  ) break ; } if ( o
.   stats   )  print_stats  ( lines_done  ,  bytes_done ) ; return   0  ;  }  static  int run_fun ( ) { const Options & o  = * g_opt ; u64 lines_done
=  0  ;  u64 bytes_done = 0 ; u64  used = 0 ; for ( ; ; ) { if   (   o   .  lines_set  && lines_done >= o . max_lines ) break ; if ( o . bytes_set &&
bytes_done >= o . max_bytes ) break   ;  const  u64  len  = render_line  ( lines_done ) ; u64   take   =   len  ;  bool truncated  = false ; if ( o .
bytes_set   )   {  const  u64 remaining  =  o . max_bytes - bytes_done  ;  if  (  take  > remaining    )   {   take   = remaining  ; truncated = true
;  }  } u64 off = 0 ; while ( off  <  take ) { if ( used == kBlockSize   )   {   if  (  ! sys_write  (  1  ,  g_block , used  ) ) return write_fail (
)  ; used = 0 ; } u64 space =
kBlockSize - used ; u64 piece
=  take  - off ; if ( piece >
space   )  piece  =  space  ;
mem_copy  (  g_block + used ,
g_line + off , piece ) ; used
+=  piece  ; off += piece ; }
bytes_done  +=  take  ;  if (
truncated   )   break   ;  ++
lines_done  ; } if ( used > 0
)  {  if  ( ! sys_write ( 1 ,
g_block  ,  used  )  ) return
write_fail  (  ) ; } if ( o .
stats    )    print_stats   (
lines_done  ,  bytes_done ) ;
return   0  ;  }  static  int
mood_index ( View v ) { for (
int  i = 0 ; i < 9 ; ++ i ) {
if ( view_eq ( v , kMoodNames
[ i ] ) ) return i ; } return
-    1   ;   }   static   int
reject_value  ( View name ) {
fail  ( "option '--" , name ,
"' doesn't allow an argument"
) ; return - 1 ; } static int
parse_args  ( int argc , char
*  *  argv  , Options & o ) {
bool done = false ; for ( int
i  =  1 ; i < argc ; ++ i ) {
const  View  a { argv [ i ] ,
slen  ( argv [ i ] ) } ; if (
! done && a . n == 2 && a . p
[  0  ] == '-' && a . p [ 1 ]
==  '-'  )  {  done  = true ;
continue ; } if ( ! done && a
. n > 2 && a . p [ 0 ] == '-'
&&  a  .  p  [ 1 ] == '-' ) {
const View body { a . p + 2 ,
a  .  n  -  2 } ; View name =
body  ; View inline_value { 0
,  0  }  ;  bool has_inline =
false ; for ( u64 k = 0 ; k <
body . n ; ++ k ) { if ( body
. p [ k ] == '=' ) { name . p
=  body  . p ; name . n = k ;
inline_value . p = body . p +
k  +  1  ; inline_value . n =
body . n - k - 1 ; has_inline
=  true  ;  break  ; } } if (
view_eq ( name , "help" ) ) {
if   (  has_inline  )  return
reject_value   (   name  )  ;
sys_write   (  1  ,  kHelp  ,
sizeof  (  kHelp  )  -  1 ) ;
return  1  ; } if ( view_eq (
name  ,  "version" ) ) { if ( has_inline      )      return reject_value   (   name  )  ; sys_write  ( 1 , kVersionText , sizeof ( kVersionText ) - 1
) ; return 1 ; } if ( view_eq (  name  , "stats" ) ) { if ( has_inline      )      return reject_value  (  name ) ; o . stats  =  true ; continue ; }
if  ( view_eq ( name , "yell" )  )  {  if  (  has_inline  ) return  reject_value ( name ) ;  o . yell = true ; continue ;  }  if  (  view_eq ( name ,
"stutter"   )   )   {   if  ( has_inline      )      return reject_value  (  name ) ; o . stutter = true ; continue ; } if   (   view_eq   (  name  ,
"rainbow"   )   )   {   if  ( has_inline      )      return reject_value  (  name ) ; o . rainbow = true ; continue ; } if   (   view_eq   (  name  ,
















"escapes"   )   )   {   if  ( has_inline      )      return reject_value  (  name ) ; o . escapes = true ; continue ; } if   (   view_eq   (  name  ,
"zero-terminated"  ) ) { if ( has_inline      )      return reject_value  (  name ) ; o . zero_terminated   =   true  ; continue   ;   }  const  bool
wants_value  = view_eq ( name , "lines" ) || view_eq ( name , "bytes" ) || view_eq ( name ,  "seed" ) || view_eq ( name ,  "separator" ) || view_eq (
name  , "mood" ) ; View value {  0 , 0 } ; if ( wants_value ) { if ( has_inline ) { value =  inline_value ; } else if ( i  + 1 < argc ) { value . p =
argv  [  ++ i ] ; value . n = slen ( value . p ) ; } else { fail  ( "option '--" , name , "' requires an argument"  ) ; return - 1 ; } } if ( view_eq
( name , "lines" ) ) { if ( !
parse_u64   (  value  ,  o  .
max_lines   )   )  {  fail  (
"invalid number of lines: '"
,  value , "'" ) ; return - 1
;  } o . lines_set = true ; }
else  if  (  view_eq ( name ,
"bytes"   )   )   {  if  (  !
parse_u64   (  value  ,  o  .
max_bytes   )   )  {  fail  (
"invalid number of bytes: '"
,  value , "'" ) ; return - 1
;  } o . bytes_set = true ; }
else  if  (  view_eq ( name ,
"seed" ) ) { if ( ! parse_u64
( value , o . seed ) ) { fail
( "invalid seed: '" , value ,
"'"  )  ;  return - 1 ; } o .
seed_set = true ; } else if (
view_eq  ( name , "separator"
) ) { o . sep = value . p ; o
.  sep_len  =  value  . n ; }
else  if  (  view_eq ( name ,
"mood"  ) ) { const int which
= mood_index ( value ) ; if (
which   <   0   )  {  fail  (
"unknown mood: '"  ,  value ,
"'"  )  ;  return - 1 ; } o .
mood  = which ; } else { fail
( "unrecognized option '--" ,
name , "'" ) ; return - 1 ; }
continue ; } if ( ! done && a
. n > 1 && a . p [ 0 ] == '-'
) { for ( u64 k = 1 ; k < a .
n ; ++ k ) { const char c = a
. p [ k ] ; if ( c == 'h' ) {
sys_write   (  1  ,  kHelp  ,
sizeof  (  kHelp  )  -  1 ) ;
return  1 ; } if ( c == 'V' )
{    sys_write    (    1    ,
kVersionText   ,   sizeof   (
kVersionText ) - 1 ) ; return
1  ;  } if ( c == 'e' ) { o .
escapes = true ; continue ; }
if  (  c  ==  'z'  )  {  o  .
zero_terminated   =   true  ;
continue ; } char cb = c ; if
(  c  != 'n' && c != 'c' && c
!= 'S' && c != 'm' ) { fail (
"invalid option -- '"  , View
{ & cb , 1 } , "'" ) ; return
-  1 ; } View value { 0 , 0 }
;  if  (  k  +  1 < a . n ) {
value  .  p = a . p + k + 1 ;
value . n = a . n - k - 1 ; k
= a . n ; } else if ( i + 1 < argc  )  { value . p = argv [ ++  i  ] ; value . n = slen ( value . p ) ; } else { fail ( "option requires an "
"argument -- '" , View { & cb ,  1 } , "'" ) ; return - 1 ; }  if  (  c == 'n' ) { if ( ! parse_u64   (  value  ,  o  . max_lines   )   )  {  fail  (
"invalid number of lines: '"  ,  value , "'" ) ; return - 1 ;  } o . lines_set = true ; } else if ( c == 'c' ) { if ( ! parse_u64   (  value  ,  o  .
max_bytes   )   )  {  fail  ( "invalid number of bytes: '"  ,  value , "'" ) ; return - 1 ;  } o . bytes_set = true ; } else  if  (  c == 'S' ) { o .
sep = value . p ; o . sep_len =  value . n ; } else { const int   which  =  mood_index  ( value  ) ; if ( which < 0 ) { fail  (  "unknown mood: '"  ,
                                                                                                                        value  , "'" ) ; return - 1 ;
                                                                                                                        }  o  .  mood  =  which ; } }
                                                                                                                        continue ; } o . first_word =
                                                                                                                        i  ;  break  ; } return 0 ; }
                                                                                                                        static  int run ( Options & o
                                                                                                                        )  { g_opt = & o ; g_start_ns
                                                                                                                        =  now_ns  (  )  ;  if  ( o .
                                                                                                                        first_word < o . argc ) { u64
                                                                                                                        n  =  0  ;  for ( int i = o .
                                                                                                                        first_word  ;  i < o . argc ;
                                                                                                                        ++  i  )  {  if  (  i  != o .
                                                                                                                        first_word  && n < kBaseCap )
                                                                                                                        g_base  [  n ++ ] = ' ' ; u64
                                                                                                                        len = slen ( o . argv [ i ] )
                                                                                                                        ;  if  ( n + len > kBaseCap )
                                                                                                                        len = kBaseCap - n ; mem_copy
                                                                                                                        ( g_base + n , o . argv [ i ]
                                                                                                                        ,  len  )  ;  n  +=  len  ; }
                                                                                                                        g_base_len  =  n  ;  } else {
                                                                                                                        g_base   [   0   ]  =  'y'  ;
                                                                                                                        g_base_len  =  1 ; } if ( o .
                                                                                                                        escapes   )  {  g_base_len  =
                                                                                                                        decode_escapes   (  g_base  ,
                                                                                                                        g_base_len    ,    g_base   ,
                                                                                                                        kBaseCap   )  ;  g_sep_len  =
                                                                                                                        decode_escapes  ( o . sep , o
                                                                                                                        . sep_len , g_sep , kSepCap )
                                                                                                                        ; } else { mem_copy ( g_sep ,
                                                                                                                        o  .  sep  ,  o . sep_len ) ;
                                                                                                                        g_sep_len  =  o . sep_len ; }
                                                                                                                        if  ( o . zero_terminated ) {
                                                                                                                        g_sep [ 0 ] = 0 ; g_sep_len =
                                                                                                                        1  ;  } u64 entropy = ( u64 )
                                                                                                                        now_ns ( ) ^ ( u64 ) ( void *
                                                                                                                        )  & o ; entropy ^= ( u64 ) (
                                                                                                                        uint    )    o   .   argc   *
                                                                                                                        0x9E3779B97F4A7C15ull ; g_rng
                                                                                                                        .  seed  ( o . seed_set ? o .
                                                                                                                        seed : entropy ) ; const bool
                                                                                                                        fun  =  o  . mood != 0 || o .
                                                                                                                        yell  ||  o  . stutter || o .
                                                                                                                        rainbow  ;  if ( fun ) return
                                                                                                                        run_fun ( ) ; return run_fast
                                                                                                                        (  g_base_len + g_sep_len ) ;
                                                                                                                        }  int main ( int argc , char
                                                                                                                        *  * argv ) { platform_init (
                                                                                                                        ) ; Options o { } ; o . sep =
                                                                                                                        "\n"  ; o . sep_len = 1 ; o .
                                                                                                                        mood  =  0 ; o . first_word =
                                                                                                                        argc  ; o . argc = argc ; o .
                                                                                                                        argv   =  argv  ;  const  int
                                                                                                                        status  = parse_args ( argc ,
                                                                                                                        argv  , o ) ; if ( status < 0
                                                                                                                        )  return 1 ; if ( status > 0
                                                                                                                        ) return 0 ; return run ( o )
;                           }





// yyes - a clean-room reimplementation of GNU yes, with moods.
// No includes, no dependencies: every helper here is written from scratch.
// Build: c++ -std=c++20 -O2 -o yyes main.cpp
#if defined(_WIN32)
extern "C" int _write(int, const void*, uint);
extern "C" int _setmode(int, int);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long*);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long*);
static int sys_write(int fd, const void* p, u64 n) {
  while (n > 0) {
    uint k = n > (1u << 30) ? (1u << 30) : (uint)n;
    int r = _write(fd, p, k);
    if (r <= 0) return 0;
    p = (const char*)p + (uint)r;
    n -= (u64)(uint)r;
  }
  return 1;
}
static long long now_ns() {
  static long long freq = 0;
  long long ticks = 0;
  if (freq == 0) QueryPerformanceFrequency(&freq);
  QueryPerformanceCounter(&ticks);
  return (ticks / freq) * 1000000000LL + ((ticks % freq) * 1000000000LL) / freq;
}
static void platform_init() { _setmode(1, 0x8000); }
#else
extern "C" long write(int, const void*, ulong);
extern "C" int clock_gettime(int, void*);
#if defined(__APPLE__)
extern "C" int* __error(void);
static int* os_errno() { return __error(); }
#else
extern "C" int* __errno_location(void);
static int* os_errno() { return __errno_location(); }
#endif
struct ts_lite { long long sec; long nsec; };
static int sys_write(int fd, const void* p, u64 n) {
  while (n > 0) {
    ulong k = n > (1u << 30) ? (1u << 30) : (ulong)n;
    long r = write(fd, p, k);
    if (r < 0) {
      if (*os_errno() == 4) continue;
      return 0;
    }
    if (r == 0) return 0;
    p = (const char*)p + (u64)r;
    n -= (u64)r;
  }
  return 1;
}
static long long now_ns() {
  ts_lite t{0, 0};
  clock_gettime(0, &t);
  return t.sec * 1000000000LL + (long long)t.nsec;
}
static void platform_init() {}
#endif
