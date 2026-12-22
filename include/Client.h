#ifndef CLIENT_H
#define CLIENT_H

#include <string>
#include <vector>

#include "Person.h"

/**
 * Sporta zāles klients. Papildus Person laukiem glabā e-pastu un reģistrācijas datumu.
 */
class Client : public Person {
public:
    /** E-pasts var būt tukšs. Reģistrācijas datumam jābūt formātā GGGG-MM-DD. */
    Client(int id, const std::string& firstName, const std::string& lastName,
           const std::string& phone, const std::string& email,
           const std::string& registrationDate);

    const std::string& getEmail() const;
    const std::string& getRegistrationDate() const;
    void setEmail(const std::string& email);

    std::string getRole() const override;
    std::string describe() const override;
    std::string toRecord() const override;

    /** Izveido klientu no ieraksta laukiem. Met std::invalid_argument, ja ieraksts ir bojāts. */
    static Client fromRecord(const std::vector<std::string>& fields);

private:
    std::string email_;
    std::string registrationDate_;
};

#endif
