#ifndef MEMBERSHIP_PLAN_H
#define MEMBERSHIP_PLAN_H

#include <string>
#include <vector>

/**
 * Abonementa veids, piemēram, "Mēneša abonements". Nosaka nosaukumu, derīguma ilgumu dienās un cenu.
 */
class MembershipPlan {
public:
    /** Met std::invalid_argument, ja nosaukums ir tukšs, ilgums nav 1-3650 dienas vai cena ir negatīva. */
    MembershipPlan(int id, const std::string& name, int durationDays, double price);

    int getId() const;
    const std::string& getName() const;
    int getDurationDays() const;
    double getPrice() const;

    void setName(const std::string& name);
    void setDurationDays(int durationDays);
    void setPrice(double price);

    /** Atgriež aprakstu izvadei konsolē. */
    std::string describe() const;

    /** Atgriež ierakstu datu failam. */
    std::string toRecord() const;

    /** Izveido abonementa veidu no ieraksta laukiem. Met std::invalid_argument, ja ieraksts ir bojāts. */
    static MembershipPlan fromRecord(const std::vector<std::string>& fields);

private:
    int id_;
    std::string name_;
    int durationDays_;
    double price_;
};

#endif
