#include <iostream>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <cstdio>
#include <ctime>


using namespace std;

const int StudentNum = 100;
const int CourseNum = 50;
const int GradeTotal = 500;



struct student {
    char id[8];
    char name[61];
    char date_of_birth[11];
    char gender[8];
    char phone_num[12];
    char national_id[15];
    char program[15];
    char level[12];
    float GPA;
};
struct course {
    char Code[7];
    char Course_Title[30];
    int CreditHours;
};
struct Grades {
    char Student_ID[8];
    char  courseCode[7];
    int Midterm;
    int FinalExam;
    int total;
    char grade_letter[3];
};


student students[StudentNum];
int     studentCount = 0;

course  courses[CourseNum];
int     courseCount = 0;

Grades   grades[GradeTotal];
int     gradeCount = 0;


void divider(char div = '=', int len = 64) {
    for (int i = 0; i < len; i++){
    cout << div;}
    cout << "\n";
}

void clearInput() {
    cin.clear(); // btshel el error lw el user dkhal char
    cin.ignore(1000, '\n'); //btshel el bad input
}

bool readnumber(int& value) {
    int temp = 0;
    if (!(cin >> temp)) {
        clearInput();
        return false;
    }
    
    while (cin.peek() == ' ' || cin.peek() == '\t')
        cin.ignore(1);
    if (cin.peek() != '\n' && cin.peek() != EOF) {
        clearInput();
        return false;
    }
    if (temp < 0) {
    clearInput();
    return false;
}
    clearInput();
    value = temp;
    return true;
}

void pause() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(1000, '\n');
}


char upper_case_convert(char c) {
    if (c >= 'a' && c <= 'z')
        c = c - ('a' - 'A');
    return c;
}


bool char_is_num(char c) {
    if (c >= '0' && c <= '9')
    return true ;
    else
    return false;
}



bool isletter(char c) {
     if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
    return true ;
    else
    return false;
}


void toUpperArr(char s[]) {
    for (int i = 0; s[i] != '\0'; i++)
        s[i] = upper_case_convert(s[i]);
}


int countWords(const char s[]) {
    int  count = 0;
    bool inWord = false;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] != ' ' && s[i] != '\t') {
            if (!inWord) 
            { count++; inWord = true; } 
        }
        else {
            inWord = false;
        }
    }
    return count;

}
// read a full line + el spaces without crashing if the user types too much.
void readline(char buf[], int maxLen) {
    cin.getline(buf, maxLen); // stops 3nd el enter or maximum length
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        buf[0] = '\0'; // btshel el garbage characters
    }
}
// Read a single word
void readword(char temp[], int maxLen) { // Read a single word
    cin >> setw(maxLen) >> temp;   // stops 3nd el space or maximum length
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        temp[0] = '\0';
        return;
    }
    bool tooLong = false;
    if (cin.peek() != '\n' && cin.peek() != ' ' && cin.peek() != '\t' && cin.peek() != EOF) {
        tooLong = true;
    }
    cin.ignore(1000, '\n');
    if (tooLong)
        temp[0] = '\0';
}

// BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS-BONUS

void saveStudentsToFile() {
    ofstream save_in_file("students.txt");  // btft7 el file fe el output mode,of stream ya3ny akteb fe el file
    if (!save_in_file) {       // btt2ked en el file is open
        cout << "Error opening file for saving!\n";
        return;
    }

    save_in_file << studentCount << "\n";    // saves num of students
    for (int i = 0; i < studentCount; i++) {
        save_in_file << students[i].id << "\n"
                << students[i].name << "\n"
                << students[i].date_of_birth << "\n" 
                << students[i].gender << "\n"
                << students[i].phone_num << "\n"
                << students[i].national_id << "\n"
                << students[i].program << "\n"
                << students[i].level << "\n"
                << students[i].GPA << "\n";
    }
    save_in_file.close();  // Close el file
}
void loadStudentsFromFile() {
    ifstream read_from_file("students.txt");   // btft7 el file fe el input mode , ifstream read data from file

    if (!read_from_file) {      // btt2ked en el file is open
        return; 
    }
    int fileCount = 0;
    if (!(read_from_file >> fileCount) || fileCount < 0) { // num of students
        studentCount = 0;
        read_from_file.close();
        return;
    }

    read_from_file.ignore(1000, '\n'); // btshel el buffers

    studentCount = 0;
    for (int i = 0; i < fileCount; i++) {  //Loop file and read el data
        student temp_stu;
        read_from_file.getline(temp_stu.id, 8); // Use getline 3shan el spaces
        read_from_file.getline(temp_stu.name, 61);
        read_from_file.getline(temp_stu.date_of_birth, 11);
        read_from_file.getline(temp_stu.gender, 8);
        read_from_file.getline(temp_stu.phone_num, 12);
        read_from_file.getline(temp_stu.national_id, 15);
        read_from_file.getline(temp_stu.program, 15);
        read_from_file.getline(temp_stu.level, 12);
        if (!(read_from_file >> temp_stu.GPA)) break;  // 3lshan el gpa float 
        read_from_file.ignore(1000, '\n'); // btshel el buffers tany
        if (!read_from_file) break;
        if (strcmp(temp_stu.program, "Computer") == 0) 
        strcpy(temp_stu.program, "CSE");
        if (strcmp(temp_stu.program, "Communication") == 0)
         strcpy(temp_stu.program, "CCE");
        if (strcmp(temp_stu.program, "Mechatronics") == 0)
         strcpy(temp_stu.program, "MCTA");
        if (strcmp(temp_stu.level, "Freshmen") == 0) 
        strcpy(temp_stu.level, "1");
        if (strcmp(temp_stu.level, "Sophomore") == 0) 
        strcpy(temp_stu.level, "2");
        if (strcmp(temp_stu.level, "Junior") == 0) 
        strcpy(temp_stu.level, "3");
        if (strcmp(temp_stu.level, "Senior") == 0) 
        strcpy(temp_stu.level, "4");
        if (studentCount < StudentNum) {
            students[studentCount] = temp_stu;
            studentCount++;
        }
    }

    read_from_file.close();   //  Close el file
}
 
// elgoz2 bta3 "validations"
// --- Student ID: exactly 2 digits + 'P' + 4 digits  (7 chars total)
bool valid_stud_format(const char id[]) {
    if (strlen(id) != 7)
        return false;
    if (!char_is_num(id[0]) || !char_is_num(id[1]))
        return false;
    if (id[2] != 'P' && id[2] != 'p')
        return false;
    for (int i = 3; i <= 6; i++)
        if (!char_is_num(id[i]))
            return false;
    return true;
}

bool Id_is_existing(const char id[]) {  //btt2kd en fe matching id 
    for (int i = 0; i < studentCount; i++)

        if (strcmp(students[i].id, id) == 0)
            return true;
    return false;
}

//National ID:14 rakam, w awel rakam msh 0
bool Valid_natid_format(const char nat_id[]) {
    if (strlen(nat_id) != 14)
     return false;
    if (nat_id[0] == '0')
    return false;
    for (int i = 0; i < 14; i++)
        if (!char_is_num(nat_id[i])) 
        return false;
    return true;
}

bool NatID_is_existing(const char nat_id[]) { //btt2kd en fe natid mawgood
    for (int i = 0; i < studentCount; i++)
        if (strcmp(students[i].national_id, nat_id) == 0)
            return true;
    return false;
}

