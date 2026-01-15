// Finanace Manager Family and Orgnization Budget - Fynance
#include <iostream>
#include <fstream>
#include <windows.h>
#include <conio.h>
#include <string.h>
using namespace std;
const int activityTotalCategories = 50;
// Indiv DB
const int indivTotalRecords = 100;
string indivEmail[indivTotalRecords];
string indivPassword[indivTotalRecords];
string indivUserName[indivTotalRecords];
string indivGender[indivTotalRecords];
string indivPhone[indivTotalRecords];
string indivDOB[indivTotalRecords];
string indivAge[indivTotalRecords];
string indivCategories[indivTotalRecords][activityTotalCategories];
int indivCategoriesIdx[indivTotalRecords];

string indivFamilyName[indivTotalRecords];
bool indivRole[indivTotalRecords];
int indivRecordIdx = 0;

// family DB
const int familyTotalRecords = 50;
string familyName[familyTotalRecords];
// int familyNoOfMembers[familyTotalRecords]; // Not now ---- we can cover it also by writing long quires to check all availavle members of a family
string familyEmail[familyTotalRecords];
// string familyAddress[familyTotalRecords];
string familyPhone[familyTotalRecords];
int familyRecordIdx = 0;

// Activity or History DB
// const int activityTotalCategories = 50;

const int activityTotalRecords = 100;
string activityAccountUserName[activityTotalRecords];
string activityUserName[activityTotalRecords];
bool activityType[activityTotalRecords]; // Income(1)  ya Expense(0)
string activityCategory[activityTotalRecords];
string activityTitle[activityTotalRecords];
int activityAmount[activityTotalRecords];
bool activityStatus[activityTotalRecords]; // Paid(1)  OR unpaid(0)
string activityPaymentDate[activityTotalRecords];
int activityIdx = 0;

// Database Operations
bool uniqueInDBArray(string array[], int arraySize, string value);
string writeDB(string inputValue[], int noOfVales, int DBNumber);
bool loadLoginindivFamilyUserData(int recordIdx);
// File Handling
void loadData();
void saveData();
bool getFields(string input, int noOfFields, string allFields[]);

// Current User
int currentUserIdx = -1;
int currentUserfamilyIdx = -1;
string currentUserUserName;
string currentUserEmail;
string currentUserGender;
string currentUserPhone;
string currentUserPassword;
string currentUserDOB;
string currentUserFamilyName = "";

// end

// Queries
int getUserBalance(string Username);
// end

void printheader(int x, int y);
void mazeonxy(char chBorder, char chFill, int xlen, int ylen, int originX, int originY);
void stylishmazeonxy(char chBorderHor, char chBorderVer, char chFill, int xlen, int ylen, int originX, int originY);
void stylishmazeonxy(char chBorderTop, char chBorderDown, char chBorderLeft, char chBorderRight, char chFill, int xlen, int ylen, int originX, int originY);
void horLine(char ch, int startX, int endx, int y);
void gotoxy(int x, int y);
void loadingAnimation(int x, int y);
void printXChars(char ch, int noOfTimes);

int selectOption(string option[], int optionxy[][2], int noOfOptions, string selectedOptionMark);
void printOptions(string option[], int optionxy[][2], string selectedOptionMark, int noOfOptions, int selectedOption[]);
string selectOptionWithUpExit(string option[], int optionxy[][2], int noOfOptions, string selectedOptionMark);
void printTabOptions(string option[], int optionxy[][2], int noOfOptions, int selectedOption[]);
void selectNext(int selectedOption[], int &noOfOptions);
void selectPrevious(int selectedOption[], int &noOfOptions);

int getInput(string label[], int labelxy[][2], int inputCursorxy[][2], string inputValue[], bool requiredLabel[], bool locked[], int validityRuleNo[], int formMsgXY[2], int noOfLabels, string selectedLabelMark, int DBNo);
void printInputs(string label[], int labelxy[][2], int inputCursorxy[][2], string inputValue[], bool requiredLabel[], string selectedLabelMark, int noOfLabelss, int selectedLabel[]);
int findIdxWhoseValueIs(int intArray[], int arraySize, int checkValue);
int findIdxWhoseValueIs(string intArray[], int arraySize, string checkValue); // Over

string checkValidity(string inputString, int validityRuleNo);
bool isDate(string inputString);
bool isValidDate(string inputString);
int containsHowManyX(string inputString, char checkChar);
bool containsCharRange(string inputValue, char allowedRange[][2], int noOfRanges);

int pow(int num, int pow);
string getchline(int x, int y);
string removeLastChar(string str);
int strToNum(string inputString);
int strLength(string str);
// int stringArrayLength(string array[]);

// Pages
int selectOptionMainPage();
int chooseIndivAccount();
// void loginedApp(int recordNo); Work later

int selectOptionSignUpPage();

bool indivNewAccountPageInputHover();
bool indivNewFamilyAccountPage(string familyName, string familyRole);

bool familyNewAccountPage();
bool OrgNewAccountPage();

// LoginedApp Pages
string profileTabPage();
bool profileTabTasks(string selectedOpNo);

string chatsTabPage();
bool chatsTabTasks(string selectedOpNo);

string financeTabPage();
bool financeTabTasks(string selectedOpNo);
int selectCategoryOfUserPage();

string familyTabPage();
bool familyTabTasks(string selectedOpNo);

string manageTabPage();
bool manageTabTasks(string selectedOpNo);

string settingTabPage();
bool settingTabTasks(string selectedOpNo);

void setColor(int fore, int back)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (fore * 16) + back); //
}
int AppTaskOptionsX = 7;
int AppTaskOptionsY = 10;
int responseX = 105; // Declared for temporary response checking % debuggung at far right side
int responseY = 0;   // Declared for temporary response checking % debuggung at far right side
int Msgx = 41;
int Msgy = 25;
int previousInputValueLength; // Used to print that no OF spaces in funtion
bool userLogin = false;
bool familyLogin = false;
string CurrencyUnit = "Rs.";

