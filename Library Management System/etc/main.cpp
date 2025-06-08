#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

void printName(const string &title, int width) {
    int len = title.length();
    if(len >= width) {
        cout << title;
    } else {
        int padding = width - len;
        int left = padding / 2;
        int right = padding - left;
        cout << "-" << setfill('-') << setw(60) << "" << "-" << endl << "|";
        cout << string(left, ' ') << title << string(right, ' ');
        cout << "|" << "\n" << "-" << setfill('-') << setw(60) << "" << "-" << endl;
    }
}

int getIntegerInput(int size) {
    int inputNumber;
    while (true) {
        cout << "Enter a Number between 1-" << size << ": ";
        cin >> inputNumber;
        cout << "\n \n \n" << endl;

        if(cin.fail() || inputNumber > 4 || inputNumber < 1) {
            cout << "Invalid input. Please enter a number between 1-" << size << ": " << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        } else { return inputNumber; }
    }
}

int main() {
    
    while(true) {
        string title = "Library Management System";
        printName(title, 60);

        cout << "1. Regular Users" << endl;
        cout << "2. Librarians" << endl;
        cout << "3. Exit" << endl;
        cout << "-" << setfill('-') << setw(60) << "" << "-" << endl;
        
        int inputNumber = getIntegerInput(4);

        switch(inputNumber) {
            case 1: {
                string title = "Regular Users";
                printName(title, 60);

                cout << "1. Log_In" << endl;
                cout << "2. Sign_Up" << endl;
                cout << "3. Return to Main Menu" << endl;
                cout << "-" << setfill('-') << setw(60) << "" << "-" << endl;

                int inputNumber = getIntegerInput(3);
                
                switch(inputNumber) {
                    case 1: {
                        int count = 3;
                        do{
                            string username;
                            cout << "Please Enter your UserName: ";
                            cin >> username;
                            string password;
                            cout << "Please Enter your Password: ";
                            cin >> password;
                            
                            if(username == "-1" || password == "-1") { return; }

                            if(false /*validation for the username*/) {
                                cout << "\n" << "Invalid UserName. It must be 5-20 characters long and contain only letters and numbers.";
                            } else { 
                                if(false /*validation for password is it ok or wrong*/) {
                                    cout << "\n" << "Wrong Password." << count << " attemps left.";
                                    count--;
                                }
                            }
                            if(count <= 0) { cout << "Too many attemps."; return; }
                        } while(true && count>=1); // validation must be done

                        cout << "Login successful.\n" << endl;

                        cout << "-" << setfill('-') << setw(60) << "" << "-";
                        cout << "1. Book Lending and Returns" << endl;
                        cout << "2. Book Reservation" << endl;
                        cout << "3. View Loan History" << endl;
                        cout << "4. View Fines Status" << endl;
                        cout << "5. View Popular Books" << endl;
                        cout << "6. Return to Main Menu" << endl;
                        cout << "-" << setfill('-') << setw(60) << "" << "-";
                        
                        int inputNum = getIntegerInput(6);

                        switch(inputNum) {
                            case 1: {
                                // book lending and Returns function
                                break;
                            }
                            case 2: {
                                // reservations
                                break;
                            }
                            case 3: {
                                // history
                                break;
                            }
                            case 4: {
                                // fines
                                break;
                            }
                            case 5: {
                                string temp = "Popular Books";
                                printName(temp,60);
                                // برای بخش گزارش های اماری برای کاربران معمولی

                                break;
                            }
                            case 6: {
                                cout << endl;
                                break;
                            }
                        }
                        break;
                    }
                    case 2: {
                        string name, last_name, username, password;
                        do {
                            cout << "Please enter your name: ";
                            getline(cin, name);
                            if(name == "-1") { return;}
                            if(/*!Validation::isValidName(name)*/ true) {
                                cout << "Invalid name! Please enter a valid name. (A-Z)\n";
                            }
                        } while(/*!Validation::isValidName(name)*/ true);

                        do {
                            cout << "Please enter your last name: ";
                            getline(cin, last_name);
                            if(last_name == "-1") { return;}
                            if(/*!Validation::isValidName(last_name)*/ true) {
                                cout << "Invalid last name! Please enter a valid last name. (A-Z)\n";
                            }
                        } while(/*!Validation::isValidName(last_name)*/ true);
                        
                        do {
                            cout << "Please enter a UserName (A-Z & 0-9): ";
                            getline(cin, last_name);
                            if(last_name == "-1") { return;}
                            if(/*!Validation::isValidName(last_name)*/ true) {
                                cout << "\n" << "Invalid UserName. It must be 5-20 characters long and contain only letters and numbers.";
                            }
                        } while(/*!Validation::isValidName(last_name)*/ true);

                        cin >> password;
                        
                        // تابعی که همه اینها رو به عنوان ارگومان بگیره
                        // و اضافه بشه به فایل در ضمن به صورت استاتیک ایدی هم تعریف بشه خوبه
                        break;
                    }
                    case 3: {
                        cout << endl;
                        break;
                    }
                }
                break;
            }
            case 2: {
                string FM_title = "Librarians";
                printName(FM_title, 60);

                cout << "1. Log_In" << endl;
                cout << "2. Add new Librarian" << endl;
                cout << "3. Return to Main Menu" << endl;
                cout << "-" << setfill('-') << setw(60) << "" << "-" << endl;
                
                int inputNumber = getIntegerInput(3);

                switch(inputNumber) {
                    case 1: {
                        int count = 3;
                        do{
                            string username;
                            cout << "Please Enter your UserName: ";
                            cin >> username;
                            string password;
                            cout << "Please Enter your Password: ";
                            cin >> password;
                            
                            if(username == "-1" || password == "-1") { return; }

                            if(false /*dose username exsists?*/) {
                                cout << "\n" << "Invalid UserName. It must be 5-20 characters long and contain only letters and numbers.";
                            } else { 
                                if(false /*password is it ok or wrong*/) {
                                    cout << "\n" << "Wrong Password." << count << " attemps left.";
                                    count--;
                                }
                            }
                            if(count <= 0) { cout << "Too many attemps."; return; }
                        } while(true && count>=1); // validation must be done

                        cout << "Login successful.\n" << endl;

                        cout << "-" << setfill('-') << setw(60) << "" << "-";
                        cout << "1. Add or Delete Book" << endl;
                        cout << "2. User Managment" << endl;
                        cout << "3. View Logs System" << endl;
                        cout << "4. Book Lending and Returns" << endl;
                        cout << "5. Book Reservation" << endl;
                        cout << "6. View Loan History" << endl;
                        cout << "7. Fines Managment" << endl;
                        cout << "8. Statistical Reports" << endl;
                        cout << "9. Return to Main Menu" << endl;
                        cout << "-" << setfill('-') << setw(60) << "" << "-";
                        
                        int inputNum = getIntegerInput(9);

                        switch(inputNum) {
                            case 1: {
                                // Add or Delete Book
                                break;
                            }
                            case 2: {
                                // User Managment
                                break;
                            }
                            case 3: {
                                // View Logs System
                                break;
                            }
                            case 4: {
                                // Book Lending and Returns
                                break;
                            }
                            case 5: {
                                // Reservation
                                break;
                            }
                            case 6: {
                                // History
                                break;
                            }
                            case 7: {
                                // fines
                                break;
                            }
                            case 8: {
                                string temp1 = "Statistical Reports";
                                printName(temp1, 60);

                                cout << "1. Popular Books" << endl;
                                cout << "2. Users with the most Fines" << endl;
                                cout << "3. System Analysis" << endl;
                                cout << "4. Return to Main Menu" << endl;

                                int input = getIntegerInput(4);

                                switch(input) {
                                    case 1: {
                                        // Popular Books
                                        break;
                                    }
                                    case 2: {
                                        // Users with the most fines
                                        break;
                                    }
                                    case 3: {
                                        // System Analysis
                                        break;
                                    }
                                    case 4: {
                                        cout << endl;
                                        break;
                                    }
                                }

                                break;
                            }
                            case 9: {
                                cout << endl;
                                break;
                            }
                        }
                        break;
                    }
                    case 2: {
                        string name, last_name, username, password;
                        do {
                            cout << "Please enter your name: ";
                            getline(cin, name);
                            if(name == "-1") { return;}
                            if(/*!Validation::isValidName(name)*/ true) {
                                cout << "Invalid name! Please enter a valid name. (A-Z)\n";
                            }
                        } while(/*!Validation::isValidName(name)*/ true);

                        do {
                            cout << "Please enter your last name: ";
                            getline(cin, last_name);
                            if(last_name == "-1") { return;}
                            if(/*!Validation::isValidName(last_name)*/ true) {
                                cout << "Invalid last name! Please enter a valid last name. (A-Z)\n";
                            }
                        } while(/*!Validation::isValidName(last_name)*/ true);
                        
                        do {
                            cout << "Please enter a UserName (A-Z & 0-9): ";
                            getline(cin, last_name);
                            if(last_name == "-1") { return;}
                            if(/*!Validation::isValidName(last_name)*/ true) {
                                cout << "\n" << "Invalid UserName. It must be 5-20 characters long and contain only letters and numbers.";
                            }
                        } while(/*!Validation::isValidName(last_name)*/ true);

                        cin >> password;
                        
                        // تابعی که همه اینها رو به عنوان ارگومان بگیره
                        // و اضافه بشه به فایل در ضمن به صورت استاتیک ایدی هم تعریف بشه خوبه
                        break;
                    }
                    case 3: {
                        cout << endl;
                        break;
                    }
                }

                break;
            }
            case 3: {
                cout << "Exiting program..." << endl;
                return 0;
            }
        }
    }
    return 0;
}
