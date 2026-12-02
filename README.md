# 📅 Timetable Clash Detector

A C++ console-based application that automatically detects timetable scheduling conflicts based on overlapping class timings, room availability, and faculty availability. The project demonstrates the practical implementation of Object-Oriented Programming (OOP) concepts.

## 📌 Project Description

The Timetable Clash Detector is designed to simplify academic timetable management by identifying scheduling conflicts between classes.

Users can enter their own timetable details, including day, start time, end time, classroom, faculty, and course name. The system automatically sorts the timetable and detects clashes when two classes are scheduled in the same room or assigned to the same faculty member at overlapping times.

It also provides a facility to check conflicts with a faculty member's personal busy schedule.

## ✨ Key Features

- **User Input:** Enter timetable details dynamically.
- **Automatic Clash Detection:** Detects overlapping class schedules.
- **Room Conflict Detection:** Identifies multiple classes assigned to the same room at the same time.
- **Faculty Conflict Detection:** Identifies faculty members assigned to multiple overlapping classes.
- **Timetable Sorting:** Sorts timetable entries by day and starting time.
- **Personal Faculty Schedule Check:** Checks conflicts with faculty members' personal busy schedules.
- **Input Validation:** Validates days and time formats.
- **Exception Handling:** Handles invalid inputs using exception handling.
- **Array of Objects:** Stores multiple timetable slots using objects.

## 🛠️ Technologies Used

- Programming Language: C++
- Compiler: GCC / MinGW
- IDE: Visual Studio Code
- Version Control: Git and GitHub

## 🧠 OOP Concepts Implemented

| OOP Concept | Implementation |
|---|---|
| Classes and Objects | TimeSlot and Faculty |
| Constructors | Default and parameterized constructors |
| Array of Objects | Stores multiple timetable slots |
| Operator Overloading (`==`) | Detects room and faculty clashes |
| Operator Overloading (`<`) | Sorts timetable slots |
| Friend Function | Checks personal faculty schedule conflicts |
| Exception Handling | Uses try, catch, and throw |

## ⚙️ How the Project Works

1. The user enters the number of timetable slots.
2. The user provides details for each class.
3. The program validates the entered information.
4. Timetable slots are sorted by day and starting time.
5. The system compares different timetable slots.
6. Room and faculty clashes are detected.
7. A clash report is displayed.
8. The user enters faculty availability details.
9. The program checks personal faculty schedule conflicts.

## ⏰ Time Input Format

Time must be entered in 24-hour HHMM format without a colon.

| Actual Time | Input |
|---|---|
| 9:00 AM | 900 |
| 10:30 AM | 1030 |
| 12:00 PM | 1200 |
| 2:00 PM | 1400 |
| 4:30 PM | 1630 |

**Supported Days:** Monday, Tuesday, Wednesday, Thursday, Friday, Saturday.

Enter one day per timetable slot.

## 💻 Installation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/yash-123-ai/Timetable-Clash-Detector.git
```

### Step 2: Open the Project Folder

```bash
cd Timetable-Clash-Detector
```

### Step 3: Compile the Program

```bash
g++ main.cpp -o timetable
```

### Step 4: Run the Program

For Windows:

```bash
timetable.exe
```

For Linux/macOS:

```bash
./timetable
```

## 📊 Sample Clash Scenarios

| Scenario | Expected Result |
|---|---|
| Two classes overlap in the same room | Room Clash |
| Same faculty has overlapping classes | Faculty Clash |
| Different rooms and different faculty | No Clash |
| Classes scheduled on different days | No Clash |

## 🎯 Project Objective

The main objective of this project is to demonstrate how Object-Oriented Programming concepts can be used to solve a real-world academic scheduling problem. It helps improve timetable management by identifying room and faculty scheduling conflicts automatically.

## 🔮 Future Enhancements

- Graphical User Interface (GUI).
- Save and load timetable data using files.
- Support for multiple faculty schedules.
- Database integration.
- Automatic timetable generation.
- Support for additional working days.

## 👨‍💻 Author

**Yash Chaudhary**

B.Tech – Computer Science (Artificial Intelligence)

## 📜 License

This project is developed for educational and academic purposes.