int main()
{

    // indivEmail[0] = "qasim@gmail.com";
    // indivUserName[0] = "Qasim";
    // indivGender[0] = "male";
    // indivPassword[0] = "qasim123";
    // indivPhone[0] = "03348081462";
    // indivAge[0] = "19";
    // indivFamilyName[0] = "Sufi";
    // indivRecordIdx++;

    // /*string*/ activityAccountUserName[activityIdx] = indivUserName[0];
    // /*string*/ activityUserName[activityIdx] = indivUserName[0];
    // /*Bool  */ activityType[activityIdx] = 1; // Income(1)  ya Expense(0)
    // /*Number*/ activityCategory[activityIdx] = "";
    // /*string*/ activityTitle[activityIdx] = "Salary";
    // /*Number*/ activityAmount[activityIdx] = 23000;
    // /*bool  */ activityStatus[activityIdx] = 1; // Paid(1)  OR unpaid(0)
    // /*string*/ activityPaymentDate[activityIdx] = "23/10/2024";
    // activityIdx++;

    // /*string*/ activityAccountUserName[activityIdx] = indivUserName[0];
    // /*string*/ activityUserName[activityIdx] = indivUserName[0];
    // /*Bool  */ activityType[activityIdx] = 1; // Income(1)  ya Expense(0)
    // /*Number*/ activityCategory[activityIdx] = "";
    // /*string*/ activityTitle[activityIdx] = "Pay";
    // /*Number*/ activityAmount[activityIdx] = strToNum("15000");
    // /*bool  */ activityStatus[activityIdx] = 1; // Paid(1)  OR unpaid(0)
    // /*string*/ activityPaymentDate[activityIdx] = "13/10/2024";
    // activityIdx++;

    // for (int i = 0; i < indivTotalRecords; i++)
    // {
    //     indivCategories[i][0] = "Living";
    //     indivCategories[i][1] = "Education";
    //     indivCategories[i][2] = "Transport";
    //     indivCategoriesIdx[i] = 3;
    // }
    loadData();

    system("mode con: cols=120 lines=52");
    system("cls");
    setColor(0, 2);
    stylishmazeonxy(205, 205, 186, 186, ' ', 100, 30, 0, 10);
    printheader(20, 1);
    // stylishmazeonxy(221, 219, ' ', 30, 12, 35, 20); // draw new smaller maze
    mazeonxy('#', ' ', 50, 20, 25, 15);

    loadingAnimation(25 + 25, 23);

    while (true) // Program main Loop
    {
        system("cls");

        setColor(0, 2);
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        stylishmazeonxy(205, 205, 186, 186, ' ', 100, 30, 0, 10);
        printheader(20, 1);
        stylishmazeonxy(221, 219, ' ', 30, 12, 35, 14); // draw new smaller maze
        gotoxy(30 + 20 - (8), 16);
        cout << "*Choose Option*";
        int op = selectOptionMainPage();

        gotoxy(responseX, responseY + 35);
        if (op == 3) // Exit
        {
            cout << "Exit selected";
            Sleep(100);
            return 0;
        }
        else if (op == 2) // SignUp
        {
            cout << "Sign Up selected";
            while (true)
            {
                mazeonxy(' ', ' ', 50, 20, 25, 10); // Erase Previous maze
                mazeonxy('#', ' ', 30, 16, 35, 14); // draw new smaller maze
                saveData();
                int op = selectOptionSignUpPage();
                saveData();
                gotoxy(responseX, responseY + 36);
                if (op == 1)
                {
                    cout << "Individual Selected";

                    mazeonxy(' ', ' ', 30, 12, 35, 14);
                    mazeonxy('#', ' ', 50, 20, 25, 10);
                    gotoxy(25 + 25 - (18 / 2), 12);
                    cout << "Create New Account";

                    indivNewAccountPageInputHover();
                }
                else if (op == 2)
                {
                    cout << "Family selected";

                    mazeonxy(' ', ' ', 30, 12, 35, 14);
                    mazeonxy('#', ' ', 50, 20, 25, 10);
                    gotoxy(25 + 25 - (18 / 2), 12);
                    cout << "Create Family Account";
                    bool familyFormResponse = familyNewAccountPage();
                    if (familyFormResponse == 1)
                    {

                        mazeonxy(' ', ' ', 30, 12, 35, 14);
                        mazeonxy('#', ' ', 50, 24, 25, 10);
                        gotoxy(25 + 25 - (18 / 2), 12);
                        cout << "Family Admin Details";

                        bool indivFormResponse = indivNewFamilyAccountPage(familyName[familyRecordIdx - 1], "Y");
                        if (indivFormResponse != 1)
                        {
                            familyRecordIdx--;
                        }
                        else if (indivFormResponse == 1)
                        {
                            int op = 1;
                            while (op == 1)
                            {
                                mazeonxy(' ', ' ', 50, 20, 25, 10);
                                stylishmazeonxy(221, 219, ' ', 30, 12, 35, 14); // draw new smaller maze
                                gotoxy(30 + 20 - (8), 16);
                                cout << "*Choose Option*";
                                int noOfOption = 2;
                                string loginOptions[noOfOption] = {"Add a Family Member", "Go to Main"};
                                int loginOptionsxy[noOfOption][2] = {{41, 18},
                                                                     {41, 20}}; // row by column

                                op = selectOption(loginOptions, loginOptionsxy, noOfOption, "->");
                                if (op == 1)
                                {

                                    mazeonxy(' ', ' ', 30, 12, 35, 14);
                                    mazeonxy('#', ' ', 50, 24, 25, 10);
                                    gotoxy(25 + 25 - (18 / 2), 12);
                                    cout << "Member Details";
                                    bool indivFormResponse = indivNewFamilyAccountPage(familyName[familyRecordIdx - 1], "N");
                                }
                            }
                        }
                    }
                }
                else if (op == 3)
                {
                    cout << "Org. selected";
                    OrgNewAccountPage();
                }
                else if (op == 4)
                {
                    cout << "Back selected";
                    Sleep(100);
                    break;
                }
            }
        }
        else if (op == 1) // Login App
        {
            cout << "Login Selected";

            int recordIdx = chooseIndivAccount(); // This is temporary
            gotoxy(responseX, responseY + 40);
            cout << "U.no:" << recordIdx;

            // Password start
            system("cls");

            stylishmazeonxy(221, 219, ' ', 30, 6, 35, 14); // draw new smaller maze
            gotoxy(37, 14 + 2);
            cout << "Password: ";
            gotoxy(47, 14 + 2);
            string password; // = getchline(40,18);
            cin >> password;
            // Password end
            int previousPasswordLen = strLength(password);
            while (password != indivPassword[recordIdx])
            {
                setColor(0, 4);
                gotoxy(41, 14 + 3);
                cout << "Incorrect Password!";
                setColor(0, 2);
                gotoxy(37, 14 + 2);
                cout << "Password: ";
                printXChars(' ', previousPasswordLen);
                gotoxy(37 + 10, 14 + 2);
                cin >> password;
                previousPasswordLen = strLength(password);
            }

            if (password == indivPassword[recordIdx])
            {
                userLogin = true;
                if (strLength(currentUserFamilyName) == 0)
                    familyLogin = false;
                else
                    familyLogin = true;
                loadLoginindivFamilyUserData(recordIdx);
            }

            // Start of code-------------------------------------------------------------------------------------------------------------------------------
            if (userLogin == true)
            {
                mazeonxy(' ', ' ', 100, 40, 0, 0);
                int noOfOptions;
                int profileOpNo, chatsOpNo, financeOpNo, familyOpNo, manageOpNo, settingOpNo;
                if (familyLogin == false)
                    noOfOptions = 5;

                if (familyLogin == true)
                    noOfOptions = 6;

                string option[noOfOptions];
                int optionxy[noOfOptions][2];
                if (noOfOptions == 5)
                {
                    int xStart = 30;
                    profileOpNo = 1, chatsOpNo = 2, financeOpNo = 3, familyOpNo = -1, manageOpNo = 4, settingOpNo = 5;
                    string tempOption[noOfOptions] = {"Profile", "Chats", "Finance", "Manage", "Setting"}; // space : 4
                    int TempOptionxy[noOfOptions][2] = {{xStart + 1, 1},
                                                        {xStart + 11, 1},
                                                        {xStart + 21, 1},
                                                        {xStart + 34, 1},
                                                        {xStart + 45, 1}}; // row by column
                    for (int i = 0; i < noOfOptions; i++)
                    {
                        option[i] = tempOption[i];
                        optionxy[i][0] = TempOptionxy[i][0];
                        optionxy[i][1] = TempOptionxy[i][1];
                    }
                }
                if (noOfOptions == 6)
                {
                    int xStart = 25;
                    profileOpNo = 1, chatsOpNo = 2, financeOpNo = 3, familyOpNo = 4, manageOpNo = 5, settingOpNo = 6;
                    string tempOption[noOfOptions] = {"Profile", "Chats", "Finance", "Family", "Manage", "Setting"}; // space : 4
                    int TempOptionxy[noOfOptions][2] = {{xStart + 1, 1},
                                                        {xStart + 11, 1},
                                                        {xStart + 21, 1},
                                                        {xStart + 34, 1},
                                                        {xStart + 47, 1},
                                                        {xStart + 58, 1}}; // row by column
                    for (int i = 0; i < noOfOptions; i++)
                    {
                        option[i] = tempOption[i];
                        optionxy[i][0] = TempOptionxy[i][0];
                        optionxy[i][1] = TempOptionxy[i][1];
                    }
                }

                const int UP_ARROW = 72, DOWN_ARROW = 80, LEFT_ARROW = 75, RIGHT_ARROW = 77, ENTER_KEY = 13;

                // int noOfOptions = (option->length()) - 2; // -1 due to Null character       // to make my own noOfElemenst calculator function

                int selectedOption[noOfOptions] = {0};
                selectedOption[0] = 1;

                printTabOptions(option, optionxy, noOfOptions, selectedOption);
                bool skip = false;
                string shiftTo = "0";
                while (userLogin == true)
                {
                    // Pages   Hover Start ................................
                    int hoverOp = findIdxWhoseValueIs(selectedOption, noOfOptions, 1) + 1;
                    gotoxy(responseX + 2, responseY + 12);
                    cout << "HoverNo " << hoverOp;

                    if (hoverOp == profileOpNo) // Profile Menu
                    {
                        mazeonxy(' ', ' ', 100, 38, 0, 3);
                        string op = profileTabPage();

                        if (op == "L" || op == "R")
                        {
                            shiftTo = op;
                        }
                        else
                        {
                            profileTabTasks(op);
                            skip = true;
                        }
                    }
                    else if (hoverOp == chatsOpNo) // Chats Menu
                    {
                        mazeonxy(' ', ' ', 100, 38, 0, 3);
                        string op = chatsTabPage();

                        if (op == "L" || op == "R")
                        {
                            shiftTo = op;
                        }
                        else
                        {
                            chatsTabTasks(op);
                            skip = true;
                        }
                    }
                    else if (hoverOp == financeOpNo) // Finance menu
                    {
                        mazeonxy(' ', ' ', 100, 38, 0, 3);
                        string op = financeTabPage();

                        if (op == "L" || op == "R")
                        {
                            shiftTo = op;
                        }
                        else
                        {
                            financeTabTasks(op);
                            skip = true;
                        }
                    }
                    else if (hoverOp == familyOpNo) // family Menu
                    {
                        mazeonxy(' ', ' ', 100, 38, 0, 3);
                        string op = familyTabPage();

                        if (op == "L" || op == "R")
                        {
                            shiftTo = op;
                        }
                        else
                        {
                            familyTabTasks(op);
                            skip = true;
                        }
                    }
                    else if (hoverOp == manageOpNo) // Manage Menu
                    {
                        mazeonxy(' ', ' ', 100, 38, 0, 3);
                        string op = manageTabPage();

                        if (op == "L" || op == "R")
                        {
                            shiftTo = op;
                        }
                        else
                        {
                            manageTabTasks(op);
                            skip = true;
                        }
                    }
                    else if (hoverOp == settingOpNo) // Setting Menu
                    {
                        mazeonxy(' ', ' ', 100, 38, 0, 3);
                        string op = settingTabPage();

                        if (op == "L" || op == "R")
                        {
                            shiftTo = op;
                        }
                        else
                        {
                            settingTabTasks(op);
                            skip = true;
                        }
                    }
                    // SHift to left or Right Menu-------------------
                    if (shiftTo == "L" || shiftTo == "R")
                    {

                        if (shiftTo == "L")
                        {
                            selectPrevious(selectedOption, noOfOptions);
                        }
                        else if (shiftTo == "R")
                        {
                            selectNext(selectedOption, noOfOptions);
                        }
                        shiftTo = "0";

                        printTabOptions(option, optionxy, noOfOptions, selectedOption);
                        // Right Test array print
                        for (int test = 0; test < noOfOptions; test++)
                        {
                            gotoxy(responseX, test + responseY + 10);
                            cout << selectedOption[test];
                        }
                        hoverOp = findIdxWhoseValueIs(selectedOption, noOfOptions, 1) + 1;
                        gotoxy(responseX + 2, responseY + 12);
                        cout << "HoverNo " << hoverOp;
                    }
                    printTabOptions(option, optionxy, noOfOptions, selectedOption);
                }
            }
        }
    }
    // Pages End..................................
    // End -----------------------------------------------------------------------------------------------------------------------------------------
}

//-------------------------------------------------- Pages Start---------------------------------------

int selectOptionMainPage()
{

    int noOfOption = 3;
    string loginOptions[noOfOption] = {"Login", "Sign Up", "Exit"};
    int loginOptionsxy[noOfOption][2] = {{41, 18},
                                         {41, 20},
                                         {41, 22}}; // row by column
    int op;
    op = selectOption(loginOptions, loginOptionsxy, noOfOption, "->");
    return op;
}

int chooseIndivAccount()
{
    mazeonxy(' ', ' ', 30, 12, 35, 14);
    mazeonxy('#', ' ', 50, 20, 25, 10);
    gotoxy(25 + 25 - (14 / 2), 12);
    cout << "Select Account";

    int noOfOption = indivRecordIdx;
    string loginOptions[noOfOption];

    // Printing Header Row
    gotoxy(31, 16);
    cout << "    Name     \t Age \t Email";
    // coping indiv records from Record array to options to applye option selection to select particular aacount
    for (int i = 0; i < noOfOption; i++)
    {
        loginOptions[i] = to_string(i + 1) + "." + indivUserName[i] + " \t " + indivAge[i] + " \t " + indivEmail[i];
    }

    // Coping xy of options Printing to in optionsxy Array
    int loginOptionsxy[noOfOption][2];
    for (int i = 0; i < noOfOption; i++)
    {
        loginOptionsxy[i][0] = 31;
    }
    for (int i = 0; i < noOfOption; i++)
    {
        loginOptionsxy[i][1] = 18 + i * 2;
    }

    int op;
    op = selectOption(loginOptions, loginOptionsxy, noOfOption, "->");
    return op - 1; // bcz 1st record is 0 where 1st option is 1
}

void loginedApp(int recordNo)
{
    mazeonxy(' ', ' ', 30, 12, 35, 14);
    mazeonxy('#', ' ', 50, 20, 25, 10);
    gotoxy(25 + 25 - (strLength(indivUserName[recordNo]) / 2), 20);
    cout << indivUserName[recordNo];
    getch();
}

int selectOptionSignUpPage()
{
    int noOfOption = 4;
    string loginOptions[noOfOption] = {"Individual", "Family ", "Organization", "Back"};
    int loginOptionsxy[noOfOption][2] = {{41, 18},
                                         {41, 20},
                                         {41, 22},
                                         {41, 24}}; // row by column
    int op;
    op = selectOption(loginOptions, loginOptionsxy, noOfOption, "->");
    return op;
}

bool indivNewAccountPageInputHover()
{

    int noOfLabels = 5;
    string label[noOfLabels] = {"Email:", "Username:", "Password:", "Gender:", "Phone:"};
    string inputValue[noOfLabels] = {"", "", "", "", ""};
    int startX = 36;
    int startY = 16;
    int labelxy[noOfLabels][2] = {{startX, startY},
                                  {startX, startY + 2},
                                  {startX, startY + 4},
                                  {startX, startY + 6},
                                  {startX, startY + 8}}; // row by column
    int inputCursorxy[noOfLabels][2] = {{startX + 11, startY},
                                        {startX + 13, startY + 2},
                                        {startX + 13, startY + 4},
                                        {startX + 11, startY + 6},
                                        {startX + 11, startY + 8}}; // row by column
    bool locked[noOfLabels] = {0, 0, 0, 0, 0};
    bool requiredLabel[noOfLabels] = {1, 1, 1, 1, 1};

    int validityRuleNo[noOfLabels] = {1, 2, 3, 6, 5}; // Define Universal Constants for definig validity No and their respective funtions to check validity

    int formMsgxy[2] = {25 + 25, 26};
    int DBNo = 1;
    bool formResponse = getInput(label, labelxy, inputCursorxy, inputValue, requiredLabel, locked, validityRuleNo, formMsgxy, noOfLabels, "->", DBNo);
    return formResponse;
}

