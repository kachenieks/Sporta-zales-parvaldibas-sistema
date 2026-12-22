#ifndef TRAINER_H
#define TRAINER_H

#include <string>
#include <vector>

#include "Person.h"

/**
 * Sporta zāles treneris. Papildus Person laukiem glabā specializāciju (piemēram, joga vai spēka treniņi).
 */
class Trainer : public Person {
public:
    Trainer(int id, const std::string& firstName, const std::string& lastName,
            const std::string& phone, const std::string& specialization);

    const std::string& getSpecialization() const;
    void setSpecialization(const std::string& specialization);

    std::string getRole() const override;
    std::string describe() const override;
    std::string toRecord() const override;

    /** Izveido treneri no ieraksta laukiem. Met std::invalid_argument, ja ieraksts ir bojāts. */
    static Trainer fromRecord(const std::vector<std::string>& fields);

private:
    std::string specialization_;
};

#endif
