#include "header.hpp"

void send_ppo_message(sf::TcpSocket* socket, const std::vector<PlayerData>& players) {
    for (const auto& player : players) {
        std::string message = "ppo " + std::to_string(player.id) + "\n";
        if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
            std::cerr << "Failed to send message for player ID " << player.id << std::endl;
            return;
        }
    }
}

void send_plv_message(sf::TcpSocket* socket, const std::vector<PlayerData>& players) {
    for (const auto& player : players) {
        std::string message = "plv " + std::to_string(player.id) + "\n";
        if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
            std::cerr << "Failed to send message for $player ID " << player.id << std::endl;
            return;
        }
    }
}

void send_pin_message(sf::TcpSocket* socket, const std::vector<PlayerData>& players) {
    for (const auto& player : players) {
        std::string message = "pin " + std::to_string(player.id) + "\n";
        if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
            std::cerr << "Failed to send message for $player ID " << player.id << std::endl;
            return;
        }
    }
}
