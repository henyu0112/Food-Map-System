//Preprocessor Directive
#include <iostream>
#include <string>
#include <fstream>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

//Function Prototype
bool validEmail(const string& email);
bool staffUsernameExists(const string& username);
bool studentExists(const string& email, const string& studID);
bool emailExists(const string& email);
bool passwordExists(const string& password);
void saveStudentToFile(const string& email, const string& studID, const string& password);
void saveStaffToFile(const string& username, const string& password);
bool validStudID(const string& studID);
int logIn();
void addReview(void);
void viewReview(void);
void deleteReview(void);
void addFoodStall();
void deleteFoodStall();
int viewFood();
void viewFoodStalls();
void logOut(void);
void searchByStreet();
void searchByCuisine();
string trim(string str);
string toLower(string str);
void suggestRandomFood();
string chooseStore();
void storerating();
void menu1(void);
void menu2(void);

//Struct the file to store the students data
struct students {
    string email;
    int studID;
    string password;
};

//Struct the file to store the staff data
struct staff {
    string username;
    string password;
};

//Struct the file to store the food store data
struct foodStallInfo {
    string name;
    string address;
    string operating_hours;
    string rest_day;
    string cuisine;

    // Convert FoodStall data to a CSV-formatted string
    string toString() const {
        stringstream storeinfo;
        storeinfo << name << "," << address << "," << operating_hours << "," << rest_day << "," << cuisine;
        return storeinfo.str();
    }


    // Load FoodStall data from a CSV-formatted string
    void fromString(const string& data) {
        stringstream storeinfo(data);
        getline(storeinfo, name, ',');
        getline(storeinfo, address, ',');
        getline(storeinfo, operating_hours, ',');
        getline(storeinfo, rest_day, ',');
        getline(storeinfo, cuisine, ',');
    }
};

// Main function 
int main(void) {
    while (true) {
        int user_type = logIn(); // get user type
        if (user_type == 1) {
            menu1();
        }
        else if (user_type == 2) {
            menu2();
        }
        else if (user_type == 3) {
            break;
        }
    }
    return 0;
}

// Email Validation 
bool validEmail(const string& email) {
    return email.find('@') != string::npos; // returns a true value when '@' is found 
}
// Staff Username Exists Or Not 
bool staffUsernameExists(const string& username) {
    ifstream file("staff.txt"); // Open for reading 
    if (!file) {
        return false; // if file does not exist , no username exist yet 
    }
    string existingUsername, existingPassword;
    while (file >> existingUsername) {
        if (existingUsername == username) {
            return true; // username found 
        }
    }
    return false;  // username not found 
}

// check student ID and email 
bool studentExists(const string& email, const string& studID) {
    ifstream file("students.txt"); // Open for reading
    if (!file) {
        return false; // if file does not exist , no student exist yet 
    }
    string existingEmail, existingStudID, existingPassword;
    while (file >> existingEmail >> existingStudID >> existingPassword) {
        if (existingEmail == email && existingStudID == studID) {
            return true; // student found
        }
    }
    return false;
}

//Check for email
bool emailExists(const string& email) {
    ifstream file("students.txt"); // Open for reading
    if (!file) {
        return false; // No students registered yet
    }
    string existingEmail, existingStudID, existingPassword;
    while (file >> existingEmail >> existingStudID >> existingPassword) {
        if (existingEmail == email) {
            return true; // Email already exists
        }
    }
    return false;
}

//Check for password
bool passwordExists(const string& password) {
    ifstream studentFile("students.txt"); // Open student for reading
    ifstream staffFile("staff.txt"); // Open student for reading

    string email, studID, studentPassword, staffUsername, staffPassword;

    // check student password
    while (studentFile >> email >> studID >> studentPassword) {
        if (studentPassword == password) {
            return true; // student password found
        }
    }
    while (staffFile >> staffUsername >> staffPassword) {
        if (staffPassword == password) {
            return true; // staff password found
        }
    }
    return false;
}

//Save Student Details
void saveStudentToFile(const string& email, const string& studID, const string& password)
{
    const string students = "students.txt";
    ofstream file(students, ios::app); // Open for appending
    file << email << " " << studID << " " << password << endl;
    file.close();
}

//Save Staff Details
void saveStaffToFile(const string& username, const string& password) {   //Function to register new user
    const string staff = "staff.txt";
    ofstream file("staff.txt", ios::app);
    file << username << " " << password << endl;
    file.close();
}