//Rakam el telephone 11 digit w bybda2 b 01
bool Valid_phonenum_format(const char phone_num[])
{
    if (strlen(phone_num) != 11)                     // condition el num length 
        return false;
    if (phone_num[0] != '0' || phone_num[1] != '1') // condition bta3et 01
        return false;
    if (phone_num[2] != '0' && phone_num[2] != '1' && phone_num[2] != '2' && phone_num[2] != '5') //en howa raqam masry (010/1/2/5)
        return false;
    for (int i = 0; i < 11; i++)          // byet2aked enoh kolo arkam
        if (!char_is_num(phone_num[i]))
            return false;
    return true;
}

//Course code: 3 7oroof w 3 arkam (ex: CSE141)
bool Valid_coursecode_format(const char Course_Code[7]) {
    if (strlen(Course_Code) != 6) return false;
    for (int i = 0; i < 3; i++)
        if (!isletter(Course_Code[i])) return false;
    for (int i = 3; i < 6; i++)
        if (!char_is_num(Course_Code[i])) return false;
    return true;
}

bool courseCodeExists(const char Course_Code[7]) {  //btt2kd en fe course mawgood
    for (int i = 0; i < courseCount; i++)
        if (strcmp(courses[i].Code, Course_Code) == 0)
            return true;
    return false;
}

// Name: klmetein
bool Name_Twowords(const char s[]) {
    if (countWords(s) != 2)
        return false;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] != ' ' && s[i] != '\t' && !isletter(s[i]))
            return false;
    }
    return true;
}

// Checks if format is exactly DD/MM/YYYY
bool Valid_DOB_Format(const char dob[]) {
    if (strlen(dob) != 10) return false;
    if (dob[2] != '/' || dob[5] != '/')  // Check for slashes
    return false;
    for (int i = 0; i < 10; i++) {     // Check that everything else is a digit
        if (i == 2 || i == 5) // y3ml lel (/) skip
        continue;
        if (!char_is_num(dob[i])) //en homa numbers
         return false;
    }
    return true;
}

bool Valid_Real_DOB(const char dob[]) {
    int day = (dob[0] - '0') * 10 + (dob[1] - '0');
    int month = (dob[3] - '0') * 10 + (dob[4] - '0');
    int year = (dob[6] - '0') * 1000 + (dob[7] - '0') * 100 + (dob[8] - '0') * 10 + (dob[9] - '0');
    if (year <= 0 || month < 1 || month > 12 || day < 1)
        return false;
    int daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 }; //btt2kd en el day entered within the range bta3 kol shahr
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        daysInMonth[1] = 29;   // leap year: February has 29 days
    if (day <= daysInMonth[month - 1]) // -1 3lshan el array [daysinmonth] awl index 0 we shahr 1
    {
        return (true);
    }
    else{
        return(false);
    }
}

// Calculates age and checks if it is >= 17
bool Valid_Age_From_DOB(const char dob[]) {
    int day = (dob[0] - '0') * 10 + (dob[1] - '0');    // Manually extract day,
    int month = (dob[3] - '0') * 10 + (dob[4] - '0');  // month
    int year = (dob[6] - '0') * 1000 + (dob[7] - '0') * 100 + (dob[8] - '0') * 10 + (dob[9] - '0'); // day 

    // Current date, read from the computer clock
    time_t now = time(nullptr);
    tm* today = localtime(&now);
    int currentYear = today->tm_year + 1900;
    int currentMonth = today->tm_mon + 1;
    int currentDay = today->tm_mday;
    int age = currentYear - year;
    
    if (currentMonth < month || (currentMonth == month && currentDay < day)) {      // hn3mel -1 lw lesa el birthday mgash
        age--;                                                                      // bithday month lesa mgash aw geh bs el youm lesa
    }
    if (age >= 17)
    return true ;
    else
    return false;
}

// credit hours mn 0 le7ad 4
bool Valid_Credit_Hours(int h) {
    if (h > 0 && h <= 4)
    return true ;
    else
    return false;
}


//  grades final w mid lazem int
bool Valid_Midterm_grades(int m)
{
    if (m >= 0 && m <= 40)
    return true ;
    else
    return false;
}


bool Valid_FinalExam_grades(int f)
{
    if (f >= 0 && f <= 60)
    return true ;
    else
    return false;

}

 
//   el goz2 el  6 (el input sa7)
 

void Valid_stu_id(char input[], const char skipId[] = "") {
    do {
        cout << "  Student ID (2 digits + P + 4 digits, e.g. 12P3456): ";
        readword(input, 8);
        toUpperArr(input);
        if (!valid_stud_format(input)) {    // el validation false
            cout << "  [ERROR] Wrong format. Must be: digit digit P digit digit digit digit\n"
                << "          Example: 12P3456\n\n";
            continue;
        }
        if (strcmp(input, skipId) != 0 && Id_is_existing(input)) {
            cout << "  [ERROR] This Student ID already exists. Choose a different one.\n\n";
            continue;
        }
        break;
    } while (true);    // infinte loop until break
}

void Valid_nat_id(char input[], const char skipnat_id[] = "") {
    do {
        cout << "  National ID (14 digits, first digit is NOT zero): ";
        readword(input, 15);
        if (!Valid_natid_format(input)) {    // el validation false
            cout << "  [ERROR] Must be exactly 14 digits and must NOT start with 0.\n"
                << "          Example: 30112198501234\n\n";
            continue;
        }
        if (strcmp(input, skipnat_id) != 0 && NatID_is_existing(input)) {
            cout << "  [ERROR] This National ID already exists.\n\n";
            continue;
        }
        break;
    } while (true);  // infinte loop until break
}

void Valid_name(char input[]) {
    do {
        cout << "  Full Name (exactly 2 words, e.g. Ahmed Ali): ";
        readline(input, 61);
        if (!Name_Twowords(input)) {    // el validation false
            cout << "  [ERROR] Name must be exactly 2 words (first name and last name).\n\n";
            continue;
        }
        break;
    } while (true);  // infinte loop until break
}

void real_dob(char input[]) {
    do {
        cout << "  Date of Birth (DD/MM/YYYY): ";
        readword(input, 11); 
        if (!Valid_DOB_Format(input)) {   // el validation false
            cout << "  [ERROR] Wrong format. Must be DD/MM/YYYY (e.g., 15/03/2005).\n\n";
            continue;
        }
        if (!Valid_Real_DOB(input)) {
            cout << "  [ERROR] Date of Birth must be a real calendar date.\n\n";
            continue;
        }
        if (!Valid_Age_From_DOB(input)) {
            cout << "  [ERROR] Student must be at least 17 years old.\n\n";
            continue;
        }
        break;
    } while (true);   // infinte loop until break
}

void addinggender(char input[]) {
    char choice[2];
    do {
        cout << "  Enter Gender (M/F): ";
        readword(choice, 2);
        if (strlen(choice) != 1) {
            cout << "  [ERROR] Gender must be M or F.\n\n";
            continue;  // return to the start of the loop
        }
        choice[0] = upper_case_convert(choice[0]);   // kol el input ykoon capital
        if (choice[0] == 'M') { strcpy(input, "Male");   
            return; }
        if (choice[0] == 'F') { strcpy(input, "Female"); 
            return; }
        cout << "  [ERROR] Gender must be M or F.\n\n";
    } while (true);  // infinte loop msh bttl3 men el loop 8er lw 3mlt return mn el if condition 
}

