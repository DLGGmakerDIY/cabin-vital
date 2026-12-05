#include "cabin_links.h"

#include "alarm_beep.h"
#include "grove_recv.h"
#include "usb_vital.h"

void cabin_links_start(void)
{
    alarm_beep_start();
    usb_vital_start();
    grove_recv_start();
}