//Check for Student ID
bool validStudID(const string& studID) { // Function to check if student ID is valid 
    if (studID.length() == 7) {
        return true;
    }
    for (int i = 0; i < 7; i++) { // To make sure all charcaters are digit 
        char c = studID[i];
        if (!isdigit(c))
            return false;
    }
    return true;
}

//Log In Interface
int logIn() {
    int user_type, choice;
    string email, studID, username, password, role, new_password, new_username, new_studID, new_email;
    while (true) {
        cout << "Welcome to FOOD MAP SYSTEM\n";
        cout << "-----------------\n";
        cout << "Please Select Your User Type \n";
        cout << "1. Student \n";
        cout << "2. Staff \n";
        cout << "3. Exit Program\n";
        cout << "-----------------\n";
        cout << "Enter your choice: ";
        cin >> user_type;

        if (user_type == 1) {
            role = "Student";
            break;  // Exit loop 
        }
        else if (user_type == 2) {
            role = "Staff";
            break;  // Exit loop 
        }
        else if (user_type == 3) {
            cout << "Thank You For Using FOOD MAP SYSTEM\n";
            cout << "Hope To See You Soon (^v^)\n";
            cout << "Exiting program...\n";
            return 3;  // Exit program
        }
        else {
            cout << "Invalid option. Try again.\n";
        }
    }
    while (true) {
        cout << "\n1. Existing user\n";
        cout << "2. New user\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // EXISTING STUDENT
        if (choice == 1 && user_type == 1) {
            cout << "Enter email >> ";
            cin >> email;
            if (!validEmail(email)) {
                cout << "Invalid email format. Please try again.\n";
                continue;
            }

            do {
                cout << "Enter student ID >> ";
                cin >> studID;
                if (!validStudID(studID)) {
                    cout << "Invalid student ID format. Please try again.\n";
                }
            } while (!validStudID(studID));

            cout << "Enter password >> ";
            cin >> password;

            if (studentExists(email, studID)) {
                if (passwordExists(password)) {
                    cout << "Login successful!\n";
                    return 1;
                }
                else {
                    cout << "Invalid password. Please try again.\n";
                    continue;
                }
            }
            else {
                cout << "Student not found. Please try again.\n";
                continue;
            }

        }

        //EXISTING STAFF
        else if (choice == 1 && user_type == 2) {
            do {
                cout << "Enter username >> ";
                cin >> username;

                if (!staffUsernameExists(username)) {
                    
                    cout << "Username not found.\n";
                }
            } while (!staffUsernameExists(username));

            cout << "Enter password >> ";
            cin >> password;

            if (passwordExists(password)) {
                cout << "Login successful!\n";
                return 2;
            }

            else {
                cout << "Invalid password. Please try again.\n";
                continue;
            }
        }

        // NEW STUDENT REGISTRATION
        else if (choice == 2 && user_type == 1) {
            do {
                cout << "Enter your email for new user log in >> ";
                cin >> new_email;
                if (!validEmail(new_email)) {
                    cout << "Invalid email format!\n";
                }
                if (emailExists(new_email)) {
                    cout << "Student with this email already exists! Try another email.\n";
                }
            } while (!validEmail(new_email) || emailExists(new_email));

            cout << "Create password >> ";
            cin >> new_password;

            do {
                cout << "Enter your student ID for new user log in >> ";
                cin >> new_studID;
                if (!validStudID(new_studID)) {
                    cout << "Invalid student ID format!\n";
                }
                if (studentExists(new_email, new_studID)) {
                    cout << "Student with this ID already exists!\n";
                }
            } while (!validStudID(new_studID) || studentExists(new_email, new_studID));

            saveStudentToFile(new_email, new_studID, new_password);
            cout << "Student registration successful!\n";
            continue; // Go back to login menu
        }

        // NEW STAFF REGISTRATION 
        else if (choice == 2 && user_type == 2) {
            do {
                cout << "Create new username >> ";
                cin >> new_username;
                if (staffUsernameExists(new_username)) {
                    cout << "Username already exists! Please try again.\n";
                }
            } while (staffUsernameExists(new_username));

            cout << "Create password >> ";
            cin >> new_password;

            saveStaffToFile(new_username, new_password);
            cout << "Staff registration successful!\n";
            continue; // Go back to login menu
        }

        //Exit
        else if (choice == 3) { 
            break;
        }

        //INVALID CHOICE
        else {
            cout << "Invalid choice. Please enter 1 for Existing user or 2 for New user.\n";
            continue;
        }
    }
}

