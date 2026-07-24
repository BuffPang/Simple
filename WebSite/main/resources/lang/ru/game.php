<?php

return [
    'steam' => [
        'id' => 'SteamID',
        'commands' => 'Вы можете использовать <code>{name}</code> для имени пользователя, <code>{steam_id}</code> для игрока SteamID 64 и <code>{steam_id_32}</code> для игрока SteamID 32.',
    ],

    'xbox' => [
        'missing' => 'Эта учётная запись Microsoft не подключена к профилю Xbox.',
    ],

    'minecraft' => [
        'id' => 'UUID',
        'missing' => 'Эта учётная запись Xbox не привязана к профилю Minecraft.',
        'child' => 'This account is a child (under 18) and must be added to a family by an adult in order to login.',
        'commands' => 'Вы можете использовать <code>{name}</code> для имени игрока и <code>{uuid}</code> для UUID игрока',
    ],

    'minecraft_bedrock' => [
        'id' => 'XUID',
        'commands' => 'Вы можете использовать <code>{name}</code> для имени игрока и <code>{xuid}</code> для XUID игрока',
    ],
];
