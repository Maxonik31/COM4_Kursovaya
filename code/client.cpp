#include <iostream>
#include <string>
#include <sockpp/inet_address.h>
#include <sockpp/tcp_connector.h>
#include <windows.h>

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);

    if (argc != 4) {
        std::cout << "Использование: client <адрес> <порт> <путь к картинке>\n";
        return 1;
    }

    std::string host = argv[1];
    std::string path = argv[3];
    int port = 0;

    try {
        port = std::stoi(argv[2]);
    } catch (const std::exception&) {
        std::cout << "Порт должен быть числом\n";
        return 1;
    }

    if (port < 1 or port > 65535) {
        std::cout << "Порт должен быть от 1 до 65535\n";
        return 1;
    }

    sockpp::initialize();

    sockpp::tcp_connector conn;

    if (!conn.connect(sockpp::inet_address(host, static_cast<in_port_t>(port)))) {
        std::cout << "Не удалось подключиться к " << host << ":" << port << "\n";
        std::cout << "Проверь, что сервер запущен и порт совпадает\n";
        return 1;
    }

    std::cout << "Подключился к " << host << ":" << port << "\n";
    std::cout << "Файл: " << path << "\n";

    return 0;
}
