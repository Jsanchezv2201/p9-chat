#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <boost/asio.hpp>

using namespace boost::asio;
using ip::tcp;
using std::string;
using std::cout;
using std::endl;
using std::vector;

// Variables globales para manejar los clientes conectados
std::mutex clients_mutex; // Mutex para proteger el acceso a la lista de clientes
vector<std::shared_ptr<tcp::socket>> clients; // Lista de sockets de clientes

// Función original mejorada: Lee un mensaje del socket hasta encontrar un salto de línea
string read_(tcp::socket& socket) {
    streambuf buf;
    read_until(socket, buf, "\n");
    string data = buffer_cast<const char*>(buf.data());
    return data.substr(0, data.length() - 1); 
}

// Función original mejorada: Envía un mensaje a través del socket
void send_(tcp::socket& socket, const string& message) {
    const string msg = message + "\n"; 
    write(socket, buffer(msg));
}

// Función que envía un mensaje a todos los clientes excepto al especificado
void broadcast(const string& message, tcp::socket* exclude_socket = nullptr) {
    std::lock_guard<std::mutex> lock(clients_mutex); // Bloquea el acceso a la lista
    for (auto& client : clients) {
        if (client->is_open() && client.get() != exclude_socket) {
            try {
                send_(*client, message); 
            } catch (...) {
            }
        }
    }
}

// Función que maneja la comunicación con un cliente en un thread separado
void handle_client(std::shared_ptr<tcp::socket> socket) {
    try {
        {
            std::lock_guard<std::mutex> lock(clients_mutex);
            clients.push_back(socket); // Añade el cliente a la lista
        }
        
        // Asigna nombre al cliente
        string client_name = "Cliente_" + std::to_string(clients.size());
        broadcast(client_name + " se ha conectado", socket.get());
        
        while (true) {
            string message = read_(*socket); 
            if (message.empty()) break;
            
            string full_message = client_name + ": " + message;
            cout << full_message << endl;
            broadcast(full_message, socket.get());
        }
    } catch (...) {
        cout << "Cliente desconectado" << endl;
    }
    
    // Elimina el cliente de la lista al desconectarse
    std::lock_guard<std::mutex> lock(clients_mutex);
    clients.erase(std::remove(clients.begin(), clients.end(), socket), clients.end());
}

int main() {
    io_service io_service;
    // Configura para escuchar en el puerto 1234
    tcp::acceptor acceptor_(io_service, tcp::endpoint(tcp::v4(), 1234));
    
    cout << "Servidor de chat iniciado. Esperando conexiones..." << endl;
    
    while (true) {
        auto socket = std::make_shared<tcp::socket>(io_service);
        acceptor_.accept(*socket); 
        
        std::thread(handle_client, socket).detach();
    }
    
    return 0;
}