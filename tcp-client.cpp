#include <iostream>
#include <thread>
#include <boost/asio.hpp>

using namespace boost::asio;
using ip::tcp;
using std::string;
using std::cout;
using std::endl;
using std::thread;

// Nueva función: Lee mensajes del servidor en un thread separado
void read_from_server(tcp::socket& socket) {
    try {
        while (true) {
            streambuf buf;
            read_until(socket, buf, "\n"); 
            string data = buffer_cast<const char*>(buf.data());
            cout << "\n" << data << "\n> " << std::flush; // Muestra el mensaje
        }
    } catch (...) {
        cout << "Desconectado del servidor" << endl;
    }
}

// Nueva función: Envía mensajes al servidor en un thread separado
void write_to_server(tcp::socket& socket) {
    try {
        while (true) {
            string message;
            std::getline(std::cin, message); 
            
            if (message == "salir") break; // Comando para salir
            
            const string msg = message + "\n";
            write(socket, buffer(msg)); 
        }
    } catch (...) {
        cout << "Error al enviar mensaje" << endl;
    }
}

int main() {
    try {
        io_service io_service;
        tcp::socket socket(io_service);
        // Conecta al servidor en localhost:1234
        socket.connect(tcp::endpoint(ip::address::from_string("127.0.0.1"), 1234));
        
        cout << "Conectado al servidor. Escribe tus mensajes (escribe 'salir' para terminar):" << endl;
        cout << "> " << std::flush;
        
        // Threads para lectura y escritura
        thread reader_thread(read_from_server, std::ref(socket));
        thread writer_thread(write_to_server, std::ref(socket));
        
        writer_thread.join(); 
        socket.close(); 
        reader_thread.detach(); 
    } catch (std::exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    
    return 0;
}