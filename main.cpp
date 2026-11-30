
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// Convert HHMM into minutes for comparison
int toMinutes(int t) {
    return (t / 100) * 60 + (t % 100);
}

// Get day number for sorting
int getDayNumber(string day) {
    string days[] = {"Monday", "Tuesday", "Wednesday",
                     "Thursday", "Friday", "Saturday"};

    for (int i = 0; i < 6; i++) {
        if (day == days[i])
            return i;
    }
    return 99;
}

// Validate time format HHMM
bool validTime(int t) {
    int hour = t / 100;
    int minute = t % 100;

    return t >= 0 && t <= 2359 &&
           hour <= 23 && minute <= 59;
}

// TimeSlot class
class TimeSlot {
public:
    string day, room, faculty, course;
    int startTime, endTime;

    // Default constructor
    TimeSlot() {
        day = room = faculty = course = "";
        startTime = endTime = 0;
    }

    // Parameterized constructor
    TimeSlot(string d, int s, int e, string r, string f, string c = "") {

        if (!validTime(s) || !validTime(e) ||
            toMinutes(s) >= toMinutes(e)) {
            throw invalid_argument("Invalid time slot!");
        }

        if (getDayNumber(d) == 99) {
            throw invalid_argument("Invalid day entered!");
        }

        day = d;
        startTime = s;
        endTime = e;
        room = r;
        faculty = f;
        course = c;
    }

    // Display timetable
    void display() const {
        cout << day << " | " << startTime << "-" << endTime
             << " | " << room << " | " << faculty
             << " | " << course << endl;
    }

    // Operator overloading ==
    // Checks room or faculty clash
    bool operator==(const TimeSlot &t) const {

        if (day != t.day)
            return false;

        bool overlap =
            toMinutes(startTime) < toMinutes(t.endTime) &&
            toMinutes(t.startTime) < toMinutes(endTime);

        return overlap &&
               (room == t.room || faculty == t.faculty);
    }

    // Operator overloading <
    // Sorts slots according to day and time
    bool operator<(const TimeSlot &t) const {

        int d1 = getDayNumber(day);
        int d2 = getDayNumber(t.day);

        if (d1 != d2)
            return d1 < d2;

        return startTime < t.startTime;
    }

    // Friend function
    friend bool checkFacultyClash(const TimeSlot &, const class Faculty &);
};

// Faculty class
class Faculty {
public:
    string facultyName, busyDay;
    int busyStartTime, busyEndTime;

    Faculty(string n, string d, int s, int e) {

        if (!validTime(s) || !validTime(e) ||
            toMinutes(s) >= toMinutes(e)) {
            throw invalid_argument("Invalid faculty busy time!");
        }

        if (getDayNumber(d) == 99) {
            throw invalid_argument("Invalid faculty day!");
        }

        facultyName = n;
        busyDay = d;
        busyStartTime = s;
        busyEndTime = e;
    }
};

// Friend function definition
bool checkFacultyClash(const TimeSlot &t, const Faculty &f) {

    if (t.faculty != f.facultyName || t.day != f.busyDay)
        return false;

    return toMinutes(t.startTime) < toMinutes(f.busyEndTime) &&
           toMinutes(f.busyStartTime) < toMinutes(t.endTime);
}

// Main function
int main() {
    try {
        const int MAX_SLOTS = 20;
        TimeSlot slots[MAX_SLOTS];

        int n;

        cout << "===== TIMETABLE CLASH DETECTOR =====\n";

        cout << "Enter number of timetable slots (1-" 
             << MAX_SLOTS << "): ";
        cin >> n;

        if (n < 1 || n > MAX_SLOTS) {
            throw invalid_argument("Invalid number of timetable slots!");
        }

        // User input for timetable
        for (int i = 0; i < n; i++) {

            string day, room, faculty, course;
            int startTime, endTime;

            cout << "\nEnter details for Slot " << i + 1 << ":\n";

            cout << "Day (Monday-Saturday): ";
            cin >> day;

            cout << "Start time (HHMM): ";
            cin >> startTime;

            cout << "End time (HHMM): ";
            cin >> endTime;

            cout << "Room: ";
            cin >> room;

            cout << "Faculty name (use _ instead of spaces): ";
            cin >> faculty;

            cout << "Course name: ";
            cin >> course;

            slots[i] = TimeSlot(day, startTime, endTime,
                               room, faculty, course);
        }

        // Bubble Sort using overloaded <
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {

                if (slots[j + 1] < slots[j]) {
                    TimeSlot temp = slots[j];
                    slots[j] = slots[j + 1];
                    slots[j + 1] = temp;
                }
            }
        }

        // Display sorted timetable
        cout << "\n===== SORTED TIMETABLE =====\n";

        for (int i = 0; i < n; i++) {
            slots[i].display();
        }

        // Detect timetable clashes
        cout << "\n===== CLASH REPORT =====\n";

        int clashNo = 1;
        bool clashFound = false;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {

                if (slots[i] == slots[j]) {

                    clashFound = true;

                    bool sameRoom =
                        (slots[i].room == slots[j].room);

                    bool sameFaculty =
                        (slots[i].faculty == slots[j].faculty);

                    cout << "\nClash " << clashNo++ << ":\n";

                    cout << "Class 1: ";
                    slots[i].display();

                    cout << "Class 2: ";
                    slots[j].display();

                    cout << "Reason: ";

                    if (sameRoom && sameFaculty)
                        cout << "Same Room and Same Faculty\n";
                    else if (sameRoom)
                        cout << "Same Room\n";
                    else
                        cout << "Same Faculty\n";
                }
            }
        }

        if (!clashFound) {
            cout << "No timetable clashes found!\n";
        }

        // Faculty personal timetable check
        cout << "\n===== FACULTY PERSONAL TIMETABLE CHECK =====\n";

        string fname, fday;
        int fstart, fend;

        cout << "Enter faculty name (use _ instead of spaces): ";
        cin >> fname;

        cout << "Enter busy day: ";
        cin >> fday;

        cout << "Enter busy start time (HHMM): ";
        cin >> fstart;

        cout << "Enter busy end time (HHMM): ";
        cin >> fend;

        Faculty f(fname, fday, fstart, fend);

        bool found = false;

        for (int i = 0; i < n; i++) {

            if (checkFacultyClash(slots[i], f)) {
                cout << "\nFaculty personal timetable clash found:\n";
                slots[i].display();
                found = true;
            }
        }

        if (!found) {
            cout << "No personal timetable clash found.\n";
        }

    }
    catch (exception &e) {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}