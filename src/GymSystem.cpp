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

std::vector<const Client*> GymSystem::searchClients(const std::string& query) const {
    std::vector<const Client*> result;
    std::string text = Utils::trim(query);
    if (text.empty()) {
        return result;
    }
    for (const Client& client : clients_) {
        bool matches = std::to_string(client.getId()) == text ||
                       Utils::containsIgnoreCase(client.getFullName(), text) ||
                       Utils::containsIgnoreCase(client.getPhone(), text) ||
                       Utils::containsIgnoreCase(client.getEmail(), text);
        if (matches) {
            result.push_back(&client);
        }
    }
    return result;
}

void GymSystem::updateClient(const Client& client) {
    auto found = std::find_if(clients_.begin(), clients_.end(), [&client](const Client& item) {
        return item.getId() == client.getId();
    });
    if (found == clients_.end()) {
        throw std::invalid_argument("Klients nav atrasts.");
    }
    *found = client;
}

void GymSystem::removeClient(int id) {
    auto found = std::find_if(clients_.begin(), clients_.end(),
                              [id](const Client& client) { return client.getId() == id; });
    if (found == clients_.end()) {
        throw std::invalid_argument("Klients nav atrasts.");
    }
    // Kopā ar klientu dzēšam visus ar viņu saistītos ierakstus, lai nepaliktu "bāreņu" ieraksti.
    memberships_.erase(std::remove_if(memberships_.begin(), memberships_.end(),
                                      [id](const Membership& m) { return m.getClientId() == id; }),
                       memberships_.end());
    attendance_.erase(std::remove_if(attendance_.begin(), attendance_.end(),
                                     [id](const AttendanceRecord& a) { return a.getClientId() == id; }),
                      attendance_.end());
    for (TrainingSession& session : sessions_) {
        if (session.hasParticipant(id)) {
            session.removeParticipant(id);
        }
    }
    clients_.erase(found);
}

const std::vector<Client>& GymSystem::getClients() const { return clients_; }

int GymSystem::createPlan(const std::string& name, int durationDays, double price) {
    MembershipPlan plan(nextPlanId_, name, durationDays, price);
    addPlan(plan);
    return plan.getId();
}

void GymSystem::addPlan(const MembershipPlan& plan) {
    if (findPlan(plan.getId()) != nullptr) {
        throw std::invalid_argument("Abonementa veids ar šādu ID jau eksistē.");
    }
    plans_.push_back(plan);
    nextPlanId_ = std::max(nextPlanId_, plan.getId() + 1);
}

const MembershipPlan* GymSystem::findPlan(int id) const {
    auto found = std::find_if(plans_.begin(), plans_.end(),
                              [id](const MembershipPlan& plan) { return plan.getId() == id; });
    return found == plans_.end() ? nullptr : &*found;
}

void GymSystem::updatePlan(const MembershipPlan& plan) {
    auto found = std::find_if(plans_.begin(), plans_.end(), [&plan](const MembershipPlan& item) {
        return item.getId() == plan.getId();
    });
    if (found == plans_.end()) {
        throw std::invalid_argument("Abonementa veids nav atrasts.");
    }
    *found = plan;
}

void GymSystem::removePlan(int id) {
    auto found = std::find_if(plans_.begin(), plans_.end(),
                              [id](const MembershipPlan& plan) { return plan.getId() == id; });
    if (found == plans_.end()) {
        throw std::invalid_argument("Abonementa veids nav atrasts.");
    }
    for (const Membership& membership : memberships_) {
        if (membership.getPlanId() == id) {
            throw std::invalid_argument("Šis abonementa veids jau ir piešķirts klientiem, tāpēc to nevar dzēst.");
        }
    }
    plans_.erase(found);
}

void GymSystem::addDefaultPlans() {
    createPlan("Dienas abonements", 1, 5.00);
    createPlan("Mēneša abonements", 30, 29.90);
    createPlan("3 mēnešu abonements", 90, 79.90);
    createPlan("Gada abonements", 365, 249.00);
}

const std::vector<MembershipPlan>& GymSystem::getPlans() const { return plans_; }

int GymSystem::createTrainer(const std::string& firstName, const std::string& lastName,
                             const std::string& phone, const std::string& specialization) {
    Trainer trainer(nextTrainerId_, firstName, lastName, phone, specialization);
    addTrainer(trainer);
    return trainer.getId();
}

void GymSystem::addTrainer(const Trainer& trainer) {
    if (findTrainer(trainer.getId()) != nullptr) {
        throw std::invalid_argument("Treneris ar šādu ID jau eksistē.");
    }
    trainers_.push_back(trainer);
    nextTrainerId_ = std::max(nextTrainerId_, trainer.getId() + 1);
}

const Trainer* GymSystem::findTrainer(int id) const {
    auto found = std::find_if(trainers_.begin(), trainers_.end(),
                              [id](const Trainer& trainer) { return trainer.getId() == id; });
    return found == trainers_.end() ? nullptr : &*found;
}

void GymSystem::updateTrainer(const Trainer& trainer) {
    auto found = std::find_if(trainers_.begin(), trainers_.end(), [&trainer](const Trainer& item) {
        return item.getId() == trainer.getId();
    });
    if (found == trainers_.end()) {
        throw std::invalid_argument("Treneris nav atrasts.");
    }
    *found = trainer;
}

void GymSystem::removeTrainer(int id) {
    auto found = std::find_if(trainers_.begin(), trainers_.end(),
                              [id](const Trainer& trainer) { return trainer.getId() == id; });
    if (found == trainers_.end()) {
        throw std::invalid_argument("Treneris nav atrasts.");
    }
    if (!getTrainerSessions(id).empty()) {
        throw std::invalid_argument("Trenerim ir piesaistītas nodarbības. Vispirms nomainiet treneri vai dzēsiet nodarbības.");
    }
    trainers_.erase(found);
}

const std::vector<Trainer>& GymSystem::getTrainers() const { return trainers_; }

std::vector<const TrainingSession*> GymSystem::getTrainerSessions(int trainerId) const {
    std::vector<const TrainingSession*> result;
    for (const TrainingSession& session : sessions_) {
        if (session.getTrainerId() == trainerId) {
            result.push_back(&session);
        }
    }
    return result;
}
