<?php

return [

    'nav' => [
        'settings' => 'Ajustes',
        'forums' => 'Foros',
        'tags' => 'Etiquetas',
    ],

    'settings' => [
        'title' => 'Configuración del foro',
        'home_message' => 'Home message',
        'webhook' => 'Discord Webhook URL',
        'webhook_info' => 'A notification will be sent on this webhook when a new message is posted. Leave empty to disable',
    ],

    'categories' => [
        'title' => 'Categorías',
        'edit' => 'Edit category :category',
        'create' => 'Create category',

        'delete_error' => 'This category contain forums and can\'t be deleted.',
    ],

    'forums' => [
        'title' => 'Foros',
        'create' => 'Create forum',
        'edit' => 'Edit forum :forum',

        'create_category' => 'Create category',
        'create_forum' => 'Create forum',

        'parent' => 'Parent forum',
        'restricted' => 'Restringir el acceso a este foro sólo a ciertos roles',
        'default_tags' => 'Etiquetas predeterminadas',
        'lock' => 'Bloquea este foro',
        'lock_info' => 'Users who are not admin will not be able to create discussions.',
        'private' => 'Private forum',
        'private_info' => 'Users can only see their own discussions and pinnedones.',

        'updated' => 'Forums order updated.',
        'delete_error' => 'A forum with discussions or sub-forums can\'t be deleted.',
    ],

    'discussions' => [
        'card' => 'Discusiones en el foro',
    ],

    'posts' => [
        'card' => 'Mensajes del foro',

        'recent' => 'Recent posts in home',
        'delay' => 'Retraso entre publicaciones',
        'seconds' => 'segundos',
    ],

    'tags' => [
        'title' => 'Etiquetas',
        'create' => 'Crear una etiqueta',
    ],

    'logs' => [
        'forum-discussions' => [
            'deleted' => 'Discusión eliminada #:id',
            'pinned' => 'Discusión fijada#:id',
            'unpinned' => 'Discusión sin fijar #:id',
            'locked' => 'Discusión bloqueada #:id',
            'unlocked' => 'Discusión desbloqueada #:id',
        ],

        'forum-posts' => [
            'deleted' => 'Publicación eliminada #:id',
        ],

        'forum-categories' => [
            'created' => 'Categoría del foro creada #:id',
            'updated' => 'Categoría de foro actualizada #:id',
            'deleted' => 'Categoría de foro eliminada #:id',
        ],

        'forum-forums' => [
            'created' => 'Foro creado #:id',
            'updated' => 'Foro actualizado #:id',
            'deleted' => 'Foro eliminado #:id',
        ],
    ],

    'permissions' => [
        'forums' => 'Administrar foros y categorías',
        'discussions' => 'Ver y gestionar los debates del foro (mover, editar, borrar, fijar, bloquear)',
        'private' => 'View discussions from others users in private forums',
        'delete_own_posts' => 'Delete own forum posts',
    ],
];
