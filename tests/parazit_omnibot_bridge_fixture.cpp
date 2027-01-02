// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
#include "../src/omnibot/common/BotExports.h"
#ifdef PRZ_NO_EXPORT
extern "C" int mock_no_export() { return 0; }
#else
extern "C" eomnibot_error ExportBotFunctionsFromDLL(Bot_EngineFuncs_t* f, int size) {
    if (!f || size != sizeof(*f)) return BOT_ERROR_BAD_INTERFACE;
    *f = {};
    f->pfnInitialize = [](IEngineInterface*, int) -> omnibot_error { return BOT_ERROR_NONE; };
#ifndef PRZ_INCOMPLETE
    f->pfnUpdate = [] {};
    f->pfnShutdown = [] {};
    f->pfnConsoleCommand = [](const Arguments&) {};
    f->pfnSendTrigger = [](const TriggerInfo&) {};
    f->pfnSendEvent = [](int, const MessageHelper&) {};
    f->pfnSendGlobalEvent = [](const MessageHelper&) {};
    f->pfnAddGoal = [](const MapGoalDef&) {};
    f->pfnDeleteGoal = [](const char*) {};
    f->pfnUpdateEntity = [](GameEntity, GameEntity) {};
#endif
    return BOT_ERROR_NONE;
}
#endif
