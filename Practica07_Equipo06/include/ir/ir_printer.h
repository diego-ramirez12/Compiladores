#ifndef MINIC_SUPPORT_IR_PRINTER_H
#define MINIC_SUPPORT_IR_PRINTER_H
#include <stdio.h>
#include "ir.h"

/* Checks label references before writing. Does not close stream.
   Checks writing and fflush; IO failure may leave partial bytes.
   Caller must avoid calling on invalid source or failed generation. */
IRStatus ir_write(FILE *stream, const IRProgram *program);
#endif