//Function for adding review
void addReview(void) {
    string review;
    int choice;

    // Open the food stall info file to read the names
    ifstream inFile("food_stall_info.txt");
    if (!inFile) {
        cout << "Error opening food stall file!\n";
        return;
    }

    vector<string> foodStalls;
    string line;

    // Read the food stall names from the file
    while (getline(inFile, line)) {
        stringstream ss(line);
        string name, address, operating_hours, rest_day, cuisine;

        // Parse the comma-separated line for each food stall's information
        getline(ss, name, ',');  // Get the food stall name
        foodStalls.push_back(name);  // Add the food stall name to the list
    }
    inFile.close();

    // Display food stalls for selection
    cout << "Select the food stall you want to add a review for:\n";
    for (int i = 0; i < foodStalls.size(); i++) {
        cout << (i + 1) << ". " << foodStalls[i] << endl;
    }

    // Get the user's choice
    cout << "Enter the number of the food stall: ";
    cin >> choice;

    if (choice < 1 || choice > foodStalls.size()) {
        cout << "Invalid choice! Please try again.\n";
        return;
    }

    // Prompt the user to enter their review
    cout << "Enter your review for " << foodStalls[choice - 1] << ":";
    cin.ignore();  // Clear any remaining newline characters
    getline(cin, review);

    // Open the file in append mode to add the review
    ofstream file("reviews.txt", ios::app);
    if (file.is_open()) {
        file << "Store: " << foodStalls[choice - 1] << ", Review: " << review << endl;
        file.close();
        cout << "Review added successfully for " << foodStalls[choice - 1] << "!\n";
    }
    else {
        cout << "Error opening file!\n";
    }
}

//Function for viewing review
void viewReview(void) {
    ifstream revFile("reviews.txt");
    if (!revFile) {
        cout << "No reviews available.\n";
        return;
    }
    string line;
    int count = 0;

    cout << "Reviews:\n";
    while (getline(revFile, line)) {
        count++;
        cout << count << ". " << line << endl;
    }
    revFile.close();
    if (count == 0) {
        cout << "No reviews found.\n";
    }
}

//Function for deleting review
void deleteReview(void) {
    ifstream revFile("reviews.txt");  //Opend reviews file for reading
    if (!revFile) {
        cout << "Error opening file ! \n";
        return;
    }

    string line;
    int count = 0;     //Count total reviews

    while (getline(revFile, line)) {  //Cout the number of reviews 
        count++;
        cout << count << ". " << line << endl;
    }
    revFile.close();
    if (count == 0) {
        cout << "No reviews found!\n";
        return;
    }
    int reviewIndex;
    cout << "Enter the number of the review you want to delete:";
    cin >> reviewIndex;

    if (reviewIndex<1 || reviewIndex>count) {
        cout << "Invalid review number!\n";
        return;
    }
    revFile.open("reviews.txt");
    ofstream tempFile("temp.txt"); //Store the updated reviews 

    if (!revFile || !tempFile) {
        cout << "Error opening files!\n";
        return;
    }
    int currentLine = 0;
    while (getline(revFile, line)) {
        currentLine++;
        if (currentLine != reviewIndex) {  //Writes the non-deleted reviews 
            tempFile << line << endl;
        }
    }
    revFile.close();
    tempFile.close();

    remove("reviews.txt");
    rename("temp.txt", "reviews.txt");
    cout << "Review deleted successfully!\n";
}

// Function for adding food stall
void addFoodStall() {
    const string foodstallinfo = "food_stall_info.txt";
    int stallNum;
    cout << "Enter number of food stalls to add: ";
    cin >> stallNum;
    cin.ignore(); // Clear newline left in input buffer

    ofstream outFile(foodstallinfo, ios::app); // Append mode to keep existing data
    if (!outFile) {
        cout << "Error opening file for writing.\n";
        return;
    }

    for (int i = 0; i < stallNum; i++) {
        foodStallInfo stall;

        cout << "\nEnter details for the food stall " << ":\n";

        cout << "Food Stall Name: ";
        getline(cin, stall.name);

        cout << "Address: ";
        getline(cin, stall.address);

        cout << "Operating Hours: ";
        getline(cin, stall.operating_hours);

        cout << "Rest Day: ";
        getline(cin, stall.rest_day);

        cout << "Cuisine Type: ";
        getline(cin, stall.cuisine);

        outFile << stall.toString() << endl;
    }

    outFile.close();
    cout << "\nData saved to file successfully!\n";
}

