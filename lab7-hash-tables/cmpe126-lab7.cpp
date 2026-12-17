#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "hashTable.h"
#include "studentRecord.h"

using namespace std;

const string CSV_HEADER = "loadFactor,capacity,records,successfulFinds,avgSuccessfulProbes,unsuccessfulFinds,avgUnsuccessfulProbes,maxSuccessfulProbes,maxUnsuccessfulProbes";

int insertAll(HashTable<string, StudentRecord>& table, const vector<StudentRecord>& students) {
    int failed = 0;

    for (int i = 0; i < (int)students.size(); i++) {
        bool good = table.insert(students[i].id, students[i]);
        if (!good) {
            failed = failed + 1;
        }
    }

    return failed;
}

int findAll(HashTable<string, StudentRecord>& table, const vector<string>& ids) {
    int found = 0;
    for (int i = 0; i < (int)ids.size(); i++) {
        StudentRecord* record = table.find(ids[i]);
        if (record != nullptr) {
            found = found + 1;
        }
    }

    return found;
}

vector<string> getIds(const vector<StudentRecord>& students) {
    vector<string> ids;
    for (int i = 0; i < (int)students.size(); i++) {
        ids.push_back(students[i].id);
    }
    return ids;
}

int main() {
    try {
        vector<StudentRecord> year1 = readRoster("roster_year1_1000.csv");
        vector<string> year1Ids = getIds(year1);
        vector<string> misses = readIds("search_misses_1000.txt");
        vector<string> graduates = readIds("graduates_year1_500.txt");
        vector<StudentRecord> incoming = readRoster("incoming_year2_500.csv");
        vector<string> year2Ids = readIds("roster_year2_1000.txt");

        ofstream csv("loadFactor.csv");
        if (!csv) {
            throw runtime_error("could not open loadFactor.csv");
        }
        csv << CSV_HEADER << "\n";

        cout << "Task 3" << endl;

        vector<int> task3Cap = {2003, 1361, 1009};

        for (int c = 0; c < (int)task3Cap.size(); c++) {
            int cap = task3Cap[c];

            HashTable<string, StudentRecord> table(cap);

            int failed = insertAll(table, year1);

            table.resetHashStats();

            findAll(table, year1Ids);

            findAll(table, misses);

            csv << table.getHashStats() << "\n";

            cout << "capacity " << cap << " (failed inserts: " << failed << ")" << endl;
            cout << "  " << table.getHashStats() << endl;
        }

        cout << endl << "Task 4" << endl;

        vector<int> task4Cap = {1361, 2003};

        for (int c = 0; c < (int)task4Cap.size(); c++) {
            int cap = task4Cap[c];

            HashTable<string, StudentRecord> table(cap);
            int failedYear1 = insertAll(table, year1);

            int erased = 0;
            for (int i = 0; i < (int)graduates.size(); i++) {
                if (table.erase(graduates[i])) {
                    erased = erased + 1;
                }
            }

            int failedYear2 = insertAll(table, incoming);
            int succeededYear2 = (int)incoming.size() - failedYear2;

            cout << "capacity " << cap << ": year-1 insert failures " << failedYear1;
            cout << ", erased " << erased;
            cout << ", year-2 inserts succeeded " << succeededYear2;
            cout << ", failed " << failedYear2;
            cout << ", size " << table.size();
            cout << ", tombstones " << table.tombstones() << endl;

            if (cap == 2003) {
                table.resetHashStats();

                int found = findAll(table, year2Ids);

                findAll(table, misses);

                csv << table.getHashStats() << "\n";

                cout << "  year-2 ids found: " << found << " of " << year2Ids.size() << endl;
                cout << "  " << table.getHashStats() << endl;
            }
        }

        cout << endl << "bonus" << endl;

        HashTable<string, StudentRecord> table(1361);
        insertAll(table, year1);

        for (int i = 0; i < (int)graduates.size(); i++) {
            table.erase(graduates[i]);
        }

        int failedYear2 = 0;
        for (int i = 0; i < (int)incoming.size(); i++) {
            bool good = table.insertRecycle(incoming[i].id, incoming[i]);

            if (!good) {
                failedYear2 = failedYear2 + 1;
            }
        }
        int succeededYear2 = (int)incoming.size() - failedYear2;

        table.resetHashStats();

        int found = findAll(table, year2Ids);

        findAll(table, misses);

        csv << table.getHashStats() << "\n";

        cout << "capacity 1361: year-2 inserts succeeded " << succeededYear2;
        cout << ", failed " << failedYear2;
        cout << ", tombstones recycled " << table.recycledTombstones();
        cout << ", tombstones left " << table.tombstones();
        cout << ", size " << table.size() << endl;
        cout << "  year-2 ids found: " << found << " of " << year2Ids.size() << endl;
        cout << "  " << table.getHashStats() << endl;
    } catch (const exception& e) {
        cerr << "error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
