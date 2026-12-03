
#include "dev_console.h"
#include "esp_console.h"

static esp_console_repl_t *s_repl = NULL;
static bool s_started = false;

esp_err_t dev_console_init(void)
{
    if(s_repl != NULL){
        return ESP_ERR_INVALID_STATE;
    }
    esp_console_repl_config_t repl_config = ESP_CONSOLE_REPL_CONFIG_DEFAULT();
    repl_config.prompt = "gate >";
    repl_config.max_cmdline_length = 64;

    return esp_console_new_repl_stdio(&repl_config, &s_repl);
}

esp_err_t dev_console_register_command(const char *command,const char *help,const char *hint,dev_console_command_fn_t handler){
    if(s_repl == NULL || s_started){
        return ESP_ERR_INVALID_STATE;
    }
    if(command ==NULL||handler==NULL){
        return ESP_ERR_INVALID_ARG;
    }
    const esp_console_cmd_t cmd = {
        .command = command,
        .help = help,
        .hint = hint,
        .func = handler,
    };
    return esp_console_cmd_register(&cmd);
}

esp_err_t dev_console_start(void){
    if(s_repl == NULL || s_started){
        return ESP_ERR_INVALID_STATE;
    }
    esp_err_t err = esp_console_start_repl(s_repl);
    if(err == ESP_OK){
        s_started  = true;
    }
    return err;
}