//Function for deleting food stall
void deleteFoodStall() {
    const string foodstallinfo = "food_stall_info.txt";
    ifstream inFile(foodstallinfo);
    if (!inFile) {
        cout << "No data found. Cannot delete.\n";
        return;
    }

    vector<foodStallInfo> stalls;
    string line;
    while (getline(inFile, line)) {
        foodStallInfo stall;
        stall.fromString(line);
        stalls.push_back(stall);
    }
    inFile.close();

    if (stalls.empty()) {
        cout << "No food stalls to delete.\n";
        return;
    }

    cout << "\nFood Stalls:\n";
    for (size_t i = 0; i < stalls.size(); ++i) {
        cout << i + 1 << ". " << stalls[i].name << endl;
    }

    int delIndex;
    cout << "Enter the number of the food stall to delete: ";
    cin >> delIndex;
    cin.ignore();

    if (delIndex < 1 || delIndex > stalls.size()) {
        cout << "Invalid selection.\n";
        return;
    }

    stalls.erase(stalls.begin() + delIndex - 1); // Delete the selected stall

    ofstream outFile(foodstallinfo);
    for (const auto& stall : stalls) {
        outFile << stall.toString() << endl;
    }
    outFile.close();

    cout << "Food stall deleted successfully.\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

//Functon to search food stall selected
int viewFood() {
    ifstream file("storesprice.txt");
    string line, currentStore;
    string item;
    double price;
    string targetStore;
    bool inTargetStore = false;
    bool storeFound = false;

    cout << "Enter the food store name you want to view: ";
    cin.ignore();
    getline(cin, targetStore); // Use getline to get all input from user including space

    if (!file) {
        cerr << "\nFailed to open the file.\n";
        return 1;
    }

    while (getline(file, line)) {
        if (line.empty()) {
            inTargetStore = false;
            continue;
        }

        if (line.rfind("Store:", 0) == 0) {
            currentStore = line.substr(7); // Skip "Store: "
            inTargetStore = (currentStore == targetStore);
            if (inTargetStore) {
                storeFound = true;
                cout << "\nItems at " << currentStore << ":\n\n";
            }
            continue;
        }

        if (inTargetStore) {
            stringstream ss(line);
            ss >> item >> price;
            if (!item.empty()) {
                cout << item << fixed << setprecision(2) << ": RM" << price << endl; //Fixed to 2 decimal places for price
            }
        }
    }


    if (!storeFound) {
        cout << "Store '" << targetStore << "' not found in the file.\n";
    }

    file.close();
    return 0;
}

//Function to view all food store
void viewFoodStalls() {
    const string foodstallinfo = "food_stall_info.txt";
    ifstream inFile(foodstallinfo);
    if (!inFile) {
        cout << "No data found. Add food stalls first.\n";
        return;
    }

    cout << "\nStored Food Stall Information:\n";
    string line;
    int count = 1;
    while (getline(inFile, line)) {
        foodStallInfo stall;
        stall.fromString(line);

        cout << "\nStall " << count++ << ":\n";
        cout << "Name: " << stall.name << endl;
        cout << "Address: " << stall.address << endl;
        cout << "Operating Hours: " << stall.operating_hours << endl;
        cout << "Rest Day: " << stall.rest_day << endl;
        cout << "Cuisine Type: " << stall.address << endl;
    }

    cout << "\nPress Enter to continue";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); //Clear input
    cin.get();
    inFile.close();
}
void logOut(void) {
    cout << "Logged out successfully!\n";
}

