#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

const string UserFile = "Users.txt";

enum enPermissions {
    eAll = -1,
    pListClients = 1,
    pAddNewClient = 2,
    pDeleteClient = 4,
    pUpdateClients = 8,
    pFindClient = 16,
    pTransactions = 32,
    pManageUsers = 64
};

enum enManageUsersMenueOptions {
    eListUser = 1,
    eAddNewUser = 2,
    eDeleteUser = 3,
    eUpdateUser = 4,
    eFindUser = 5,
    eGoToMainMenue = 6
};

struct stUsers {
    string UserName;
    string Password;
    int Permissions;
    bool MarkForDelete = false;
};

extern stUsers CurrentUser;

// ==========================================================
// 1. String <-> Record Converters
// ==========================================================
stUsers ConvertLineToRecordUser(string Line, string Seperator = "#//#");
string ConvertRecordUserToLine(stUsers User, string Seperator = "#//#");

// ==========================================================
// 2. File Operations
// ==========================================================
vector <stUsers> LoadDataFromUsersFile();
vector <stUsers> SaveUsersDataToFile(string FileName, vector <stUsers> vUsers);

// ==========================================================
// 3. Utilities & Search
// ==========================================================
bool FindUserByUserName(string Username, vector <stUsers> vUsers, stUsers& User);
bool FindUserByUsernameAndPassword(string Username, string Password, const vector <stUsers>& veUsers, stUsers& UserRecord);
bool MarkUserForDeleteByUsername(string Username, vector <stUsers>& vUsers);
void PrintUserRecordLine(stUsers User);
void PrintUserCard(stUsers User);
string ReadUserName();
string ReadUsername();
int ReadPermissions();

// ==========================================================
// 4. Core Operations (List, Add, Delete, Update, Find)
// ==========================================================
void ListUsers();
stUsers ReadNewUser();
void AddNewUser();
void AddNewUsers();
void ShowAddNewUserScreen();
bool DeleteUserByUsername(string UserName, vector <stUsers>& vUsers);
void ShowDeleteUserScreen();
void ReadUpdateUserInfo(stUsers& User);
void UpdateUser(string Username, vector <stUsers>& vUsers);
void FindUser();
void ShowUpdateUserScreen();
void ShowFindUserScreen();

// ==========================================================
// 5. Manage Users Menu Navigation
// ==========================================================
short ReadManageUsersMenuOptions();
void GoBackToManageUsersMenue();
bool CheckAccessPermission(enPermissions Permission);
void PerformManageUsersOption(enManageUsersMenueOptions Option);
void ShowManageUsers();

// ==========================================================
// 6. Login Logic
// ==========================================================
bool LoadUserInfo(string Username, string Password);
void Login();