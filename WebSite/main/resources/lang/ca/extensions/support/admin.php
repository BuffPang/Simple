<?php

return [
    'title' => 'Assistència',

    'categories' => [
        'title' => 'Categories',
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
        'tickets' => 'Veure i administrar tickets d\'assistència',
        'categories' => 'Veure i administrar categories d\'assistència',
    ],

    'settings' => [
        'title' => 'Configuració d\'assistència',
        'home_message' => 'Home message',
        'webhook' => 'Enllaç del Webhook de Discord',
        'webhook_info' => 'When an user create a ticket or add a comment it will create a notification on this webhook. Leave empty to disable',
    ],

    'logs' => [
        'tickets' => [
            'closed' => 'Closed ticket #:id',
        ],
    ],
];
