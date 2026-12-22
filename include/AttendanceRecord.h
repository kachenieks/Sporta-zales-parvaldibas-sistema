#ifndef ATTENDANCE_RECORD_H
#define ATTENDANCE_RECORD_H

#include <string>
#include <vector>

/**
 * Viens klienta apmeklējums: ierašanās laiks un aiziešanas laiks.
 * Kamēr klients nav izgājis, aiziešanas laiks ir tukšs.
 */
class AttendanceRecord {
public:
    /** Laikiem jābūt formātā GGGG-MM-DD HH:MM. Aiziešanas laiks var būt tukšs. */
    AttendanceRecord(int id, int clientId, const std::string& checkIn,
                     const std::string& checkOut = "");

    int getId() const;
    int getClientId() const;
    const std::string& getCheckIn() const;
    const std::string& getCheckOut() const;

    /** Atgriež ierašanās datumu (GGGG-MM-DD). */
    std::string getDate() const;

    /** Atgriež true, ja klients vēl nav izgājis no sporta zāles. */
    bool isInside() const;

    /** Atzīmē aiziešanu. Met std::invalid_argument, ja laiks nav korekts vai ir agrāks par ierašanos. */
    void setCheckOut(const std::string& checkOut);

    /** Atgriež aprakstu izvadei konsolē. */
    std::string describe() const;

    /** Atgriež ierakstu datu failam. */
    std::string toRecord() const;

    /** Izveido apmeklējumu no ieraksta laukiem. Met std::invalid_argument, ja ieraksts ir bojāts. */
    static AttendanceRecord fromRecord(const std::vector<std::string>& fields);

private:
    int id_;
    int clientId_;
    std::string checkIn_;
    std::string checkOut_;
};

#endif
