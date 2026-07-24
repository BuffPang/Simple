<?php

return [
    'title' => 'Segítségnyújtás',

    'categories' => [
        'title' => 'Kategóriák',
        'edit' => '#:category kategória szerkeztése',
        'create' => 'Kategória létrehozása',

        'delete_empty' => 'A kategória jegyeket tartalmaz, és nem törölhető.',
    ],

    'tickets' => [
        'title' => 'Jegyek',
        'show' => '#:ticket Jegy - :name',
        'create' => 'Jegy létrehozása',

        'open' => 'Nyitott Jegyek',
    ],

    'permissions' => [
        'tickets' => 'Segítségnyújtási jegyek megtekintése és kezelése',
        'categories' => 'Segítségnyújtási kategóriák megtekintése és kezelése',
    ],

    'settings' => [
        'title' => 'Segítségnyújtási beállítások',
        'home_message' => 'Home message',
        'webhook' => 'Discord Webhook URL-je',
        'webhook_info' => 'Amikor egy felhasználó jegyet hoz létre vagy megjegyzést ad hozzá, értesítést hoz létre ezen a webhookon. Üresen hagyva letiltja',
    ],

    'logs' => [
        'tickets' => [
            'closed' => '#:id jegy lezárva',
        ],
    ],
];