void addingProgram(char input[]) {
    char choice[5];
    do {
        cout << "  Enter Program (CSE/CCE/MCTA): ";
        readword(choice, 5);
        toUpperArr(choice);
        if (strcmp(choice, "CSE") == 0 || strcmp(choice, "CCE") == 0 || strcmp(choice, "MCTA") == 0) {
            strcpy(input, choice);
            return;
        }
        cout << "  [ERROR] Program must be CSE, CCE, or MCTA.\n\n";
    } while (true);  // infinte loop msh bttl3 men el loop 8er lw 3mlt return mn el if condition
}

void  addinglevel(char input[]) {
    char choice[2];
    do {
        cout << "  Enter Academic Level (1-4): ";
        readword(choice, 2);
        if (strlen(choice) != 1) {
            cout << "  [ERROR] Level must be 1, 2, 3, or 4.\n\n";
            continue;
        }
        if (choice[0] >= '1' && choice[0] <= '4') {
            strcpy(input, choice);
            return;
        }
        cout << "  [ERROR] Level must be 1, 2, 3, or 4.\n\n";
    } while (true);  // infinte loop msh bttl3 men el loop 8er lw 3mlt return mn el if condition
}
void addingphone(char input[]) {
    do {
        cout << "  Phone (starts with 01, exactly 11 digits, ex : 01012345678): ";
        readword(input, 12);
        if (!Valid_phonenum_format(input)) {       // el validation false
            cout << "  [ERROR] Phone must start with 01 and be exactly 11 digits.\n\n";
            continue;
        }
        break;
    } while (true);  // infinte loop until break
}

void addingcoursecode(char input[], const char skipCode[] = "") {
    do {
        cout << "  Course Code (3 letters + 3 digits, e.g. CSE141): ";
        readline(input, 7);
        toUpperArr(input);
        if (!Valid_coursecode_format(input)) {        // el validation false
            cout << "  [ERROR] Wrong format. Must be exactly 3 letters then 3 digits.\n"
                << "          Example: CSE141  or  MTH201\n\n";
            continue;
        }
        if (strcmp(input, skipCode) != 0 && courseCodeExists(input)) {
            cout << "  [ERROR] This course code already exists. Use a unique code.\n\n";
            continue;
        }
        break;
    } while (true);  // infinte loop until break
}

void addingcoursename(char input[]) {
    do {
        cout << "  Course Name (cannot be empty): ";
        readline(input, 30);
        if (strlen(input) == 0) {          // el validation false
            cout << "  [ERROR] Course name cannot be empty.\n\n";
            continue;
        }
        break;
    } while (true);  // infinte loop until break
}

int addingcredithours() {
    int input = 0;
    do {
        cout << "  Credit Hours (1 - 4): ";
        if (!readnumber(input)) {
            cout << "  [ERROR] Please enter a number between 1 and 4.\n\n";
            continue;
        }
        if (!Valid_Credit_Hours(input)) {
            cout << "  [ERROR] Credit hours must be between 1 and 4.\n\n";
            continue;
        }
        break;
    } while (true);  // infinte loop until break
    return input;
}

int submitingMidtermgrade() {
    int val = 0;
    do {
        cout << "  Midterm Score (0 - 40): ";
        if (!readnumber(val)) {
            cout << "  [ERROR] Please enter a valid number.\n\n";
            continue;
        }
        if (!Valid_Midterm_grades(val)) {
            cout << "  [ERROR] Midterm must be between 0 and 40.\n\n";
            continue;
        }
        break;
    } while (true);   // infinte loop until break
    return val;
}

int submitingfinalgrade() {
    int val = 0;
    do {
        cout << "  Final Exam Score (0 - 60): ";
        if (!readnumber(val)) {  
            cout << "  [ERROR] Please enter a valid number.\n\n";
            continue;
        }
        if (!Valid_FinalExam_grades(val)) {
            cout << "  [ERROR] Final exam must be between 0 and 60.\n\n";
            continue;
        }
        break;
    } while (true);
    return val;
}

 
//   el goz2 el  7: GRADE CALCULATION 
 

void grade_to_letter(float total, char letter[]) {
    if (total >= 90) 
    strcpy(letter, "A+");
    else if (total >= 85) 
    strcpy(letter, "A");
    else if (total >= 80) 
    strcpy(letter, "B+");
    else if (total >= 75) 
    strcpy(letter, "B");
    else if (total >= 70) 
    strcpy(letter, "C+");
    else if (total >= 65) 
    strcpy(letter, "C");
    else if (total >= 60) 
    strcpy(letter, "D+");
    else if (total >= 50) 
    strcpy(letter, "D");
    else                  
    strcpy(letter, "F");
}

float gradepoints(const char letter[]) {
    if (strcmp(letter, "A+") == 0) 
    return 4.0f;
    else if (strcmp(letter, "A") == 0) 
    return 4.0f;
    else if (strcmp(letter, "B+") == 0) 
    return 3.3f;
    else if (strcmp(letter, "B") == 0) 
    return 3.0f;
    else if (strcmp(letter, "C+") == 0) 
    return 2.3f;
    else if (strcmp(letter, "C") == 0) 
    return 2.0f;
    else if (strcmp(letter, "D+") == 0) 
    return 1.3f;
    else if (strcmp(letter, "D") == 0) 
    return 1.0f;
    else                               
     return 0.0f;
}
float calculategpa(const char stu_id[]) {
    float totalWeighted = 0;
    int totalCredits = 0;
    for (int i = 0; i < gradeCount; i++) {
        if (strcmp(grades[i].Student_ID, stu_id) == 0) {   // ttaked mn el id
            for (int j = 0; j < courseCount; j++) {
                if (strcmp(courses[j].Code, grades[i].courseCode) == 0) {  // ttaked mn el course code
                    totalWeighted += gradepoints(grades[i].grade_letter) * courses[j].CreditHours;
                    totalCredits += courses[j].CreditHours;
                    break;
                }
            }
        }
    }
    if (totalCredits == 0) 
    return 0.0f;
    return totalWeighted / totalCredits;
}

void updategpa(const char stu_id[]) {
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].id, stu_id) == 0) {
            students[i].GPA = calculategpa(stu_id);
            break;
        }
    }
}

void updategpa() {    // 3lshan b3d el update aw el load aw el delete grade
    for (int i = 0; i < studentCount; i++)
        students[i].GPA = calculategpa(students[i].id);
}

bool grade_exist(const char stu_id[], const char Course_Code[]) {
    for (int i = 0; i < gradeCount; i++)
        if (strcmp(grades[i].Student_ID, stu_id) == 0 &&
            strcmp(grades[i].courseCode, Course_Code) == 0)
            return true;
    return false;
}

void saveCoursesToFile() {
    ofstream save_in_file("courses.txt");
    if (!save_in_file) {
        cout << "Error opening courses file for saving!\n";
        return;
    }

    save_in_file << courseCount << "\n";
    for (int i = 0; i < courseCount; i++) {
        save_in_file << courses[i].Code << "\n"
                << courses[i].Course_Title << "\n"
                << courses[i].CreditHours << "\n";
    }
    save_in_file.close();
}

