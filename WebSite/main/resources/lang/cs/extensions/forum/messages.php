<?php

return [
    'title' => 'Fórum',

    'fields' => [
        'forum' => 'Fórum',
        'tags' => 'Štítky',
        'editor' => 'Editor',
    ],

    'actions' => [
        'pin' => 'Připnout',
        'unpin' => 'Odepnout',
        'lock' => 'Uzamknout',
        'unlock' => 'Odemknout',
    ],

    'latest' => [
        'title' => 'Poslední příspěvky',
    ],

    'stats' => [
        'title' => 'Statistiky',

        'discussions' => 'Diskuze: :count',
        'posts' => 'Příspěvky: :count',
        'users' => 'Uživatelé: :count',
    ],

    'online' => [
        'title' => 'Online uživatelé',

        'none' => 'Žádní online uživatelé...',
    ],

    'forums' => [
        'discussions' => ':count discussion|:count discussions',

        'locked' => 'Toto fórum je uzamčeno.',
    ],

    'discussions' => [
        'title' => 'Diskuze',
        'create' => 'Create discussion',
        'edit' => 'Edit discussion',

        'pin' => 'Připnout tuto diskuzi',
        'lock' => 'Uzamknout tuto diskuzi',

        'respond' => 'Odpovědět',
        'views' => ':count zobrazení|:count zobrazení',

        'locked' => 'Uzamčeno',
        'pinned' => 'Připnuto',

        'locked_info' => 'This discussion is locked.',

        'posts' => ':count post|:count posts',

        'delete' => 'Opravdu chcete odstranit tuto diskuzi?',

        'status' => [
            'created' => 'Diskuze byla vytvořena.',
            'updated' => 'Diskuze byla upravena.',
            'deleted' => 'Diskuze byla odstraněna.',

            'pinned' => 'Diskuze byla připnuta.',
            'unpinned' => 'Diskuze byla odepnuta.',
            'locked' => 'Diskuze byla uzamknuta.',
            'unlocked' => 'Diskuze byla odemknuta.',
        ],
    ],

    'posts' => [
        'title' => 'Příspěvky',
        'edit' => 'Edit post',

        'delay' => 'Můžete psát znovu za :time.',

        'delete' => 'Opravdu chcete odstranit tento příspěvek?',

        'status' => [
            'created' => 'Příspěvek byl vytvořen.',
            'updated' => 'Příspěvek byl upraven.',
            'deleted' => 'Příspěvek byl odstraněn.',
        ],
    ],

    'notifications' => [
        'reply' => 'Uživatel :user odpověděl na vaši diskuzi :discussion',
        'mention' => 'Uživatel :user vás zmínil v diskuzi :discussion',
    ],

    'profile' => [
        'likes' => 'Líbí se mi',
        'posts' => 'Příspěvky',
        'discussions' => 'Diskuze',

        'information' => 'Informace',
        'edit' => 'Upravit profil',

        'location' => 'Lokace',
        'website' => 'Web',
        'about' => 'O mně',
        'signature' => 'Podpis',
        'registered' => 'Registered',
        'last_seen' => 'Last seen',
        'display_last_seen' => 'Display last visit',
    ],
];
