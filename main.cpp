#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

// TUTOR CLASS
// Represents an employee/tutor of the tutoring company.
// Stores tutor ID, name, subjects, and hourly rate.
class Tutor {
private:
    // Basic tutor data
    int id;
    string name;
    vector<string> subjects;
    double hourlyRate;

public:
    // Default constructor
    Tutor() : id(0), hourlyRate(0.0) {}

    // Parameterized constructor to create a tutor with full details
    Tutor(int id, const string& name, const vector<string>& subjects, double hourlyRate)
        : id(id), name(name), subjects(subjects), hourlyRate(hourlyRate) {}

    // Getter functions for tutor data
    int getId() const { return id; }
    string getName() const { return name; }
    vector<string> getSubjects() const { return subjects; }
    double getRate() const { return hourlyRate; }

    // Converts tutor subjects from vector into one readable string
    string subjectsToString() const {
        string result;
        for (size_t i = 0; i < subjects.size(); ++i) {
            result += subjects[i];
            if (i + 1 < subjects.size()) result += ", ";
        }
        return result;
    }

    // Displays tutor information on the screen
    void display() const {
        cout << "Tutor ID: " << id << " | Name: " << name
             << " | Subjects: " << subjectsToString()
             << " | Hourly rate: " << hourlyRate << endl;
    }
};

// STUDENT CLASS
// Represents a customer/student of the tutoring service.
// Stores student ID, name, contact, and required subject.
class Student {
private:
    // Basic student/customer data
    int id;
    string name;
    string contact;
    string subject;

public:
    // Default constructor
    Student() : id(0) {}

    // Parameterized constructor to create a student with full details
    Student(int id, const string& name, const string& contact, const string& subject)
        : id(id), name(name), contact(contact), subject(subject) {}

    // Getter functions for student data
    int getId() const { return id; }
    string getName() const { return name; }
    string getContact() const { return contact; }
    string getSubject() const { return subject; }

    // Displays student/customer information on the screen
    void display() const {
        cout << "Student ID: " << id << " | Name: " << name
             << " | Contact: " << contact
             << " | Subject: " << subject << endl;
    }
};

// SESSION CLASS
// Represents one tutoring lesson/session.
// Connects a tutor, a student, subject, date, duration, and payment status.
class Session {
private:
    // Session identification and relationship data
    int id;
    int tutorId;
    int studentId;

    // Session details
    string subject;
    string date;
    double durationHours;
    bool paid;

public:
    // Default constructor
    Session() : id(0), tutorId(0), studentId(0), durationHours(0.0), paid(false) {}

    // Parameterized constructor to create a tutoring session
    Session(int id, int tutorId, int studentId, const string& subject,
            const string& date, double durationHours)
        : id(id), tutorId(tutorId), studentId(studentId), subject(subject),
          date(date), durationHours(durationHours), paid(false) {}

    // Getter functions for session data
    int getId() const { return id; }
    int getTutorId() const { return tutorId; }
    int getStudentId() const { return studentId; }
    string getSubject() const { return subject; }
    string getDate() const { return date; }
    double getDurationHours() const { return durationHours; }
    bool isPaid() const { return paid; }

    // Marks this session as paid after payment is recorded
    void markPaid() { paid = true; }

    // Calculates session cost using tutor hourly rate
    double getTotalCost(double hourlyRate) const {
        return durationHours * hourlyRate;
    }

    // Displays session information on the screen
    void display() const {
        cout << "Session ID: " << id
             << " | Tutor ID: " << tutorId
             << " | Student ID: " << studentId
             << " | Subject: " << subject
             << " | Date: " << date
             << " | Duration: " << durationHours << " hours"
             << " | Paid: " << (paid ? "Yes" : "No") << endl;
    }
};

// PAYMENT CLASS
// Represents income received for a tutoring session.
// Stores session ID, payment amount, and payment date.
class Payment {
private:
    // Payment data
    int sessionId;
    double amount;
    string date;

public:
    // Default constructor
    Payment() : sessionId(0), amount(0.0) {}

    // Parameterized constructor to create a payment record
    Payment(int sessionId, double amount, const string& date)
        : sessionId(sessionId), amount(amount), date(date) {}

    // Getter functions for payment data
    int getSessionId() const { return sessionId; }
    double getAmount() const { return amount; }
    string getDate() const { return date; }

