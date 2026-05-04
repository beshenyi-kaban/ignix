/* ===================================================================== */
/*  ignix : types.inc                                                    */
/*  Common scalar / record types, status codes, configuration literals.  */
/*  This file is %INCLUDE'd by every module; keep it self-contained.     */
/* ===================================================================== */

/* --- fixed-width type aliases ---------------------------------------- */
DECLARE  U8        LITERALLY 'BYTE';
DECLARE  U16       LITERALLY 'WORD';
DECLARE  U32       LITERALLY 'DWORD';
DECLARE  S16       LITERALLY 'INTEGER';
DECLARE  PTR       LITERALLY 'POINTER';
DECLARE  BOOL      LITERALLY 'BYTE';   /* 0 = FALSE, non-zero = TRUE   */

DECLARE  TRUE$VAL  LITERALLY '0FFH';
DECLARE  FALSE$VAL LITERALLY '00H';

/* --- engineering-unit scaling ---------------------------------------- */
/* Process variables are carried as 16-bit signed counts in 0.1-unit     */
/* resolution unless noted: temperature in 0.1 degC, pressure in 0.01    */
/* inches w.c., flow in 0.1 SCFH.  ADC raw counts are 12-bit unsigned    */
/* in U16, left-justified by io$read$ai.                                 */
DECLARE  EU$SCALE        LITERALLY '10';   /* 1 EU = 10 raw ticks       */
DECLARE  ADC$FULLSCALE   LITERALLY '4095'; /* 12-bit ADC                */

/* --- scheduler tick -------------------------------------------------- */
/* The scheduler runs on a 10 ms hardware tick (Timer 2, 100 Hz).        */
/* All soft timers are expressed in milliseconds and converted on the   */
/* fly via MS$TO$TICKS().  Values up to 65535 ms are representable.     */
DECLARE  TICK$MS         LITERALLY '10';
MS$TO$TICKS:  PROCEDURE (MS) WORD;
    DECLARE MS WORD;
    RETURN MS / TICK$MS;
END MS$TO$TICKS;

/* --- standard status codes ------------------------------------------- */
DECLARE  ST$OK              LITERALLY '00H';
DECLARE  ST$BUSY            LITERALLY '01H';
DECLARE  ST$TIMEOUT         LITERALLY '02H';
DECLARE  ST$BADPARAM        LITERALLY '03H';
DECLARE  ST$NOT$READY       LITERALLY '04H';
DECLARE  ST$IO$FAULT        LITERALLY '10H';
DECLARE  ST$RANGE$FAULT     LITERALLY '11H';
DECLARE  ST$CRC$FAULT       LITERALLY '12H';
DECLARE  ST$PROOF$FAILED    LITERALLY '20H';
DECLARE  ST$FLAME$LOST      LITERALLY '21H';
DECLARE  ST$AIRFLOW$LOSS    LITERALLY '22H';
DECLARE  ST$LOCKOUT         LITERALLY '0FFH';

/* --- sequence states ------------------------------------------------- */
DECLARE  S$IDLE             LITERALLY '00H';
DECLARE  S$STANDBY          LITERALLY '01H';
DECLARE  S$PREPURGE         LITERALLY '02H';
DECLARE  S$PILOT$TFI        LITERALLY '03H';
DECLARE  S$MAIN$TFI         LITERALLY '04H';
DECLARE  S$RUN              LITERALLY '05H';
DECLARE  S$POSTPURGE        LITERALLY '06H';
DECLARE  S$LOCKOUT$LATCH    LITERALLY '07H';

