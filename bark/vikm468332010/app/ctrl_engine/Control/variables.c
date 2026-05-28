//
//	variables.c - опсание глобальных переменных
//
#include "typeDefs.h"
#include "mainDefs.h"
#include "variables.h"

// #include "param.h"
// #include "an_param_model.h"


// #include "../../../paramtest.h"
// #include "../../low_level/msg_defs.h"
// tpAN_PARAMS AN_PARAMS;

// tpNARAB     NARAB;		// наработки во флеши (бывшая MEM)
tpINPUTS    INPUTS;
tpDEFVAL    DEFVAL;
tpEXTERNAL  EXTERNAL;

tpvalid		  valid;	  // mix20	 = { (sizeof(tpvalid)/sizeof(int16)) * 1 };

uint16
  EngState=0,         // состояние двигателя и БАРК для следующего шага
  EngStateNext=0;			

enEngineWork
  EngineWork = _EW_NOTWORK;	// 1 - ДР есть, 0 - нет ДР

int16	EngineWork_sos;

uint32
		NumberTick;       // текущий тик (=0.025 с)
//  NumTick4KPA;      // тик для вывода в КПА


bool RightOut,
    DisableControl,
    RS_Gt;            // флаг отказа основной системы Gt (формируется по состоянию датчиков)	

enFLASHstate FLASHstate;        // состояние флеш (отказ СНП, изменение СНП) бывшее DefaultFLASH (FailureFLASH)

enEngineMode EngineMode;        // режим работы двигателя (включая полетные)

uint16       KPA_EngineMode;    // режим работы двигателя (включая полетные) для КПА