    // Displays payment/income information on the screen
    void display() const {
        cout << "Session ID: " << sessionId
             << " | Payment amount: " << amount
             << " | Date: " << date << endl;
    }
};

// EXPENSE CLASS
// Represents business expenses of the tutoring company.
// Examples: learning materials, platform fee, rent, etc.
class Expense {
private:
    // Expense data
    string description;
    double amount;
    string date;

public:
    // Default constructor
    Expense() : amount(0.0) {}

    // Parameterized constructor to create an expense record
    Expense(const string& description, double amount, const string& date)
        : description(description), amount(amount), date(date) {}

    // Getter functions for expense data
    string getDescription() const { return description; }
    double getAmount() const { return amount; }
    string getDate() const { return date; }

    // Displays expense information on the screen
    void display() const {
        cout << "Description: " << description
             << " | Amount: " << amount
             << " | Date: " << date << endl;
    }
};

// TUTORING SERVICE CLASS
// Main management class of the whole system.
// Stores and manages tutors, students, sessions, payments, and expenses.
class TutoringService {
private:
    // Main data storage using STL vectors
    vector<Tutor> tutors;
    vector<Student> students;
    vector<Session> sessions;
    vector<Payment> payments;
    vector<Expense> expenses;

    // SEARCH HELPER FUNCTIONS
    // These private functions find records by ID.
    // They are used before adding sessions or payments.

    // Finds tutor by ID
    Tutor* findTutor(int id) {
        for (auto& tutor : tutors) {
            if (tutor.getId() == id) return &tutor;
        }
        return nullptr;
    }

    // Finds student by ID
    Student* findStudent(int id) {
        for (auto& student : students) {
            if (student.getId() == id) return &student;
        }
        return nullptr;
    }

    // Finds session by ID
    Session* findSession(int id) {
        for (auto& session : sessions) {
            if (session.getId() == id) return &session;
        }
        return nullptr;
    }

public:
    // TUTOR MANAGEMENT FUNCTIONS
    // Used to add and manage tutors/employees.

    // Adds a new tutor if the ID is not already used
    void addTutor(int id, const string& name, const vector<string>& subjects, double rate) {
        if (findTutor(id) != nullptr) {
            cout << "Tutor with this ID already exists.\n";
            return;
        }
        tutors.push_back(Tutor(id, name, subjects, rate));
        cout << "Tutor added successfully.\n";
    }

    // STUDENT / CUSTOMER MANAGEMENT FUNCTIONS
    // Used to add and manage students/customers.

    // Adds a new student if the ID is not already used
    void addStudent(int id, const string& name, const string& contact, const string& subject) {
        if (findStudent(id) != nullptr) {
            cout << "Student with this ID already exists.\n";
            return;
        }
        students.push_back(Student(id, name, contact, subject));
        cout << "Student added successfully.\n";
    }

    // SESSION MANAGEMENT FUNCTIONS
    // Used to schedule tutoring lessons/services.

    // Schedules a new session between an existing tutor and student
    void scheduleSession(int id, int tutorId, int studentId, const string& subject,
                         const string& date, double duration) {
        if (findSession(id) != nullptr) {
            cout << "Session with this ID already exists.\n";
            return;
        }
        if (findTutor(tutorId) == nullptr) {
            cout << "Tutor not found.\n";
            return;
        }
        if (findStudent(studentId) == nullptr) {
            cout << "Student not found.\n";
            return;
        }
        sessions.push_back(Session(id, tutorId, studentId, subject, date, duration));
        cout << "Session scheduled successfully.\n";
    }

    // PAYMENT / INCOME MANAGEMENT FUNCTIONS
    // Used to record income from tutoring sessions.

    // Records payment for a session and marks the session as paid
    void recordPayment(int sessionId, double amount, const string& date) {
        Session* session = findSession(sessionId);
        if (session == nullptr) {
            cout << "Session not found.\n";
            return;
        }
        session->markPaid();
        payments.push_back(Payment(sessionId, amount, date));
        cout << "Payment recorded successfully.\n";
    }

    // EXPENSE MANAGEMENT FUNCTIONS
    // Used to record company expenses.

    // Adds a new business expense
    void addExpense(const string& description, double amount, const string& date) {
        expenses.push_back(Expense(description, amount, date));
        cout << "Expense recorded successfully.\n";
    }

