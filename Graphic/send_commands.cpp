#include "send_commands.hpp"

PlayerMessageSender::PlayerMessageSender() {}

PlayerMessageSender::~PlayerMessageSender() {}

void PlayerMessageSender::sendMessage(sf::TcpSocket* socket, const std::string& prefix, const std::vector<PlayerData>& players) {
    for (const auto& player : players) {
        std::string message = prefix + " " + std::to_string(player.id) + "\n";
        if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
            std::cerr << "Failed to send message for player ID " << player.id << std::endl;
            return;
        }
    }
}

void PlayerMessageSender::sendMessage(sf::TcpSocket* socket, const std::string& prefix) {
        std::string message = prefix + "\n";
        if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
            std::cerr << "Failed to send message: " << prefix << std::endl;
            return;
        }
}

// void PlayerMessageSender::sendPpoMessage(sf::TcpSocket* socket, const std::vector<PlayerData>& players) {
//     sendMessage(socket, "ppo", players);
// }

// void PlayerMessageSender::sendPlvMessage(sf::TcpSocket* socket, const std::vector<PlayerData>& players) {
//     sendMessage(socket, "plv", players);
// }

// void PlayerMessageSender::sendPinMessage(sf::TcpSocket* socket, const std::vector<PlayerData>& players) {
//     sendMessage(socket, "pin", players);
// }

// void get_tiles_data(sf::TcpSocket* socket) {
//     std::string message = "mct\n";
//     if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
//         std::cerr << "Failed to send message" << std::endl;
//         return;
//     }
// }

// void PlayerMessageSender::send_tna(sf::TcpSocket* socket) {
//     std::string message = "tna\n";
//     if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
//         std::cerr << "Failed to send team name request" << std::endl;
//         return;
//     }
// }