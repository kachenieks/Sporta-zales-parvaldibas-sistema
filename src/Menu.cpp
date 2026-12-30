#include "Menu.h"

#include <iostream>

#include "Utils.h"

Menu::Menu(GymSystem& gym, const Storage& storage) : gym_(gym), storage_(storage) {}

void Menu::run() {
    while (true) {
        std::cout << "\nSporta zāles pārvaldības sistēma\n"
                  << "1. Klienti\n"
                  << "2. Abonementi\n"
                  << "3. Treneri\n"
                  << "4. Treniņu nodarbības\n"
                  << "5. Apmeklējumi\n"
                  << "6. Statistika\n"
                  << "0. Iziet\n";
        switch (Utils::readInt("Izvēle: ", 0, 6)) {
            case 1: clientMenu(); break;
            case 2: membershipMenu(); break;
            case 3: trainerMenu(); break;
            case 4: sessionMenu(); break;
            case 5: attendanceMenu(); break;
            case 6: safely([this] { showStatistics(); }); break;
            default: return;
        }
    }
}

void Menu::clientMenu() {
    while (true) {
        std::cout << "\nKlientu pārvaldība\n"
                  << "1. Pievienot klientu\n"
                  << "2. Meklēt klientu\n"
                  << "3. Rediģēt klientu\n"
                  << "4. Dzēst klientu\n"
                  << "5. Klientu saraksts\n"
                  << "0. Atpakaļ\n";
        switch (Utils::readInt("Izvēle: ", 0, 5)) {
            case 1: safely([this] { addClient(); }); break;
            case 2: safely([this] { searchClients(); }); break;
            case 3: safely([this] { editClient(); }); break;
            case 4: safely([this] { deleteClient(); }); break;
            case 5: safely([this] { listClients(); }); break;
            default: return;
        }
    }
}

void Menu::membershipMenu() {
    while (true) {
        std::cout << "\nAbonementu pārvaldība\n"
                  << "1. Abonementu veidu saraksts\n"
                  << "2. Pievienot abonementa veidu\n"
                  << "3. Mainīt abonementa veidu\n"
                  << "4. Dzēst abonementa veidu\n"
                  << "5. Piešķirt abonementu klientam\n"
                  << "6. Pagarināt klienta abonementu\n"
                  << "7. Pārbaudīt klienta abonementa derīgumu\n"
                  << "8. Klienta abonementu vēsture\n"
                  << "0. Atpakaļ\n";
        switch (Utils::readInt("Izvēle: ", 0, 8)) {
            case 1: safely([this] { listPlans(); }); break;
            case 2: safely([this] { addPlan(); }); break;
            case 3: safely([this] { editPlan(); }); break;
            case 4: safely([this] { deletePlan(); }); break;
            case 5: safely([this] { assignMembership(); }); break;
            case 6: safely([this] { extendMembership(); }); break;
            case 7: safely([this] { checkMembership(); }); break;
            case 8: safely([this] { showClientMemberships(); }); break;
            default: return;
        }
    }
}

void Menu::trainerMenu() {
    while (true) {
        std::cout << "\nTreneru pārvaldība\n"
                  << "1. Pievienot treneri\n"
                  << "2. Rediģēt treneri\n"
                  << "3. Dzēst treneri\n"
                  << "4. Treneru saraksts\n"
                  << "5. Trenera nodarbības\n"
                  << "6. Piesaistīt treneri nodarbībai\n"
                  << "7. Meklēt treneri\n"
                  << "0. Atpakaļ\n";
        switch (Utils::readInt("Izvēle: ", 0, 7)) {
            case 1: safely([this] { addTrainer(); }); break;
            case 2: safely([this] { editTrainer(); }); break;
            case 3: safely([this] { deleteTrainer(); }); break;
            case 4: safely([this] { listTrainers(); }); break;
            case 5: safely([this] { showTrainerSessions(); }); break;
            case 6: safely([this] { assignTrainerToSession(); }); break;
            case 7: safely([this] { searchTrainers(); }); break;
            default: return;
        }
    }
}