bool familyNewAccountPage()
{

    int noOfLabels = 3;
    string label[noOfLabels] = {"Email:", "FamilyName:", "Phone:"};
    string inputValue[noOfLabels] = {"", "", ""};
    int startX = 36;
    int startY = 16;
    int labelxy[noOfLabels][2] = {{startX, startY},
                                  {startX, startY + 2},
                                  {startX, startY + 4}}; // row by column
    int inputCursorxy[noOfLabels][2] = {{startX + 11, startY},
                                        {startX + 17, startY + 2},
                                        {startX + 13, startY + 4}}; // row by column
    bool locked[noOfLabels] = {0, 0, 0};
    bool requiredLabel[noOfLabels] = {1, 1, 1};

    int validityRuleNo[noOfLabels] = {1, 2, 5}; // Define Universal Constants for definig validity No and their respective funtions to check validity

    int formMsgxy[2] = {25 + 25, 26};
    int DBNo = 3;
    bool formResponse = getInput(label, labelxy, inputCursorxy, inputValue, requiredLabel, locked, validityRuleNo, formMsgxy, noOfLabels, "->", DBNo);
    return formResponse;
    // indiv aacount makin
}
bool indivNewFamilyAccountPage(string familyName, string familyRole)
{

    int noOfLabels = 7;
    string label[noOfLabels] = {"Family Name:", "Admin(Y/N)", "Email:", "Username:", "Password:", "Gender:", "Phone:"};
    string inputValue[noOfLabels] = {familyName, familyRole, "", "", "", "", ""};
    int startX = 36;
    int startY = 16;
    int labelxy[noOfLabels][2] = {{startX, startY + 0},
                                  {startX, startY + 2},
                                  {startX, startY + 4},
                                  {startX, startY + 6},
                                  {startX, startY + 8},
                                  {startX, startY + 10},
                                  {startX, startY + 12}}; // row by column
    int inputCursorxy[noOfLabels][2] = {{startX + 17, startY + 0},
                                        {startX + 14, startY + 2},
                                        {startX + 11, startY + 4},
                                        {startX + 13, startY + 6},
                                        {startX + 13, startY + 8},
                                        {startX + 11, startY + 10},
                                        {startX + 11, startY + 12}}; // row by column
    bool locked[noOfLabels] = {1, 0, 0, 0, 0, 0, 0};
    if (familyRole == "Y") // then lock role in FamilyAdmin Page
        locked[1] = 1;
    else // then unlock Role to chose  by user
        locked[1] = 0;

    bool requiredLabel[noOfLabels] = {1, 1, 1, 1, 1, 1, 1};

    int validityRuleNo[noOfLabels] = {0, 7, 1, 2, 3, 6, 5}; // Define Universal Constants for definig validity No and their respective funtions to check validity

    int formMsgxy[2] = {25 + 25, 32};
    int DBNo = 4;
    bool formResponse = getInput(label, labelxy, inputCursorxy, inputValue, requiredLabel, locked, validityRuleNo, formMsgxy, noOfLabels, "->", DBNo);
    return formResponse;
}

bool OrgNewAccountPage()
{
}

// LoginedApp pages Functions  Strat....................................................

int selectCategoryOfUserPage()
{
    mazeonxy(' ', ' ', 30, 12, 35, 14);
    mazeonxy('#', ' ', 50, 20, 25, 10);
    gotoxy(25 + 25 - (14 / 2), 12);
    cout << "Select Category";

    int noOfOption = indivCategoriesIdx[currentUserIdx];
    string options[noOfOption];

    // Printing Header Row
    gotoxy(31, 16);
    cout << "Category";
    // coping indiv records from Record array to options to applye option selection to select particular aacount
    for (int i = 0; i < noOfOption; i++)
    {
        options[i] = indivCategories[currentUserIdx][i];
    }

    // Coping xy of options Printing to in optionsxy Array
    int optionsxy[noOfOption][2];
    for (int i = 0; i < noOfOption; i++)
    {
        optionsxy[i][0] = 31;
    }
    for (int i = 0; i < noOfOption; i++)
    {
        optionsxy[i][1] = 18 + i * 2;
    }

    int op;
    op = selectOption(options, optionsxy, noOfOption, "->");
    return op;
}

string profileTabPage()
{ // Balance Query
    if (familyLogin == true)
    {
        gotoxy(5, 4);
        cout << "Family: " << currentUserFamilyName;
    }
    gotoxy(5, 6);
    cout << "Username: " << currentUserUserName;
    gotoxy(5, 8);
    cout << "DOB: " << indivAge[currentUserIdx];
    gotoxy(5, 10);
    cout << "Gender: " << indivGender[currentUserIdx];
    gotoxy(35, 6);
    cout << "E-mail: " << indivEmail[currentUserIdx];
    gotoxy(35, 8);
    cout << "Phone: " << indivPhone[currentUserIdx];
    gotoxy(35, 10);
    cout << "Age: " << indivAge[currentUserIdx];
    gotoxy(5, 12);
    cout << "Current Balance: " << getUserBalance(currentUserUserName) << CurrencyUnit;

    int noOfOption = 6;
    string loginOptions[noOfOption] = {"Add Income", "Add Expense", "House Budget", "Educational Budget", "Transport Budget", "Other Regular Expense", "History"};
    int loginOptionsxy[noOfOption][2] = {{AppTaskOptionsX, AppTaskOptionsY + 8},
                                         {AppTaskOptionsX, AppTaskOptionsY + 10},
                                         {AppTaskOptionsX, AppTaskOptionsY + 12},
                                         {AppTaskOptionsX, AppTaskOptionsY + 14},
                                         {AppTaskOptionsX, AppTaskOptionsY + 16},
                                         {AppTaskOptionsX, AppTaskOptionsY + 18}}; // row by column
    string op;
    op = selectOptionWithUpExit(loginOptions, loginOptionsxy, noOfOption, "->");

    return op;
}

bool profileTabTasks(string selectedOpNo)
{
    if (selectedOpNo == "1") // Add Income
    {
        mazeonxy(' ', ' ', 50, 20, 25, 10); // Erase Previous maze
        mazeonxy('#', ' ', 30, 16, 35, 14); // draw new smaller maze

        gotoxy(25 + 25 - (18 / 2), 12);
        cout << "Add Income";
        int noOfLabels = 5;
        string label[noOfLabels] = {"Account:", "Username:", "Title:", "Date:", "Amount:"}; // Username for activityObjectUserName
        string inputValue[noOfLabels] = {currentUserUserName, currentUserUserName, "", "", ""};
        int startX = 36;
        int startY = 16;
        int labelxy[noOfLabels][2] = {{startX, startY + 0},
                                      {startX, startY + 2},
                                      {startX, startY + 4},
                                      {startX, startY + 6},
                                      {startX, startY + 8}}; // row by column
        int inputCursorxy[noOfLabels][2] = {{startX + 11, startY + 0},
                                            {startX + 13, startY + 2},
                                            {startX + 13, startY + 4},
                                            {startX + 11, startY + 6},
                                            {startX + 11, startY + 8}}; // row by column
        bool locked[noOfLabels] = {1, 1, 0, 0, 0};
        bool requiredLabel[noOfLabels] = {1, 1, 1, 1, 1};
        int validityRuleNo[noOfLabels] = {2, 2, 9, 8, 4}; // Define Universal Constants for definig validity No and their respective funtions to check validity

        int formMsgxy[2] = {41, 26};
        int DBNo = 6;
        getInput(label, labelxy, inputCursorxy, inputValue, requiredLabel, locked, validityRuleNo, formMsgxy, noOfLabels, "->", DBNo);
        return true; // temporary to show code is run
    }
    else if (selectedOpNo == "2") // Add Expense
    {

        int selectedCategoryNo = selectCategoryOfUserPage();
        if (selectedCategoryNo == 0)
        {
            return true; // temporary to show code is run and end
        }
        else
        {
            int selectedCategoryIdx = selectedCategoryNo - 1;
            string categoryValue = indivCategories[currentUserIdx][selectedCategoryIdx];

            mazeonxy(' ', ' ', 50, 20, 25, 10); // Erase Previous maze
            mazeonxy('#', ' ', 30, 20, 35, 14); // draw new smaller maze

            gotoxy(25 + 25 - (18 / 2), 12);
            cout << "Add Expense";
            int noOfLabels = 6;
            string label[noOfLabels] = {"Account:", "Username:", "Title:", "Category", "Date:", "Amount:"};
            string inputValue[noOfLabels] = {currentUserUserName, currentUserUserName, "", categoryValue, "", ""};
            int startX = 36;
            int startY = 16;
            int labelxy[noOfLabels][2] = {{startX, startY},
                                          {startX, startY + 2},
                                          {startX, startY + 4},
                                          {startX, startY + 6},
                                          {startX, startY + 8},
                                          {startX, startY + 10}}; // row by column
            int inputCursorxy[noOfLabels][2] = {{startX + 13, startY + 0},
                                                {startX + 13, startY + 2},
                                                {startX + 11, startY + 4},
                                                {startX + 13, startY + 6},
                                                {startX + 13, startY + 8},
                                                {startX + 13, startY + 10}}; // row by column

            bool requiredLabel[noOfLabels] = {1, 1, 1, 1, 1, 1};
            bool locked[noOfLabels] = {1, 1, 0, 1, 0, 0};
            int validityRuleNo[noOfLabels] = {2, 2, 9, 0, 8, 4}; // Define Universal Constants for definig validity No and their respective funtions to check validity

            int formMsgxy[2] = {41, 26};
            int DBNo = 7;
            getInput(label, labelxy, inputCursorxy, inputValue, requiredLabel, locked, validityRuleNo, formMsgxy, noOfLabels, "->", DBNo);
        }
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "3") // House Budget
    {
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "4") // Educational Budget
    {
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "5") // Transport Budget
    {
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "6") // Other Regular Expense
    {
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "7") // History
    {
        mazeonxy(' ', ' ', 100, 38, 0, 3);
        gotoxy(5 - 2, 5);
        cout << "Username";
        gotoxy(20, 5);
        cout << "Type"; // Income(1)  ya Expense(0)
        gotoxy(30, 5);
        cout << "Category";
        gotoxy(42, 5);
        cout << "Tilte";
        gotoxy(52, 5);
        cout << "Amount";
        gotoxy(62, 5);
        cout << "Status";
        gotoxy(72, 5);
        cout << "Date";
        for (int i = 0; i < activityIdx; i++)
        {
            // Query if-condition
            if (activityAccountUserName[i] == currentUserUserName) // 1 for income(1) OR Expense(0)
            {
                string type, category, status;

                if (activityType[i] == 1) // Income(1)  ya Expense(0)
                    type = "Income";
                else
                    type = "Expense";

                category = activityCategory[i];

                if (activityStatus[i] == 1) // Paid(1)  OR unpaid(0)
                    status = "Paid";
                else
                    status = "Unpaid";

                gotoxy(3, 7 + i * 2);
                cout << i + 1 << ". ";
                gotoxy(5, 7 + i * 2);
                cout << activityAccountUserName[i];
                gotoxy(20, 7 + i * 2);
                cout << type;
                gotoxy(30, 7 + i * 2);
                cout << activityCategory[i];
                gotoxy(42, 7 + i * 2);
                cout << activityTitle[i];
                gotoxy(52, 7 + i * 2);
                cout << activityAmount[i] << CurrencyUnit;
                gotoxy(62, 7 + i * 2);
                cout << status;
                gotoxy(72, 7 + i * 2);
                cout << activityPaymentDate[i];
            }
        }
        getch();
        return true; // temporary to show code is run and end
    }
}

