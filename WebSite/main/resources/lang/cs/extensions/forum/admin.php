<?php

return [

    'nav' => [
        'settings' => 'Nastavení',
        'forums' => 'Fóra',
        'tags' => 'Štítky',
    ],

    'settings' => [
        'title' => 'Nastavení fóra',
        'home_message' => 'Home message',
        'webhook' => 'Discord Webhook URL',
        'webhook_info' => 'A notification will be sent on this webhook when a new message is posted. Leave empty to disable',
    ],

    'categories' => [
        'title' => 'Kategorie',
        'edit' => 'Edit category :category',
        'create' => 'Create category',

        'delete_error' => 'This category contain forums and can\'t be deleted.',
    ],

    'forums' => [
        'title' => 'Fóra',
        'create' => 'Create forum',
        'edit' => 'Edit forum :forum',

        'create_category' => 'Create category',
        'create_forum' => 'Create forum',

        'parent' => 'Parent forum',
        'restricted' => 'Omezit přístup k tomuto fóru pouze na určité role',
        'default_tags' => 'Výchozí štítky',
        'lock' => 'Uzamknout tuto fórum',
        'lock_info' => 'Users who are not admin will not be able to create discussions.',
        'private' => 'Private forum',
        'private_info' => 'Users can only see their own discussions and pinnedones.',

        'updated' => 'Forums order updated.',
        'delete_error' => 'A forum with discussions or sub-forums can\'t be deleted.',
    ],

    'discussions' => [
        'card' => 'Diskuze ve fóru',
    ],

    'posts' => [
        'card' => 'Příspěvky ve fóru',

        'recent' => 'Recent posts in home',
        'delay' => 'Zpoždění mezi příspěvky',
        'seconds' => 'sekund',
    ],

    'tags' => [
        'title' => 'Štítky',
        'create' => 'Vytvořit štítek',
    ],

    'logs' => [
        'forum-discussions' => [
            'deleted' => 'Odstraněna diskuze #:id',
            'pinned' => 'Připnuta diskuze #:id',
            'unpinned' => 'Odepnuta diskuze #:id',
            'locked' => 'Uzamknuta diskuze #:id',
            'unlocked' => 'Odemknuta diskuze #:id',
        ],

        'forum-posts' => [
            'deleted' => 'Odstraněn příspěvek #:id',
        ],

        'forum-categories' => [
            'created' => 'Vytvořena kategorie fóra #:id',
            'updated' => 'Upravena kategorie fóra #:id',
            'deleted' => 'Odstraněna kategorie fóra #:id',
        ],

        'forum-forums' => [
            'created' => 'Vytvořeno fórum #:id',
            'updated' => 'Upraveno fórum #:id',
            'deleted' => 'Odstraněno fórum #:id',
        ],
    ],

    'permissions' => [
        'forums' => 'Spravovat fóra a kategorie',
        'discussions' => 'Spravovat diskuze fóra (přesouvat, upravovat, mazat, připínat, uzamknout)',
        'private' => 'View discussions from others users in private forums',
        'delete_own_posts' => 'Delete own forum posts',
    ],
];
