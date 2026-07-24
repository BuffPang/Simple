<?php

return [
    'title' => 'Suporte',

    'categories' => [
        'title' => 'Categorias',
        'edit' => 'Editar categoria #:category',
        'create' => 'Criar categoria',

        'delete_empty' => 'A categoria contém tickets e não pode ser excluída.',
    ],

    'tickets' => [
        'title' => 'Tickets',
        'show' => 'Ticket #:ticket - :name',
        'create' => 'Criar ticket',

        'open' => 'Tickets abertos',
    ],

    'permissions' => [
        'tickets' => 'Ver e gerenciar tickets de suporte',
        'categories' => 'Ver e gerenciar categorias de suporte',
    ],

    'settings' => [
        'title' => 'Configurações de suporte',
        'home_message' => 'Mensagem de boas vindas',
        'webhook' => 'Discord Webhook URL',
        'webhook_info' => 'Quando um usuário criar um ticket ou adicionar um comentário, ele criará uma notificação neste webhook. Deixe em branco para desativar',
    ],

    'logs' => [
        'tickets' => [
            'closed' => 'Ticket fechado #:id',
        ],
    ],
];
