#include <iostream>
#include <string>
#include <sockpp/tcp_acceptor.h>
#include <sockpp/tcp_socket.h>
#include <windows.h>

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);

    if (argc != 2) {
        std::cout << "Использование: server <порт>\n";
        return 1;
    }

    int port = 0;

    try {
        port = std::stoi(argv[1]);
    } catch (const std::exception&) {
        std::cout << "Порт должен быть числом\n";
        return 1;
    }

    if (port < 1 or port > 65535) {
        std::cout << "Порт должен быть от 1 до 65535\n";
        return 1;
    }

    sockpp::initialize();

    sockpp::tcp_acceptor acc(static_cast<in_port_t>(port));

    if (!acc) {
        std::cout << "Не удалось открыть порт " << port << "\n";
        std::cout << "Возможно, он уже занят\n";
        return 1;
    }

    std::cout << "Сервер слушает порт " << acc.address().port() << "\n";
    std::cout.flush();

    while (true) {
        sockpp::tcp_socket sock = acc.accept();

        if (!sock) {
            std::cout << "Не удалось принять подключение\n";
            continue;
        }

        std::cout << "Подключился клиент: " << sock.peer_address() << "\n";
        std::cout.flush();
    }

    return 0;
}
