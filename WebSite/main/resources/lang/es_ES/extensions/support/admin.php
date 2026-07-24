<?php

return [
    'title' => 'Soporte',

    'categories' => [
        'title' => 'Categorías',
        'edit' => 'Edit category #:category',
        'create' => 'Create category',

        'delete_empty' => 'The category contains tickets and can\'t be deleted.',
    ],

    'tickets' => [
        'title' => 'Tickets',
        'show' => 'Ticket #:ticket - :name',
        'create' => 'Create ticket',

        'open' => 'Open tickets',
    ],

    'permissions' => [
        'tickets' => 'Ver y administrar tickets de soporte',
        'categories' => 'Ver y administrar categorías de soporte',
    ],

    'settings' => [
        'title' => 'Ajustes de soporte',
        'home_message' => 'Home message',
        'webhook' => 'URL del Webbook de Discord',
        'webhook_info' => 'When an user create a ticket or add a comment it will create a notification on this webhook. Leave empty to disable',
    ],

    'logs' => [
        'tickets' => [
            'closed' => 'Ticket cerrado #:id',
        ],
    ],
];
