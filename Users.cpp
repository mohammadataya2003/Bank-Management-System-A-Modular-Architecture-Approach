#include "Users.h"
#include "BankSystem.h" 
#include <fstream>
#include <iomanip> 

stUsers CurrentUser;

// ==========================================================
// 1. String <-> Record Converters
// ==========================================================

stUsers ConvertLineToRecordUser(string Line, string Seperator )
{
    stUsers User;
    vector <string> veUsers = SplitString(Line, Seperator);

    User.UserName = veUsers[0];
    User.Password = veUsers[1];
    User.Permissions = stoi(veUsers[2]);

    return User;
}

string ConvertRecordUserToLine(stUsers User, string Seperator )
{
    string stUserRecord = "";
    stUserRecord += User.UserName + Seperator;
    stUserRecord += User.Password + Seperator;
    stUserRecord += to_string(User.Permissions);
    return stUserRecord;
}


// ==========================================================
// 2. File Operations
// ==========================================================

vector <stUsers> LoadDataFromUsersFile()
{
    vector <stUsers> veUsers;
    fstream UsersFile;
    UsersFile.open(UserFile, ios::in);

    if (UsersFile.is_open())
    {
        string Line;
        while (getline(UsersFile, Line))
        {
            if (Line == "") continue;
            veUsers.push_back(ConvertLineToRecordUser(Line));
        }
        UsersFile.close();
    }
    return veUsers;
}

