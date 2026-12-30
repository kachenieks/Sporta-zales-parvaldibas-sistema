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
    // Pēc faila ielasīšanas turpinām numerāciju aiz lielākā ielasītā ID.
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

int GymSystem::assignMembership(int clientId, int planId, const std::string& startDate) {
    if (findClient(clientId) == nullptr) {
        throw std::invalid_argument("Klients nav atrasts.");
    }
    const MembershipPlan* plan = findPlan(planId);
    if (plan == nullptr) {
        throw std::invalid_argument("Abonementa veids nav atrasts.");
    }
    if (!Utils::isValidDate(startDate)) {
        throw std::invalid_argument("Sākuma datums nav korekts.");
    }
    // Abonements, kas sākas šodien un ilgst 1 dienu, beidzas tajā pašā dienā.
    std::string endDate = Utils::addDays(startDate, plan->getDurationDays() - 1);
    Membership membership(nextMembershipId_, clientId, planId, startDate, endDate,
                          plan->getPrice());
    addMembership(membership);
    return membership.getId();
}

int GymSystem::extendMembership(int clientId, int planId, const std::string& today) {
    if (findClient(clientId) == nullptr) {
        throw std::invalid_argument("Klients nav atrasts.");
    }
    if (!Utils::isValidDate(today)) {
        throw std::invalid_argument("Datums nav korekts.");
    }
    std::string currentEnd = getMembershipEnd(clientId);
    std::string startDate = today;
    if (!currentEnd.empty() && currentEnd >= today) {
        startDate = Utils::addDays(currentEnd, 1);
    }
    return assignMembership(clientId, planId, startDate);
}

void GymSystem::addMembership(const Membership& membership) {
    for (const Membership& existing : memberships_) {
        if (existing.getId() == membership.getId()) {
            throw std::invalid_argument("Abonements ar šādu ID jau eksistē.");
        }
    }
    if (findClient(membership.getClientId()) == nullptr) {
        throw std::invalid_argument("Abonementam norādītais klients neeksistē.");
    }
    if (findPlan(membership.getPlanId()) == nullptr) {
        throw std::invalid_argument("Abonementam norādītais veids neeksistē.");
    }
    memberships_.push_back(membership);
    nextMembershipId_ = std::max(nextMembershipId_, membership.getId() + 1);
}

bool GymSystem::hasActiveMembership(int clientId, const std::string& date) const {
    return std::any_of(memberships_.begin(), memberships_.end(),
                       [clientId, &date](const Membership& membership) {
                           return membership.getClientId() == clientId &&
                                  membership.isActiveOn(date);
                       });
}

std::string GymSystem::getMembershipEnd(int clientId) const {
    std::string latest;
    for (const Membership& membership : memberships_) {
        if (membership.getClientId() == clientId && membership.getEndDate() > latest) {
            latest = membership.getEndDate();
        }
    }
    return latest;
}

std::vector<const Membership*> GymSystem::getClientMemberships(int clientId) const {
    std::vector<const Membership*> result;
    for (const Membership& membership : memberships_) {
        if (membership.getClientId() == clientId) {
            result.push_back(&membership);
        }
    }
    return result;
}

const std::vector<Membership>& GymSystem::getMemberships() const { return memberships_; }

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

