#ifndef TRAINING_SESSION_H
#define TRAINING_SESSION_H

#include <string>
#include <vector>

/**
 * Treniņu nodarbība ar datumu, laiku, treneri, dalībnieku limitu un reģistrēto klientu sarakstu.
 */
class TrainingSession {
public:
    /** Met std::invalid_argument, ja nosaukums, datums, laiks vai limits (1-200) nav korekts. */
    TrainingSession(int id, const std::string& title, const std::string& date,
                    const std::string& time, int trainerId, int capacity);

    int getId() const;
    const std::string& getTitle() const;
    const std::string& getDate() const;
    const std::string& getTime() const;
    int getTrainerId() const;
    int getCapacity() const;
    const std::vector<int>& getParticipants() const;
    int getParticipantCount() const;

    void setTitle(const std::string& title);
    void setDate(const std::string& date);
    void setTime(const std::string& time);
    void setTrainerId(int trainerId);

    /** Maina limitu. Limits nedrīkst būt mazāks par jau reģistrēto dalībnieku skaitu. */
    void setCapacity(int capacity);

    bool isFull() const;
    bool hasParticipant(int clientId) const;

    /** Reģistrē klientu nodarbībai. Met std::invalid_argument, ja nodarbība ir pilna vai klients jau reģistrēts. */
    void addParticipant(int clientId);

    /** Atceļ klienta reģistrāciju. Met std::invalid_argument, ja klients nav reģistrēts. */
    void removeParticipant(int clientId);

    /** Atgriež aprakstu izvadei konsolē. Trenera vārdu padod izsaucējs. */
    std::string describe(const std::string& trainerName) const;

    /** Atgriež ierakstu datu failam (dalībnieku ID atdalīti ar komatiem). */
    std::string toRecord() const;

    /** Izveido nodarbību no ieraksta laukiem. Met std::invalid_argument, ja ieraksts ir bojāts. */
    static TrainingSession fromRecord(const std::vector<std::string>& fields);

private:
    int id_;
    std::string title_;
    std::string date_;
    std::string time_;
    int trainerId_;
    int capacity_;
    std::vector<int> participants_;
};

#endif
