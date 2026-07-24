<?php

return [
    'title' => 'Podpora',

    'categories' => [
        'title' => 'Kategorie',
        'edit' => 'Úprava kategorie #:category',
        'create' => 'Vytvořit kategorii',

        'delete_empty' => 'Kategorie obsahuje tickety a nemůže být odstraněna.',
    ],

    'tickets' => [
        'title' => 'Tickety',
        'show' => 'Ticket #:ticket - :name',
        'create' => 'Vytvořit ticket',

        'open' => 'Otevřené tickety',
    ],

    'permissions' => [
        'tickets' => 'Zobrazit a spravovat tickety podpory',
        'categories' => 'Zobrazit a spravovat kategorie podpory',
    ],

    'settings' => [
        'title' => 'Nastavení podpory',
        'home_message' => 'Home message',
        'webhook' => 'URL Discord webhooku',
        'webhook_info' => 'Když si uživatel vytvoří ticket nebo přidá komentář, bude vytvořeno oznámení na tento webhook. Ponechte prázdné pro zakázání',
    ],

    'logs' => [
        'tickets' => [
            'closed' => 'Uzavřen ticket #:id',
        ],
    ],
];
