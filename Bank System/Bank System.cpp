#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

const string ClientsFile = "Clients.txt";

enum enMainMenuOptions
{
    enListClients = 1, enAddNewClient = 2,
    enDeleteClient = 3, enUpdateClient = 4,
    enFindClient = 5, enTransactions = 6, enExit = 7
};

enum enTransactionsMenuOptions{enDeposit = 1, enWithdraw = 2, enTotalBalances = 3, enMainMenu = 4};

struct stClientData
{
    string AccountNumber, PinCode, Name, Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

string ReadAccountNumber();
void PerformMainMenuOptions(enMainMenuOptions MainMenuOption);
void ShowTransactionsMenuScreen();
void GoBackToMainMenu();
void ShowMainMenuScreen();

string ReadAccountNumber();

void PerformMainMenuOptions(enMainMenuOptions MainMenuOption);

vector <string> Splitstring(string s, string delim)
{
    vector <string> vS;
    size_t pos = 0;
    string word = "";

    while ((pos = s.find(delim)) != string::npos)
    {
        word = s.substr(0, pos);

        if (word != "")
            vS.push_back(word);

        s.erase(0, pos + delim.length());
    }

    if (s != "")
        vS.push_back(s);

    return vS;
}

vector <stClientData> LoadDataFromFileToVector(string FileName)
{
    vector <stClientData> vClients;
    vector <string> vLine;
    stClientData Client;
    string line;
    fstream File;

    File.open(FileName, ios::in);

    if (File.is_open())
    {
        while (getline(File, line))
        {


            vLine = Splitstring(line, "#//#");

            if (vLine.size() < 5)
                continue;

            Client.AccountNumber = vLine[0];
            Client.PinCode = vLine[1];
            Client.Name = vLine[2];
            Client.Phone = vLine[3];
            Client.AccountBalance = stod(vLine[4]);

            vClients.push_back(Client);
        }
        File.close();
    }

    return vClients;
}

void ShowClientDataInTable(stClientData CD)
{
    cout << "|" << left << setw(15) << CD.AccountNumber;
    cout << "|" << left << setw(10) << CD.PinCode;
    cout << "|" << left << setw(38) << CD.Name;
    cout << "|" << left << setw(12) << CD.Phone;
    cout << "|" << left << setw(12) << CD.AccountBalance;
}

void ShowClientsDataInTableScreen()
{
    vector <stClientData> vCD = LoadDataFromFileToVector(ClientsFile);

    cout << "\t\t\t\tClient List (" << vCD.size() << ") Client(s).\n\n";

    cout << "==========================================================================================\n\n";

    cout << "|" << left << setw(15) << " Account Number";
    cout << "|" << left << setw(10) << " Pin Code";
    cout << "|" << left << setw(38) << " Client Name";
    cout << "|" << left << setw(12) << " Phone";
    cout << "|" << left << setw(12) << " Balance";

    cout << "\n\n==========================================================================================\n\n";

    for (stClientData CD : vCD)
    {
        ShowClientDataInTable(CD);
        cout << "\n";
    }

    cout << "\n\n==========================================================================================\n\n";

}

string ConvertRecordToLine(stClientData CD,string delim)
{
    string line = "";

    line += CD.AccountNumber + delim;
    line += CD.PinCode + delim;
    line += CD.Name + delim;
    line += CD.Phone + delim;
    line += to_string(CD.AccountBalance);

    return line;
}

stClientData ConvertLineToRecord(string line,string delim)
{
    stClientData Client;
    vector <string> vClient = Splitstring(line, delim);

    Client.AccountNumber = vClient[0];
    Client.PinCode = vClient[1];
    Client.Name = vClient[2];
    Client.Phone = vClient[3];
    Client.AccountBalance = stod(vClient[4]);

    return Client;
}

bool FindClientUsingAccountNumber(string AN, vector <stClientData> vCD, stClientData & CD)
{
    for (stClientData cd : vCD)
    {
        if (cd.AccountNumber == AN)
        {
            CD.AccountNumber = AN;
            CD.PinCode = cd.PinCode;
            CD.Name = cd.Name;
            CD.Phone = cd.Phone;
            CD.AccountBalance = cd.AccountBalance;

            return true;
        }
    }

    return false;
}

bool ClientExistByAccountNumber(string FileName, string AccountNumber)
{
    vector <stClientData> vClientData;
    stClientData Client;
    string line;
    fstream File;
    File.open(FileName, ios::in);

    if (File.is_open())
    {
        while (getline(File, line))
        {
            Client = ConvertLineToRecord(line,"#//#");

            if (Client.AccountNumber == AccountNumber)
            {
                File.close();
                return true;
            }
        }

        File.close();
    }

    return false;
}

stClientData ReadNewClient()
{
    stClientData CD;

    cout << "Enter account number : \n";
    getline(cin >> ws, CD.AccountNumber);
   
    while (ClientExistByAccountNumber(ClientsFile, CD.AccountNumber))
    {
        cout << "The Account Number [" << CD.AccountNumber << "] is Already Taken!Try Another one : ";
        getline(cin >> ws, CD.AccountNumber);
    }

    cout << "Enter a pin code : \n";
    getline(cin, CD.PinCode);

    cout << "Enter a Name : \n";
    getline(cin, CD.Name);

    cout << "Enter a Phone number : \n";
    getline(cin, CD.Phone);

    cout << "Enter an Account Balance : \n";
    cin >> CD.AccountBalance;

    return CD;
}

void AddDataLineToFile(string FileName, string line)
{
    fstream File;

    File.open(FileName, ios::out | ios::app);

    if (File.is_open())
    {
        File << line << endl;

        File.close();
    }
}

void AddNewClient()
{
    stClientData Client;
    Client = ReadNewClient();
    AddDataLineToFile(ClientsFile, ConvertRecordToLine(Client,"#//#"));
}

void AddNewClients()
{
    char More = 'y';

    do
    {
        system("cls");
        cout << "Adding New Client:\n\n\n";
        AddNewClient();

        cout << "Client Added Successfully, do you want to add more clients? Y/N?\n";
        cin >> More;

    } while (tolower(More) == 'y');
}

void AddNewClientScreen()
{
    system("cls");
    cout << "--------------------------------------\n\n";
    cout << "\t\tAdd New Clients Screen\n\n";
    cout << "--------------------------------------\n\n";

    AddNewClients();
}

void PrintClientData(stClientData c)
{
    cout << "The following are the client details : \n\n";
    cout << "--------------------------------------\n\n";
    cout << "Account Number :" << c.AccountNumber << endl;
    cout << "Pin Code       :" << c.PinCode << endl;
    cout << "Name           :" << c.Name << endl;
    cout << "Phone          :" << c.Phone << endl;
    cout << "Account Balance:" << c.AccountBalance << endl << endl;
    cout << "--------------------------------------\n\n";
}

void FindClientScreen()
{
    vector <stClientData> vCD = LoadDataFromFileToVector(ClientsFile);
    stClientData CD;
    cout << "--------------------------------------\n\n";
    cout << "\t\tFind Client Screen\n\n";
    cout << "--------------------------------------\n\n";
    
    string AN = ReadAccountNumber();



    if (FindClientUsingAccountNumber(AN, vCD, CD))
        PrintClientData(CD);
    else
        cout << "The Client with Account Number [" << AN << "] not found!";
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <stClientData>& vClients)
{
    for (stClientData& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

vector <stClientData> SaveCleintsDataToFile(string FileName, vector <stClientData> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite
    string DataLine;
    if (MyFile.is_open())
    {
        for (stClientData C : vClients)
        {
            if (C.MarkForDelete == false)
            {
                    DataLine = ConvertRecordToLine(C,"#//#");
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vClients;
}

void DeleteClient(vector <stClientData> & vCD, string AN)
{
    stClientData CD;
    char ConfirmDelete = 'n';

    if (FindClientUsingAccountNumber(AN, vCD, CD))
    {

        PrintClientData(CD);
        cout << "\n\n\n";
        cout << "Are you sure you want delete this client? y/n? \n";
        cin >> ConfirmDelete;

        if (tolower(ConfirmDelete) == 'y')
        {
            MarkClientForDeleteByAccountNumber(AN, vCD);
            SaveCleintsDataToFile(ClientsFile, vCD);

            vCD = LoadDataFromFileToVector(ClientsFile);
            cout << "Client Deleted Successfully.";
        }
    }
}

string ReadAccountNumber()
{
    string AN;

    cout << "Please enter account number? \n";
    cin >> AN;

    return AN;
}

void DeleteClientScreen()
{
    cout << "--------------------------------------\n\n";
    cout << "\t\tDelete Client Screen\n\n";
    cout << "--------------------------------------\n\n";

    vector <stClientData> vCD = LoadDataFromFileToVector(ClientsFile);
    string AN = ReadAccountNumber();
    DeleteClient(vCD,AN);
}

stClientData ChangeClientData(string AN)
{
    stClientData cd;

    cd.AccountNumber = AN;

    cout << "Enter PinCode:\n";
    getline(cin >> ws, cd.PinCode);

    cout << "Enter Name:\n";
    getline(cin, cd.Name);

    cout << "Enter Phone:\n";
    getline(cin, cd.Phone);

    cout << "Enter Account Balance:\n";
    cin >> cd.AccountBalance;

    return cd;
}

void UpdateClient(string AN,vector <stClientData> vCD)
{
    stClientData CD;
  
    if (FindClientUsingAccountNumber(AN, vCD, CD))
    {
        char ConfirmUpdate = 'n';

        PrintClientData(CD);
        cout << "\n\n\n";
        cout << "Are you sure you want update this client? y/n? \n";
        cin >> ConfirmUpdate;

        if (tolower(ConfirmUpdate) == 'y')
        {
            for (stClientData& c : vCD)
            {
                if (c.AccountNumber == AN)
                {
                    c = ChangeClientData(AN);
                    break;
                }
            }

            SaveCleintsDataToFile(ClientsFile, vCD);

            cout << "Client Updated Successfully.";
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AN << ") is Not Found!";
    }
}

void UpdateClientScreen()
{
    cout << "--------------------------------------\n\n";
    cout << "\t\tUpdate Client Info Screen\n\n";
    cout << "--------------------------------------\n\n";

    vector <stClientData> vCD = LoadDataFromFileToVector(ClientsFile);
    string AN = ReadAccountNumber();

    UpdateClient(AN,vCD);
}

string ReadExistAccountNumber()
{
    string AN = "";

    AN = ReadAccountNumber();

    while (!ClientExistByAccountNumber(ClientsFile, AN))
    {
        cout << "Client with [" << AN << "] does not exist.";

        AN = ReadAccountNumber();
    }

    return AN;
}

stClientData DepositOrWithdrawBalanceToClientByAccountNumber(string AN, double Amount, vector<stClientData>& vCD)
{
    for (stClientData& C : vCD)
    {
        if (C.AccountNumber == AN)
        {
            C.AccountBalance += Amount;
            return C;
        }
    }
}

void Deposit(string AN)
{
    vector <stClientData> vCD = LoadDataFromFileToVector(ClientsFile);
    stClientData c;
    double Amount;
    char Perform;
    
    FindClientUsingAccountNumber(AN, vCD, c);
    PrintClientData(c);

    cout << "Please enter deposit amount?\n";
    cin >> Amount;

    cout << "Are you sure want perform this transaction? y/n?\n";
    cin >> Perform;

    if (tolower(Perform) == 'y')
    {
        c = DepositOrWithdrawBalanceToClientByAccountNumber(AN, Amount, vCD);

        SaveCleintsDataToFile(ClientsFile,vCD);

        cout << "Now you have " << c.AccountBalance << " at " << c.Name << " Account.";
    }
}

void ShowDepositScreen()
{
    cout << "-----------------------------------------------\n\n";
    cout << "\tDeposit Screen\n\n";
    cout << "-----------------------------------------------\n\n";

    string AN = ReadExistAccountNumber();
    Deposit(AN);
}

void Withdraw(string AN)
{
    vector <stClientData> vCD = LoadDataFromFileToVector(ClientsFile);
    stClientData c;
    double WithdrawAmount;
    char Perform;

    FindClientUsingAccountNumber(AN, vCD, c);
    PrintClientData(c);

    cout << "Please enter Withdraw amount?\n";
    cin >> WithdrawAmount;

    while (WithdrawAmount > c.AccountBalance)
    {
        cout << "Amount Exceeds the balance, you can withdraw up to : "
            << c.AccountBalance;

        cout << "Please enter another amount?\n";
        cin >> WithdrawAmount;
    }

    cout << "Are you sure want perform this transaction? y/n?\n";
    cin >> Perform;

    if (tolower(Perform) == 'y')
    {
        c = DepositOrWithdrawBalanceToClientByAccountNumber(AN, -1 * WithdrawAmount, vCD);

        SaveCleintsDataToFile(ClientsFile, vCD);

        cout << "Now you have " << c.AccountBalance << " at " << c.Name << " Account.";
    }
}

void ShowWithdrawScreen()
{
    cout << "-----------------------------------------------\n\n";
    cout << "\tWithdraw Screen\n\n";
    cout << "-----------------------------------------------\n\n";

    string AN = ReadExistAccountNumber();
    Withdraw(AN);
}

void ShowClientBalanceInTable(stClientData CD)
{
    cout << "|" << left << setw(15) << CD.AccountNumber;
    cout << "|" << left << setw(38) << CD.Name;
    cout << "|" << left << setw(12) << CD.AccountBalance;
}

double CalcTotalBalances(vector <stClientData> vCD)
{
    double TotalBalances = 0;
    
    for (stClientData& c : vCD)
    {
        TotalBalances += c.AccountBalance;
    }

    return TotalBalances;
}

void ShowTotalBalancesScreen()
{
    vector <stClientData> vCD = LoadDataFromFileToVector(ClientsFile);

    cout << "\t\t\t\tBalances List (" << vCD.size() << ") Client(s).\n\n";

    cout << "==========================================================================================\n\n";

    cout << "|" << left << setw(15) << " Account Number";
    cout << "|" << left << setw(38) << " Client Name";
    cout << "|" << left << setw(12) << " Balance";

    cout << "\n\n==========================================================================================\n\n";

    for (stClientData CD : vCD)
    {
        ShowClientBalanceInTable(CD);
        cout << "\n";
    }

    cout << "\n\n==========================================================================================\n\n";

    cout << "\t\t\t\tTotal Balances = " << CalcTotalBalances(vCD);
}

short ReadTransactionsMenuOption()
{
    short num = 0;

    cout << "Choose what do you want to do? [1 to 4]?\n";
    cin >> num;

    return num;
}

void GoBackToTransactionsMenu()
{
    cout << "\n\nPress any key to go back to Transactions menu ...";
    system("pause>0");
    ShowTransactionsMenuScreen();
}

void PerformTransactionsMenuOptions(enTransactionsMenuOptions TransactionMenuOption)
{
    switch (TransactionMenuOption)
    {
    case enTransactionsMenuOptions ::enDeposit:
    {
        system("cls");
        ShowDepositScreen();
        GoBackToTransactionsMenu();
        break;
    }
    case enTransactionsMenuOptions::enWithdraw:
    {
        system("cls");
        ShowWithdrawScreen();
        GoBackToTransactionsMenu();
        break;
    }
    case enTransactionsMenuOptions::enTotalBalances:
    {
        system("cls");
        ShowTotalBalancesScreen();
        GoBackToTransactionsMenu();
        break;
    }
    case enTransactionsMenuOptions::enMainMenu:
    {
        system("cls");
        ShowMainMenuScreen();
        break;
    }
    }
}

void ShowTransactionsMenuScreen()
{
    system("cls");
    cout << "====================================================\n\n";
    cout << "\t\t\t  Transactions Menu Screen\n\n";
    cout << "====================================================\n\n";
    cout << "\t\t[1] Deposit.\n";
    cout << "\t\t[2] Withdraw.\n";
    cout << "\t\t[3] Total Balances.\n";
    cout << "\t\t[4] Main Menu.\n";
    cout << "====================================================\n\n";
    PerformTransactionsMenuOptions((enTransactionsMenuOptions)ReadTransactionsMenuOption());
}

short ReadMainMenuOption()
{
    short num = 0;

    cout << "Choose what do you want to do? [1 to 7]?";
    cin >> num;

    return num;
}

void ShowMainMenuScreen()
{
    system("cls");
    cout << "====================================================\n\n";
    cout << "\t\t\t  Main Menu Screen\n\n";
    cout << "====================================================\n\n";
    cout << "\t\t[1] Show Client List.\n";
    cout << "\t\t[2] Add New Client.\n";
    cout << "\t\t[3] Delete Client.\n";
    cout << "\t\t[4] Update Client Info.\n";
    cout << "\t\t[5] Find Client.\n";
    cout << "\t\t[6] Transactions.\n";
    cout << "\t\t[7] Exit.\n";
    cout << "====================================================\n\n";
    PerformMainMenuOptions((enMainMenuOptions)ReadMainMenuOption());
}

void GoBackToMainMenu()
{
    cout << "\n\nPress any key to go back to main menu ...";
    system("pause>0");
    ShowMainMenuScreen();
}

void ShowEndScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n-----------------------------------\n";
}

void PerformMainMenuOptions(enMainMenuOptions MainMenuOption)
{

        switch (MainMenuOption)
        {
              case enMainMenuOptions::enListClients:
                   {
                       system("cls");
                       ShowClientsDataInTableScreen();
                       GoBackToMainMenu();
                       break;
                   }
              case enMainMenuOptions::enAddNewClient:
                   {
                       system("cls");
                       AddNewClientScreen();
                       GoBackToMainMenu();
                       break;
                   }
              case enMainMenuOptions::enDeleteClient:
                   {
                       system("cls");
                       DeleteClientScreen();
                       GoBackToMainMenu();
                       break;
                   }
              case enMainMenuOptions::enUpdateClient:
                   {
                       system("cls");
                       UpdateClientScreen();
                       GoBackToMainMenu();
                       break;
                   }
              case enMainMenuOptions::enFindClient:
                   {
                       system("cls");
                       FindClientScreen();
                       GoBackToMainMenu();
                       break;
                   }
              case enMainMenuOptions::enTransactions:
              {
                  system("cls");
                  ShowTransactionsMenuScreen();
                  GoBackToMainMenu();
                  break;
              }
              case enMainMenuOptions::enExit:
                   {
                       system("cls");
                       ShowEndScreen();
                       break;
                   }
        }

}

int main()
{
    ShowMainMenuScreen();

    return 0;
}
