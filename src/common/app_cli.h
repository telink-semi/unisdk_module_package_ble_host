#define APP_CLI_MAX_ARGV    32

typedef void (*app_cli_callback_t)(char *argv[], int argc);

struct app_cli_handler {
    const char *name;
    app_cli_callback_t callback;
    const char *help;
};

void app_cli_init(void);
void app_cli_register_handlers(struct app_cli_handler *handlers, int num_handlers);
