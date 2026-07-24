<?php

return [

    /*
    |--------------------------------------------------------------------------
    | Mail Language Lines
    |--------------------------------------------------------------------------
    |
    | The following language lines are used by the mail library to build
    | the mails layout.
    |
    */

    'hello' => 'Olá!',
    'whoops' => 'Ooppss!',

    'regards' => 'Saudações,',

    'link' => "Se você está tendo problemas ao clicar no botão \":actionText\", copie e cole o link abaixo no seu navegador de internet: [:displayableActionUrl] (:actionURL)",

    'copyright' => '&copy; :year :name. Todos os direitos reservados.',

    'test' => [
        'subject' => 'Testar mensagem em :name',
        'content' => 'Como pode-se perceber, este e-mail significa que enviar e-mails de :name funciona!',
    ],

    'delete' => [
        'subject' => 'Solicitação de exclusão de conta',
        'line1' => 'Você está recebendo este email porque recebemos um pedido de exclusão da sua conta.',
        'action' => 'Excluir minha conta',
        'line2' => 'Esta ação não pode ser desfeita. Isto irá apagar permanentemente a sua conta e os dados associados. Este link irá expirar em :count minutos.',
        'line3' => 'Se você não solicitou a exclusão da sua conta, certifique-se de rever suas configurações de segurança.',
    ],
];