void loadCoursesFromFile() {
    ifstream read_from_file("courses.txt");
    if (!read_from_file) {
        return;
    }
    int fileCount = 0;
    if (!(read_from_file >> fileCount) || fileCount < 0) {
        courseCount = 0;
        read_from_file.close();
        return;
    }
    read_from_file.ignore(1000, '\n');
    courseCount = 0;
    for (int i = 0; i < fileCount; i++) {
        course c;
        read_from_file.getline(c.Code, 7);
        read_from_file.getline(c.Course_Title, 30);
        if (!(read_from_file >> c.CreditHours)) break;
        read_from_file.ignore(1000, '\n');
        toUpperArr(c.Code);
        if (!read_from_file) break;
        if (courseCount < CourseNum &&
            Valid_coursecode_format(c.Code) &&
            strlen(c.Course_Title) > 0 &&
            Valid_Credit_Hours(c.CreditHours) &&
            !courseCodeExists(c.Code)) {
            courses[courseCount] = c;
            courseCount++;
        }
    }
    read_from_file.close();
}

void saveGradesToFile() {
    ofstream save_in_file("grades.txt");
    if (!save_in_file) {
        cout << "Error opening grades file for saving!\n";
        return;
    }

    save_in_file << gradeCount << "\n";
    for (int i = 0; i < gradeCount; i++) {
        save_in_file << grades[i].Student_ID << "\n"
                << grades[i].courseCode << "\n"
                << grades[i].Midterm << "\n"
                << grades[i].FinalExam << "\n"
                << grades[i].total << "\n"
                << grades[i].grade_letter << "\n";
    }
    save_in_file.close();
}

void loadGradesFromFile() {
    ifstream read_from_file("grades.txt");
    if (!read_from_file) {
        return;
    }
    int fileCount = 0;
    if (!(read_from_file >> fileCount) || fileCount < 0) {
        gradeCount = 0;
        read_from_file.close();
        return;
    }
    read_from_file.ignore(1000, '\n');
    gradeCount = 0;
    for (int i = 0; i < fileCount; i++) {
        Grades g;
        read_from_file.getline(g.Student_ID, 8);
        read_from_file.getline(g.courseCode, 7);
        if (!(read_from_file >> g.Midterm)) break;
        read_from_file.ignore(1000, '\n');
        if (!(read_from_file >> g.FinalExam)) break;
        read_from_file.ignore(1000, '\n');
        if (!(read_from_file >> g.total)) break;
        read_from_file.ignore(1000, '\n');
        char savedLetter[10];
        read_from_file.getline(savedLetter, 10);
        toUpperArr(g.Student_ID);
        toUpperArr(g.courseCode);
        g.total = g.Midterm + g.FinalExam;
        grade_to_letter(g.total, g.grade_letter);
        if (!read_from_file) break;
        if (gradeCount < GradeTotal &&
            valid_stud_format(g.Student_ID) &&
            Valid_coursecode_format(g.courseCode) &&
            Id_is_existing(g.Student_ID) &&
            courseCodeExists(g.courseCode) &&
            Valid_Midterm_grades(g.Midterm) &&
            Valid_FinalExam_grades(g.FinalExam) &&
            !grade_exist(g.Student_ID, g.courseCode)) {
            grades[gradeCount] = g;
            gradeCount++;
        }
    }
    read_from_file.close();
}

bool askYesNo(const char message[]) {
    char ans[4];
    do {
        cout << message;
        readline(ans, 4);
        if (strlen(ans) == 1) {
            ans[0] = upper_case_convert(ans[0]);
            if (ans[0] == 'Y') return true;
            if (ans[0] == 'N') return false;
        }
        cout << "  [ERROR] Please enter Y or N.\n\n";
    } while (true);
}
 
//   el goz2 el  8: STUDENT MANAGEMENT
 

// displaying students info
void display_Student_info(const student& s) {
    divider();
    cout << "  Student ID  : " << s.id << "\n";
    cout << "  Name        : " << s.name << "\n";
    cout << "  date_of_birth        : " << s.date_of_birth << "\n";
    cout << "  Gender      : " << s.gender << "\n";
    cout << "  Program     : " << s.program << "\n";
    cout << "  Level       : " << s.level << "\n";
    cout << "  GPA         : " << fixed << setprecision(2) << calculategpa(s.id) << "\n";
    cout << "  Phone       : " << s.phone_num << "\n";
    cout << "  National ID : " << s.national_id << "\n";
    divider();
}
//adding new students
void addNEWstudent() {
    if (studentCount >= StudentNum) {        //checking if array is full
        cout << "\n  [ERROR] Array is full! Cannot add more students.\n";
        pause(); return;
    }

    divider('=');
    cout << "              ADD NEW STUDENT\n";
    divider('=');
    cout << "  Fill in each field. Errors will ask you to re-enter that field only.\n\n";
    //adding the new student nfo 
    student s;
    Valid_stu_id(s.id);
    Valid_name(s.name);
    Valid_nat_id(s.national_id);
    addinggender(s.gender);
    real_dob(s.date_of_birth);
    addingphone(s.phone_num);
    addingProgram(s.program);
    addinglevel(s.level);
    s.GPA = 0.0f;

    students[studentCount] = s;
    studentCount++;

    cout << "\n  Student added successfully!\n";
    cout << "  Student ID: " << s.id << "\n";
    saveStudentsToFile();   // save el data 
    pause();
}
// searching for students
void searchStudent() {
    if (studentCount == 0) {
        cout << "\n  No students recorded yet.\n";
        pause();
        return;
    }
    divider('=');
    cout << "             SEARCH STUDENT\n";
    divider('=');
    cout << "  1. Search by student ID\n"
        << "  2. Search by student name\n"
        << "  3. Search by student national ID\n"
        << "  4. Search by student program\n"
        << "  5. Search by student level\n"
        << "  6. Back\n"
        << "  Choice: ";
    int choice = 0;
    if (!readnumber(choice)) {
    cout << "\n  [ERROR] Please enter a number.\n";
    pause();
    return;
}

    bool found = false;

    if (choice == 1) {
        char val[8];
        cout << " please enter your Student ID: ";
        readword(val, 8);
        toUpperArr(val);
        if (!valid_stud_format(val)) {
            cout << "\n  [ERROR] Invalid Student ID format.\n";
            pause();
            return;
        }
        for (int i = 0; i < studentCount; i++)
            if (strcmp(students[i].id, val) == 0)
            {
                display_Student_info(students[i]);
                found = true;
                break;
            }
    }
    else if (choice == 2) {
        char val[60];
        cout << "  please enter your name : ";
        readline(val, 60);
        if (strlen(val) == 0) {
            cout << "\n  [ERROR] Name cannot be empty.\n";
            pause();
            return;
        }
        for (int i = 0; i < studentCount; i++)
            if (strstr(students[i].name, val) != nullptr) {
                display_Student_info(students[i]);
                found = true;
            }
    }
    else if (choice == 3) {
        char val[15];
        cout << " please enter National ID: ";
        readword(val, 15);
        if (!Valid_natid_format(val)) {
            cout << "\n  [ERROR] Invalid National ID format.\n";
            pause();
            return;
        }
        for (int i = 0; i < studentCount; i++)
            if (strcmp(students[i].national_id, val) == 0) { display_Student_info(students[i]); found = true; break; }
    }
    else if (choice == 4) {
        cout << "  Program to search:\n"
            << "    1. CSE\n"
            << "    2. CCE\n"
            << "    3. MCTA\n"
            << "  Choice: ";
        int programchoice = 0; 
        if (!readnumber(programchoice)) {    // makes sure that the input is not a letter
            cout << "\n  [ERROR] Please enter a number.\n\n";
            pause();
            return;
                } 
    
        char prog[15] = "";
        if (programchoice == 1) strcpy(prog, "CSE");
        else if (programchoice == 2) strcpy(prog, "CCE");
        else if (programchoice == 3) strcpy(prog, "MCTA");
        if (strlen(prog) == 0) { cout << "\n  [ERROR] Invalid choice.\n"; }
        else {
            for (int i = 0; i < studentCount; i++)
                if (strcmp(students[i].program, prog) == 0) { display_Student_info(students[i]); found = true; }
        }
    }
    else if (choice == 5) {
        cout << "  Level to search:\n"
            << "    1. Level 1\n"
            << "    2. Level 2\n"
            << "    3. Level 3\n"
            << "    4. Level 4\n"
            << "  Choice: ";
        int level = 0;
        if (!readnumber(level)) {
            cout << "\n  [ERROR] Please enter a number.\n\n";
            pause();
            return;
        }
        char lvl_entered[12] = "";
        if (level == 1) strcpy(lvl_entered, "1");
        else if (level == 2) strcpy(lvl_entered, "2");
        else if (level == 3) strcpy(lvl_entered, "3");
        else if (level == 4) strcpy(lvl_entered, "4");
        if (strlen(lvl_entered) == 0)
        {
            cout << "\n  [ERROR] Invalid choice.\n";
        }
        else {
            for (int i = 0; i < studentCount; i++)
                if (strcmp(students[i].level, lvl_entered) == 0)
                {
                    display_Student_info(students[i]);
                    found = true;
                }
        }
    }
    else if (choice == 6) { return; }
    else { cout << "\n  [ERROR] Invalid choice.\n"; }

    if (!found) cout << "\n  [INFO] No matching student found.\n";
    pause();
}

