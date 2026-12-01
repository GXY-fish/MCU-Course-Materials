$NOMOD51
;------------------------------------------------------------------------------
;  This file is part of the C51 Compiler package
;  Copyright (c) 1988-2005 Keil Elektronik GmbH and Keil Software, Inc.
;------------------------------------------------------------------------------

Name    ?C_STARTUP

?C_C51STARTUP   SEGMENT   CODE
?STACK          SEGMENT   IDATA

                EXTRN CODE (?C_START)
                PUBLIC  ?STACK

                RSEG    ?STACK
                DS      1

                RSEG    ?C_C51STARTUP
                LJMP    STARTUP1

                CSEG    AT      0
                LJMP    STARTUP1

                RSEG    ?C_C51STARTUP
STARTUP1:
                MOV     SP,#?STACK-1
                IF      IDATALEN <> 0
                MOV     R0,#IDATALEN-1
                CLR     A
IDATALOOP:      MOV     @R0,A
                DJNZ    R0,IDATALOOP
                ENDIF

                IF      XDATALEN <> 0
                MOV     DPTR,#XDATASTART
                MOV     R7,#LOW(XDATALEN)
                IF      LOW(XDATALEN) <> 0
                MOV     R6,#(HIGH(XDATALEN) + 1)
                ELSE
                MOV     R6,#HIGH(XDATALEN)
                ENDIF
                CLR     A
XDATALOOP:      MOVX    @DPTR,A
                INC     DPTR
                DJNZ    R7,XDATALOOP
                DJNZ    R6,XDATALOOP
                ENDIF

                LJMP    ?C_START

                END
