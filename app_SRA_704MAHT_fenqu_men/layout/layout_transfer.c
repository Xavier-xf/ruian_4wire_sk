#include "layout_define.h"

static void LAYOUT_ENTER_FUNC(transfer)
{
    ak_sleep_ms(500);
    goto_layout(pLAYOUT(home));
}

static void LAYOUT_QUIT_FUNC(transfer)
{
}

CREATE_LAYOUT(transfer);