void updateStudent() {
    if (studentCount == 0) {
        cout << "\n  [INFO] No students to update.\n";
        pause();
        return;
    }
    char id[8];
    cout << " please enter student ID to update: ";
    readword(id, 8);
    toUpperArr(id);
    if (!valid_stud_format(id)) {
        cout << "\n  [ERROR] Invalid Student ID format.\n";
        pause();
        return;
    }
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].id, id) == 0) {
            cout << "\n  Current record:\n";
            display_Student_info(students[i]);
            cout << "  (Leave a field blank / enter 0 to keep the current value)\n\n";

            // Program
            cout << " do you want to update your program? (1=Yes, 0=Keep): ";
            int up = 0;
            if (!readnumber(up)) {
                cout << "\n  [ERROR] Please enter 1 or 0.\n";
                pause();
                return;
            }
            if (up == 1) {
                addingProgram(students[i].program);
            }
            else if (up != 0) {
                cout << "\n  [ERROR] Please enter 1 or 0.\n";
                pause();
                return;
            }

            // Level
            cout << " do you want to update your level? (enter 1=Yes or 0=Keep): ";
            int ul = 0;
            if (!readnumber(ul)) {
                cout << "\n  [ERROR] Please enter 1 or 0.\n";
                pause();
                return;
            }
            if (ul == 1)
            {
                addinglevel(students[i].level);
            }
            else if (ul != 0) {
                cout << "\n  [ERROR] Please enter 1 or 0.\n";
                pause();
                return;
            }

            // Phone
            char phone[12] = "";
            cout << "  do you want to enter a new PhoneNO ( press enter to keep the old one): ";
            readline(phone, 12);
            if (strlen(phone) > 0) {
                while (!Valid_phonenum_format(phone)) {
                    cout << "  [ERROR] Phone must start with 01 and be 11 digits.\n  New Phone: ";
                    readline(phone, 12); //read a new phone number.

                    if (strlen(phone) == 0)
                        break;
                }
                if (strlen(phone) > 0)
                    strcpy(students[i].phone_num, phone);
            }

            // National ID
            char nat_id[15] = "";
            cout << "  please enter a new National ID ( press enter to keep old one ): ";
            readline(nat_id, 15);
            if (strlen(nat_id) > 0) {
                while (!Valid_natid_format(nat_id) ||
                    (strcmp(nat_id, students[i].national_id) != 0 && NatID_is_existing(nat_id))) {
                    if (!Valid_natid_format(nat_id))
                        cout << "  [ERROR] Must be 14 digits and not start with 0.\n";
                    else
                        cout << "  [ERROR] This National ID already exists.\n";
                    cout << "  New National ID: ";
                    readline(nat_id, 15); //read the new national id
                    if (strlen(nat_id) == 0)
                        break;
                }
                if (strlen(nat_id) > 0)
                    strcpy(students[i].national_id, nat_id);
            }

            cout << "\n  [SUCCESS] Student updated!\n";
            saveStudentsToFile();   // save el data 
            pause();
            return;
        }
    }
    cout << "\n  [ERROR] Student not found.\n";
    pause();
}

void deleteStudent() {
    if (studentCount == 0) {
        cout << "\n  [INFO] No students to delete.\n";
        pause();
        return;
    }
    char id[8];
    cout << " please enter Student ID to delete: ";
    readword(id, 8);
    toUpperArr(id);
    if (!valid_stud_format(id)) {
        cout << "\n  [ERROR] Invalid Student ID format.\n";
        pause();
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].id, id) == 0) {
            cout << "\n  Student found:\n";
            display_Student_info(students[i]);
            if (!askYesNo("  Are you sure you want to delete this student? (Y/N): "))//works if user says no
            {
                cout << "\n  [INFO] Delete cancelled.\n";
                pause();
                return;
            }
            char name[61];
            strcpy(name, students[i].name);

            // Shifting left to empty and delet
            for (int j = i; j < studentCount - 1; j++)
                students[j] = students[j + 1];
            studentCount--;

            // Removing el related grades
            for (int j = 0; j < gradeCount; j++) {
                if (strcmp(grades[j].Student_ID, id) == 0) {
                    for (int k = j; k < gradeCount - 1; k++)
                        grades[k] = grades[k + 1];
                    gradeCount--; j--;
                }
            }
            cout << "\n  [SUCCESS] Student '" << name << "' and their grades deleted.\n";
            saveStudentsToFile();   // save el data 
            saveGradesToFile();
            pause();
            return;
        }
    }
    cout << "\n  [ERROR] Student not found.\n";
    pause();
}

