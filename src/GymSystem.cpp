#include "GymSystem.h"

#include <algorithm>
#include <map>
#include <stdexcept>

#include "Utils.h"

int GymSystem::createClient(const std::string& firstName, const std::string& lastName,
                            const std::string& phone, const std::string& email,
                            const std::string& registrationDate) {
    Client client(nextClientId_, firstName, lastName, phone, email, registrationDate);
    addClient(client);
    return client.getId();
}

void GymSystem::addClient(const Client& client) {
    if (findClient(client.getId()) != nullptr) {
        throw std::invalid_argument("Klients ar šādu ID jau eksistē.");
    }
    clients_.push_back(client);
    nextClientId_ = std::max(nextClientId_, client.getId() + 1);
}

const Client* GymSystem::findClient(int id) const {
    auto found = std::find_if(clients_.begin(), clients_.end(),
                              [id](const Client& client) { return client.getId() == id; });
    return found == clients_.end() ? nullptr : &*found;
}

const std::vector<Client>& GymSystem::getClients() const { return clients_; }