string chatsTabPage()
{
    int noOfOption = 6;
    string loginOptions[noOfOption] = {"New Chat (Comming Soon)", "Delete Chat (Comming Soon)", "Chats (Comming Soon)", "Groups (Comming Soon)", "FYNANCE Community (Comming Soon)", "Orgnizations (Comming Soon)"};
    int loginOptionsxy[noOfOption][2] = {{AppTaskOptionsX, 8},
                                         {AppTaskOptionsX, 10},
                                         {AppTaskOptionsX, 12},
                                         {AppTaskOptionsX, 14},
                                         {AppTaskOptionsX, 16},
                                         {AppTaskOptionsX, 18}}; // row by column
    string op;
    op = selectOptionWithUpExit(loginOptions, loginOptionsxy, noOfOption, "->");

    return op;
}
bool chatsTabTasks(string selectedOpNo)
{
    return true; // temporary to show code is run and end
}
string financeTabPage()
{
    int noOfOption = 7;
    string loginOptions[noOfOption] = {"Add Income", "Add Expense", "House Budget (Comming Soon)", "Educational Budget", "Transport Budget", "Other Regular Expense", "History"};
    int loginOptionsxy[noOfOption][2] = {{AppTaskOptionsX, 8},
                                         {AppTaskOptionsX, 10},
                                         {AppTaskOptionsX, 12},
                                         {AppTaskOptionsX, 14},
                                         {AppTaskOptionsX, 16},
                                         {AppTaskOptionsX, 18},
                                         {AppTaskOptionsX, 20}}; // row by column
    string op;
    op = selectOptionWithUpExit(loginOptions, loginOptionsxy, noOfOption, "->");

    return op;
}
bool financeTabTasks(string selectedOpNo)
{
    if (selectedOpNo == "1") // Add Income
    {
        mazeonxy(' ', ' ', 50, 20, 25, 10); // Erase Previous maze
        mazeonxy('#', ' ', 30, 16, 35, 14); // draw new smaller maze

        gotoxy(25 + 25 - (18 / 2), 12);
        cout << "Add Income";
        int noOfLabels = 5;
        string label[noOfLabels] = {"Account:", "Username:", "Title:", "Date:", "Amount:"}; // Username for activityObjectUserName
        string inputValue[noOfLabels] = {currentUserUserName, currentUserUserName, "", "", ""};
        int startX = 36;
        int startY = 16;
        int labelxy[noOfLabels][2] = {{startX, startY + 0},
                                      {startX, startY + 2},
                                      {startX, startY + 4},
                                      {startX, startY + 6},
                                      {startX, startY + 8}}; // row by column
        int inputCursorxy[noOfLabels][2] = {{startX + 11, startY + 0},
                                            {startX + 13, startY + 2},
                                            {startX + 13, startY + 4},
                                            {startX + 11, startY + 6},
                                            {startX + 11, startY + 8}}; // row by column
        bool locked[noOfLabels] = {1, 1, 0, 0, 0};
        bool requiredLabel[noOfLabels] = {1, 1, 1, 1, 1};
        int validityRuleNo[noOfLabels] = {2, 2, 9, 8, 4}; // Define Universal Constants for definig validity No and their respective funtions to check validity

        int formMsgxy[2] = {41, 26};
        int DBNo = 6;
        getInput(label, labelxy, inputCursorxy, inputValue, requiredLabel, locked, validityRuleNo, formMsgxy, noOfLabels, "->", DBNo);
        return true; // temporary to show code is run
    }
    else if (selectedOpNo == "2") // Add Expense
    {

        int selectedCategoryNo = selectCategoryOfUserPage();
        if (selectedCategoryNo == 0)
        {
            return true; // temporary to show code is run and end
        }
        else
        {
            int selectedCategoryIdx = selectedCategoryNo - 1;
            string categoryValue = indivCategories[currentUserIdx][selectedCategoryIdx];

            mazeonxy(' ', ' ', 50, 20, 25, 10); // Erase Previous maze
            mazeonxy('#', ' ', 30, 20, 35, 14); // draw new smaller maze

            gotoxy(25 + 25 - (18 / 2), 12);
            cout << "Add Expense";
            int noOfLabels = 6;
            string label[noOfLabels] = {"Account:", "Username:", "Title:", "Category", "Date:", "Amount:"};
            string inputValue[noOfLabels] = {currentUserUserName, currentUserUserName, "", categoryValue, "", ""};
            int startX = 36;
            int startY = 16;
            int labelxy[noOfLabels][2] = {{startX, startY},
                                          {startX, startY + 2},
                                          {startX, startY + 4},
                                          {startX, startY + 6},
                                          {startX, startY + 8},
                                          {startX, startY + 10}}; // row by column
            int inputCursorxy[noOfLabels][2] = {{startX + 13, startY + 0},
                                                {startX + 13, startY + 2},
                                                {startX + 11, startY + 4},
                                                {startX + 13, startY + 6},
                                                {startX + 13, startY + 8},
                                                {startX + 13, startY + 10}}; // row by column

            bool requiredLabel[noOfLabels] = {1, 1, 1, 1, 1, 1};
            bool locked[noOfLabels] = {1, 1, 0, 1, 0, 0};
            int validityRuleNo[noOfLabels] = {2, 2, 9, 0, 8, 4}; // Define Universal Constants for definig validity No and their respective funtions to check validity

            int formMsgxy[2] = {41, 26};
            int DBNo = 7;
            getInput(label, labelxy, inputCursorxy, inputValue, requiredLabel, locked, validityRuleNo, formMsgxy, noOfLabels, "->", DBNo);
        }
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "3") // House Budget
    {
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "4") // Educational Budget
    {
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "5") // Transport Budget
    {
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "6") // Other Regular Expense
    {
        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "7") // History
    {
        mazeonxy(' ', ' ', 100, 38, 0, 3);
        gotoxy(5 - 2, 5);
        cout << "Username";
        gotoxy(20, 5);
        cout << "Type"; // Income(1)  ya Expense(0)
        gotoxy(30, 5);
        cout << "Category";
        gotoxy(42, 5);
        cout << "Tilte";
        gotoxy(52, 5);
        cout << "Amount";
        gotoxy(62, 5);
        cout << "Status";
        gotoxy(72, 5);
        cout << "Date";
        for (int i = 0; i < activityIdx; i++)
        {
            // Query if-condition
            if (activityAccountUserName[i] == currentUserUserName) // 1 for income(1) OR Expense(0)
            {
                string type, category, status;

                if (activityType[i] == 1) // Income(1)  ya Expense(0)
                    type = "Income";
                else
                    type = "Expense";

                category = activityCategory[i];

                if (activityStatus[i] == 1) // Paid(1)  OR unpaid(0)
                    status = "Paid";
                else
                    status = "Unpaid";

                gotoxy(3, 7 + i * 2);
                cout << i + 1 << ". ";
                gotoxy(5, 7 + i * 2);
                cout << activityAccountUserName[i];
                gotoxy(20, 7 + i * 2);
                cout << type;
                gotoxy(30, 7 + i * 2);
                cout << activityCategory[i];
                gotoxy(42, 7 + i * 2);
                cout << activityTitle[i];
                gotoxy(52, 7 + i * 2);
                cout << activityAmount[i] << CurrencyUnit;
                gotoxy(62, 7 + i * 2);
                cout << status;
                gotoxy(72, 7 + i * 2);
                cout << activityPaymentDate[i];
            }
        }
        getch();
        return true; // temporary to show code is run and end
    }
}
string familyTabPage()
{
    int noOfOption = 6;
    string loginOptions[noOfOption] = {"Add Income", "Add Expense", "House Budget", "Educational Budget", "Transport Budget", "Other Regular Expense", "Activities & History"};
    int loginOptionsxy[noOfOption][2] = {{AppTaskOptionsX, 8},
                                         {AppTaskOptionsX, 10},
                                         {AppTaskOptionsX, 12},
                                         {AppTaskOptionsX, 14},
                                         {AppTaskOptionsX, 16},
                                         {AppTaskOptionsX, 18}}; // row by column
    string op;
    op = selectOptionWithUpExit(loginOptions, loginOptionsxy, noOfOption, "->");

    return op;
}
bool familyTabTasks(string selectedOpNo)
{
    return true; // temporary to show code is run and end
}

string manageTabPage()
{
    int noOfOption = 11;
    string loginOptions[noOfOption] = {"Edit Activities & History", "Manage Categories", "Add Regular Expenses", "Add Regular Incomes", "Donate Now (Comming Soon)", "Pay Zakat (Comming Soon)", "Apply for Donnation (Comming Soon)", "Apply for Zakat (Comming Soon)", "Apply for Scholarships (Comming Soon)", "You Money Bank (Comming Soon)", "Buy Shares (Comming Soon)"};
    int loginOptionsxy[noOfOption][2] = {{AppTaskOptionsX, 8},
                                         {AppTaskOptionsX, 10},
                                         {AppTaskOptionsX, 12},
                                         {AppTaskOptionsX, 14},
                                         {AppTaskOptionsX, 16},
                                         {AppTaskOptionsX, 18},
                                         {AppTaskOptionsX, 20},
                                         {AppTaskOptionsX, 22},
                                         {AppTaskOptionsX, 24},
                                         {AppTaskOptionsX, 26},
                                         {AppTaskOptionsX, 28}}; // row by column
    string op;
    op = selectOptionWithUpExit(loginOptions, loginOptionsxy, noOfOption, "->");

    return op;
}
bool manageTabTasks(string selectedOpNo)
{
    return true; // temporary to show code is run and end
}

