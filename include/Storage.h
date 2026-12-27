#ifndef STORAGE_H
#define STORAGE_H

#include <functional>
#include <string>
#include <vector>

#include "GymSystem.h"

/** Datu ielasīšanas rezultāts: cik ierakstu ielasīts, cik izlaists un kādi brīdinājumi radušies. */
struct LoadReport {
    int loadedRecords = 0;
    int skippedRecords = 0;
    std::vector<std::string> warnings;
};

/**
 * Datu saglabāšana un ielasīšana no teksta failiem. Katrs ieraksts ir vienā rindā, lauki atdalīti ar '|'.
 * Trūkstoši faili netiek uzskatīti par kļūdu, bet bojātas rindas tiek izlaistas ar brīdinājumu.
 */
class Storage {
public:
    /** Norāda mapi, kurā atrodas datu faili (piemēram, "data/"). */
    explicit Storage(const std::string& directory);

    /** Ielasa visus datus no failiem. Datu failu vārdi ir fiksēti (clients.txt, trainers.txt u.c.). */
    LoadReport load(GymSystem& gym) const;

    /** Saglabā visus datus failos. Met std::runtime_error, ja failu nevar ierakstīt. */
    void save(const GymSystem& gym) const;

private:
    std::string pathFor(const std::string& fileName) const;

    /** Nolasa failu pa rindām un katru rindu padod apstrādei. Bojātas rindas tiek saskaitītas un izlaistas. */
    void loadFile(const std::string& fileName, LoadReport& report,
                  const std::function<void(const std::vector<std::string>&)>& handler) const;

    void saveLines(const std::string& fileName, const std::vector<std::string>& lines) const;

    std::string directory_;
};

#endif
