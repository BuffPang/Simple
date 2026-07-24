<?php

return [
    'title' => 'Stöd',

    'categories' => [
        'title' => 'Kategorier',
        'edit' => 'Redigera kategori #:category',
        'create' => 'Skapa kategori',

        'delete_empty' => 'Kategorin innehåller ärenden och kan inte tas bort.',
    ],

    'tickets' => [
        'title' => 'Biljetter',
        'show' => 'Ärende #:ticket - :name',
        'create' => 'Skapa ärende',

        'open' => 'Öppna biljetter',
    ],

    'permissions' => [
        'tickets' => 'Visa och hantera supportärenden',
        'categories' => 'Visa och hantera supportkategorier',
    ],

    'settings' => [
        'title' => 'Inställningar för support',
        'home_message' => 'Hem meddelande',
        'webhook' => 'Discord Webhook URL',
        'webhook_info' => 'När en användare skapar ett ärende eller lägger till en kommentar kommer det att skapa ett meddelande på denna webhook. Lämna tomt för att inaktivera',
    ],

    'logs' => [
        'tickets' => [
            'closed' => 'Stängt ärende #:id',
        ],
    ],
];