//Search Food Stalls by the street
void searchByStreet() {
    const string foodstallinfo = "food_stall_info.txt";
    ifstream inFile(foodstallinfo);
    if (!inFile) {
        cout << "No data found. Add food stalls first.\n";
        return;
    }

    string keyword;
    cout << "Enter the street or address keyword to search: ";
    cin.ignore(); // Clear input buffer
    getline(cin, keyword);

    string line;
    bool found = false;
    int count = 1;

    while (getline(inFile, line)) {
        foodStallInfo stall;
        stall.fromString(line);

        if (stall.address.find(keyword) != string::npos) {
            cout << "\nMatch " << count++ << ":\n";
            cout << "Name: " << stall.name << endl;
            cout << "Address: " << stall.address << endl;
            cout << "Operating Hours: " << stall.operating_hours << endl;
            cout << "Rest Day: " << stall.rest_day << endl;
            cout << "Cuisine Type: " << stall.cuisine << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "\nNo food stalls found on the specified street or address.\n";
    }

    inFile.close();
    cout << "\nPress Enter to continue.";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

//Search Food Stalls by Cuisine
void searchByCuisine() {
    const string foodstallinfo = "food_stall_info.txt";
    ifstream inFile(foodstallinfo);
    if (!inFile) {
        cout << "No data found.\n";
        return;
    }

    string keyword;
    cout << "Enter cuisine type to search: ";
    cin.ignore(); //Clear input buffer
    getline(cin, keyword);

    string line;
    bool found = false;
    int count = 1;

    while (getline(inFile, line)) {
        foodStallInfo stall;
        stall.fromString(line);

        if (stall.cuisine.find(keyword) != string::npos) {
            cout << "\nMatch " << count++ << ":\n";
            cout << "Name: " << stall.name << endl;
            cout << "Address: " << stall.address << endl;
            cout << "Operating Hours: " << stall.operating_hours << endl;
            cout << "Rest Day: " << stall.rest_day << endl;
            cout << "Cuisine Type: " << stall.cuisine << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "\nNo stalls found with that cuisine type.\n";
    }

    inFile.close();
    cout << "\nPress Enter to continue.";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
string trim(string str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    size_t last = str.find_last_not_of(" \t\r\n");
    return (first == string::npos || last == string::npos) ? "" : str.substr(first, last - first + 1);
}

string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

//random food suggestion 
void suggestRandomFood() {
    ifstream file("food_stall_info.txt");
    if (!file) {
        cout << "Error finding file!\n";
        return;
    }

    vector<string> cuisineTypes;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string name, address, hours, restDay, cuisine;
        getline(ss, name, ',');
        getline(ss, address, ',');
        getline(ss, hours, ',');
        getline(ss, restDay, ',');
        getline(ss, cuisine);

        cuisine = trim(cuisine);
        if (!cuisine.empty()) {
            cuisineTypes.push_back(cuisine);
        }
    }
    file.close();

    if (cuisineTypes.empty()) {
        cout << "No cuisine types available.\n";
        return;
    }

    srand(time(0));
    string response;
    string selectedCuisine;
    bool accepted = false;

    while (!accepted && !cuisineTypes.empty()) {
        int randomidx = rand() % cuisineTypes.size();
        selectedCuisine = cuisineTypes[randomidx];

        cout << "\nHave some " << selectedCuisine << "?" << endl;
        cout << "Do u like it? (y/n)" << endl;
        cin >> response;
        char ans = tolower(response[0]);

        if (ans == 'y') {
            accepted = true;
        }
        else if (ans == 'n') {
            cuisineTypes.erase(cuisineTypes.begin() + randomidx);
        }
        else {
            cout << "Invalid input! y or n only.\n";
        }
    }

    if (!accepted) {
        cout << "No cuisine selected.\n";
        return;
    }

    //find stalls that serve the selected cuisine
    const int MAX_STALLS = 50;
    string stallNames[MAX_STALLS], stallAddresses[MAX_STALLS], workingHours[MAX_STALLS], dayOff[MAX_STALLS];
    int stallCount = 0;

    ifstream infoFile("food_stall_info.txt");
    while (getline(infoFile, line)) {
        stringstream ss(line);
        string name, address, hours, restDay, cuisine;
        getline(ss, name, ',');
        getline(ss, address, ',');
        getline(ss, hours, ',');
        getline(ss, restDay, ',');
        getline(ss, cuisine);

        if (toLower(trim(cuisine)) == toLower(trim(selectedCuisine))) {
            stallNames[stallCount] = trim(name);
            stallAddresses[stallCount] = trim(address);
            workingHours[stallCount] = trim(hours);
            dayOff[stallCount] = trim(restDay);
            stallCount++;
        }
    }
    infoFile.close();

    cout << "\n--------------------------------\n";
    cout << stallCount << " stalls serving " << selectedCuisine << endl;
    cout << "--------------------------------\n";

    for (int i = 0; i < stallCount; i++) {
        cout << i + 1 << ". " << stallNames[i] << endl;
        cout << "Address: " << stallAddresses[i] << endl;
        cout << "Working Hours: " << workingHours[i] << endl;
        cout << "Day Off: " << dayOff[i] << endl;
    }

    if (stallCount > 0) {
        int choice;
        cout << "Enter number of the restaurant to view their menu >> ";
        cin >> choice;
        cin.ignore();

        if (choice > 0 && choice <= stallCount) {
            ifstream menu("storesprice.txt");
            bool found = false;
            string targetStore = toLower(trim(stallNames[choice - 1]));

            cout << "\n----- " << stallNames[choice - 1] << " Menu -----" << endl;
            while (getline(menu, line)) {
                string trimmedLine = trim(line);
                if (toLower(trimmedLine).find("store: ") == 0) {
                    string storeName = trim(trimmedLine.substr(7));
                    if (toLower(storeName) == targetStore) {
                        found = true;
                        continue;
                    }
                    else if (found) {

                        break;
                    }
                }
                if (found && !trimmedLine.empty()) {
                    cout << trimmedLine << "\n";
                }
            }
            menu.close();
        }
        else {
            cout << "Invalid input.\n";
        }
    }
}

//Choose the food store to view the menu
string chooseStore()
{
    ifstream file("storesprice.txt");
    if (!file)
    {
        cout << "Error opening file\n";
        return"";
    }
    vector <string> stores;
    string line;

    while (getline(file, line)) {
        if (line.find("Store:", 0) == 0) {
            string storename = line.substr(7);
            stores.push_back(storename);

        }
    }
    if (stores.empty()) {
        cout << "No stores found in the file.\n";
        return"";
    }
    cout << "Available Food Stalls:\n";
    for (size_t i = 0; i < stores.size(); ++i)
    {
        cout << i + 1 << "." << stores[i] << endl;
    }
    int choice;
    cout << "Choose a store (1-" << stores.size() << "):";
    cin >> choice;

    if (choice >= 1 && choice <= stores.size()) {
        return stores[choice - 1];

    }
    else {
        cout << "Invalid choice.";
        return"";

    }

}

//Store Rating function 
void storerating()
{
    string store = chooseStore();
    if (store.empty()) {
        return;
    }

    double rating = 0;
    while (rating < 1 || rating > 5) {
        cout << "Rate " << store << "out of 5:";
        cin >> rating;

        if (rating < 1 || rating>5) {
            cout << "Invalid rating. Please enter between 1 to 5.\n";
        }
    }

    ofstream reviewFile("reviews.txt", ios::app);
    if (!reviewFile) {
        cout << "Error opening file\n";
        return;
    }
    reviewFile << "Store:" << store << ", Rating: " << rating << endl;
    reviewFile.close();

    cout << "Your rating has been saved!\n";


}

// After log in for student
void menu1(void) {
    int option;
    while (true) {
        cout << "WELCOME\n";
        cout << "What do u want to do?\n";
        cout << "1. View all food stalls\n";
        cout << "2. View Food of the food stalls\n";
        cout << "3. Add a review\n";
        cout << "4. View review\n";
        cout << "5. Search food stall\n";
        cout << "6. Suggest something to eat\n";
        cout << "7. Rating for food stall\n";
        cout << "8. Log out\n";
        cout << "\nPlease Select Your Option: ";
        cin >> option;

        switch (option) {
        case 1:
            viewFoodStalls();
            break;
        case 2:
            viewFood();
            break;

        case 3:
            addReview();
            break;

        case 4:
            viewReview();
            break;

        case 5:
            int choice;
            while (true) {
                cout << "Select How Would You Like To Search The Food Stalls by: \n";
                cout << "1. Search by Street Name\n";
                cout << "2. Search by Cuisine Type\n";
                cout << "3. Exit";
                cout << "\nPlease Select Your Option: ";
                cin >> choice;

                switch (choice) {
                case 1:
                    searchByStreet();
                    break;

                case 2:
                    searchByCuisine();
                    break;

                case 3:
                    return;
                    break;

                default:
                    cout << "Invalid Input\n";
                    cout << "Please Select Another Option\n";
                }
            }
        case 6:
            suggestRandomFood();
            break;
        case 7:
            storerating();
            break;
        case 8:
            logOut();
            return;
            break;

        default:
            cout << "Invalid Input\n";
            cout << "Please Select Another Option\n";
        }
    }
}

//After log in for staff
void menu2(void) {
    int option;
    while (true) {
        cout << "WELCOME\n";
        cout << "1. Add food stall\n";
        cout << "2. Delete food stall\n";
        cout << "3. Delete Review\n";
        cout << "4. Log out\n";
        cout << "\nPlease Select Your Option: ";
        cin >> option;

        switch (option) {
        case 1:
            addFoodStall();
            break;

        case 2:
            deleteFoodStall();
            break;

        case 3:
            deleteReview();
            break;

        case 4:
            logOut();
            return;

        default:
            cout << "Invalid Input\n";
            cout << "Please Select Another Option\n";
        }
    }
}