vector <stUsers> SaveUsersDataToFile(string FileName, vector <stUsers> vUsers)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string DataLine;
    if (MyFile.is_open())
    {
        for (stUsers C : vUsers)
        {
            if (C.MarkForDelete == false)
            {
                DataLine = ConvertRecordUserToLine(C, "#//#");
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vUsers;
}


// ==========================================================
// 3. Utilities & Search
// ==========================================================

bool FindUserByUserName(string Username, vector <stUsers> vUsers, stUsers& User)
{
    for (stUsers sUser : vUsers)
    {
        if (Username == sUser.UserName)
        {
            User = sUser;
            return true;
        }
    }
    return false;
}

bool FindUserByUsernameAndPassword(string Username, string Password, const vector <stUsers>& veUsers, stUsers& UserRecord)
{
    for (const stUsers& User : veUsers)
    {
        if (User.UserName == Username && User.Password == Password)
        {
            UserRecord = User;
            return true;
        }
    }
    return false;
}

bool MarkUserForDeleteByUsername(string Username, vector <stUsers>& vUsers)
{
    for (stUsers& User : vUsers)
    {
        if (User.UserName == Username)
        {
            User.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

void PrintUserRecordLine(stUsers User)
{
    cout << "| " << left << setw(15) << User.UserName;
    cout << "| " << left << setw(10) << User.Password;
    cout << "| " << left << setw(40) << User.Permissions << "\n";
}

void PrintUserCard(stUsers User)
{
    cout << "The Following are the user details\n";
    cout << "====================================\n";
    cout << "Username: " << User.UserName << endl;
    cout << "Password: " << User.Password << endl;
    cout << "Permissions: " << User.Permissions << endl;
    cout << "====================================\n";
}

string ReadUserName()
{
    string UserName = "";
    cout << "Please Enter UserName? ";
    cin >> UserName;
    return UserName;
}

int ReadPermissions()
{
    int Permission = 0;
    char UserAnswer;

    cout << "\nDo you want to give full access? y/n? ";
    cin >> UserAnswer;

    if (UserAnswer == 'Y' || UserAnswer == 'y')
    {
        return enPermissions::eAll;
    }

    cout << "\nDo you want to give access to:\n";

    cout << "\nShow Client List? y/n? ";
    cin >> UserAnswer;
    if (UserAnswer == 'Y' || UserAnswer == 'y')
        Permission |= enPermissions::pListClients;

    cout << "\nAdd New Client? y/n? ";
    cin >> UserAnswer;
    if (UserAnswer == 'Y' || UserAnswer == 'y')
        Permission |= enPermissions::pAddNewClient;

    cout << "\nDelete Client? y/n? ";
    cin >> UserAnswer;
    if (UserAnswer == 'Y' || UserAnswer == 'y')
        Permission |= enPermissions::pDeleteClient;

    cout << "\nUpdate Client? y/n? ";
    cin >> UserAnswer;
    if (UserAnswer == 'Y' || UserAnswer == 'y')
        Permission |= enPermissions::pUpdateClients;

    cout << "\nFind Client? y/n? ";
    cin >> UserAnswer;
    if (UserAnswer == 'Y' || UserAnswer == 'y')
        Permission |= enPermissions::pFindClient;

    cout << "\nTransactions? y/n? ";
    cin >> UserAnswer;
    if (UserAnswer == 'Y' || UserAnswer == 'y')
        Permission |= enPermissions::pTransactions;

    cout << "\nManage Users? y/n? ";
    cin >> UserAnswer;
    if (UserAnswer == 'Y' || UserAnswer == 'y')
        Permission |= enPermissions::pManageUsers;

    return Permission;
}


// ==========================================================
// 4. Core Operations (List, Add, Delete, Update, Find)
// ==========================================================

void ListUsers()
{
    vector <stUsers> vUsers = LoadDataFromUsersFile();
    cout << "\n\t\t\t\t\t Users List (" << vUsers.size() << ") User(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "User Name";
    cout << "| " << left << setw(10) << "Password";
    cout << "| " << left << setw(40) << "Permissions";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    if (vUsers.size() == 0)
        cout << "\t\t\t\tNo Users Available In the System!";
    else
        for (stUsers User : vUsers)
        {
            PrintUserRecordLine(User);
        }

    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
}

stUsers ReadNewUser()
{
    stUsers User;
    vector <stUsers> vUsers = LoadDataFromUsersFile();
    cout << "Enter Username? ";
    cin >> User.UserName;
    while (FindUserByUserName(User.UserName, vUsers, User))
    {
        cout << "User With [" << User.UserName << "] already exists, Enter another Username?";
        cin >> User.UserName;
    }

    cout << "Enter Password? ";
    cin >> User.Password;

    User.Permissions = ReadPermissions();

    return User;
}

void AddNewUser()
{
    stUsers User;
    User = ReadNewUser();
    AddDataLineToFile(UserFile, ConvertRecordUserToLine(User, "#//#"));
}

void AddNewUsers()
{
    char AddMore = 'Y';
    do
    {
        cout << "Adding New User:\n\n";
        AddNewUser();
        cout << "\nUser Added Successfully, Do You Want To Add More Users? y/n? ";
        cin >> AddMore;
    } while (AddMore == 'y' || AddMore == 'Y');
}

void ShowAddNewUserScreen()
{
    cout << "==========================================\n";
    cout << "\t\t Add New User Screen\n";
    cout << "==========================================\n";
    AddNewUsers();
}

bool DeleteUserByUsername(string UserName, vector <stUsers>& vUsers)
{
    stUsers User;
    char Answer = 'n';
    if (FindUserByUserName(UserName, vUsers, User))
    {
        PrintUserCard(User);
        cout << "\n\nAre you sure you want delete this User? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkUserForDeleteByUsername(UserName, vUsers);
            SaveUsersDataToFile(UserFile, vUsers);
            vUsers = LoadDataFromUsersFile();
            cout << "\n\n User Deleted Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\nUser with Username (" << UserName << ") is Not Found!";
        return false;
    }
    return false;
}

void ShowDeleteUserScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tDelete User Screen";
    cout << "\n-----------------------------------\n";
    vector <stUsers> vUsers = LoadDataFromUsersFile();
    string UserName = ReadUserName();
    if (UserName == "Admin")
        cout << "You Cant Delete The Admin" << endl;
    else
        DeleteUserByUsername(UserName, vUsers);
}

void ReadUpdateUserInfo(stUsers &User)
{
    string Password = "";
    cout << "Enter Password: ";
    cin >> Password;
    User.Password = Password;
    User.Permissions = ReadPermissions();
}

void UpdateUser(string Username , vector <stUsers>& vUsers)
{
    stUsers User;
    if (FindUserByUserName(Username, vUsers, User))
    {
        PrintUserCard(User);
        char UserAnswer;
        cout << "Are You sure you want update this user? u/n: ";
        cin >> UserAnswer;
        if (UserAnswer == 'Y' || UserAnswer == 'y')
        {
            for (stUsers& U : vUsers)
            {
                if (U.UserName == Username)
                {
                    ReadUpdateUserInfo(U);
                    break;
                }
            }
            SaveUsersDataToFile(UserFile, vUsers);
            cout << "\n User Updated Successfully\n";
        }
    }
    else
    {
        cout << "\n User With Username (" << Username << " ) Is Not Found \n";
    }
}

void FindUser()
{
    cout << "\nFind User Screen\n" << endl;
}

string ReadUsername()
{
    string Username = "";
    cout << "Please Enter Username: ";
    cin >> Username;
    return Username;
}

void ShowUpdateUserScreen()
{
    cout << "=======================================\n";
    cout << "\t\t Update Users Screen\n";
    cout << "=======================================\n";
    string Username = ReadUsername();
    vector <stUsers> vUsers = LoadDataFromUsersFile();
    UpdateUser(Username , vUsers);
}

void ShowFindUserScreen()
{
    cout << "==================================\n";
    cout << "\t\t Find User Screen\n";
    cout << "==================================\n";
    string Username = ReadUserName();
    stUsers User;
    vector <stUsers> vUsers = LoadDataFromUsersFile();
    if (FindUserByUserName(Username, vUsers, User))
        PrintUserCard(User);
    else
        cout << "The User wiht (" << Username << ") Not Found \n";
}
// ==========================================================
// 5. Manage Users Menu Navigation
// ==========================================================

short ReadManageUsersMenuOptions()
{
    cout << "Choose What Do You Want To Do? [1 to 6]? ";
    short Number;
    cin >> Number;
    return Number;
}

void GoBackToManageUsersMenue()
{
    cout << "\n\nPress Any Key To Go Back To Manage Users Menue...\n";
    system("pause>0");
}

bool CheckAccessPermission(enPermissions Permission)
{
    return (CurrentUser.Permissions & Permission) == Permission;
}
void PerformManageUsersOption(enManageUsersMenueOptions Option)
{
    switch (Option)
    {
    case enManageUsersMenueOptions::eListUser:
        system("cls");
        ListUsers();
        GoBackToManageUsersMenue();
        break;
    case enManageUsersMenueOptions::eAddNewUser:
        system("cls");
        ShowAddNewUserScreen();
        GoBackToManageUsersMenue();
        break;
    case enManageUsersMenueOptions::eDeleteUser:
        system("cls");
        ShowDeleteUserScreen();
        GoBackToManageUsersMenue();
        break;
    case enManageUsersMenueOptions::eUpdateUser:
        system("cls");
        ShowUpdateUserScreen();
        GoBackToManageUsersMenue();
        break;
    case enManageUsersMenueOptions::eFindUser:
        system("cls");
        ShowFindUserScreen();
        GoBackToManageUsersMenue();
        break;
    case enManageUsersMenueOptions::eGoToMainMenue:
        system("cls");
        break;
    }
}

void ShowManageUsers()
{
    enManageUsersMenueOptions Option;
    do {
        system("cls");
        cout << "==============================================\n";
        cout << "\t\t Manage Users Menue Screen\n";
        cout << "==============================================\n";

        cout << "\t [1] List Users\n";
        cout << "\t [2] Add New User\n";
        cout << "\t [3] Delete User\n";
        cout << "\t [4] Update User\n";
        cout << "\t [5] Find User\n";
        cout << "\t [6] Main Menue\n";

        cout << "==============================================\n";
        Option = enManageUsersMenueOptions(ReadManageUsersMenuOptions());
        PerformManageUsersOption(Option);
    } while (Option != enManageUsersMenueOptions::eGoToMainMenue);
}


// ==========================================================
// 6. Login Logic
// ==========================================================

bool LoadUserInfo(string Username, string Password)
{
    vector <stUsers> veUsers = LoadDataFromUsersFile();
    return FindUserByUsernameAndPassword(Username, Password, veUsers, CurrentUser);
}

void Login()
{
    bool LoginFailed = false;
    string Username, Password;

    do {
        system("cls");
        cout << "=================================================\n";
        cout << "\t\tLogin Screen\n";
        cout << "=================================================\n";

        if (LoginFailed)
        {
            cout << "Invalid Username/Password!\n";
            cout << "-------------------------------------------------\n";
        }

        cout << "Enter Username: ";
        getline(cin >> ws, Username);
        cout << "Enter Password: ";
        getline(cin >> ws, Password);

        LoginFailed = true;

    } while (!LoadUserInfo(Username, Password));

    ShowMainMenue();
}