string settingTabPage()
{
    int noOfOption = 6;
    string loginOptions[noOfOption] = {"Edit Profile", "Delete Profile", "Family links (Comming Soon)", "Curreny Unit (Comming Soon)", "Theme (Comming Soon)", "Logout"};
    int loginOptionsxy[noOfOption][2] = {{AppTaskOptionsX, 8},
                                         {AppTaskOptionsX, 10},
                                         {AppTaskOptionsX, 12},
                                         {AppTaskOptionsX, 14},
                                         {AppTaskOptionsX, 16},
                                         {AppTaskOptionsX, 18}}; // row by column
    string op;
    op = selectOptionWithUpExit(loginOptions, loginOptionsxy, noOfOption, "->");

    return op;
}
bool settingTabTasks(string selectedOpNo)
{
    if (selectedOpNo == "1") // Edit Profile - Repeted code as in account creation
    {

        mazeonxy(' ', ' ', 100, 38, 0, 3);
        gotoxy(25 + 25 - (18 / 2), 12);
        cout << "Update Account Info";
        int noOfLabels = 4;
        string label[noOfLabels] = {"Email:", "Password:", "Gender:", "Phone:"};
        string inputValue[noOfLabels] = {currentUserEmail, currentUserPassword, currentUserGender, currentUserPhone};
        int startX = 36;
        int startY = 16;
        int labelxy[noOfLabels][2] = {{startX, startY},
                                      {startX, startY + 2},
                                      {startX, startY + 4},
                                      {startX, startY + 6}}; // row by column
        int inputCursorxy[noOfLabels][2] = {{startX + 11, startY},
                                            {startX + 13, startY + 2},
                                            {startX + 13, startY + 4},
                                            {startX + 11, startY + 6}}; // row by column

        bool locked[noOfLabels] = {0, 0, 0, 0};
        bool requiredLabel[noOfLabels] = {1, 1, 1, 1};
        int validityRuleNo[noOfLabels] = {1, 3, 0, 0}; // Define Universal Constants for definig validity No and their respective funtions to check validity

        int formMsgxy[2] = {41, 26};
        int DBNo = 2;
        getInput(label, labelxy, inputCursorxy, inputValue, requiredLabel, locked, validityRuleNo, formMsgxy, noOfLabels, "->", DBNo);

        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "2") // Delete Account (temporary for Indiv Only)
    {
        // Password start
        system("cls");

        stylishmazeonxy(221, 219, ' ', 30, 6, 35, 14); // draw new smaller maze
        gotoxy(37, 14 + 2);
        cout << "Password: ";
        gotoxy(47, 14 + 2);
        string password; // = getchline(40,18);
        cin >> password;
        // Password end

        if (password == currentUserPassword)
        {
            if (indivRecordIdx == 1) // if only one user
            {
                indivUserName[currentUserIdx] = "";
                indivEmail[currentUserIdx] = "";
                indivGender[currentUserIdx] = "";
                indivPhone[currentUserIdx] = "";
                indivDOB[currentUserIdx] = "";
                indivPassword[currentUserIdx] = "";
            }
            else
            {
                for (int i = currentUserIdx; i < indivRecordIdx; i++)
                {
                    indivUserName[currentUserIdx] = indivUserName[currentUserIdx + 1];
                    indivEmail[currentUserIdx] = indivEmail[currentUserIdx + 1];
                    indivGender[currentUserIdx] = indivGender[currentUserIdx + 1];
                    indivPhone[currentUserIdx] = indivPhone[currentUserIdx + 1];
                    indivDOB[currentUserIdx] = indivDOB[currentUserIdx + 1];
                    indivPassword[currentUserIdx] = indivPassword[currentUserIdx + 1];
                }
            }
            indivRecordIdx--;

            userLogin = true;
            currentUserUserName = "-----------"; // also used in settings delete account
            currentUserPassword = "-----------";
            currentUserEmail = "----------";
            currentUserGender = "----------";
            currentUserPhone = "-----------";
            currentUserDOB = "---------";
            currentUserIdx = -1;
            userLogin = false;
        }

        return true; // temporary to show code is run and end
    }
    else if (selectedOpNo == "6") // Logout
    {
        userLogin = false;
        return true; // temporary to show code is run and end
    }
}

// LoginedApp pages functions End

//--------------------------------------Pages End-------------------------------------------

//=========================================Oueries Start========================================

int getUserBalance(string Username)
{
    int UserBalance = 0;
    for (int i = 0; i < activityIdx; i++)
    {
        if (activityAccountUserName[i] == Username)
        {
            if (activityType[i] == 1) // income(1) OR Expense(0)
                UserBalance = UserBalance + activityAmount[i];
            else
                UserBalance = UserBalance - activityAmount[i];
        }
    }
    return UserBalance;
}

//=========================================Oueries End========================================

string selectOptionWithUpExit(string option[], int optionxy[][2], int noOfOptions, string selectedOptionMark)
{
    const int UP_ARROW = 72, DOWN_ARROW = 80, LEFT_ARROW = 75, RIGHT_ARROW = 77, ENTER_KEY = 13;

    // int noOfOptions = (option->length()) - 2; // -1 due to Null character       // to make my own noOfElemenst calculator function

    int selectedOption[noOfOptions] = {0};
    selectedOption[0] = 1;

    printOptions(option, optionxy, selectedOptionMark, noOfOptions, selectedOption);
    while (true)
    {
        char keyPressed = getch();
        if (keyPressed == UP_ARROW) // for Up
        {

            selectPrevious(selectedOption, noOfOptions);

            for (int test = 0; test < noOfOptions; test++)
            {
                gotoxy(responseX, test + responseY + 10);
                cout << selectedOption[test];
            }
            printOptions(option, optionxy, selectedOptionMark, noOfOptions, selectedOption);
        }

        if (keyPressed == DOWN_ARROW)
        {

            selectNext(selectedOption, noOfOptions);

            for (int test = 0; test < noOfOptions; test++)
            {
                gotoxy(responseX, test + responseY + 10); // printng the selectedOption array
                cout << selectedOption[test];
            }

            printOptions(option, optionxy, selectedOptionMark, noOfOptions, selectedOption);
        }

        if (keyPressed == LEFT_ARROW && GetAsyncKeyState(VK_LEFT))
        {
            return "L";
        }
        if (keyPressed == RIGHT_ARROW && GetAsyncKeyState(VK_RIGHT))
        {
            return "R";
        }

        // if(keyPressed == ESCAPE_KEY)   no needed here

        if (keyPressed == ENTER_KEY)
        {
            int resultOption;
            for (int s = 0; s < noOfOptions; s++)
            {
                if (selectedOption[s] == 1)
                {
                    resultOption = s + 1; // 1 added to get optionNumber bcz index start from {0-3] for noOfOptions 4
                    break;
                }
            }

            return to_string(resultOption);
        }
    }
}

//--------------------------------------Reusable structure---------------------------------
int selectOption(string option[], int optionxy[][2], int noOfOptions, string selectedOptionMark)
{
    const int UP_ARROW = 72, DOWN_ARROW = 80, LEFT_ARROW = 75, RIGHT_ARROW = 77, ENTER_KEY = 13, ESCAPE_KEY = 27;

    // int noOfOptions = (option->length()) - 2; // -1 due to Null character       // to make my own noOfElemenst calculator function

    int selectedOption[noOfOptions] = {0};
    selectedOption[0] = 1;

    printOptions(option, optionxy, selectedOptionMark, noOfOptions, selectedOption);
    while (true)
    {
        char keyPressed = getch();
        if (keyPressed == UP_ARROW) // for Up
        {

            selectPrevious(selectedOption, noOfOptions);

            for (int test = 0; test < noOfOptions; test++)
            {
                gotoxy(responseX, test + responseY + 10);
                cout << selectedOption[test];
            }
            printOptions(option, optionxy, selectedOptionMark, noOfOptions, selectedOption);
        }

        if (keyPressed == DOWN_ARROW)
        {
            selectNext(selectedOption, noOfOptions); // Select Next

            for (int test = 0; test < noOfOptions; test++)
            {
                gotoxy(responseX, test + responseY + 10); // printng the selectedOption array
                cout << selectedOption[test];
            }

            printOptions(option, optionxy, selectedOptionMark, noOfOptions, selectedOption);
        }
        if (keyPressed == ESCAPE_KEY)
        {
            return 0;
        }

        if (keyPressed == ENTER_KEY)
        {
            int resultOption;
            for (int s = 0; s < noOfOptions; s++)
            {
                if (selectedOption[s] == 1)
                {
                    resultOption = s + 1; // 1 added to get optionNumber bcz index start from {0-3] for noOfOptions 4
                    break;
                }
            }

            return resultOption;
        }
    }
}

void printOptions(string option[], int optionxy[][2], string selectedOptionMark, int noOfOptions, int selectedOption[])
{
    int selectedOptionMarkLength = strLength(selectedOptionMark);
    for (int i = 0; i < noOfOptions; i++)
    {

        if (selectedOption[i] == 1)
        {
            gotoxy(optionxy[i][0], optionxy[i][1]);
            setColor(0, 7);
            cout << selectedOptionMark;
            setColor(0, 2);
            cout << option[i];
        }
        else
        {
            gotoxy(optionxy[i][0], optionxy[i][1]);
            printXChars(' ', selectedOptionMarkLength);
            cout << option[i];
        }
    }
}

void printTabOptions(string option[], int optionxy[][2], int noOfOptions, int selectedOption[])
{
    for (int i = 0; i < noOfOptions; i++)
    {

        if (selectedOption[i] == 1)
        {
            char ch192 = 192, ch191 = 191, ch218 = 218, ch217 = 217;
            setColor(0, 6);
            gotoxy(optionxy[i][0], optionxy[i][1] - 1);
            cout << ch218;
            printXChars(196, strLength(option[i]));
            cout << ch191;
            gotoxy(optionxy[i][0], optionxy[i][1]);
            cout << "|" + option[i] << "|";
            gotoxy(optionxy[i][0], optionxy[i][1] + 1);
            cout << ch192;
            printXChars(196, strLength(option[i]));
            cout << ch217;
            setColor(0, 2);
        }
        else
        {

            gotoxy(optionxy[i][0], optionxy[i][1] - 1);
            cout << " ";
            printXChars(' ', strLength(option[i]));
            cout << " ";
            gotoxy(optionxy[i][0], optionxy[i][1]);
            cout << " ";
            printXChars(' ', strLength(option[i]));
            cout << " ";
            gotoxy(optionxy[i][0], optionxy[i][1] + 1);
            cout << " ";
            printXChars(' ', strLength(option[i]));
            cout << " ";

            gotoxy(optionxy[i][0], optionxy[i][1]);

            cout << " " << option[i] << " ";
        }
    }
}