void listStudents() {
    if (studentCount == 0) {
        cout << "\n  [INFO] No students to list.\n"; pause();
        return;
    }

    cout << "  Sort by:  1. ID   2. Name   3. GPA (highest first)   4. Back  Choice: ";
    int choice = 0;
    if (!readnumber(choice) || choice < 1 || choice > 4) // bat2aked en el choice rakam we within el range
    {
        cout << "\n  [ERROR] Invalid sort choice.\n";
        pause();
        return;
    }
    if (choice == 4)
        return;

    
    student temp[StudentNum];
    for (int i = 0; i < studentCount; i++)
        temp[i] = students[i];//ba5od copy lel saftey 3ashan mafeesh 7aga tetghayar

    if (choice == 1) {   // Bubble sort by el ID
        for (int i = 0; i < studentCount - 1; i++)
            for (int j = 0; j < studentCount - i - 1; j++)
                if (strcmp(temp[j].id, temp[j + 1].id) > 0) {
                    student t = temp[j];
                    temp[j] = temp[j + 1];
                    temp[j + 1] = t;
                }
    }
    else if (choice == 2) {   // Bubble sort by el Name
        for (int i = 0; i < studentCount - 1; i++)
            for (int j = 0; j < studentCount - i - 1; j++)
                if (strcmp(temp[j].name, temp[j + 1].name) > 0) {
                    student t = temp[j];
                    temp[j] = temp[j + 1];
                    temp[j + 1] = t;
                }
    }
    else if (choice == 3) {   // Sort by el GPA (Highest to Lowest)
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {
            if (calculategpa(temp[j].id) < calculategpa(temp[j + 1].id)) {
                student t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }
}

    divider('=', 105);
    cout << left
        << setw(10) << "ID"
        << setw(18) << "Name"
        << setw(20) << "Date Of Birth"
        << setw(8) << "Gender"
        << setw(15) << "Program"
        << setw(12) << "Level"
        << setw(13) << "Phone"
        <<setw(10) << "GPA"
        << "\n";
    divider('=', 105);
    for (int i = 0; i < studentCount; i++) { //batba3 el list
        cout << left
            << setw(10) << temp[i].id
            << setw(18) << temp[i].name
            << setw(20) << temp[i].date_of_birth
            << setw(8) << temp[i].gender
            << setw(15) << temp[i].program
            << setw(12) << temp[i].level
            << setw(13) << temp[i].phone_num
            << setw(10) << calculategpa(temp[i].id)
            << "\n";
    }
    divider('=', 105);
    cout << "  Total: " << studentCount << " students\n";
    pause();
}
 
//   el goz2 el  9: COURSE MANAGEMENT
 
void DisplayingTheCourses(const course& c) {
    divider();
    cout << "  Code         : " << c.Code << "\n";
    cout << "  Name         : " << c.Course_Title << "\n";
    cout << "  Credit Hours : " << c.CreditHours << "\n";
    divider();
}

void course_addition() {
    if (courseCount >= CourseNum)//bat2aked en fe mesa7a
     {
        cout << "\n  [ERROR] Array is full! Cannot add more courses.\n";
        pause(); return;
    }

    divider('=');
    cout << "              ADD NEW COURSE\n";
    divider('=');
    cout << "  Fill in each field. Errors will ask you to re-enter .\n\n";

    course c;
    addingcoursecode(c.Code);
    addingcoursename(c.Course_Title);
    c.CreditHours = addingcredithours(); 

    courses[courseCount] = c;
    courseCount++;

    cout << "\n  [SUCCESS] Course added! ("
        << courseCount << " / " << CourseNum << " used)\n";
    saveCoursesToFile();
    pause();
}

void CourseViwer() {
    if (courseCount == 0) {
        cout << "\n  [INFO] No courses recorded yet.\n"; pause(); return;
    }
    divider('=');
    cout << left
        << setw(10) << "Code"
        << setw(30) << "Name"
        << setw(8) << "Credits"
        << "\n";
    divider('=');
    for (int i = 0; i < courseCount; i++) {
        cout << left
            << setw(10) << courses[i].Code
            << setw(30) << courses[i].Course_Title
            << setw(8) << courses[i].CreditHours
            << "\n";
    }
    divider('=');
    cout << "  Total: " << courseCount << " courses\n";
    pause();
}

void CourseUpdating() {
    if (courseCount == 0) {
        cout << "\n  [INFO] No courses to update.\n";
        pause();
        return;
    }
    char code[7];
    cout << " please enter Course Code to update: ";
    readword(code, 7);
    toUpperArr(code);
    if (!Valid_coursecode_format(code)) {
        cout << "\n  [ERROR] Invalid Course Code format.\n";
        pause();
        return;
    }

    for (int i = 0; i < courseCount; i++) {
        if (strcmp(courses[i].Code, code) == 0) {
            cout << "\n  Current record:\n";
            DisplayingTheCourses(courses[i]);


            char name[30] = "";
            cout << "  New Name (Enter to keep): ";
            readline(name, 30);
            if (strlen(name) > 0) {
                while (strlen(name) == 0) {
                    cout << "  [ERROR] Course name cannot be empty.\n  New Name: ";
                    readline(name, 30); //read new course name
                    if (strlen(name) == 0) break;
                }
                if (strlen(name) > 0) strcpy(courses[i].Course_Title, name);
            }


            cout << "  New Credit Hours 1-4 (0 to keep): ";
            int cr = 0;
            if (!readnumber(cr)) {
                cout << "\n  [ERROR] Please enter a number.\n";
                pause();
                return;
            }
            if (cr != 0) {
                while (!Valid_Credit_Hours(cr)) {
                    cout << "  [ERROR] Must be 1-4.\n  New Credit Hours: ";
                    if (!readnumber(cr)) {
                        cout << "  [ERROR] Please enter a number.\n";
                        continue;
                    }
                    if (cr == 0) break;
                }
                if (cr != 0) courses[i].CreditHours = cr;
            }

            cout << "\n  [SUCCESS] Course updated!\n";
            updategpa();
            saveCoursesToFile();
            saveStudentsToFile();
            pause(); return;
        }
    }
    cout << "\n  [ERROR] Course not found.\n";
    pause();
}

void corseremoval() {
    if (courseCount == 0) {
        cout << "\n  [INFO] No courses to delete.\n"; pause();
        return;
    }
    char code[7];
    cout << "  Enter Course Code to delete: ";
    readword(code, 7);
    toUpperArr(code);
    if (!Valid_coursecode_format(code)) {
        cout << "\n  [ERROR] Invalid Course Code format.\n";
        pause();
        return;
    }

    for (int i = 0; i < courseCount; i++) {
        if (strcmp(courses[i].Code, code) == 0) {
            cout << "\n  Course found:\n";
            DisplayingTheCourses(courses[i]);
            if (!askYesNo("  Are you sure you want to delete this course? (Y/N): ")) {
                cout << "\n  [INFO] Delete cancelled.\n";
                pause();
                return;
            }
            char name[60];
            strcpy(name, courses[i].Course_Title);

            for (int j = i; j < courseCount - 1; j++)
                courses[j] = courses[j + 1];
            courseCount--;


            for (int j = 0; j < gradeCount; j++) {
                if (strcmp(grades[j].courseCode, code) == 0) {
                    for (int k = j; k < gradeCount - 1; k++)
                        grades[k] = grades[k + 1];
                    gradeCount--; j--;
                }
            }
            cout << "\n  [SUCCESS] Course '" << name << "' deleted.\n";
            updategpa();
            saveCoursesToFile();
            saveGradesToFile();
            saveStudentsToFile();
            pause(); return;
        }
    }
    cout << "\n  [ERROR] Course not found.\n";
    pause();
}
 
//   el goz2  10: GRADE MANAGEMENT
 

void enterGrade() {
    if (studentCount == 0)
    {
        cout << "\n  [INFO] No students yet.\n"; pause(); return;
    }
    if (courseCount == 0)
    {
        cout << "\n  [INFO] No courses yet.\n";  pause(); return;
    }
    if (gradeCount >= GradeTotal)
    {
        cout << "\n  [ERROR] Grades array full!\n"; pause(); return;
    }

    divider('=');
    cout << "            ENTER GRADE\n";
    divider('=');

    char stu_id[8];
    do {
        cout << "  Student ID: ";
        readword(stu_id, 8); toUpperArr(stu_id);
        if (!valid_stud_format(stu_id))
            cout << "  [ERROR] Invalid Student ID format.\n\n";
        else if (!Id_is_existing(stu_id))
            cout << "  [ERROR] Student not found. Check the ID and try again.\n\n";
        else break;
    } while (true);

    char Course_Code[7];
    do {
        cout << "  Course Code: ";
        readword(Course_Code, 7); toUpperArr(Course_Code);
        if (!Valid_coursecode_format(Course_Code))
            cout << "  [ERROR] Invalid Course Code format.\n\n";
        else if (!courseCodeExists(Course_Code))
            cout << "  [ERROR] Course not found. Check the code and try again.\n\n";
        else break;
    } while (true);

    // Duplicate check
    if (grade_exist(stu_id, Course_Code)) {
        cout << "\n  [ERROR] A grade already exists for this student in this course.\n"
            << "          Use 'Update Grade' to change it.\n";
        pause(); return;
    }

    Grades g;
    strcpy(g.Student_ID, stu_id);
    strcpy(g.courseCode, Course_Code);
    g.Midterm = submitingMidtermgrade();
    g.FinalExam = submitingfinalgrade();
    g.total = g.Midterm + g.FinalExam;
    grade_to_letter(g.total, g.grade_letter);

    grades[gradeCount] = g;
    gradeCount++;

    cout << "\n  Total: " << g.total << "/100\n";
    cout << "  Letter Grade: " << g.grade_letter << "\n";
    cout << "  Grade recorded successfully!\n";
    updategpa(stu_id);
    saveGradesToFile();
    saveStudentsToFile();
    pause();
}

void updateGrade() {
    if (gradeCount == 0) {
        cout << "\n  [INFO] No grades recorded yet.\n"; pause(); return;
    }

    char stu_id[8], Course_Code[7];
    cout << "Enter Student ID: ";
    readword(stu_id, 8); toUpperArr(stu_id);
    if (!valid_stud_format(stu_id) || !Id_is_existing(stu_id)) {
        cout << "\n  [ERROR] Student not found or invalid ID format.\n";
        pause();
        return;
    }
    cout << "Enter Course Code: ";
    readword(Course_Code, 7); toUpperArr(Course_Code);
    if (!Valid_coursecode_format(Course_Code) || !courseCodeExists(Course_Code)) {
        cout << "\n  [ERROR] Course not found or invalid code format.\n";
        pause();
        return;
    }

    for (int i = 0; i < gradeCount; i++) {
        if (strcmp(grades[i].Student_ID, stu_id) == 0 &&
            strcmp(grades[i].courseCode, Course_Code) == 0) {

            cout << "\n  Current  ->  Midterm: " << grades[i].Midterm
                << "  |  Final: " << grades[i].FinalExam
                << "  |  Total: " << grades[i].total
                << "  |  Grade: " << grades[i].grade_letter << "\n\n";

            grades[i].Midterm = submitingMidtermgrade();
            grades[i].FinalExam = submitingfinalgrade();
            grades[i].total = grades[i].Midterm + grades[i].FinalExam;
            grade_to_letter(grades[i].total, grades[i].grade_letter);

            cout << "\n  [SUCCESS] Grade updated!  New Total: " << grades[i].total
                << "  |  Grade: " << grades[i].grade_letter << "\n";
            updategpa(stu_id);
            saveGradesToFile();
            saveStudentsToFile();
            pause(); return;
        }
    }
    cout << "\n  [ERROR] No grade record found for that student + course.\n";
    pause();
}

void viewStudentGrades() {
    if (studentCount == 0) {
        cout << "\n  [INFO] No students recorded yet.\n"; pause(); return;
    }
    char stu_id[8];
    cout << "  Enter Student ID: ";
    readword(stu_id, 8); toUpperArr(stu_id);
    if (!valid_stud_format(stu_id)) {
        cout << "\n  [ERROR] Invalid Student ID format.\n"; pause(); return;
    }

    char stu_name[61] = "";
    for (int i = 0; i < studentCount; i++)
        if (strcmp(students[i].id, stu_id) == 0) { strcpy(stu_name, students[i].name); break; }
    if (strlen(stu_name) == 0) {
        cout << "\n  [ERROR] Student not found.\n"; pause(); return;
    }

    bool found = false;
    divider('=');
    cout << "  Grades for: " << stu_name << "  (ID: " << stu_id << ")\n";
    divider('=');
    cout << left
        << setw(10) << "Code"
        << setw(25) << "Course"
        << setw(10) << "Midterm"
        << setw(8) << "Final"
        << setw(8) << "Total"
        << setw(8) << "Grade"
        << "\n";
    divider('-');
    for (int i = 0; i < gradeCount; i++) {
        if (strcmp(grades[i].Student_ID, stu_id) == 0) {
            char cname[60] = "Unknown";
            for (int j = 0; j < courseCount; j++)
                if (strcmp(courses[j].Code, grades[i].courseCode) == 0) {
                    strcpy(cname, courses[j].Course_Title); break;
                }
            cout << left
                << setw(10) << grades[i].courseCode
                << setw(25) << cname
                << setw(10) << grades[i].Midterm
                << setw(8) << grades[i].FinalExam
                << setw(8) << grades[i].total
                << setw(8) << grades[i].grade_letter
                << "\n";
            found = true;
        }
    }
    if (!found) cout << "  No grades found for this student.\n";
    else        divider('=');
    pause();
}

void calculateGPA() {
    if (studentCount == 0) {
        cout << "\n  [INFO] No students recorded yet.\n"; pause(); return;
    }
    char stu_id[8];
    cout << "  Enter Student ID: ";
    readword(stu_id, 8); toUpperArr(stu_id);

    if (!valid_stud_format(stu_id) || !Id_is_existing(stu_id)) {
        cout << "\n  [ERROR] Student not found.\n"; pause(); return;
    }

    float totalWeighted = 0;
    int   totalCredits = 0;
    int   count = 0;

    for (int i = 0; i < gradeCount; i++) {
        if (strcmp(grades[i].Student_ID, stu_id) == 0) {
            for (int j = 0; j < courseCount; j++) {
                if (strcmp(courses[j].Code, grades[i].courseCode) == 0) {
                    totalWeighted += gradepoints(grades[i].grade_letter) * courses[j].CreditHours;
                    totalCredits += courses[j].CreditHours;
                    count++;
                    break;
                }
            }
        }
    }

    if (count == 0) {
        cout << "\n  [INFO] No graded courses for this student.\n"; pause(); return;
    }

    float gpa = totalWeighted / totalCredits;
    cout << fixed << setprecision(2);
    divider('=');
    cout << "  GPA for Student ID: " << stu_id << "\n";
    divider('-');
    cout << "  Courses Taken     : " << count << "\n";
    cout << "  Total Credits     : " << totalCredits << "\n";
    cout << "  GPA               : " << gpa << " / 4.00\n";
    cout << "  Academic Standing : ";
    if (gpa >= 3.7) cout << "Excellent\n";
    else if (gpa >= 3.0) cout << "Very Good\n";
    else if (gpa >= 2.0) cout << "Good\n";
    else if (gpa >= 1.0) cout << "Pass\n";
    else                 cout << "Fail\n";
    divider('=');
    pause();
}

void generateTranscript() {
    if (studentCount == 0) {
        cout << "\n  [INFO] No students.\n"; pause(); return;
    }
    char stu_id[8];
    cout << "  Enter Student ID: ";
    readword(stu_id, 8); toUpperArr(stu_id);
    if (!valid_stud_format(stu_id)) {
        cout << "\n  [ERROR] Invalid Student ID format.\n"; pause(); return;
    }

    // Find the student index 
    int stu_idx = -1;
    for (int i = 0; i < studentCount; i++)
        if (strcmp(students[i].id, stu_id) == 0) { stu_idx = i; break; }
    if (stu_idx == -1) { cout << "\n  [ERROR] Student not found.\n"; pause(); return; }

    float totalWeighted = 0;
    int   totalCredits = 0;
    bool  grades_found = false;

    divider('=', 75);
    cout << right << setw(45) << "STUDENT TRANSCRIPT" << left << "\n";
    divider('=', 75);
    cout << "  Student ID: " << students[stu_idx].id << "\n"
        << "  Name: " << students[stu_idx].name << "\n"
        << "  Program: " << students[stu_idx].program << " | Level: " << students[stu_idx].level << "\n";
    divider('-', 75);
    cout << left
        << setw(10) << "Course"
        << setw(28) << "Title"
        << setw(9) << "Credits"
        << setw(8) << "Grade"
        << setw(6) << "Pts"
        << "\n";
    divider('-', 75);

    for (int i = 0; i < gradeCount; i++) {
        if (strcmp(grades[i].Student_ID, stu_id) == 0) {
            for (int j = 0; j < courseCount; j++) {
                if (strcmp(courses[j].Code, grades[i].courseCode) == 0) {
                    cout << left
                        << setw(10) << courses[j].Code
                        << setw(28) << courses[j].Course_Title
                        << setw(9) << courses[j].CreditHours
                        << setw(8) << grades[i].grade_letter
                        << setw(6) << fixed << setprecision(1) << gradepoints(grades[i].grade_letter)
                        << "\n";
                    totalWeighted += gradepoints(grades[i].grade_letter) * courses[j].CreditHours;
                    totalCredits += courses[j].CreditHours;
                    grades_found = true;
                    break;
                }
            }
        }
    }

    divider('-', 75);
    if (grades_found) {
        cout << fixed << setprecision(2);
        cout << "  Total Credit Hours : " << totalCredits << "\n";
        cout << "  Cumulative GPA     : " << (totalWeighted / totalCredits) << " / 4.00\n";
    }
    else {
        cout << "  No grades recorded.\n";
    }
    divider('=', 75);
    pause();
}

//   el goz2 el  11: MENUS

void studentMenu() {
    int ch = -1;
    do {
        divider('=');
        cout << "         STUDENT MANAGEMENT\n";
        divider('=');
        cout << "  1. Add Student\n"
            << "  2. Search Student\n"
            << "  3. Update Student\n"
            << "  4. Delete Student\n"
            << "  5. List All Students\n"
            << "  6. Back to Main Menu\n";
        divider('=');
        cout << "  Choice: "; 
        if (!readnumber(ch)) {    // makes sure that the input is not a letter
            cout << "\n  [ERROR] Please enter a number.\n\n";
            continue;
                }
        switch (ch) {
        case 1: addNEWstudent();    break;
        case 2: searchStudent(); break;
        case 3: updateStudent(); break;
        case 4: deleteStudent(); break;
        case 5: listStudents();  break;
        case 6: break;
        case 0: break;
        default: cout << "\n  [ERROR] Invalid choice.\n\n"; break;
        }
    } while (ch != 0 && ch != 6);
}

void courseMenu() {
    int ch = -1;
    do {
        divider('=');
        cout << "         COURSE MANAGEMENT\n";
        divider('=');
        cout << "  1. Add Course\n"
            << "  2. View All Courses\n"
            << "  3. Update Course\n"
            << "  4. Delete Course\n"
            << "  5. Back to Main Menu\n";
        divider('=');
        cout << "  Choice: "; 
         if (!readnumber(ch)) {    // makes sure that the input is not a letter
            cout << "\n  [ERROR] Please enter a number.\n\n";
            continue;
                }
        switch (ch) {
        case 1: course_addition();    break;
        case 2: CourseViwer();  break;
        case 3: CourseUpdating(); break;
        case 4: corseremoval(); break;
        case 5: break;
        case 0: break;
        default: cout << "\n  [ERROR] Invalid choice.\n\n"; break;
        }
    } while (ch != 0 && ch != 5);
}

void gradeMenu() {
    int ch = -1;
    do {
        divider('=');
        cout << "         GRADES MANAGEMENT\n";
        divider('=');
        cout << "  1. Enter Grade\n"
            << "  2. Update Grade\n"
            << "  3. View Student Grades\n"
            << "  4. Calculate GPA\n"
            << "  5. Generate Transcript\n"
            << "  6. Back to Main Menu\n";
        divider('=');
        cout << "  Choice: ";
         if (!readnumber(ch)) {    // makes sure that the input is not a letter
            cout << "\n  [ERROR] Please enter a number.\n\n";
            continue;
                }
        switch (ch) {
        case 1: enterGrade();         break;
        case 2: updateGrade();        break;
        case 3: viewStudentGrades();  break;
        case 4: calculateGPA();       break;
        case 5: generateTranscript(); break;
        case 6: break;
        case 0: break;
        default: cout << "\n  [ERROR] Invalid choice.\n\n"; break;
        }
    } while (ch != 0 && ch != 6);
}

void mainMenu() {
    int ch = -1;
    do {
        divider('*');
        cout << "      STUDENT INFORMATION SYSTEM (SIS)\n";
        divider('*');
        cout << "  1. Student Management\n"
            << "  2. Course Management\n"
            << "  3. Grades Management\n"
            << "  4. Exit\n";
        divider('*');
        cout << "  Choice: ";
         if (!readnumber(ch)) {    // makes sure that the input is not a letter
            cout << "\n  [ERROR] Please enter a number.\n\n";
            continue;
                }
        switch (ch) {
        case 1: studentMenu(); break;
        case 2: courseMenu();  break;
        case 3: gradeMenu();   break;
        case 4:
            cout << "\n  Goodbye!\n\n";
            break;
        case 0:
            cout << "\n  Goodbye!\n\n";
            break;
        default: cout << "\n  [ERROR] Invalid choice (1-4).\n\n"; break;
        }
    } while (ch != 0 && ch != 4);
}

int main() {
    cout << "\n";
    divider('*');
    cout << "  Welcome to the Student Information System!\n";
    divider('*');
    cout << "\n";
    loadStudentsFromFile();  // htl3 el data mn el file 
    loadCoursesFromFile();
    loadGradesFromFile();
    updategpa();
    mainMenu();
    return 0;
}
