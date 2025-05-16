# p9-chat

Metodología Utilizada

    Mantenimiento de funciones originales:

        Conservé read_() y send_() como base para las operaciones de E/S

        Las mejoré para manejar mejor los saltos de línea y casos de error

    Implementación de multithread:

        Servidor: Un thread por cliente usando std::thread

        Cliente: Dos threads (lectura/escritura) para comunicación asíncrona

    Gestión de conexiones:

        Lista de sockets protegida por mutex

        Sistema de broadcast para enviar mensajes a múltiples clientes

    Manejo de errores:

        Try-catch en puntos críticos

        Eliminación segura de clientes desconectados

Funciones Clave Implementadas

    Servidor:

        broadcast(): Difunde mensajes a todos los clientes

        handle_client(): Gestiona la comunicación con cada cliente

    Cliente:

        read_from_server(): Recibe mensajes en segundo plano

        write_to_server(): Envía mensajes desde la entrada estándar



Mejoras Adicionales Implementadas

    Sobre el código original:

        Sistema de nombres para clientes

        Mejor manejo de desconexiones


    Robustez:

        Protección con mutex para datos compartidos, como aprendimos en la práctica 8 sobre threads

        Manejo de errores 

        Liberación adecuada de recursos