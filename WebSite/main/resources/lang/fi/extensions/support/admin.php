<?php

return [
    'title' => 'Tuki',

    'categories' => [
        'title' => 'Kategoriat',
        'edit' => 'Muokkaa kategoriaa #:category',
        'create' => 'Luo kategoria',

        'delete_empty' => 'Tämä kategoria sisältää tukipyyntöjä, eikä sitä voi poistaa.',
    ],

    'tickets' => [
        'title' => 'Tukipyynnöt',
        'show' => 'Tukipyyntö #:ticket - :name',
        'create' => 'Luo uusi tukipyyntö',

        'open' => 'Avoimet tukipyynnöt',
    ],

    'permissions' => [
        'tickets' => 'Tarkastele ja hallitse tukipyyntöjä',
        'categories' => 'Tarkastele ja hallitse tukikategorioita',
    ],

    'settings' => [
        'title' => 'Tuki asetukset',
        'home_message' => 'Home message',
        'webhook' => 'Discord Webhook URL',
        'webhook_info' => 'Kun käyttäjä luo tukipyynnöt tai lisää kommentin, se luo ilmoituksen tähän webhookkiin. Jätä tyhjäksi poistaaksesi käytöstä',
    ],

    'logs' => [
        'tickets' => [
            'closed' => 'Suljettu tukipyyntö #:id',
        ],
    ],
];