void Menu::addClient() {
    std::string firstName = Utils::readNonEmpty("Vārds: ");
    std::string lastName = Utils::readNonEmpty("Uzvārds: ");
    std::string phone = Utils::readPhone("Tālrunis: ");
    std::string email = Utils::readEmail("E-pasts (var atstāt tukšu): ");
    int id = gym_.createClient(firstName, lastName, phone, email, Utils::getToday());
    std::cout << "Klients pievienots, ID: " << id << "\n";
    saveData();
}

void Menu::searchClients() const {
    std::string query = Utils::readNonEmpty("Meklēt pēc ID, vārda, tālruņa vai e-pasta: ");
    std::vector<const Client*> found = gym_.searchClients(query);
    if (found.empty()) {
        std::cout << "Neviens klients netika atrasts.\n";
        return;
    }
    std::cout << "Atrasti klienti: " << found.size() << "\n";
    for (const Client* client : found) {
        std::cout << clientLine(*client) << "\n";
    }
}

void Menu::editClient() {
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    std::cout << "Atstājiet lauku tukšu, lai saglabātu pašreizējo vērtību.\n";
    // Izmaiņas veicam kopijai, lai kļūdas gadījumā oriģinālie dati nemainītos.
    Client changed = *client;
    std::string value = Utils::readLine("Vārds [" + changed.getFirstName() + "]: ");
    if (!value.empty()) {
        changed.setFirstName(value);
    }
    value = Utils::readLine("Uzvārds [" + changed.getLastName() + "]: ");
    if (!value.empty()) {
        changed.setLastName(value);
    }
    value = Utils::readLine("Tālrunis [" + changed.getPhone() + "]: ");
    if (!value.empty()) {
        changed.setPhone(value);
    }
    value = Utils::readLine("E-pasts [" + changed.getEmail() + "] (\"-\" lai dzēstu): ");
    if (value == "-") {
        changed.setEmail("");
    } else if (!value.empty()) {
        changed.setEmail(value);
    }
    gym_.updateClient(changed);
    std::cout << "Klienta dati atjaunināti.\n";
    saveData();
}

void Menu::deleteClient() {
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    std::cout << "Tiks dzēsti arī klienta abonementi, apmeklējumi un nodarbību reģistrācijas.\n";
    if (!Utils::readYesNo("Vai tiešām dzēst klientu " + client->getFullName() + "?")) {
        std::cout << "Dzēšana atcelta.\n";
        return;
    }
    gym_.removeClient(client->getId());
    std::cout << "Klients dzēsts.\n";
    saveData();
}

void Menu::listClients() const {
    if (gym_.getClients().empty()) {
        std::cout << "Klientu saraksts ir tukšs.\n";
        return;
    }
    for (const Client& client : gym_.getClients()) {
        std::cout << clientLine(client) << "\n";
    }
}

void Menu::listPlans() const {
    if (gym_.getPlans().empty()) {
        std::cout << "Nav neviena abonementa veida.\n";
        return;
    }
    for (const MembershipPlan& plan : gym_.getPlans()) {
        std::cout << plan.describe() << "\n";
    }
}

void Menu::addPlan() {
    std::string name = Utils::readNonEmpty("Nosaukums: ");
    int days = Utils::readInt("Derīguma ilgums dienās (1-3650): ", 1, 3650);
    double price = Utils::readDouble("Cena EUR: ", 0.0);
    int id = gym_.createPlan(name, days, price);
    std::cout << "Abonementa veids pievienots, ID: " << id << "\n";
    saveData();
}

void Menu::editPlan() {
    const MembershipPlan* plan = askPlan();
    if (plan == nullptr) {
        return;
    }
    std::cout << "Atstājiet lauku tukšu, lai saglabātu pašreizējo vērtību.\n";
    std::cout << "Jaunā cena attieksies tikai uz turpmāk piešķirtajiem abonementiem.\n";
    MembershipPlan changed = *plan;
    std::string value = Utils::readLine("Nosaukums [" + changed.getName() + "]: ");
    if (!value.empty()) {
        changed.setName(value);
    }
    value = Utils::readLine("Ilgums dienās [" + std::to_string(changed.getDurationDays()) + "]: ");
    if (!value.empty()) {
        changed.setDurationDays(Utils::toInt(value, "Ilgums"));
    }
    value = Utils::readLine("Cena EUR [" + Utils::formatMoney(changed.getPrice()) + "]: ");
    if (!value.empty()) {
        changed.setPrice(Utils::toDouble(value, "Cena"));
    }
    gym_.updatePlan(changed);
    std::cout << "Abonementa veids atjaunināts.\n";
    saveData();
}

