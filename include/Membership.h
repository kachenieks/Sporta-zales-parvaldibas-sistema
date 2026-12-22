#ifndef MEMBERSHIP_H
#define MEMBERSHIP_H

#include <string>
#include <vector>

/**
 * Konkrēta abonementa piešķiršana klientam uz noteiktu laika periodu.
 * Cena tiek saglabāta piešķiršanas brīdī, lai vēlāka cenu maiņa neietekmētu ieņēmumu statistiku.
 */
class Membership {
public:
    /** Datumiem jābūt formātā GGGG-MM-DD, beigu datums nedrīkst būt agrāks par sākuma datumu. */
    Membership(int id, int clientId, int planId, const std::string& startDate,
               const std::string& endDate, double pricePaid);

    int getId() const;
    int getClientId() const;
    int getPlanId() const;
    const std::string& getStartDate() const;
    const std::string& getEndDate() const;
    double getPricePaid() const;

    /** Atgriež true, ja norādītais datums ietilpst abonementa derīguma periodā (ieskaitot robežas). */
    bool isActiveOn(const std::string& date) const;

    /** Atgriež aprakstu izvadei konsolē. Abonementa veida nosaukumu padod izsaucējs. */
    std::string describe(const std::string& planName) const;

    /** Atgriež ierakstu datu failam. */
    std::string toRecord() const;

    /** Izveido abonementu no ieraksta laukiem. Met std::invalid_argument, ja ieraksts ir bojāts. */
    static Membership fromRecord(const std::vector<std::string>& fields);

private:
    int id_;
    int clientId_;
    int planId_;
    std::string startDate_;
    std::string endDate_;
    double pricePaid_;
};

#endif
