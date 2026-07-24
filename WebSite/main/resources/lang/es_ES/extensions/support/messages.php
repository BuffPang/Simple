<?php

return [
    'title' => 'Soporte',

    'fields' => [
        'subject' => 'Asunto',
        'category' => 'Categoría',
        'ticket' => 'Ticket',
        'comment' => 'Comment',
    ],

    'actions' => [
        'create' => 'Open a new ticket',
        'reopen' => 'Volver a abrir',
        'close' => 'Marcar como resuelto',
    ],

    'state' => [
        'open' => 'Pendiente',
        'closed' => 'Resuelto',
    ],

    'tickets' => [
        'closed' => 'Éste ticket ya ha sido resuelto.',

        'open' => 'Open a ticket',

        'notification' => 'Has recibido una respuesta en tu ticket de ayuda.',

        'info' => '<strong>:author</strong> created this ticket in the category <strong>:category</strong> the :date.',
    ],

    'webhook' => [
        'ticket' => 'Ticket abierto',
        'comment' => 'Hay nuevas respuestas a un ticket',
        'closed' => 'Ticket cerrado',
    ],

    'mails' => [
        'comment' => [
            'subject' => 'Has recibido una respuesta en tu ticket de ayuda',
            'message' => 'Hola :user, tu ticket de soporte #:id obtuvo una nueva respuesta de :author.',
            'view' => 'Ver el ticket',
        ],
    ],
];
