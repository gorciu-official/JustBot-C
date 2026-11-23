#include <stddef.h>

#include <concord.h>
#include <concord/application_command.h>
#include <bot/bot.h>
#include <bot/command.h>
#include <lib/logger.h>

DECLARE_CMD(ping);
DECLARE_CMD(lvl);
DECLARE_CMD(restart);
DECLARE_CMD(help);
DECLARE_CMD(toplvl);

JustBotCommand* commands[] = {
    // general
    &cmd_ping,
    &cmd_help,

    // leveling
    &cmd_lvl,
    &cmd_toplvl,

    // dev
    &cmd_restart,
    NULL
};

void bot_init_commands(JustBot* bot, const DiscordReady* event) {
    uint64_t command_ok_no = 0;
    uint64_t command_fail_no = 0;

    for (size_t i = 0; commands[i] != NULL; i++) {
        JustBotCommand* cmd = commands[i];

        logger_mod_trace("Commands", "Registering command: %s", cmd->name);

        if (
            !cmd->name || !cmd->description.main || !cmd->description.shortened ||
            !cmd->execute || !cmd->category
        ) {
            logger_mod_error("Commands", "Found an uninitialized, but required field in command %s", cmd->name);
            logger_mod_error("Commands", "Please ensure all fields were set. This is an internal code error.");
            command_fail_no++;
            continue;
        }

        DiscordCreateGuildApplicationCommand params = {
            .name = cmd->name,
            .description = cmd->description.main
        };

        discord_create_guild_application_command(
            bot->clients.discord,
            event->application->id,
            bot->config.guild_id,
            &params,
            NULL
        );
        
        command_ok_no++;
    }

    logger_mod_success(
        "Commands", "Commands initialized and registered (%d succeeded, %d failed).", 
        command_ok_no, command_fail_no
    );
}