void Menu::deletePlan() {
    const MembershipPlan* plan = askPlan();
    if (plan == nullptr) {
        return;
    }
    if (!Utils::readYesNo("Vai tiešām dzēst abonementa veidu " + plan->getName() + "?")) {
        std::cout << "Dzēšana atcelta.\n";
        return;
    }
    gym_.removePlan(plan->getId());
    std::cout << "Abonementa veids dzēsts.\n";
    saveData();
}

void Menu::assignMembership() {
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    listPlans();
    const MembershipPlan* plan = askPlan();
    if (plan == nullptr) {
        return;
    }
    std::string startDate = Utils::readLine("Sākuma datums GGGG-MM-DD (Enter = šodien): ");
    if (startDate.empty()) {
        startDate = Utils::getToday();
    }
    gym_.assignMembership(client->getId(), plan->getId(), startDate);
    std::cout << "Abonements piešķirts. Derīgs līdz " << gym_.getMembershipEnd(client->getId())
              << ", maksa: " << Utils::formatMoney(plan->getPrice()) << "\n";
    saveData();
}

void Menu::extendMembership() {
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    listPlans();
    const MembershipPlan* plan = askPlan();
    if (plan == nullptr) {
        return;
    }
    gym_.extendMembership(client->getId(), plan->getId(), Utils::getToday());
    std::cout << "Abonements pagarināts. Jaunais derīguma termiņš: "
              << gym_.getMembershipEnd(client->getId())
              << ", maksa: " << Utils::formatMoney(plan->getPrice()) << "\n";
    saveData();
}

void Menu::checkMembership() const {
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    std::string today = Utils::getToday();
    std::string endDate = gym_.getMembershipEnd(client->getId());
    if (gym_.hasActiveMembership(client->getId(), today)) {
        std::cout << client->getFullName() << ": abonements ir derīgs līdz " << endDate << ".\n";
    } else if (!endDate.empty()) {
        std::cout << client->getFullName() << ": abonements nav derīgs (pēdējais beidzās " << endDate
                  << ").\n";
    } else {
        std::cout << client->getFullName() << ": klientam vēl nav neviena abonementa.\n";
    }
}

void Menu::showClientMemberships() const {
    const Client* client = askClient();
    if (client == nullptr) {
        return;
    }
    std::vector<const Membership*> memberships = gym_.getClientMemberships(client->getId());
    if (memberships.empty()) {
        std::cout << "Klientam nav abonementu.\n";
        return;
    }
    for (const Membership* membership : memberships) {
        const MembershipPlan* plan = gym_.findPlan(membership->getPlanId());
        std::cout << membership->describe(plan != nullptr ? plan->getName() : "(nezināms veids)")
                  << "\n";
    }
}

void Menu::addTrainer() {
    std::string firstName = Utils::readNonEmpty("Vārds: ");
    std::string lastName = Utils::readNonEmpty("Uzvārds: ");
    std::string phone = Utils::readPhone("Tālrunis: ");
    std::string specialization = Utils::readNonEmpty("Specializācija: ");
    int id = gym_.createTrainer(firstName, lastName, phone, specialization);
    std::cout << "Treneris pievienots, ID: " << id << "\n";
    saveData();
}

void Menu::editTrainer() {
    const Trainer* trainer = askTrainer();
    if (trainer == nullptr) {
        return;
    }
    std::cout << "Atstājiet lauku tukšu, lai saglabātu pašreizējo vērtību.\n";
    Trainer changed = *trainer;
    std::string value = Utils::readLine("Vārds [" + changed.getFirstName() + "]: ");
    if (!value.empty()) {
        changed.setFirstName(value);
    }
    value = Utils::readLine("Uzvārds [" + changed.getLastName() + "]: ");
    if (!value.empty()) {
        changed.setLastName(value);
    }
    value = Utils::readLine("Tālrunis [" + changed.getPhone() + "]: ");
    if (!value.empty()) {
        changed.setPhone(value);
    }
    value = Utils::readLine("Specializācija [" + changed.getSpecialization() + "]: ");
    if (!value.empty()) {
        changed.setSpecialization(value);
    }
    gym_.updateTrainer(changed);
    std::cout << "Trenera dati atjaunināti.\n";
    saveData();
}

