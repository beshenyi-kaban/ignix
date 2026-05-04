/* ===================================================================== */
/*  ignix : externs.inc                                                  */
/*  EXTERNAL declarations for every public procedure exported by the     */
/*  modules.  Modules that define a procedure declare PUBLIC; consumers  */
/*  pull this file in for the EXTERNAL form.                             */
/* ===================================================================== */

/* runtime ------------------------------------------------------------ */
RT$INIT:        PROCEDURE EXTERNAL;        END RT$INIT;
RT$TICKS:       PROCEDURE WORD EXTERNAL;   END RT$TICKS;
RT$TICKS$HI:    PROCEDURE WORD EXTERNAL;   END RT$TICKS$HI;
RT$DELAY$MS:    PROCEDURE (MS) EXTERNAL;
    DECLARE MS WORD;
END RT$DELAY$MS;
RT$ARM:         PROCEDURE (TP, MS) EXTERNAL;
    DECLARE TP POINTER;
    DECLARE MS WORD;
END RT$ARM;
RT$EXPIRED:     PROCEDURE (TP) BYTE EXTERNAL;
    DECLARE TP POINTER;
END RT$EXPIRED;

/* io ----------------------------------------------------------------- */
IO$INIT:        PROCEDURE EXTERNAL;        END IO$INIT;
IO$READ$DI:     PROCEDURE (PT) BYTE EXTERNAL;
    DECLARE PT BYTE;
END IO$READ$DI;
IO$READ$DI$DEB: PROCEDURE (PT, MS) BYTE EXTERNAL;
    DECLARE PT BYTE; DECLARE MS WORD;
END IO$READ$DI$DEB;
IO$WRITE$DO:    PROCEDURE (PT, V) EXTERNAL;
    DECLARE PT BYTE; DECLARE V BYTE;
END IO$WRITE$DO;
IO$READ$AI:     PROCEDURE (PT) WORD EXTERNAL;
    DECLARE PT BYTE;
END IO$READ$AI;
IO$WRITE$AO:    PROCEDURE (PT, V) EXTERNAL;
    DECLARE PT BYTE; DECLARE V WORD;
END IO$WRITE$AO;
IO$READBACK$OK: PROCEDURE BYTE EXTERNAL; END IO$READBACK$OK;

/* flame -------------------------------------------------------------- */
FLAME$INIT:     PROCEDURE EXTERNAL;        END FLAME$INIT;
FLAME$SAMPLE:   PROCEDURE EXTERNAL;        END FLAME$SAMPLE;
FLAME$PRESENT:  PROCEDURE BYTE EXTERNAL;   END FLAME$PRESENT;
FLAME$QUALITY:  PROCEDURE WORD EXTERNAL;   END FLAME$QUALITY;

/* fuel --------------------------------------------------------------- */
FUEL$INIT:      PROCEDURE EXTERNAL;        END FUEL$INIT;
FUEL$PROVE$CLOSED: PROCEDURE BYTE EXTERNAL; END FUEL$PROVE$CLOSED;
FUEL$OPEN$PILOT:   PROCEDURE EXTERNAL;     END FUEL$OPEN$PILOT;
FUEL$OPEN$MAIN:    PROCEDURE EXTERNAL;     END FUEL$OPEN$MAIN;
FUEL$CLOSE$ALL:    PROCEDURE EXTERNAL;     END FUEL$CLOSE$ALL;

/* purge -------------------------------------------------------------- */
PURGE$START:    PROCEDURE EXTERNAL;        END PURGE$START;
PURGE$STEP:     PROCEDURE BYTE EXTERNAL;   END PURGE$STEP;

/* ignition ----------------------------------------------------------- */
IGN$START$PILOT: PROCEDURE EXTERNAL;       END IGN$START$PILOT;
IGN$START$MAIN:  PROCEDURE EXTERNAL;       END IGN$START$MAIN;
IGN$STEP:        PROCEDURE BYTE EXTERNAL;  END IGN$STEP;

/* modulation --------------------------------------------------------- */
MOD$INIT:       PROCEDURE EXTERNAL;        END MOD$INIT;
MOD$SET$SP:     PROCEDURE (SP) EXTERNAL;
    DECLARE SP WORD;
END MOD$SET$SP;
MOD$STEP:       PROCEDURE EXTERNAL;        END MOD$STEP;

/* airfuel ------------------------------------------------------------ */
AF$LOOKUP$AIR:  PROCEDURE (FUEL$CMD) WORD EXTERNAL;
    DECLARE FUEL$CMD WORD;
END AF$LOOKUP$AIR;

/* flame safeguard / esd ---------------------------------------------- */
FSG$STEP:       PROCEDURE EXTERNAL;        END FSG$STEP;
FSG$STATE:      PROCEDURE BYTE EXTERNAL;   END FSG$STATE;
FSG$REQUEST$RESET: PROCEDURE EXTERNAL;     END FSG$REQUEST$RESET;
ESD$TRIP:       PROCEDURE (CAUSE) EXTERNAL;
    DECLARE CAUSE BYTE;
END ESD$TRIP;
ESD$LAST$CAUSE: PROCEDURE BYTE EXTERNAL;   END ESD$LAST$CAUSE;

/* log ---------------------------------------------------------------- */
LOG$INIT:       PROCEDURE EXTERNAL;        END LOG$INIT;
LOG$WRITE:      PROCEDURE (CODE, PARAM) EXTERNAL;
    DECLARE CODE BYTE; DECLARE PARAM BYTE;
END LOG$WRITE;
LOG$READ:       PROCEDURE (IDX, EP) BYTE EXTERNAL;
    DECLARE IDX WORD; DECLARE EP POINTER;
END LOG$READ;
LOG$COUNT:      PROCEDURE WORD EXTERNAL;   END LOG$COUNT;

/* crc ---------------------------------------------------------------- */
CRC16$MODBUS:   PROCEDURE (BUF, LEN) WORD EXTERNAL;
    DECLARE BUF POINTER; DECLARE LEN WORD;
END CRC16$MODBUS;
XOR8:           PROCEDURE (BUF, LEN) BYTE EXTERNAL;
    DECLARE BUF POINTER; DECLARE LEN WORD;
END XOR8;

/* watchdog ----------------------------------------------------------- */
WDT$INIT:       PROCEDURE EXTERNAL;        END WDT$INIT;
WDT$KICK:       PROCEDURE EXTERNAL;        END WDT$KICK;
SELFTEST$RAM:   PROCEDURE BYTE EXTERNAL;   END SELFTEST$RAM;
SELFTEST$ROM:   PROCEDURE BYTE EXTERNAL;   END SELFTEST$ROM;

/* comms -------------------------------------------------------------- */
COMMS$INIT:     PROCEDURE EXTERNAL;        END COMMS$INIT;
COMMS$POLL:     PROCEDURE EXTERNAL;        END COMMS$POLL;