int getInput(string label[], int labelxy[][2], int inputCursorxy[][2], string inputValue[], bool requiredLabel[], bool locked[], int validityRuleNo[], int formMsgXY[2], int noOfLabels, string selectedLabelMark, int DBNo)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int UP_ARROW = 72, DOWN_ARROW = 80, LEFT_ARROW = 75, RIGHT_ARROW = 77, ENTER_KEY = 13, TAB = 9, ESCAPE_KEY = 27;
    int selectedLabelIdx;
    int previousMsgLength = 0; // Used to remove previous msg by pring no of spaces equal to chars in previous msg
    // int noOfLabelss = (label->length()) - 2; // -1 due to Null character       // to make my own noOfElemenst calculator function

    int selectedLabel[noOfLabels] = {0};
    for (int i = 0; i < noOfLabels; i++) // making first non locked input as selected Label in start
    {
        if (locked[i] == 0)
        {
            selectedLabel[i] = 1;
            break;
        }
    }
    selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1); // Assign selected Label idx

    printInputs(label, labelxy, inputCursorxy, inputValue, requiredLabel, selectedLabelMark, noOfLabels, selectedLabel);
    while (true)
    {
        gotoxy(inputCursorxy[selectedLabelIdx][0] + strLength(inputValue[selectedLabelIdx]), inputCursorxy[selectedLabelIdx][1]);
        char keyPressed = getch();
        if (keyPressed == UP_ARROW) // for Up
        {
            selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1); // it
            selectPrevious(selectedLabel, noOfLabels);

            selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1);
            while (locked[selectedLabelIdx] == 1) // if next idx is locked then (skip/ moveNext) to agle index
            {

                selectPrevious(selectedLabel, noOfLabels);
                selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1);
            }

            for (int test = 0; test < noOfLabels; test++)
            {
                gotoxy(responseX, test + responseY + 10);
                cout << selectedLabel[test];
            }
            printInputs(label, labelxy, inputCursorxy, inputValue, requiredLabel, selectedLabelMark, noOfLabels, selectedLabel);
        }

        if (keyPressed == DOWN_ARROW || keyPressed == TAB) // TAB is used to move to next option
        {
            selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1); // it
            selectNext(selectedLabel, noOfLabels);

            selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1);
            while (locked[selectedLabelIdx] == 1) // if next idx is locked then (skip/ moveNext) to agle index
            {

                selectNext(selectedLabel, noOfLabels);
                selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1);
            }

            for (int test = 0; test < noOfLabels; test++)
            {
                gotoxy(responseX, test + responseY + 10); // printng the selectedLabel array
                cout << selectedLabel[test];
            }

            printInputs(label, labelxy, inputCursorxy, inputValue, requiredLabel, selectedLabelMark, noOfLabels, selectedLabel);
        }
        if (keyPressed == ESCAPE_KEY)
        {
            return 0;
        }

        if (keyPressed == ENTER_KEY)
        {
            selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1); // it
            int resultLabelNo;

            resultLabelNo = selectedLabelIdx + 1; // 1 added to get labelNumber bcz index start from {0-3] for noOfLabelss

            // Checking both validity and required inputs done
            bool allValid = true;
            bool allRequiredDone = true;
            for (int i = 0; i < noOfLabels; i++)
            {
                string validityMsg = checkValidity(inputValue[i], validityRuleNo[i]);

                if (validityMsg != "1") // if False then print msg
                {
                    allValid = false;
                    int MsgLength = strLength(validityMsg); // to place msg in mid
                    gotoxy(formMsgXY[0] - previousMsgLength / 2, formMsgXY[1]);
                    printXChars(' ', previousMsgLength);
                    gotoxy(formMsgXY[0] - MsgLength / 2, formMsgXY[1]);
                    SetConsoleTextAttribute(hConsole, 4); // 4 Red
                    cout << validityMsg;
                    SetConsoleTextAttribute(hConsole, 7); // 7 White Defualt

                    previousMsgLength = strLength(validityMsg); // Used at (A)
                }
                else if (inputValue[i] == "" && requiredLabel[i] == 1)
                {
                    allRequiredDone = false;

                    gotoxy(formMsgXY[0] - previousMsgLength / 2, formMsgXY[1]);
                    printXChars(' ', previousMsgLength);
                    gotoxy(formMsgXY[0] - 14 / 2, formMsgXY[1]);
                    SetConsoleTextAttribute(hConsole, 4 | 0x08); // 4 Red and bold
                    cout << "*";
                    SetConsoleTextAttribute(hConsole, 4); // 4 Red
                    cout << "are mandatory";
                    SetConsoleTextAttribute(hConsole, 7); // 4 Red

                    previousMsgLength = 14; // for uppr msg fixed
                }
            }
            // End Validity and Required Inputs

            // writedata in data base
            if (allValid && allRequiredDone)
            {

                string DBResponse = writeDB(inputValue, noOfLabels, DBNo);
                if (DBResponse == "1") // Data Is saved;
                {
                    return 1; // form successfully submitted
                }
                else
                {
                    int MsgLength = strLength(DBResponse); // to place msg in mid
                    gotoxy(formMsgXY[0] - previousMsgLength / 2, formMsgXY[1]);
                    printXChars(' ', previousMsgLength);
                    gotoxy(formMsgXY[0] - MsgLength / 2, formMsgXY[1]);
                    SetConsoleTextAttribute(hConsole, 4 | 0x08); // 4 Red and bold
                    cout << DBResponse << endl;
                    SetConsoleTextAttribute(hConsole, 7);      // 4 Red
                    previousMsgLength = strLength(DBResponse); // Used at (A)
                }
            }
            // End writeData
        }

        if ((GetAsyncKeyState(VK_UP) || GetAsyncKeyState(VK_DOWN) || GetAsyncKeyState(VK_LEFT) || GetAsyncKeyState(VK_RIGHT)) == false)
        {
            if (keyPressed >= 'A' && keyPressed <= 'Z' || keyPressed >= 'a' && keyPressed <= 'z' || keyPressed >= '0' && keyPressed <= '9' || keyPressed >= 33 && keyPressed <= 126)
            {

                selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1); // Input value is stored at that index in inputValue which is currently selected input
                if (locked[selectedLabelIdx] == false)                                // append data only if not locked
                {
                    inputValue[selectedLabelIdx] = inputValue[selectedLabelIdx] + keyPressed;
                    printInputs(label, labelxy, inputCursorxy, inputValue, requiredLabel, selectedLabelMark, noOfLabels, selectedLabel);
                }
            }
        }
        if (keyPressed == 8) // BackSpace
        {
            if (locked[selectedLabelIdx] == false) // append data only if not locked
            {
                inputValue[selectedLabelIdx] = removeLastChar(inputValue[selectedLabelIdx]);
                printInputs(label, labelxy, inputCursorxy, inputValue, requiredLabel, selectedLabelMark, noOfLabels, selectedLabel);
            }
        }
        // cin >> indivEmail[indivRecordIdx];

        gotoxy(responseX, responseY + 13);
        cout << inputCursorxy[selectedLabelIdx][0] << " " << inputCursorxy[selectedLabelIdx][1];
        gotoxy(responseX, responseY + 14);
        cout << strLength(inputValue[0]) << "  " << strLength(inputValue[1]) << " " << strLength(inputValue[2]);

        selectedLabelIdx = findIdxWhoseValueIs(selectedLabel, noOfLabels, 1); // it
        gotoxy(responseX, responseY + 16);
        cout << selectedLabelIdx;
    }
}

void printInputs(string label[], int labelxy[][2], int inputCursorxy[][2], string inputValue[], bool requiredLabel[], string selectedLabelMark, int noOfLabelss, int selectedLabel[])
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int selectedLabelMarkLength = strLength(selectedLabelMark);
    for (int i = 0; i < noOfLabelss; i++)
    {

        if (selectedLabel[i] == 1) // to check selected label
        {
            setColor(0, 7);
            gotoxy(labelxy[i][0], labelxy[i][1]);
            cout << selectedLabelMark + label[i];
            // to check if label is requiedLabel in requiredLabelArray then print * else print space
            if (requiredLabel[i] == 1)
            {
                SetConsoleTextAttribute(hConsole, 4 | 0x08); // 4 Red and bold
                cout << "*";
                SetConsoleTextAttribute(hConsole, 7); // 4 Red
            }
            else
            {
                cout << "";
            }
            // end
            setColor(0, 7);
            gotoxy(inputCursorxy[i][0], inputCursorxy[i][1]);
            printXChars(' ', strLength(inputValue[i]) + 3);
            gotoxy(inputCursorxy[i][0], inputCursorxy[i][1]);
            cout << inputValue[i];
            setColor(0, 2);
        }
        else
        {
            setColor(0, 7);
            gotoxy(labelxy[i][0], labelxy[i][1]);
            printXChars(' ', selectedLabelMarkLength);
            cout << label[i];
            // cout << "  " << label[i];

            // to check if label is requiedLabel in requiredLabelArray then print * else print space
            if (requiredLabel[i] == 1)
            {
                SetConsoleTextAttribute(hConsole, 4 | 0x08); // 4 Red and bold
                cout << "*";
                SetConsoleTextAttribute(hConsole, 7); // 4 Red
            }
            else
            {
                cout << "";
            }
            // end
            setColor(0, 7);
            gotoxy(inputCursorxy[i][0], inputCursorxy[i][1]);
            printXChars(' ', strLength(inputValue[i]) + 3);
            gotoxy(inputCursorxy[i][0], inputCursorxy[i][1]);
            cout << inputValue[i];
            setColor(0, 2);
        }
    }
}

void selectPrevious(int selectedOption[], int &noOfOptions)
{
    for (int s = 0; s < noOfOptions; s++)
    {
        if (selectedOption[s] == 1)
        {
            gotoxy(responseX, responseY + 20);
            cout << "enter";
            if (s == 0)
            {
                selectedOption[s] = 0;               // set current option 0
                selectedOption[noOfOptions - 1] = 1; // last option
            }
            else
            {
                selectedOption[s] = 0;     // set current option 0
                selectedOption[s - 1] = 1; // Set upper option 1
            }
            break;
        }
    }
}

void selectNext(int selectedOption[], int &noOfOptions)
{
    for (int s = 0; s < noOfOptions; s++)
    {
        if (selectedOption[s] == 1)
        {
            gotoxy(responseX, responseY + 20);
            cout << "enter";
            if (s == (noOfOptions - 1)) // if s is last option
            {
                selectedOption[s] = 0; // set current option 0
                selectedOption[0] = 1; // set First option 1
            }
            else
            {
                selectedOption[s] = 0;     // set current option 0
                selectedOption[s + 1] = 1; // Set lower option 1
            }
            break;
        }
    }
}

// Reusable end----------------------------------------------------------------

string getchline(int x, int y)
{
    int ENTER_KEY = 13, BACKSPACE_KEY = 8;
    int previousMsgLength = 0;
    string result = "";
    char keyPressed = ' ';
    while (keyPressed != ENTER_KEY)
    {
        keyPressed = getch();
        result = result + keyPressed;
        if (keyPressed == BACKSPACE_KEY)
        {
            result = removeLastChar(result);
        }
        gotoxy(x, y);
        printXChars(' ', previousMsgLength);
        gotoxy(x, y);
        cout << result;
        previousMsgLength = strLength(result);
    }
    return result;
}

int findIdxWhoseValueIs(int intArray[], int arraySize, int checkValue)
{
    int selectedIdx;
    for (int s = 0; s < arraySize; s++)
    {
        if (intArray[s] == checkValue)
        {
            selectedIdx = s;
            break;
        }
    }
    return selectedIdx;
}
int findIdxWhoseValueIs(string intArray[], int arraySize, string checkValue)
{
    int selectedIdx;
    for (int s = 0; s < arraySize; s++)
    {
        if (intArray[s] == checkValue)
        {
            selectedIdx = s;
            break;
        }
    }
    return selectedIdx;
}

// Validity
string checkValidity(string inputString, int validityRuleNo)
{
    string result = "1";
    if (validityRuleNo == 0) // No Valifity rules;
    {
        result = "1";
    }
    else if (validityRuleNo == 1) // Email
    {
        bool r1 = (containsHowManyX(inputString, '.') >= 1);
        bool r2 = (containsHowManyX(inputString, '@') == 1);
        // bool r3 = (containsHowManyX(inputString, ' ') == 0); it is done in the ranges
        int noOfRanges = 5;
        char allowedRange[noOfRanges][2] = {{'A', 'Z'}, {'a', 'z'}, {'0', '9'}, {'.', '.'}, {'@', '@'}};
        bool r4 = (containsCharRange(inputString, allowedRange, noOfRanges));
        bool r5 = strLength(inputString) <= 255;

        if (r1 && r2 && r4 && r5)
            result = "1";
        else
            result = "Email should contains only @,.,A-Z,a-z,0-9";
    }
    else if (validityRuleNo == 2) // Username & Family Name
    {
        int noOfRanges = 4;
        char allowedRange[noOfRanges][2] = {{'A', 'Z'}, {'a', 'z'}, {'0', '9'}, {'_', '_'}};
        bool r1 = (containsCharRange(inputString, allowedRange, noOfRanges));
        bool r2 = strLength(inputString) <= 255;

        if (r1 && r2)
            result = "1";
        else
            result = "Invalid Username";
    }
    else if (validityRuleNo == 3) // Password
    {
        int noOfRanges = 3;
        char allowedRange[noOfRanges][2] = {{'A', 'Z'}, {'a', 'z'}, {'0', '9'}};
        bool r1 = (containsCharRange(inputString, allowedRange, noOfRanges));
        bool r2 = strLength(inputString) >= 8;

        if (r1 && r2)
            result = "1";
        else
            result = "Invalid Password";
    }
    else if (validityRuleNo == 4) // Money
    {
        int noOfRanges = 1;
        char allowedRange[noOfRanges][2] = {{'0', '9'}};
        bool r1 = (containsCharRange(inputString, allowedRange, noOfRanges));
        bool r2 = strToNum(inputString) > 0;
        if (r1 && r2)
            result = "1";
        else
            result = "Invalid Amount";
    }
    else if (validityRuleNo == 5) // Phone
    {
        int noOfRanges = 1;
        char allowedRange[noOfRanges][2] = {{'0', '9'}};
        bool r1 = (containsCharRange(inputString, allowedRange, noOfRanges));
        bool r2 = strLength(inputString) == 13;
        if (r1 && r2)
            result = "1";
        else
            result = "Invalid Number";
    }
    else if (validityRuleNo == 6) // Gender (m/f/o)
    {
        int noOfRanges = 3;
        char allowedRange[noOfRanges][2] = {{'m', 'm'}, {'f', 'f'}, {'o', 'o'}};
        bool r1 = (containsCharRange(inputString, allowedRange, noOfRanges));
        bool r2 = strLength(inputString) == 1;
        if (r1 && r2)
            result = "1";
        else
            result = "Invalid Gender";
    }
    else if (validityRuleNo == 7) // Role
    {
        int noOfRanges = 2;
        char allowedRange[noOfRanges][2] = {{'Y', 'Y'}, {'N', 'N'}};
        bool r1 = (containsCharRange(inputString, allowedRange, noOfRanges));
        bool r2 = strLength(inputString) == 1;
        if (r1 && r2)
            result = "1";
        else
            result = "Invalid Role";
    }
    else if (validityRuleNo == 8) // Date
    {
        if (isDate(inputString) == false)
            return "Wrong format!";
        if (isValidDate(inputString) == false)
            return "Invalid Date!";

        return "1";
    }
    else if (validityRuleNo == 9) // Title
    {
        int noOfRanges = 3;
        char allowedRange[noOfRanges][2] = {{'A', 'Z'}, {'a', 'z'}, {'0', '9'}};
        bool r1 = (containsCharRange(inputString, allowedRange, noOfRanges));

        if (r1)
            result = "1";
        else
            result = "Invalid Title";
    }

    return result;
}

