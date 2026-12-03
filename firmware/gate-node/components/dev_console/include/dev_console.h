#pragma once
#include "esp_err.h"

typedef int (*dev_console_command_fn_t)(int argc, char **argv);

esp_err_t dev_console_init(void);
esp_err_t dev_console_register_command(const char *command, const char *help, const char *hint, dev_console_command_fn_t handler);
esp_err_t dev_console_start(void);