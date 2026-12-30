#ifndef GYM_SYSTEM_H
#define GYM_SYSTEM_H

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "AttendanceRecord.h"
#include "Client.h"
#include "Membership.h"
#include "MembershipPlan.h"
#include "Trainer.h"
#include "TrainingSession.h"

/**
 * Sporta zāles datu un biznesa loģikas klase. Glabā visus ierakstus atmiņā un pārbauda noteikumus
 * (derīgs abonements, nodarbības limits, saistītie ieraksti). Kļūdainas darbības met std::invalid_argument.
 */
class GymSystem {
public:
    /** Izveido jaunu klientu ar nākamo brīvo ID un atgriež tā ID. */
    int createClient(const std::string& firstName, const std::string& lastName,
                     const std::string& phone, const std::string& email,
                     const std::string& registrationDate);

    /** Pievieno jau izveidotu klientu (izmanto arī datu ielasīšanai no faila). */
    void addClient(const Client& client);

    /** Atrod klientu pēc ID. Atgriež nullptr, ja klients neeksistē. */
    const Client* findClient(int id) const;

    /** Meklē klientus pēc ID, vārda, uzvārda, tālruņa vai e-pasta daļas. */
    std::vector<const Client*> searchClients(const std::string& query) const;

    /** Aizvieto esošā klienta datus ar jaunajiem (pēc ID). */
    void updateClient(const Client& client);

    /** Dzēš klientu kopā ar viņa abonementiem, apmeklējumiem un nodarbību reģistrācijām. */
    void removeClient(int id);

    const std::vector<Client>& getClients() const;

    int createPlan(const std::string& name, int durationDays, double price);
    void addPlan(const MembershipPlan& plan);
    const MembershipPlan* findPlan(int id) const;
    void updatePlan(const MembershipPlan& plan);

    /** Dzēš abonementa veidu. Nedrīkst dzēst veidu, kas jau ir piešķirts kādam klientam. */
    void removePlan(int id);

    /** Pievieno standarta abonementa veidus (dienas, mēneša, 3 mēnešu un gada). */
    void addDefaultPlans();

    const std::vector<MembershipPlan>& getPlans() const;

    /** Piešķir klientam abonementu no norādītā sākuma datuma. Atgriež abonementa ID. */
    int assignMembership(int clientId, int planId, const std::string& startDate);

    /**
     * Pagarina klienta abonementu: jaunais periods sākas dienu pēc pašreizējā abonementa beigām
     * vai šodien, ja abonements ir beidzies. Atgriež jaunā abonementa ID.
     */
    int extendMembership(int clientId, int planId, const std::string& today);

    /** Pievieno jau izveidotu abonementu (izmanto arī datu ielasīšanai no faila). */
    void addMembership(const Membership& membership);

    /** Pārbauda, vai klientam norādītajā datumā ir derīgs abonements. */
    bool hasActiveMembership(int clientId, const std::string& date) const;

    /** Atgriež klienta vēlākā abonementa beigu datumu vai tukšu tekstu, ja abonementu nav. */
    std::string getMembershipEnd(int clientId) const;

    std::vector<const Membership*> getClientMemberships(int clientId) const;
    const std::vector<Membership>& getMemberships() const;

    int createTrainer(const std::string& firstName, const std::string& lastName,
                      const std::string& phone, const std::string& specialization);
    void addTrainer(const Trainer& trainer);
    const Trainer* findTrainer(int id) const;
    /** Meklē trenerus pēc ID, vārda, tālruņa vai specializācijas. */
    std::vector<const Trainer*> searchTrainers(const std::string& query) const;
    void updateTrainer(const Trainer& trainer);

    /** Dzēš treneri. Nedrīkst dzēst treneri, kuram ir piesaistītas nodarbības. */
    void removeTrainer(int id);

    const std::vector<Trainer>& getTrainers() const;

    /** Izveido nodarbību un atgriež tās ID. Pārbauda, vai treneris eksistē un nav aizņemts tajā laikā. */
    int createSession(const std::string& title, const std::string& date, const std::string& time,
                      int trainerId, int capacity);

    /** Pievieno jau izveidotu nodarbību (izmanto arī datu ielasīšanai no faila). */
    void addSession(const TrainingSession& session);

    const TrainingSession* findSession(int id) const;

    /** Aizvieto esošo nodarbību ar jauno (pēc ID), pārbaudot trenera pieejamību. */
    void updateSession(const TrainingSession& session);

    void removeSession(int id);

    /** Piesaista nodarbībai citu treneri. */
    void assignTrainer(int sessionId, int trainerId);

    /** Reģistrē klientu nodarbībai. Klientam jābūt derīgam abonementam nodarbības datumā. */
    void registerClient(int sessionId, int clientId);

    void cancelRegistration(int sessionId, int clientId);

    const std::vector<TrainingSession>& getSessions() const;
    std::vector<const TrainingSession*> getTrainerSessions(int trainerId) const;

    /** Reģistrē klienta ierašanos. dateTime formāts: GGGG-MM-DD HH:MM. Atgriež apmeklējuma ID. */
    int checkIn(int clientId, const std::string& dateTime);

    /** Reģistrē klienta aiziešanu. Klientam jābūt atzīmētam kā esošam zālē. */
    void checkOut(int clientId, const std::string& dateTime);

    /** Pievieno jau izveidotu apmeklējumu (izmanto arī datu ielasīšanai no faila). */
    void addAttendance(const AttendanceRecord& record);

    std::vector<const AttendanceRecord*> getClientAttendance(int clientId) const;
    /** Atgriež visus apmeklējumus, kuru ierašanās datums sakrīt ar norādīto. */
    std::vector<const AttendanceRecord*> getAttendanceByDate(const std::string& date) const;
    std::vector<const AttendanceRecord*> getClientsInside() const;
    const std::vector<AttendanceRecord>& getAttendance() const;

    /** Saskaita klientus, kuriem norādītajā datumā ir derīgs abonements. */
    int countActiveMemberships(const std::string& date) const;

    /** Kopējie ieņēmumi no visiem piešķirtajiem abonementiem. */
    double getTotalRevenue() const;

    /** Ieņēmumi no konkrēta abonementa veida. */
    double getPlanRevenue(int planId) const;

    /** Atgriež nodarbību nosaukumus ar kopējo reģistrāciju skaitu, sakārtotus dilstoši. */
    std::vector<std::pair<std::string, int>> getPopularSessions(std::size_t limit) const;

private:
    TrainingSession* findSessionPtr(int id);
    AttendanceRecord* findOpenAttendance(int clientId);
    void checkTrainerAvailable(int trainerId, const std::string& date, const std::string& time,
                               int ignoredSessionId) const;

    std::vector<Client> clients_;
    std::vector<Trainer> trainers_;
    std::vector<MembershipPlan> plans_;
    std::vector<Membership> memberships_;
    std::vector<TrainingSession> sessions_;
    std::vector<AttendanceRecord> attendance_;

    int nextClientId_ = 1;
    int nextTrainerId_ = 1;
    int nextPlanId_ = 1;
    int nextMembershipId_ = 1;
    int nextSessionId_ = 1;
    int nextAttendanceId_ = 1;
};

#endif