/* --- discrete I/O point identifiers --------------------------------- */
/* Numbering matches the I/O card silkscreen on the BMS-86 backplane.    */
DECLARE  DI$BURNER$DEMAND       LITERALLY '01H';
DECLARE  DI$AIRFLOW$SWITCH      LITERALLY '02H';
DECLARE  DI$LOW$GAS$PRESSURE    LITERALLY '03H';
DECLARE  DI$HIGH$GAS$PRESSURE   LITERALLY '04H';
DECLARE  DI$POC$MAIN            LITERALLY '05H';   /* proof-of-closure */
DECLARE  DI$POC$PILOT           LITERALLY '06H';
DECLARE  DI$HI$LIMIT            LITERALLY '07H';
DECLARE  DI$LO$WATER            LITERALLY '08H';
DECLARE  DI$ESD$PUSHBUTTON      LITERALLY '09H';
DECLARE  DI$RESET$PUSHBUTTON    LITERALLY '0AH';

DECLARE  DO$PILOT$VALVE         LITERALLY '01H';
DECLARE  DO$MAIN$SSOV1          LITERALLY '02H';
DECLARE  DO$MAIN$SSOV2          LITERALLY '03H';
DECLARE  DO$BLOWER              LITERALLY '04H';
DECLARE  DO$IGNITION$XFMR       LITERALLY '05H';
DECLARE  DO$ALARM               LITERALLY '06H';
DECLARE  DO$RUNNING             LITERALLY '07H';

/* --- analog point identifiers ---------------------------------------- */
DECLARE  AI$STACK$TEMP          LITERALLY '01H';
DECLARE  AI$DRUM$PRESSURE       LITERALLY '02H';
DECLARE  AI$AIRFLOW             LITERALLY '03H';
DECLARE  AI$FUEL$FLOW           LITERALLY '04H';
DECLARE  AI$O2                  LITERALLY '05H';
DECLARE  AI$FLAME$UV            LITERALLY '06H';
DECLARE  AI$FLAME$IR            LITERALLY '07H';
DECLARE  AI$DAMPER$POS          LITERALLY '08H';

DECLARE  AO$DAMPER$CMD          LITERALLY '01H';
DECLARE  AO$FUEL$VALVE$CMD      LITERALLY '02H';

/* --- safety timing parameters (seconds * 100 = 10ms ticks) ----------- */
/* These match the BMS commissioning record; do not alter without a      */
/* signed parameter-change request.                                      */
DECLARE  T$PREPURGE$MS          LITERALLY '60000';   /* 60 s            */
DECLARE  T$POSTPURGE$MS         LITERALLY '15000';   /* 15 s            */
DECLARE  T$PILOT$TFI$MS         LITERALLY '10000';   /* 10 s PTFI       */
DECLARE  T$MAIN$TFI$MS          LITERALLY '4000';    /*  4 s MTFI       */
DECLARE  T$FLAME$RESPONSE$MS    LITERALLY '4000';    /* FFRT 4 s        */
DECLARE  T$VALVE$PROOF$MS       LITERALLY '5000';    /* SSOV proving    */
DECLARE  T$AIRFLOW$DEBOUNCE$MS  LITERALLY '500';

/* --- flame-quality thresholds (ADC counts) --------------------------- */
DECLARE  FLAME$ON$THRESHOLD     LITERALLY '600';
DECLARE  FLAME$OFF$THRESHOLD    LITERALLY '500';

/* --- common record types -------------------------------------------- */
DECLARE  TIMER$T STRUCTURE (
    DEADLINE   WORD,    /* tick count at which timer expires            */
    ACTIVE     BYTE );  /* TRUE while timer is armed                    */

DECLARE  EVT$T STRUCTURE (
    TS$LO      WORD,    /* timestamp, low word (10ms ticks since boot)  */
    TS$HI      WORD,
    CODE       BYTE,
    PARAM      BYTE,
    CRC        BYTE );  /* 8-bit XOR over the preceding 6 bytes         */

/* --- macros ---------------------------------------------------------- */
/* Latch a Boolean flag without read-modify-write race vs ISR.  The     */
/* underlying SBC has byte-atomic stores, so a single MOV is sufficient.*/
DECLARE  ATOMIC$SET     LITERALLY 'DISABLE';
DECLARE  ATOMIC$CLR     LITERALLY 'ENABLE';
