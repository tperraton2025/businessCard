#ifndef ANSI_H
#define ANSI_H

#define ANSI_MAX_LEN (10LU)

/* Regular Colors
Value 	Color #" define */
#define ANSI_TMOD_FMT_RESET "\e[0m"
#define ANSI_TMOD_FMT "\e[%lu;%lum"


#define ANSI_TMOD_BLACK "\e[0;30m"
#define ANSI_TMOD_RED "\e[0;31m"
#define ANSI_TMOD_GREEN "\e[0;32m"
#define ANSI_TMOD_YELLOW "\e[0;33m"
#define ANSI_TMOD_BLUE "\e[0;34m"
#define ANSI_TMOD_PURPLE "\e[0;35m"
#define ANSI_TMOD_CYAN "\e[0;36m"
#define ANSI_TMOD_WHITE "\e[0;37m"

/* Bold
Value 	Color */
#define ANSI_TMOD_BBLACK "\e[1;30m"
#define ANSI_TMOD_BRED "\e[1;31m"
#define ANSI_TMOD_BGREEN "\e[1;32m"
#define ANSI_TMOD_BYELLOW "\e[1;33m"
#define ANSI_TMOD_BBLUE "\e[1;34m"
#define ANSI_TMOD_BPURPLE "\e[1;35m"
#define ANSI_TMOD_BCYAN "\e[1;36m"
#define ANSI_TMOD_BWHITE "\e[1;37m"

/* Underline
Value 	Color */
#define ANSI_TMOD_UBLACK "\e[4;30m"
#define ANSI_TMOD_URED "\e[4;31m"
#define ANSI_TMOD_UGREEN "\e[4;32m"
#define ANSI_TMOD_UYELLOW "\e[4;33m"
#define ANSI_TMOD_UBLUE "\e[4;34m"
#define ANSI_TMOD_UPURPLE "\e[4;35m"
#define ANSI_TMOD_UCYAN "\e[4;36m"
#define ANSI_TMOD_UWHITE "\e[4;37m"

/* Background
Value 	Color */
#define ANSI_TMOD_BGBLACK "\e[40m "
#define ANSI_TMOD_BGRED "\e[41m "
#define ANSI_TMOD_BGGREEN "\e[42m "
#define ANSI_TMOD_BGYELLOW "\e[43m "
#define ANSI_TMOD_BGBLUE "\e[44m "
#define ANSI_TMOD_BGPURPLE "\e[45m "
#define ANSI_TMOD_BGCYAN "\e[46m "
#define ANSI_TMOD_BGWHITE "\e[47m "

/* High Intensity
Value 	Color */
#define ANSI_TMOD_HIBLACK "\e[0;90m"
#define ANSI_TMOD_HIRED "\e[0;91m"
#define ANSI_TMOD_HIGREEN "\e[0;92m"
#define ANSI_TMOD_HIYELLOW "\e[0;93m"
#define ANSI_TMOD_HIBLUE "\e[0;94m"
#define ANSI_TMOD_HIPURPLE "\e[0;95m"
#define ANSI_TMOD_HICYAN "\e[0;96m"
#define ANSI_TMOD_HIWHITE "\e[0;97m"

/* Bold High Intensity
Value 	Color */
#define ANSI_TMOD_BHIBLACK "\e[1;90m"
#define ANSI_TMOD_BHIRED "\e[1;91m"
#define ANSI_TMOD_BHIGREEN "\e[1;92m"
#define ANSI_TMOD_BHIYELLOW "\e[1;93m"
#define ANSI_TMOD_BHIBLUE "\e[1;94m"
#define ANSI_TMOD_BHIPURPLE "\e[1;95m"
#define ANSI_TMOD_BHICYAN "\e[1;96m"
#define ANSI_TMOD_BHIWHITE "\e[1;97m"