    // FINANCIAL CALCULATION FUNCTIONS
    // Used to calculate income, expenses, and profit.

    // Calculates total income from all payments
    double totalIncome() const {
        double total = 0.0;
        for (const auto& payment : payments) total += payment.getAmount();
        return total;
    }

    // Calculates total expenses from all expense records
    double totalExpenses() const {
        double total = 0.0;
        for (const auto& expense : expenses) total += expense.getAmount();
        return total;
    }

    // DISPLAY FUNCTIONS
    // These functions print stored data to the console.

    // Shows all tutors
    void showTutors() const {
        cout << "\n--- TUTORS ---\n";
        for (const auto& tutor : tutors) tutor.display();
    }

    // Shows all students/customers
    void showStudents() const {
        cout << "\n--- STUDENTS / CUSTOMERS ---\n";
        for (const auto& student : students) student.display();
    }

    // Shows all tutoring sessions
    void showSessions() const {
        cout << "\n--- TUTORING SESSIONS ---\n";
        for (const auto& session : sessions) session.display();
    }

    // Shows all payments/income
    void showPayments() const {
        cout << "\n--- PAYMENTS / INCOME ---\n";
        for (const auto& payment : payments) payment.display();
    }

    // Shows all expenses
    void showExpenses() const {
        cout << "\n--- EXPENSES ---\n";
        for (const auto& expense : expenses) expense.display();
    }

    // Shows income, expenses, and profit summary
    void showFinancialSummary() const {
        cout << fixed << setprecision(2);
        cout << "\n--- FINANCIAL SUMMARY ---\n";
        cout << "Total income: " << totalIncome() << endl;
        cout << "Total expenses: " << totalExpenses() << endl;
        cout << "Profit: " << totalIncome() - totalExpenses() << endl;
    }

    // FILE PERSISTENCE - SAVE FUNCTION
    // Saves all system data into a text file.
    // This is required so data can be used after program restart.

    // Saves tutors, students, sessions, payments, and expenses
    void saveToFile(const string& filename) const {
        ofstream fout(filename);
        if (!fout) {
            cout << "Could not open file for saving.\n";
            return;
        }

        // Save tutors
        fout << tutors.size() << '\n';
        for (const auto& t : tutors) {
            fout << t.getId() << ';' << t.getName() << ';' << t.subjectsToString()
                 << ';' << t.getRate() << '\n';
        }

        // Save students/customers
        fout << students.size() << '\n';
        for (const auto& s : students) {
            fout << s.getId() << ';' << s.getName() << ';' << s.getContact()
                 << ';' << s.getSubject() << '\n';
        }

        // Save tutoring sessions
        fout << sessions.size() << '\n';
        for (const auto& se : sessions) {
            fout << se.getId() << ';' << se.getTutorId() << ';' << se.getStudentId()
                 << ';' << se.getSubject() << ';' << se.getDate() << ';'
                 << se.getDurationHours() << ';' << se.isPaid() << '\n';
        }

        // Save payments/income
        fout << payments.size() << '\n';
        for (const auto& p : payments) {
            fout << p.getSessionId() << ';' << p.getAmount() << ';' << p.getDate() << '\n';
        }

        // Save expenses
        fout << expenses.size() << '\n';
        for (const auto& e : expenses) {
            fout << e.getDescription() << ';' << e.getAmount() << ';' << e.getDate() << '\n';
        }

        cout << "Data saved to " << filename << endl;
    }

    // FILE PERSISTENCE - LOAD FUNCTION
    // Loads all system data back from a text file.
    // It clears old data first, then rebuilds the object lists.

