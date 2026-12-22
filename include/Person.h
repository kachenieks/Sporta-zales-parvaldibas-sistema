#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <vector>

/**
 * Abstrakta bāzes klase cilvēkam sporta zālē. No tās manto Client un Trainer.
 * Visi lauki tiek validēti konstruktorā un set metodēs.
 */
class Person {
public:
    /** Izveido personu. Met std::invalid_argument, ja kāds no laukiem nav korekts. */
    Person(int id, const std::string& firstName, const std::string& lastName,
           const std::string& phone);
    Person(const Person&) = default;
    Person(Person&&) = default;
    Person& operator=(const Person&) = default;
    Person& operator=(Person&&) = default;
    virtual ~Person() = default;

    int getId() const;
    const std::string& getFirstName() const;
    const std::string& getLastName() const;
    const std::string& getPhone() const;
    std::string getFullName() const;

    void setFirstName(const std::string& firstName);
    void setLastName(const std::string& lastName);
    void setPhone(const std::string& phone);

    /** Atgriež lomas nosaukumu latviski (Klients vai Treneris). */
    virtual std::string getRole() const = 0;

    /** Atgriež īsu aprakstu izvadei konsolē. */
    virtual std::string describe() const;

    /** Atgriež ierakstu, kas tiek saglabāts datu failā (lauki atdalīti ar '|'). */
    virtual std::string toRecord() const = 0;

protected:
    /** Atgriež kopīgos laukus (id, vārds, uzvārds, tālrunis), ko izmanto abu apakšklašu ieraksti. */
    std::vector<std::string> baseFields() const;

private:
    int id_;
    std::string firstName_;
    std::string lastName_;
    std::string phone_;
};

#endif