/* High Intensity backgrounds
Value 	Color */
#define ANSI_TMOD_HIBGBLACK "\e[0;100m"
#define ANSI_TMOD_HIBGRED "\e[0;101m"
#define ANSI_TMOD_HIBGGREEN "\e[0;102m"
#define ANSI_TMOD_HIBGYELLOW "\e[0;103m"
#define ANSI_TMOD_HIBGBLUE "\e[0;104m"
#define ANSI_TMOD_HIBGPURPLE "\e[0;105m"
#define ANSI_TMOD_HIBGCYAN "\e[0;106m"
#define ANSI_TMOD_HIBGWHITE "\e[0;107m"

#define MHOME "\e[H"      /** moves cursor to home position (0, 0)  */
#define MCURUPSCRL "\e M" /**   moves cursor one line up, scrolling if needed */

#define CUR_REPORT "\e[6n" /**  request cursor position (reports as "\e"[#;#R") */
#define SAVECUR1 "\e 7"    /**  save cursor position (DEC) */
#define RESTCUR1 "\e 8"    /**  restores the cursor to the last saved position (DEC) */
#define SAVECUR2 "\e[s"    /**  save cursor position (SCO) */
#define RESTCUR2 "\e[u"    /**  restores the cursor to the last saved position (SCO) */

#define ERASE_FMT "\e[%luJ"            /** 	erase in display (same as ESC[0J) */
#define ERASE_DISPLAY "\e[2J"         /** 	erase in display (same as ESC[0J) */
#define ERASE_ALL_FROM_CURSOR "\e[0J" /** 	erase from cursor until end of screen */
#define ERASE_BACK "\e[1J"            /** 	erase from cursor to beginning of screen */
#define ERASE_FULL_SCREEN "\e[2J"     /** 	erase entire screen */
#define ERASE_SAVED_LINES "\e[3J"     /** 	erase saved lines */

#define ERASE_IN_LINE "\e[K"             /** 	erase in line (same as ESC[0K) */
#define ERASE_LINE_FROM_CR "\e[0K"       /** 	erase from cursor to end of line */
#define ERASE_LINE_TO_CURS "\e[1K"       /** 	erase start of line to the cursor */
#define ERASE_FULL_LINE "\e[2K"          /** 	erase the entire line */
#define MODE_SEL(value) "\e[=" value "h" /**  	Changes the screen width or type to the mode specified by value. */
#define MODE_40x25_BW "\e[=0h"           /**  40 x 25 monochrome (text) */
#define MODE_40x25_COL "\e[=1h"          /**  40 x 25 color (text) */
#define MODE_80x25_BW "\e[=2h"           /**  80 x 25 monochrome (text) */
#define MODE_80x25_COL "\e[=3h"          /**  80 x 25 color (text) */
#define MODE_320x200_4BCOL "\e[=4h"      /**  320 x 200 4-color (graphics) */
#define MODE_320x200_BW "\e[=5h"         /**  320 x 200 monochrome (graphics) */
#define MODE_640x200_BW "\e[=6h"         /**  640 x 200 monochrome (graphics) */
#define MODE_EN_WRAP "\e[=7h"            /**  Enables line wrapping */
#define MODE_320x200_COL "\e[=13h"       /**  320 x 200 color (graphics) */
#define MODE_640x200_COL "\e[=14h"       /**  640 x 200 color (16-color graphics) */
#define MODE_640x350_BW "\e[=15h"        /**  640 x 350 monochrome (2-color graphics) */
#define MODE_640x350_16COL "\e[=16h"     /**  640 x 350 color (16-color graphics) */
#define MODE_640x480_BW "\e[=17h"        /**  640 x 480 monochrome (2-color graphics) */
#define MODE_640x480_COL "\e[=18h"       /**  640 x 480 color (16-color graphics) */
#define MODE_320x200_256COL "\e[=19h"    /**  320 x 200 color (256-color graphics) */
#define MODE "\e[={value}l"              /**  	Resets the mode by using the same values that Set Mode uses, except for 7, which disables line wrapping. The last character in this escape sequence is a lowercase L. */

#endif /* ANSI_H */