// Validity Rules bool functions
bool isDate(string inputString)
{
    bool Date = true;
    // inputString[0] >= '0' && inputString[0] <= '9';  // Dates like 39//19/2005 will be valid in this case
    // inputString[0] >= '0' && inputString[0] <= '9';
    // inputString[0] >= '0' && inputString[0] <= '9';
    // inputString[0] >= '0' && inputString[0] <= '9';
    // inputString[0] >= '0' && inputString[0] <= '9';
    // inputString[0] >= '0' && inputString[0] <= '9';
    // inputString[0] >= '0' && inputString[0] <= '9';
    // inputString[0] >= '0' && inputString[0] <= '9';
    // inputString[0] >= '0' && inputString[0] <= '9';
    // inputString[0] >= '0' && inputString[0] <= '9';
    // inputString[0] >= '0' && inputString[0] <= '9';

    for (int i = 0; i < 10; i++) // check its in Date format
    {
        if (((inputString[i] >= '0' && inputString[i] <= '9') || inputString[i] == '/'))
        {
            if ((i == 2 || i == 5) && inputString[i] != '/')
            {
                Date = false;
            }
        }
        else
        {
            Date = false;
        }
    }
    return Date;
}
bool isValidDate(string inputString)
{
    bool Date = true;
    if (strLength(inputString) == 10)
    {
        string day = {inputString[0], inputString[1]};
        string month = {inputString[3], inputString[4]};
        string year = {inputString[6], inputString[7], inputString[8], inputString[9]};

        if ((strToNum(day) >= 0 && strToNum(day) <= 31) == false)
            Date = false;
        if ((strToNum(month) >= 0 && strToNum(month) <= 12) == false)
            Date = false;
        if ((strToNum(year) >= 2000 && strToNum(year) <= 2050) == false)
            Date = false;
    }
    else
        Date = false;

    return Date;
}
int containsHowManyX(string inputString, char checkChar)
{
    int i = 0, count = 0;
    while (inputString[i] != '\0')
    {
        if (inputString[i] == checkChar)
            count++;
        i++;
    }
    return count;
}
bool containsCharRange(string inputValue, char allowedRange[][2], int noOfRanges)
{
    bool result = true;
    int rulesSatisfied = 0;
    // int unSatisfiedRuleIdx = -1;
    int j = 0;

    while (inputValue[j] != '\0')
    {
        rulesSatisfied = 0;
        for (int i = 0; i < noOfRanges; i++)
        { // Don't Delete it
            // cout << inputValue[j]  << ">=" << allowedRange[i][0] <<  "&&" << inputValue[j] << "<=" <<allowedRange[i][1]<< endl ;
            if ((inputValue[j] >= allowedRange[i][0] && inputValue[j] <= allowedRange[i][1]))
            {
                rulesSatisfied++;
            }
            // else
            // {
            //     unSatisfiedRuleIdx = i;
            // }
        }

        j++;
        if (rulesSatisfied != 1)
        {
            result = false;
        }

        // cout << rulesSatisfied << endl << endl;
    }
    // cout << unSatisfiedRuleIdx << endl << endl;
    return result;
}

// Manage DataBase
bool loadLoginindivFamilyUserData(int recordIdx)
{

    currentUserUserName = indivUserName[recordIdx]; // also used in settings delete account
    currentUserPassword = indivPassword[recordIdx];
    currentUserEmail = indivEmail[recordIdx];
    currentUserGender = indivGender[recordIdx];
    currentUserPhone = indivPhone[recordIdx];
    currentUserDOB = indivPhone[recordIdx];
    currentUserIdx = recordIdx;
    currentUserFamilyName = indivFamilyName[recordIdx];

    gotoxy(responseX, responseY + 17);
    /* Temporary*/ cout << "CF:" << currentUserFamilyName << "l:" << strLength(currentUserFamilyName);

    // currentUserfamilyIdx = findIdxWhoseValueIs(familyName, familyRecordIdx,currentUserFamilyName );
}

bool uniqueInDBArray(string array[], int noOfActualRecords, string value)
{
    for (int i = 0; i < noOfActualRecords; i++)
    {
        if (array[i] == value)
            return false;
    }
    return true;
}
string writeDB(string inputValue[], int noOfVales, int DBNumber)
{
    if (DBNumber == 1)
    {
        if (uniqueInDBArray(indivUserName, indivRecordIdx, inputValue[1]))
        {
            indivEmail[indivRecordIdx] = inputValue[0];
            indivUserName[indivRecordIdx] = inputValue[1];
            indivPassword[indivRecordIdx] = inputValue[2];
            indivGender[indivRecordIdx] = inputValue[3];
            indivPhone[indivRecordIdx] = inputValue[4];

            indivFamilyName[indivRecordIdx] = "";
            indivRole[indivRecordIdx] = 0; // admin(1) or nothing(0)

            indivRecordIdx++;
            return "1";
        }
        else
            return "This Username is already takken";
    }
    else if (DBNumber == 2) // Update IndivData
    {
        indivEmail[currentUserIdx] = inputValue[0];
        indivPassword[currentUserIdx] = inputValue[1];
        indivGender[currentUserIdx] = inputValue[2];
        indivPhone[currentUserIdx] = inputValue[3];
        return "1";
    }
    else if (DBNumber == 3) // New FAmily
    {
        if (uniqueInDBArray(familyName, familyRecordIdx, inputValue[0]))
        {
            familyEmail[familyRecordIdx] = inputValue[0];
            familyName[familyRecordIdx] = inputValue[1];
            familyPhone[familyRecordIdx] = inputValue[2];
            familyRecordIdx++;
            return "1";
        }
        else
            return "This name is already rakken";
    }
    else if (DBNumber == 4) // FamiyAccount
    {
        if (uniqueInDBArray(indivUserName, indivRecordIdx, inputValue[1]))
        {
            indivFamilyName[indivRecordIdx] = inputValue[0];
            if (inputValue[1] == "Y")
            {
                indivRole[indivRecordIdx] = 1; // admin(1) or nothing(0)
            }
            else
            {
                indivRole[indivRecordIdx] = 0; // admin(1) or nothing(0)
            }
            indivEmail[indivRecordIdx] = inputValue[2];
            indivUserName[indivRecordIdx] = inputValue[3];
            indivPassword[indivRecordIdx] = inputValue[4];
            indivGender[indivRecordIdx] = inputValue[5];
            indivPhone[indivRecordIdx] = inputValue[6];

            indivRecordIdx++;
            return "1";
        }
        else
            return "This Username is already takken";
    }

    else if (DBNumber == 6) // Income activity
    {

        /*string*/ activityAccountUserName[activityIdx] = inputValue[0];
        /*string*/ activityUserName[activityIdx] = inputValue[1];
        /*Bool  */ activityType[activityIdx] = 1; // Income(1)  ya Expense(0)
        /*Number*/ activityCategory[activityIdx] = "";
        /*string*/ activityTitle[activityIdx] = inputValue[2];
        /*string*/ activityPaymentDate[activityIdx] = inputValue[3];
        /*Number*/ activityAmount[activityIdx] = strToNum(inputValue[4]);
        /*bool  */ activityStatus[activityIdx] = 1; // Paid(1)  OR unpaid(0)
        activityIdx++;

        return "1";
    }
    else if (DBNumber == 7) // Expense activity
    {
        /*string*/ activityAccountUserName[activityIdx] = inputValue[0];
        /*string*/ activityUserName[activityIdx] = inputValue[1];
        /*Bool  */ activityType[activityIdx] = 0; // Income(1)  ya Expense(0)
        /*string*/ activityTitle[activityIdx] = inputValue[2];
        /*Number*/ activityCategory[activityIdx] = inputValue[3];
        /*string*/ activityPaymentDate[activityIdx] = inputValue[4];
        /*Number*/ activityAmount[activityIdx] = strToNum(inputValue[5]);
        /*bool  */ activityStatus[activityIdx] = 1; // Paid(1)  OR unpaid(0)
        activityIdx++;

        return "1";
    }
}

// File Handling
void loadData()
{
    // Indiv -------------------
    fstream indivFile;
    string tempIndivLine = "";
    indivFile.open("Data\\indivFile.txt", ios::in);
    int idx = 0;
    while (!indivFile.eof())
    {
        string tempFields[8];
        getline(indivFile, tempIndivLine);
        if (tempIndivLine == "")
            ;
            else
            {
                getFields(tempIndivLine, 8, tempFields);
                indivUserName[indivRecordIdx] = tempFields[0];
                indivEmail[indivRecordIdx] = tempFields[1];
                indivPassword[indivRecordIdx] = tempFields[2];
                indivGender[indivRecordIdx] = tempFields[3];
                indivPhone[indivRecordIdx] = tempFields[4];
                indivDOB[indivRecordIdx] = tempFields[5];
                indivFamilyName[indivRecordIdx] = tempFields[6];
                indivRole[indivRecordIdx] = strToNum(tempFields[7]);
                indivRecordIdx++;
            }
    }
    indivFile.close();

    // family -------------------
    fstream familyFile;
    string tempFamilyLine = "";
    familyFile.open("Data\\familyFile.txt", ios::in);
    while (!familyFile.eof())
    {
        string tempFields[8];
        getline(familyFile, tempFamilyLine);
        if (tempFamilyLine == "")
            ;
            else
            { // familyRecordIdx is zero when app starts
                getFields(tempFamilyLine, 3, tempFields);
                
                familyRecordIdx++;
            }
    }
    familyFile.close();



    fstream activityFile;
    string tempActivityLine = "";
    familyFile.open("Data\\activityFile.txt", ios::in);
    while (!activityFile.eof())
    {
        // string tempFields[8];
        // getline(activityFile, tempActivityLine);
        // if (tempActivityLine == "")
        //     ;
        //     else
        //     { // activityRecordIdx is zero when app starts
        //         getFields(tempActivityLine, 3, tempFields);
        //         activityName[activityRecordIdx] = tempFields[0];
        //         activityEmail[activityRecordIdx] = tempFields[1];
        //         activityPhone[activityRecordIdx] = tempFields[2];
        //         familyRecordIdx++;
        //     }
    }
    familyFile.close();
}
// how to retuen array
bool getFields(string input, int noOfFields, string allFields[])
{
    int i = 0;
    int field = 0;
    while (input[i] != '\0')
    {
        if (input[i] == '~')
        {
            field++;
        }
        else
        {
            allFields[field] += input[i];
        }
        i++;
    }
    return true;
}