    // Loads tutors, students, sessions, payments, and expenses
    void loadFromFile(const string& filename) {
        ifstream fin(filename);
        if (!fin) {
            cout << "Could not open file for loading.\n";
            return;
        }

        // Clear current data before loading new data
        tutors.clear();
        students.clear();
        sessions.clear();
        payments.clear();
        expenses.clear();

        size_t count;
        string line;

        // Load tutors
        fin >> count;
        fin.ignore(numeric_limits<streamsize>::max(), '\n');
        for (size_t i = 0; i < count; ++i) {
            string idText, name, subjectsText, rateText;
            getline(fin, idText, ';');
            getline(fin, name, ';');
            getline(fin, subjectsText, ';');
            getline(fin, rateText);

            // Convert subject string back into vector
            vector<string> subjects;
            size_t start = 0;
            while (true) {
                size_t pos = subjectsText.find(", ", start);
                if (pos == string::npos) {
                    subjects.push_back(subjectsText.substr(start));
                    break;
                }
                subjects.push_back(subjectsText.substr(start, pos - start));
                start = pos + 2;
            }
            tutors.push_back(Tutor(stoi(idText), name, subjects, stod(rateText)));
        }

        // Load students/customers
        fin >> count;
        fin.ignore(numeric_limits<streamsize>::max(), '\n');
        for (size_t i = 0; i < count; ++i) {
            string idText, name, contact, subject;
            getline(fin, idText, ';');
            getline(fin, name, ';');
            getline(fin, contact, ';');
            getline(fin, subject);
            students.push_back(Student(stoi(idText), name, contact, subject));
        }

        // Load tutoring sessions
        fin >> count;
        fin.ignore(numeric_limits<streamsize>::max(), '\n');
        for (size_t i = 0; i < count; ++i) {
            string idText, tutorText, studentText, subject, date, durationText, paidText;
            getline(fin, idText, ';');
            getline(fin, tutorText, ';');
            getline(fin, studentText, ';');
            getline(fin, subject, ';');
            getline(fin, date, ';');
            getline(fin, durationText, ';');
            getline(fin, paidText);

            Session session(stoi(idText), stoi(tutorText), stoi(studentText),
                            subject, date, stod(durationText));

            // Restore paid status
            if (paidText == "1") session.markPaid();
            sessions.push_back(session);
        }

        // Load payments/income
        fin >> count;
        fin.ignore(numeric_limits<streamsize>::max(), '\n');
        for (size_t i = 0; i < count; ++i) {
            string sessionText, amountText, date;
            getline(fin, sessionText, ';');
            getline(fin, amountText, ';');
            getline(fin, date);
            payments.push_back(Payment(stoi(sessionText), stod(amountText), date));
        }

        // Load expenses
        fin >> count;
        fin.ignore(numeric_limits<streamsize>::max(), '\n');
        for (size_t i = 0; i < count; ++i) {
            string description, amountText, date;
            getline(fin, description, ';');
            getline(fin, amountText, ';');
            getline(fin, date);
            expenses.push_back(Expense(description, stod(amountText), date));
        }

        cout << "Data loaded from " << filename << endl;
    }
};

// DEMO DATA FUNCTION
// Creates sample tutors, students, sessions, payments, and expenses.
// This helps demonstrate that the system works.
void createDemoData(TutoringService& service) {
    // Add sample tutors/employees
    service.addTutor(1, "Ali Khan", {"Mathematics", "Physics"}, 20.0);
    service.addTutor(2, "Sara Ahmed", {"English", "Biology"}, 18.0);

    // Add sample students/customers
    service.addStudent(1, "John Smith", "john@email.com", "Mathematics");
    service.addStudent(2, "Emma Brown", "emma@email.com", "English");

    // Schedule sample tutoring sessions
    service.scheduleSession(1, 1, 1, "Mathematics", "2026-06-10", 2.0);
    service.scheduleSession(2, 2, 2, "English", "2026-06-11", 1.5);

    // Record sample income and expenses
    service.recordPayment(1, 40.0, "2026-06-10");
    service.addExpense("Learning materials", 15.0, "2026-06-09");
    service.addExpense("Platform fee", 10.0, "2026-06-09");
}

// MAIN FUNCTION / PROGRAM DEMONSTRATION
// Runs the tutoring service system and displays all outputs.
// Also tests saving and loading from a file.
int main() {
    // Create the main service object
    TutoringService service;

    // Fill the system with demo data
    createDemoData(service);

    // Display complete system information
    cout << "\nTUTORING SERVICE MANAGEMENT SYSTEM\n";
    service.showTutors();
    service.showStudents();
    service.showSessions();
    service.showPayments();
    service.showExpenses();
    service.showFinancialSummary();

    // Save all data to text file
    service.saveToFile("tutoring_data.txt");

    // Test whether loading from file works correctly
    cout << "\n--- TESTING LOAD FUNCTION ---\n";
    TutoringService loadedService;
    loadedService.loadFromFile("tutoring_data.txt");
    loadedService.showTutors();
    loadedService.showStudents();
    loadedService.showSessions();
    loadedService.showFinancialSummary();

    return 0;
}