std::vector<const Trainer*> GymSystem::searchTrainers(const std::string& query) const {
    std::vector<const Trainer*> result;
    std::string text = Utils::trim(query);
    if (text.empty()) {
        return result;
    }
    for (const Trainer& trainer : trainers_) {
        // Meklējam gan personas datos, gan specializācijas tekstā.
        if (std::to_string(trainer.getId()) == text ||
            Utils::containsIgnoreCase(trainer.getFullName(), text) ||
            Utils::containsIgnoreCase(trainer.getPhone(), text) ||
            Utils::containsIgnoreCase(trainer.getSpecialization(), text)) {
            result.push_back(&trainer);
        }
    }
    return result;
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

int GymSystem::createSession(const std::string& title, const std::string& date,
                             const std::string& time, int trainerId, int capacity) {
    TrainingSession session(nextSessionId_, title, date, time, trainerId, capacity);
    addSession(session);
    return session.getId();
}

void GymSystem::addSession(const TrainingSession& session) {
    if (findSession(session.getId()) != nullptr) {
        throw std::invalid_argument("Nodarbība ar šādu ID jau eksistē.");
    }
    if (findTrainer(session.getTrainerId()) == nullptr) {
        throw std::invalid_argument("Nodarbībai norādītais treneris neeksistē.");
    }
    for (int clientId : session.getParticipants()) {
        if (findClient(clientId) == nullptr) {
            throw std::invalid_argument("Nodarbības dalībnieks neeksistē.");
        }
    }
    checkTrainerAvailable(session.getTrainerId(), session.getDate(), session.getTime(), 0);
    sessions_.push_back(session);
    nextSessionId_ = std::max(nextSessionId_, session.getId() + 1);
}

const TrainingSession* GymSystem::findSession(int id) const {
    auto found = std::find_if(sessions_.begin(), sessions_.end(),
                              [id](const TrainingSession& s) { return s.getId() == id; });
    return found == sessions_.end() ? nullptr : &*found;
}

void GymSystem::updateSession(const TrainingSession& session) {
    TrainingSession* existing = findSessionPtr(session.getId());
    if (existing == nullptr) {
        throw std::invalid_argument("Nodarbība nav atrasta.");
    }
    if (findTrainer(session.getTrainerId()) == nullptr) {
        throw std::invalid_argument("Norādītais treneris neeksistē.");
    }
    // Mainot datumu, atkārtoti pārbaudām jau reģistrētos dalībniekus.
    for (int clientId : session.getParticipants()) {
        if (findClient(clientId) == nullptr ||
            !hasActiveMembership(clientId, session.getDate())) {
            throw std::invalid_argument("Dalībniekam nav derīga abonementa jaunajā nodarbības datumā.");
        }
    }
    checkTrainerAvailable(session.getTrainerId(), session.getDate(), session.getTime(),
                          session.getId());
    *existing = session;
}

void GymSystem::removeSession(int id) {
    auto found = std::find_if(sessions_.begin(), sessions_.end(),
                              [id](const TrainingSession& s) { return s.getId() == id; });
    if (found == sessions_.end()) {
        throw std::invalid_argument("Nodarbība nav atrasta.");
    }
    sessions_.erase(found);
}

void GymSystem::assignTrainer(int sessionId, int trainerId) {
    const TrainingSession* existing = findSession(sessionId);
    if (existing == nullptr) {
        throw std::invalid_argument("Nodarbība nav atrasta.");
    }
    TrainingSession changed = *existing;
    changed.setTrainerId(trainerId);
    updateSession(changed);
}

void GymSystem::registerClient(int sessionId, int clientId) {
    TrainingSession* session = findSessionPtr(sessionId);
    if (session == nullptr) {
        throw std::invalid_argument("Nodarbība nav atrasta.");
    }
    if (findClient(clientId) == nullptr) {
        throw std::invalid_argument("Klients nav atrasts.");
    }
    if (!hasActiveMembership(clientId, session->getDate())) {
        throw std::invalid_argument("Klientam nav derīga abonementa nodarbības datumā.");
    }
    session->addParticipant(clientId);
}

void GymSystem::cancelRegistration(int sessionId, int clientId) {
    TrainingSession* session = findSessionPtr(sessionId);
    if (session == nullptr) {
        throw std::invalid_argument("Nodarbība nav atrasta.");
    }
    session->removeParticipant(clientId);
}

const std::vector<TrainingSession>& GymSystem::getSessions() const { return sessions_; }

std::vector<const TrainingSession*> GymSystem::getTrainerSessions(int trainerId) const {
    std::vector<const TrainingSession*> result;
    for (const TrainingSession& session : sessions_) {
        if (session.getTrainerId() == trainerId) {
            result.push_back(&session);
        }
    }
    return result;
}

int GymSystem::checkIn(int clientId, const std::string& dateTime) {
    AttendanceRecord record(nextAttendanceId_, clientId, dateTime);
    if (findClient(clientId) == nullptr) {
        throw std::invalid_argument("Klients nav atrasts.");
    }
    if (findOpenAttendance(clientId) != nullptr) {
        throw std::invalid_argument("Klients jau ir atzīmēts kā esošs sporta zālē.");
    }
    if (!hasActiveMembership(clientId, record.getDate())) {
        throw std::invalid_argument("Klientam nav derīga abonementa, ieeja nav atļauta.");
    }
    addAttendance(record);
    return record.getId();
}

void GymSystem::checkOut(int clientId, const std::string& dateTime) {
    AttendanceRecord* record = findOpenAttendance(clientId);
    if (record == nullptr) {
        throw std::invalid_argument("Klients nav atzīmēts kā esošs sporta zālē.");
    }
    record->setCheckOut(dateTime);
}

void GymSystem::addAttendance(const AttendanceRecord& record) {
    for (const AttendanceRecord& existing : attendance_) {
        if (existing.getId() == record.getId()) {
            throw std::invalid_argument("Apmeklējums ar šādu ID jau eksistē.");
        }
    }
    if (findClient(record.getClientId()) == nullptr) {
        throw std::invalid_argument("Apmeklējumam norādītais klients neeksistē.");
    }
    // Arī no faila ielasīts ieraksts nedrīkst atvērt otru apmeklējumu tam pašam klientam.
    if (record.isInside() && findOpenAttendance(record.getClientId()) != nullptr) {
        throw std::invalid_argument("Klientam jau ir atvērts apmeklējums.");
    }
    attendance_.push_back(record);
    nextAttendanceId_ = std::max(nextAttendanceId_, record.getId() + 1);
}

std::vector<const AttendanceRecord*> GymSystem::getClientAttendance(int clientId) const {
    std::vector<const AttendanceRecord*> result;
    for (const AttendanceRecord& record : attendance_) {
        if (record.getClientId() == clientId) {
            result.push_back(&record);
        }
    }
    return result;
}

std::vector<const AttendanceRecord*> GymSystem::getAttendanceByDate(const std::string& date) const {
    if (!Utils::isValidDate(date)) {
        throw std::invalid_argument("Datums nav korekts.");
    }
    std::vector<const AttendanceRecord*> result;
    for (const AttendanceRecord& record : attendance_) {
        // Ierašanās datums nosaka, pie kuras dienas apmeklējums pieder.
        if (record.getDate() == date) {
            result.push_back(&record);
        }
    }
    return result;
}

std::vector<const AttendanceRecord*> GymSystem::getClientsInside() const {
    std::vector<const AttendanceRecord*> result;
    for (const AttendanceRecord& record : attendance_) {
        if (record.isInside()) {
            result.push_back(&record);
        }
    }
    return result;
}

const std::vector<AttendanceRecord>& GymSystem::getAttendance() const { return attendance_; }

int GymSystem::countActiveMemberships(const std::string& date) const {
    int count = 0;
    for (const Client& client : clients_) {
        if (hasActiveMembership(client.getId(), date)) {
            ++count;
        }
    }
    return count;
}

double GymSystem::getTotalRevenue() const {
    double total = 0.0;
    for (const Membership& membership : memberships_) {
        total += membership.getPricePaid();
    }
    return total;
}

double GymSystem::getPlanRevenue(int planId) const {
    double total = 0.0;
    for (const Membership& membership : memberships_) {
        if (membership.getPlanId() == planId) {
            total += membership.getPricePaid();
        }
    }
    return total;
}

std::vector<std::pair<std::string, int>> GymSystem::getPopularSessions(std::size_t limit) const {
    // Vienāda nosaukuma nodarbību reģistrācijas summējam vienā ierakstā.
    std::map<std::string, int> registrations;
    for (const TrainingSession& session : sessions_) {
        registrations[session.getTitle()] += session.getParticipantCount();
    }
    std::vector<std::pair<std::string, int>> result(registrations.begin(), registrations.end());
    // stable_sort saglabā alfabētisko secību nodarbībām ar vienādu dalībnieku skaitu.
    std::stable_sort(result.begin(), result.end(),
                     [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                         return a.second > b.second;
                     });
    if (result.size() > limit) {
        result.resize(limit);
    }
    return result;
}

TrainingSession* GymSystem::findSessionPtr(int id) {
    auto found = std::find_if(sessions_.begin(), sessions_.end(),
                              [id](const TrainingSession& s) { return s.getId() == id; });
    return found == sessions_.end() ? nullptr : &*found;
}

AttendanceRecord* GymSystem::findOpenAttendance(int clientId) {
    for (AttendanceRecord& record : attendance_) {
        if (record.getClientId() == clientId && record.isInside()) {
            return &record;
        }
    }
    return nullptr;
}

void GymSystem::checkTrainerAvailable(int trainerId, const std::string& date,
                                      const std::string& time, int ignoredSessionId) const {
    for (const TrainingSession& session : sessions_) {
        if (session.getId() != ignoredSessionId && session.getTrainerId() == trainerId &&
            session.getDate() == date && session.getTime() == time) {
            throw std::invalid_argument("Treneris šajā laikā jau vada citu nodarbību.");
        }
    }
}
