/* disc_hold.h  The Dreamcast disc kept in memory on the PC, Linux and the MiSTer (disc_hold.c, CVS2_DC_HOLD) */
#ifndef DISC_HOLD_H
#define DISC_HOLD_H

void disc_hold_start(const char* disc_path);    /* after dc_init: its files read on a thread of their own */
void disc_hold_drop(void);                      /* that thread stopped and what it keeps let go of */

#endif
