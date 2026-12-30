#ifndef MENU_H
#define MENU_H

#include <functional>
#include <string>

#include "GymSystem.h"
#include "Storage.h"

/**
 * Konsoles izvēlņu klase. Nolasa administratora ievadi, izsauc GymSystem metodes
 * un pēc katras izmaiņas saglabā datus failos.
 * Realizācija ir sadalīta divos failos: Menu.cpp (galvenā izvēlne, klienti, abonementi, treneri)
 * un MenuSessions.cpp (nodarbības, apmeklējumi, statistika).
 */
class Menu {
public:
    Menu(GymSystem& gym, const Storage& storage);

    /** Palaiž galveno izvēlni, kamēr administrators izvēlas iziet. */
    void run();

private:
    void clientMenu();
    void membershipMenu();
    void trainerMenu();
    void sessionMenu();
    void attendanceMenu();

    void addClient();
    void searchClients() const;
    void editClient();
    void deleteClient();
    void listClients() const;

    void listPlans() const;
    void addPlan();
    void editPlan();
    void deletePlan();
    void assignMembership();
    void extendMembership();
    void checkMembership() const;
    void showClientMemberships() const;

    void addTrainer();
    void editTrainer();
    void deleteTrainer();
    void listTrainers() const;
    void searchTrainers() const;
    void showTrainerSessions() const;

    void createSession();
    void listSessions() const;
    void editSession();
    void assignTrainerToSession();
    void registerForSession();
    void cancelRegistration();
    void deleteSession();
    void showSessionParticipants() const;

    void checkIn();
    void checkOut();
    void showClientAttendance() const;
    void showAttendanceByDate() const;
    void showClientsInside() const;

    void showStatistics() const;

    /** Palaiž darbību un parāda kļūdas paziņojumu, ja darbība met izņēmumu. */
    void safely(const std::function<void()>& action) const;

    /** Saglabā datus failos. Kļūdas gadījumā parāda paziņojumu. */
    void saveData() const;

    /** Jautā ID un atrod ierakstu. Ja ieraksta nav, parāda paziņojumu un atgriež nullptr. */
    const Client* askClient() const;
    const Trainer* askTrainer() const;
    const MembershipPlan* askPlan() const;
    const TrainingSession* askSession() const;

    /** Atgriež klienta aprakstu kopā ar abonementa statusu. */
    std::string clientLine(const Client& client) const;
    std::string trainerName(int trainerId) const;

    GymSystem& gym_;
    const Storage& storage_;
};

#endif
