#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

const string ClientsFileName = "Clients.txt";


struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

enum enMainMenueOptions
{
    eListClients = 1, eAddNewClient = 2,
    eDeleteClient = 3, eUpdateClient = 4,
    eFindClient = 5, eTransaction = 6,
    eManageUsers = 7, eLogout=8,
};

enum enTransactionMenueOptions {
    eDeposite = 1, eWithdraw = 2,
    eTotalBalances = 3, eMainMenue = 4
};

//   (Function Prototypes)
void ShowMainMenue();
void ShowTransactionMenue();
vector<string> SplitString(string S1, string Delim);

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#");
string ConvertRecordToLine(sClient Client, string Seperator = "#//#");

bool ClientExistsByAccountNumber(string AccountNumber, string FileName);
sClient ReadNewClient();
vector <sClient> LoadCleintsDataFromFile(string FileName);
void PrintClientRecordLine(sClient Client);
void ShowAllClientsScreen();
void PrintClientCard(sClient Client);
bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client);
sClient ChangeClientRecord(string AccountNumber);
bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients);
vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients);
void AddDataLineToFile(string FileName, string stDataLine);
void AddNewClient();
void AddNewClients();
bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients);
bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClients);
string ReadClientAccountNumber();
void ShowDeleteClientScreen();
void ShowUpdateClientScreen();
void ShowAddNewClientsScreen();
void ShowFindClientScreen();
void ShowEndScreen();
void GoBackToMainMenue();
short ReadMainMenueOption();
void GoToTransactionMenue();
sClient FindClientForTransaction(string AccountNumber);
double EditBalance();
bool DepositeClientBalance(string AccountNumber, vector <sClient>& vClients);
bool WithdrawClientBalance(string AccountNumber, vector <sClient>& vClients);
void Deposite();
void ShowDepoisteScreen();
void Withdraw();
void ShowWithdrawScreen();
void PerfromTransactionMenueOption(enTransactionMenueOptions TransactionMenueOption);
short ReadTransactionMenueOption();
void PerfromMainMenueOption(enMainMenueOptions MainMenueOption);