<?php

return [

    'nav' => [
        'settings' => 'Настройки',
        'forums' => 'Форумы',
        'tags' => 'Теги',
    ],

    'settings' => [
        'title' => 'Настройки форума',
        'home_message' => 'Home message',
        'webhook' => 'Discord Webhook URL',
        'webhook_info' => 'A notification will be sent on this webhook when a new message is posted. Leave empty to disable',
    ],

    'categories' => [
        'title' => 'Категории',
        'edit' => 'Edit category :category',
        'create' => 'Create category',

        'delete_error' => 'This category contain forums and can\'t be deleted.',
    ],

    'forums' => [
        'title' => 'Форумы',
        'create' => 'Create forum',
        'edit' => 'Edit forum :forum',

        'create_category' => 'Create category',
        'create_forum' => 'Create forum',

        'parent' => 'Parent forum',
        'restricted' => 'Предоставить доступ только определенным ролям',
        'default_tags' => 'Теги по умолчанию',
        'lock' => 'Закрыть этот форум',
        'lock_info' => 'Users who are not admin will not be able to create discussions.',
        'private' => 'Private forum',
        'private_info' => 'Users can only see their own discussions and pinnedones.',

        'updated' => 'Forums order updated.',
        'delete_error' => 'A forum with discussions or sub-forums can\'t be deleted.',
    ],

    'discussions' => [
        'card' => 'Обсуждения на форуме',
    ],

    'posts' => [
        'card' => 'Посты на форуме',

        'recent' => 'Recent posts in home',
        'delay' => 'Задержка между постами',
        'seconds' => 'секунд',
    ],

    'tags' => [
        'title' => 'Теги',
        'create' => 'Создать тег',
    ],

    'logs' => [
        'forum-discussions' => [
            'deleted' => 'Удалено обсуждение #:id',
            'pinned' => 'Закреплено обсуждение #:id',
            'unpinned' => 'Откреплено обсуждение #:id',
            'locked' => 'Заблокировано обсуждение #:id',
            'unlocked' => 'Разблокировано обсуждение #:id',
        ],

        'forum-posts' => [
            'deleted' => 'Удалён пост #:id',
        ],

        'forum-categories' => [
            'created' => 'Создана категория форума #:id',
            'updated' => 'Обновлена категория форума #:id',
            'deleted' => 'Удалена категория форума #:id',
        ],

        'forum-forums' => [
            'created' => 'Создан форум #:id',
            'updated' => 'Обновлен форум #:id',
            'deleted' => 'Удален форум #:id',
        ],
    ],

    'permissions' => [
        'forums' => 'Управление форумами и категориями',
        'discussions' => 'Управление обсуждениями форума (перемещение, редактирование, удаление, пинг, блокировка)',
        'private' => 'View discussions from others users in private forums',
        'delete_own_posts' => 'Delete own forum posts',
    ],
];
