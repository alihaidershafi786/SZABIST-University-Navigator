#ifndef STUDENT_DIRECTORY_H
#define STUDENT_DIRECTORY_H

#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Student {
    string name, roll, section, program;
};

string lower(string s);

class StudentDirectory {
    vector<Student> students;

public:
    StudentDirectory() {
        students = {
            {"M. ALI HAIDER","25108192","3B","BS AI"},
            {"JAVERIA ASAVIR","25108309","3B","BS AI"},
            {"AQSA NADEEM","25108292","3B","BS AI"},
            {"M. SHAHZAIB SIDDIQUI","25108197","3B","BS AI"},
            {"M. TAHA SARFRAZ","25108198","3B","BS AI"},
            {"HASSAN RAZA","25108201","3B","BS AI"},
            {"FATIMA NOOR","25108202","3B","BS AI"},
            {"AHMED KHAN","25108203","3B","BS AI"},
            {"MARYAM FATIMA","25108204","3B","BS AI"},
            {"USMAN ALI","25108205","3B","BS AI"},
            {"HIRA ASLAM","25108206","3B","BS AI"},
            {"ABDULLAH SAEED","25108207","3B","BS AI"},
            {"ZAINAB AHMED","25108208","3B","BS AI"},
            {"HAMZA SHAH","25108209","3B","BS AI"},
            {"AYESHA SIDDIQUI","25108210","3B","BS AI"},
            {"BILAL HUSSAIN","25108211","3B","BS AI"},
            {"SARA IMRAN","25108212","3B","BS AI"},
            {"DANIYAL ABBAS","25108213","3B","BS AI"},
            {"LAIBA TARIQ","25108214","3B","BS AI"},
            {"FAHAD MALIK","25108215","3B","BS AI"}
        };
    }

    vector<Student> all() const {
        return students;
    }

    vector<Student> linearSearch(string k) const {
        vector<Student> o;
        k = lower(k);

        for (auto& s : students) {
            if (lower(s.name).find(k) != string::npos ||
                s.roll.find(k) != string::npos)
                o.push_back(s);
        }
        return o;
    }

    vector<Student> binarySearch(string k) const {
        vector<Student> a = students;

        for (size_t i = 1; i < a.size(); i++) {
            Student x = a[i];
            int j = (int)i - 1;

            while (j >= 0 && a[j].roll > x.roll) {
                a[j+1] = a[j];
                --j;
            }
            a[j+1] = x;
        }

        vector<Student> o;
        int l = 0, r = (int)a.size() - 1;

        while (l <= r) {
            int m = l + (r-l)/2;

            if (a[m].roll == k) {
                o.push_back(a[m]);
                break;
            }

            if (a[m].roll < k) l = m+1;
            else r = m-1;
        }
        return o;
    }

    vector<Student> sortBy(string method, string field = "name") const {
        vector<Student> a = students;
        int n = (int)a.size();

        auto key = [&](const Student& x) -> string {
            return field == "roll" ? x.roll : lower(x.name);
        };

        if (method == "bubble") {
            for (int i = 0; i < n-1; i++)
                for (int j = 0; j < n-i-1; j++)
                    if (key(a[j]) > key(a[j+1]))
                        swap(a[j], a[j+1]);
        }
        else if (method == "selection") {
            for (int i = 0; i < n-1; i++) {
                int m = i;
                for (int j = i+1; j < n; j++)
                    if (key(a[j]) < key(a[m])) m = j;
                swap(a[i], a[m]);
            }
        }
        else {
            for (int i = 1; i < n; i++) {
                Student k = a[i];
                int j = i-1;

                while (j >= 0 && key(a[j]) > key(k)) {
                    a[j+1] = a[j];
                    --j;
                }
                a[j+1] = k;
            }
        }
        return a;
    }
};

#endif