void Menu::deleteTrainer() {
    const Trainer* trainer = askTrainer();
    if (trainer == nullptr) {
        return;
    }
    if (!Utils::readYesNo("Vai tiešām dzēst treneri " + trainer->getFullName() + "?")) {
        std::cout << "Dzēšana atcelta.\n";
        return;
    }
    gym_.removeTrainer(trainer->getId());
    std::cout << "Treneris dzēsts.\n";
    saveData();
}

void Menu::listTrainers() const {
    if (gym_.getTrainers().empty()) {
        std::cout << "Treneru saraksts ir tukšs.\n";
        return;
    }
    for (const Trainer& trainer : gym_.getTrainers()) {
        std::cout << trainer.describe() << "\n";
    }
}

void Menu::searchTrainers() const {
    std::string query = Utils::readNonEmpty("Meklēt treneri: ");
    auto matches = gym_.searchTrainers(query);
    if (matches.empty()) {
        std::cout << "Treneri netika atrasti.\n";
        return;
    }
    for (const Trainer* trainer : matches) {
        std::cout << trainer->describe() << "\n";
    }
}

void Menu::showTrainerSessions() const {
    const Trainer* trainer = askTrainer();
    if (trainer == nullptr) {
        return;
    }
    std::vector<const TrainingSession*> sessions = gym_.getTrainerSessions(trainer->getId());
    if (sessions.empty()) {
        std::cout << "Trenerim nav piesaistītu nodarbību.\n";
        return;
    }
    for (const TrainingSession* session : sessions) {
        std::cout << session->describe(trainer->getFullName()) << "\n";
    }
}

void Menu::safely(const std::function<void()>& action) const {
    try {
        action();
    } catch (const Utils::InputEndedError&) {
        // Ievades beigas nododam main(), lai programma korekti aizvērtos.
        throw;
    } catch (const std::exception& error) {
        std::cout << "Kļūda: " << error.what() << "\n";
    }
}

void Menu::saveData() const {
    try {
        storage_.save(gym_);
    } catch (const std::exception& error) {
        std::cout << "Brīdinājums: dati netika saglabāti. " << error.what() << "\n";
    }
}

const Client* Menu::askClient() const {
    int id = Utils::readInt("Klienta ID: ", 1, 2000000000);
    const Client* client = gym_.findClient(id);
    if (client == nullptr) {
        std::cout << "Klients ar ID " << id << " netika atrasts.\n";
    }
    return client;
}

const Trainer* Menu::askTrainer() const {
    int id = Utils::readInt("Trenera ID: ", 1, 2000000000);
    const Trainer* trainer = gym_.findTrainer(id);
    if (trainer == nullptr) {
        std::cout << "Treneris ar ID " << id << " netika atrasts.\n";
    }
    return trainer;
}

const MembershipPlan* Menu::askPlan() const {
    int id = Utils::readInt("Abonementa veida ID: ", 1, 2000000000);
    const MembershipPlan* plan = gym_.findPlan(id);
    if (plan == nullptr) {
        std::cout << "Abonementa veids ar ID " << id << " netika atrasts.\n";
    }
    return plan;
}

const TrainingSession* Menu::askSession() const {
    int id = Utils::readInt("Nodarbības ID: ", 1, 2000000000);
    const TrainingSession* session = gym_.findSession(id);
    if (session == nullptr) {
        std::cout << "Nodarbība ar ID " << id << " netika atrasta.\n";
    }
    return session;
}

std::string Menu::clientLine(const Client& client) const {
    std::string today = Utils::getToday();
    std::string line = client.describe();
    if (gym_.hasActiveMembership(client.getId(), today)) {
        line += " | abonements līdz " + gym_.getMembershipEnd(client.getId());
    } else {
        line += " | abonements nav derīgs";
    }
    return line;
}

std::string Menu::trainerName(int trainerId) const {
    const Trainer* trainer = gym_.findTrainer(trainerId);
    return trainer != nullptr ? trainer->getFullName() : "(nezināms treneris)";
}