void saveData()
{
    // Indiv -------------------
    fstream indivFile;
    string tempIndiv = "";

    indivFile.open("Data\\indivFile.txt", ios::out);
    for (int i = 0; i < indivRecordIdx; i++)
    {
        tempIndiv += indivUserName[i] + "~" + indivEmail[i] + "~" + indivPassword[i] + "~" + indivGender[i] + "~" + indivPhone[i] + "~" + indivDOB[i] + "~" + indivFamilyName[i] + "~" + to_string(indivRole[i]);
        tempIndiv += '\n';
    }
    indivFile << tempIndiv;
    indivFile.close();

    // Family-----------------------
    fstream familyFile;
    string tempFamily = "";

    familyFile.open("Data\\familyFile.txt", ios::out);
    for (int i = 0; i < familyRecordIdx; i++)
    {
        tempFamily += familyName[i] + "~" + familyEmail[i] + "~" + familyPhone[i];
        tempFamily += '\n';
    }
    familyFile << tempFamily;
    familyFile.close();

    // Activity ---------------------------
    fstream activityFile;
    string tempAct = "";

    activityFile.open("Data\\activity&historyFile.txt", ios::out);
    for (int i = 0; i < activityIdx; i++)
    {
        tempAct += activityAccountUserName[i] + "~" + activityUserName[i] + "~" + to_string(activityType[i]) + "~" + activityCategory[i] + "~" + activityTitle[i] + "~" + to_string(activityAmount[i]) + "~" + to_string(activityStatus[i]) + "~" + activityPaymentDate[i];
        tempAct += '\n';
    }
    activityFile << tempAct;
    activityFile.close();

    // Categories UNder working---------------------------
    fstream categoriesFile;
    string tempCategories = "";

    categoriesFile.open("Data\\activity&historyFile.txt", ios::out);
    for (int recordIdx = 0; recordIdx < indivRecordIdx; recordIdx++)
    {
        for (int categoryIdx = 0; categoryIdx < indivCategoriesIdx[recordIdx]; categoryIdx++)
        {
            tempCategories += indivCategories[recordIdx][categoryIdx];
        }
    }
    categoriesFile << tempCategories;
    categoriesFile.close();
}

int strToNum(string inputString)
{
    int number = 0;

    int noOfRanges = 1;
    char allowedRange[noOfRanges][2] = {{'0', '9'}};
    bool r1 = (containsCharRange(inputString, allowedRange, noOfRanges));
    if (r1)
    {
        int length = strLength(inputString);
        for (int i = length - 1; i >= 0; i--)
        {
            if (inputString[i] == '0')
            {
                continue;
            }
            else
            {
                int d = inputString[i] - 48;
                number = number + d * pow(10, length - 1 - i);
            }
        }
    }
    return number;
}

int pow(int num, int pow)
{
    int result = 1;
    for (int i = 1; i <= pow; i++)
    {
        result = result * num;
    }
    return result;
}

string removeLastChar(string str)
{
    int strSize = strLength(str);
    string result = "";
    for (int i = 0; i < strSize - 1; i++)
    {
        result = result + str[i];
    }
    return result;
}

void loadingAnimation(int x, int y)
{
    gotoxy(x - 5, y - 1);
    cout << "Loading...";
    gotoxy(x - 5, y);
    cout << "----------";
    gotoxy(x - 6, y + 1);
    cout << "|";
    gotoxy(x + 5, y + 1);
    cout << "|";
    gotoxy(x - 5, y + 2);
    cout << "----------";
    for (int i = 0; i < 10; i++)
    {
        gotoxy(x + i - 5, y + 1);
        cout << "#";
        Sleep(30);
        if (i == 5)
            ;
        saveData();
    }
}
void mazeonxy(char chBorder, char chFill, int xlen, int ylen, int originX, int originY)
{
    int i, j;
    gotoxy(originX, originY);
    for (i = 1; i <= xlen; i++)
        cout << chBorder;
    cout << endl; // Draw upper Horizontal line ot originX , originY

    for (j = 1; j <= (ylen - 1); j++)
    {
        gotoxy(originX, originY + j);
        cout << chBorder;
        for (i = 1; i <= (xlen - 2); i++)
            cout << chFill;
        cout << chBorder << endl;
    } // goto next row using "originY+j"th iteration   -> print all (y-2) rows as 2 rows are upper horizontal and lower horizontal rows

    gotoxy(originX, originY + (ylen - 1));
    for (i = 0; i < xlen; i++)
        cout << chBorder;
    cout << endl; // Draw lower Horizontal line ot originX , originY
}
void stylishmazeonxy(char chBorderHor, char chBorderVer, char chFill, int xlen, int ylen, int originX, int originY)
{
    int i, j;
    gotoxy(originX, originY);
    for (i = 1; i <= xlen; i++)
        cout << chBorderHor;
    cout << endl; // Draw upper Horizontal line ot originX , originY

    for (j = 1; j <= (ylen - 1); j++)
    {
        gotoxy(originX, originY + j);
        cout << chBorderVer;
        for (i = 1; i <= (xlen - 2); i++)
            cout << chFill;
        cout << chBorderVer << endl;
    } // goto next row using "originY+j"th iteration   -> print all (y-2) rows as 2 rows are upper horizontal and lower horizontal rows

    gotoxy(originX, originY + (ylen - 1));
    for (i = 0; i < xlen; i++)
        cout << chBorderHor;
    cout << endl; // Draw lower Horizontal line ot originX , originY
}

void stylishmazeonxy(char chBorderTop, char chBorderDown, char chBorderLeft, char chBorderRight, char chFill, int xlen, int ylen, int originX, int originY)
{
    int i, j;
    gotoxy(originX, originY);
    for (i = 1; i <= xlen; i++)
        cout << chBorderTop;
    cout << endl; // Draw upper Horizontal line ot originX , originY

    for (j = 1; j <= (ylen - 1); j++)
    {
        gotoxy(originX, originY + j);
        cout << chBorderLeft;
        for (i = 1; i <= (xlen - 2); i++)
            cout << chFill;
        cout << chBorderRight << endl;
    } // goto next row using "originY+j"th iteration   -> print all (y-2) rows as 2 rows are upper horizontal and lower horizontal rows

    gotoxy(originX, originY + (ylen - 1));
    for (i = 0; i < xlen; i++)
        cout << chBorderDown;
    cout << endl; // Draw lower Horizontal line ot originX , originY
}

//  ╔═════════╦═════════════╗
//  ║         ║             ║
//  ╠═════════╬═════════════╣
//  ║         ║             ║
//  ╚═══════════════════════╝

// void printheader(int x, int y)
// {
//     gotoxy(x,y+0); cout << "    ╔═════════╦═════════════╗ " << endl;
//     gotoxy(x,y+1); cout << "    ║         ║             ║ " << endl;
//     gotoxy(x,y+2); cout << "    ╠═════════╬═════════════╣ " << endl;
//     gotoxy(x,y+3); cout << "    ║         ║             ║ " << endl;
//     gotoxy(x,y+4); cout << "    ╚═══════════════════════╝ " << endl;
// }

// void printheader(int x, int y)
// {
//     gotoxy(x,y+0); cout << "     ▄▄▄▄▄▄  ▄   ▄  ▄    ▄     ▄     ▄    ▄    ▄▀▀▄   ▄▀▀▄ ";
//     gotoxy(x,y+1); cout << "     █       █   █  ██   █    █ █    ██   █   █      █    █";
//     gotoxy(x,y+2); cout << "     █▄▄▄     ███   █ █  █   █▄▄▄█   █ █  █   █      █▀▀▀▀▀";
//     gotoxy(x,y+3); cout << "     █         █    █  █ █  █     █  █  █ █   █      █     ";
//     gotoxy(x,y+4); cout << "     █        █     █   ██  █     █  █   ██    ▀▄▄▀   ▀▄▄▀ ";
// }
void printheader(int x, int y)
{
    char ch20 = 220, ch19 = 219, ch23 = 223;
    horLine(205, 0, 100, y + 0);
    gotoxy(x, y + 2);
    cout << "     " << ch20 << ch20 << ch20 << ch20 << ch20 << "   " << ch20 << "   " << ch20 << "  " << ch20 << "    " << ch20 << "     " << ch20 << "     " << ch20 << "    " << ch20 << "    " << ch20 << ch23 << ch23 << ch20 << "   " << ch20 << ch23 << ch23 << ch20;
    gotoxy(x, y + 3);
    cout << "     " << ch19 << "       " << ch19 << "   " << ch19 << "  " << ch19 << ch19 << "   " << ch19 << "    " << ch19 << " " << ch19 << "    " << ch19 << ch19 << "   " << ch19 << "   " << ch19 << "      " << ch19 << "    " << ch19;
    gotoxy(x, y + 4);
    cout << "     " << ch19 << ch20 << ch20 << ch20 << "     " << ch19 << ch19 << ch19 << "   " << ch19 << " " << ch19 << "  " << ch19 << "   " << ch19 << ch20 << ch20 << ch20 << ch19 << "   " << ch19 << " " << ch19 << "  " << ch19 << "   " << ch19 << "      " << ch19 << ch23 << ch23 << ch23 << ch23 << ch23;
    gotoxy(x, y + 5);
    cout << "     " << ch19 << "         " << ch19 << "    " << ch19 << "  " << ch19 << " " << ch19 << "  " << ch19 << "     " << ch19 << "  " << ch19 << "  " << ch19 << " " << ch19 << "   " << ch19 << "      " << ch19;
    gotoxy(x, y + 6);
    cout << "     " << ch19 << "        " << ch19 << "     " << ch19 << "   " << ch19 << ch19 << "  " << ch19 << "     " << ch19 << "  " << ch19 << "   " << ch19 << ch19 << "    " << ch23 << ch20 << ch20 << ch23 << "   " << ch23 << ch20 << ch20 << ch23;
    horLine(205, 0, 100, y + 10);
}
void horLine(char ch, int startX, int horLen, int y)
{
    ;
    gotoxy(startX, y);
    for (int i = 1; i <= horLen; i++)
        cout << ch;
}

void gotoxy(int x, int y)
{
    COORD coordinates;
    coordinates.X = x;
    coordinates.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordinates);
}

int strLength(string str)
{
    int i = 0;
    while (str[i] != '\0')
    {
        i++;
    }
    return i;
}

// int stringArrayLength(string array[])
// {
//     int i = 0;
//     while (array[i] != "\0")
//     {
//         i++;
//     }
//     i++;
//     return i;
// }

void printXChars(char ch, int noOfTimes)
{
    for (int i = 1; i <= noOfTimes; i++)
        cout << ch;
}



