#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

const string ClientsFile = "Clients.txt";
const string UsersFile = "Users.txt";

enum enMainMenuOptions
{
    enListClients = 1, enAddNewClient = 2,
    enDeleteClient = 3, enUpdateClient = 4,
    enFindClient = 5, enTransactions = 6, enManageUsers = 7, enLogout = 8
};

enum enTransactionsMenuOptions{enDeposit = 1, enWithdraw = 2, enTotalBalances = 3, enMainMenu = 4};

enum enManageUsersMenuOptions{
    enListUsers = 1, enAddNewUser = 2,
    enDeleteUser = 3, enUpdateUser = 4,
    enFindUser = 5, enMain_Menu = 6
};

enum enPermissions { enFullAccess = -1, enClient_List = 1, enAddNew_Client = 2, enDelete_Client = 4, enUpdate_Client = 8,
    enFind_Client = 16,enTransactions_ = 32,enManage_Users = 64 };

struct stClientData
{
    string AccountNumber, PinCode, Name, Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

struct stUserData
{
    string Name = "", Password = "";
    int Permissions = 0;
    bool MarkForDelete = false;
};

stUserData CurrentUser;

void ShowManageUsersMenuScreen();
bool CheckAccessPermission(enPermissions);
void ShowAccessDeniedScreen();
vector <stUserData> LoadUserDataToVector(string);
void ShowLoginScreen();
string ReadAccountNumber();
void PerformMainMenuOptions(enMainMenuOptions);
void ShowTransactionsMenuScreen();
void GoBackToMainMenu();
void ShowMainMenuScreen();
string ReadAccountNumber();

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

vector <stClientData> LoadClientDataFromFileToVector(string FileName)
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
    if
        (!CheckAccessPermission(enPermissions::enClient_List))
    {
        ShowAccessDeniedScreen();
        return;
    }

    vector <stClientData> vCD = LoadClientDataFromFileToVector(ClientsFile);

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
    for (stClientData& cd : vCD)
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
    if
        (!CheckAccessPermission(enPermissions::enAddNew_Client))
    {
        ShowAccessDeniedScreen();
        return;
    }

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
    if
        (!CheckAccessPermission(enPermissions::enFind_Client))
    {
        ShowAccessDeniedScreen();
        return;
    }

    vector <stClientData> vCD = LoadClientDataFromFileToVector(ClientsFile);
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

vector <stClientData> SaveClientsDataToFile(string FileName, vector <stClientData> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite
    string DataLine;
    if (MyFile.is_open())
    {
        for (stClientData& C : vClients)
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
            SaveClientsDataToFile(ClientsFile, vCD);

            vCD = LoadClientDataFromFileToVector(ClientsFile);
            cout << "Client Deleted Successfully.";
        }
    }
    else
        cout << "Client not found!";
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
    if
        (!CheckAccessPermission(enPermissions::enDelete_Client))
    {
        ShowAccessDeniedScreen();
        return;
    }

    cout << "--------------------------------------\n\n";
    cout << "\t\tDelete Client Screen\n\n";
    cout << "--------------------------------------\n\n";

    vector <stClientData> vCD = LoadClientDataFromFileToVector(ClientsFile);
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

            SaveClientsDataToFile(ClientsFile, vCD);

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
    if
        (!CheckAccessPermission(enPermissions::enUpdate_Client))
    {
        ShowAccessDeniedScreen();
        return;
    }

    cout << "--------------------------------------\n\n";
    cout << "\t\tUpdate Client Info Screen\n\n";
    cout << "--------------------------------------\n\n";

    vector <stClientData> vCD = LoadClientDataFromFileToVector(ClientsFile);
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
    vector <stClientData> vCD = LoadClientDataFromFileToVector(ClientsFile);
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

        SaveClientsDataToFile(ClientsFile,vCD);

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
    vector <stClientData> vCD = LoadClientDataFromFileToVector(ClientsFile);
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

        SaveClientsDataToFile(ClientsFile, vCD);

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
    vector <stClientData> vCD = LoadClientDataFromFileToVector(ClientsFile);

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

short ReadOption(int To)
{
    short num = 0;

    cout << "Choose what do you want to do? [1 to " << To << "]?";
    cin >> num;

    return num;
}

void ShowTransactionsMenuScreen()
{
    if
        (!CheckAccessPermission(enPermissions::enUpdate_Client))
    {
        ShowAccessDeniedScreen();
        return;
    }

    system("cls");
    cout << "====================================================\n\n";
    cout << "\t\t\t  Transactions Menu Screen\n\n";
    cout << "====================================================\n\n";
    cout << "\t\t[1] Deposit.\n";
    cout << "\t\t[2] Withdraw.\n";
    cout << "\t\t[3] Total Balances.\n";
    cout << "\t\t[4] Main Menu.\n";
    cout << "====================================================\n\n";
    PerformTransactionsMenuOptions((enTransactionsMenuOptions)ReadOption(4));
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
    cout << "\t\t[7] Manage User.\n";
    cout << "\t\t[8] Logout.\n";
    cout << "====================================================\n\n";
    PerformMainMenuOptions((enMainMenuOptions)ReadOption(8));
}

void GoBackToMainMenu()
{
    cout << "\n\nPress any key to go back to main menu ...";
    system("pause>0");
    ShowMainMenuScreen();
}

void GoBackToManageUsersMenu()
{
    cout << "\n\nPress any key to go back to manage users menu ...";
    system("pause>0");
    ShowManageUsersMenuScreen();
}

void ShowEndScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n-----------------------------------\n";
}

void ShowUserDataInTable(stUserData UD)
{
    cout << "|" << left << setw(15) << UD.Name;
    cout << "|" << left << setw(10) << UD.Password;
    cout << "|" << left << setw(12) << UD.Permissions;
}

stUserData ConvertUserDataLineToRecord(string line, string delim)
{
    stUserData User;
    vector <string> vUser = Splitstring(line, delim);

    User.Name = vUser[0];
    User.Password = vUser[1];
    User.Permissions = stoi(vUser[2]);

    return User;
}

bool IsUserExistByName(string FileName, string Name)
{
    stUserData User;
    string line;
    fstream File;
    File.open(FileName, ios::in);

    if (File.is_open())
    {
        while (getline(File, line))
        {
            User = ConvertUserDataLineToRecord(line, "#//#");

            if (User.Name == Name)
            {
                File.close();
                return true;
            }
        }

        File.close();
    }

    return false;
}

void ShowUsersListScreen()
{
    vector <stUserData> vUD = LoadUserDataToVector(UsersFile);

    cout << "\t\t\t\tUsers List (" << vUD.size() << ") User(s).\n\n";

    cout << "==========================================================================================\n\n";

    cout << "|" << left << setw(15) << " User Name ";
    cout << "|" << left << setw(10) << " Password ";
    cout << "|" << left << setw(12) << " Permissions ";

    cout << "\n\n==========================================================================================\n\n";

    for (stUserData UD : vUD)
    {
        ShowUserDataInTable(UD);
        cout << "\n";
    }

    cout << "\n\n==========================================================================================\n\n";
}

int AllowPermissionOrNot(int NumOfOption, string message)
{
    char Allow = 'n';

    cout << message << endl;
    cin >> Allow;

    if (tolower(Allow) == 'n')
        return 0;
    else
        return NumOfOption;
}

int ReadPermissions()
{
	int Permissions = 0;
    char FullAccess = 'n';

    cout << "Do you want to give this user full access ? y/n?\n";
    cin >> FullAccess;

    if (tolower(FullAccess) == 'y')
        return -1;
    
    cout << "[1] Show Client List? y/n?";
	cin >> FullAccess;

    if(tolower(FullAccess) == 'y')
		Permissions += enPermissions::enClient_List;

    cout << "[2] Add New Client? y/n?";
	cin >> FullAccess;

	if (tolower(FullAccess) == 'y')
    		Permissions += enPermissions::enAddNew_Client;

	cout << "[3] Delete Client? y/n?";
	cin >> FullAccess;  

	if (tolower(FullAccess) == 'y')
		Permissions += enPermissions::enDelete_Client;

	cout << "[4] Update Client Info? y/n?";
	cin >> FullAccess;

	if (tolower(FullAccess) == 'y')
		Permissions += enPermissions::enUpdate_Client;  

	cout << "[5] Find Client? y/n?";    
	cin >> FullAccess;

	if (tolower(FullAccess) == 'y')
		Permissions += enPermissions::enFind_Client;

	cout << "[6] Transactions? y/n?";   
	cin >> FullAccess;  

	if (tolower(FullAccess) == 'y')
		Permissions += enPermissions::enTransactions_;

	cout << "[7] Manage User? y/n?";    
	cin >> FullAccess;

	if (tolower(FullAccess) == 'y')
		Permissions += enPermissions::enManage_Users;

	return Permissions;
}

bool CheckAccessPermission(enPermissions Option)
{
    if(CurrentUser.Permissions == enPermissions::enFullAccess)
		return true;

	if((CurrentUser.Permissions & Option) == Option)
		return true;

	return false;
}

stUserData ReadNewUser()
{
    stUserData UD;

    cout << "Enter user name : \n";
    getline(cin >> ws, UD.Name);

    while (IsUserExistByName(UsersFile, UD.Name))
    {
        cout << "The User Name [" << UD.Name << "] is Already Taken!Try Another one : ";
        getline(cin >> ws, UD.Name);
    }

    cout << "Enter a password : \n";
    getline(cin, UD.Password);

    UD.Permissions =  ReadPermissions();

    return UD;
}

string ConvertUserRecordToLine(stUserData UD, string delim)
{
    string line = "";

    line += UD.Name + delim;
    line += UD.Password + delim;
    line += to_string(UD.Permissions);

    return line;
}

void AddNewUser()
{
    stUserData User;
    User = ReadNewUser();
    AddDataLineToFile(UsersFile, ConvertUserRecordToLine(User, "#//#"));
}

void AddNewUsers()
{
    char More = 'y';

    do
    {
        cout << "Adding New User:\n\n\n";
        AddNewUser();

        cout << "User Added Successfully, do you want to add more Users? Y/N?\n";
        cin >> More;

    } while (tolower(More) == 'y');
}

void ShowAddUserScreen()
{
    cout << "--------------------------------------\n\n";
    cout << "\t\tAdd New Users Screen\n\n";
    cout << "--------------------------------------\n\n";

    AddNewUsers();
}

void PrintUserData(stUserData u)
{
    cout << "The following are the user details : \n\n";
    cout << "--------------------------------------\n\n";
    cout << "Name           :" << u.Name << endl;
    cout << "Password       :" << u.Password << endl;
    cout << "Permissions    :" << u.Permissions << endl << endl;
    cout << "--------------------------------------\n\n";
}

string ReadName()
{
    string Name;

    cout << "Please enter User Name? \n";
    cin >> Name;

    return Name;
}

bool FindUserUsingNameAndPassword(string Name, vector <stUserData> vUD, stUserData& UD)
{
    for (stUserData& ud : vUD)
    {
        if (ud.Name == Name)
        {
            UD.Name = ud.Name;
            UD.Password = ud.Password;
            UD.Permissions = ud.Permissions;
            return true;
        }
    }

    return false;
}

void ShowFindUserScreen()
{
    vector <stUserData> vUD = LoadUserDataToVector(UsersFile);
    stUserData UD;
    cout << "--------------------------------------\n\n";
    cout << "\t\tFind User Screen\n\n";
    cout << "--------------------------------------\n\n";

    string Name = ReadName();

    if (FindUserUsingNameAndPassword(Name, vUD, UD))
        PrintUserData(UD);
    else
        cout << "The User with Name [" << Name << "] not found!";
}

bool MarkUserForDeleteByName(string Name, vector <stUserData>& vUsers)
{
    for (stUserData& U : vUsers)
    {
        if (U.Name == Name)
        {
            U.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

vector <stUserData> SaveUsersDataToFile(string FileName, vector <stUserData> vUsers)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string DataLine;
    if (MyFile.is_open())
    {
        for (stUserData& U : vUsers)
        {
            if (U.MarkForDelete == false)
            {
                DataLine = ConvertUserRecordToLine(U, "#//#");
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vUsers;
}

void DeleteUser(vector <stUserData>& vUD, string Name)
{
    stUserData UD;

    if (Name == "Admin")
    {
        cout << "You Cannot Delete This User!";
        return;
    }

    if (FindUserUsingNameAndPassword(Name, vUD, UD))
    {

        PrintUserData(UD);

        char ConfirmDelete = 'n';
        cout << "\n\n\n";
        cout << "Are you sure you want delete this user? y/n? \n";
        cin >> ConfirmDelete;

        if (tolower(ConfirmDelete) == 'y')
        {
            MarkUserForDeleteByName(Name, vUD);
            SaveUsersDataToFile(UsersFile, vUD);

            vUD = LoadUserDataToVector(UsersFile);
            cout << "User Deleted Successfully.";
        }
    }
    else
        cout << "User not found!";
}

void ShowDeleteUserScreen()
{
    cout << "--------------------------------------\n\n";
    cout << "\t\tDelete User Screen\n\n";
    cout << "--------------------------------------\n\n";

    vector <stUserData> vUD = LoadUserDataToVector(UsersFile);
    string Name = ReadName();
    DeleteUser(vUD, Name);
}

stUserData ChangeUserData(string Name)
{
    stUserData ud;

    ud.Name = Name;

    cout << "Enter Password:\n";
    getline(cin >> ws, ud.Password);

    ud.Permissions = ReadPermissions();

    return ud;
}

void UpdateUser(vector <stUserData>& vUD, string Name)
{
    stUserData UD;

    if (FindUserUsingNameAndPassword(Name, vUD, UD))
    {

        PrintUserData(UD);

        char ConfirmUpdate = 'n';
        cout << "\n\n\n";
        cout << "Are you sure you want update this user? y/n? \n";
        cin >> ConfirmUpdate;

        if (tolower(ConfirmUpdate) == 'y')
        {
            for (stUserData& ud : vUD)
            {
                if (ud.Name == Name)
                {
                    ud = ChangeUserData(Name);
                }
            }

            SaveUsersDataToFile(UsersFile, vUD);

            cout << "User Updated Successfully.";
        }
    }
    else
        cout << "User not found!";
}

void ShowUpdateUserScreen()
{
    cout << "--------------------------------------\n\n";
    cout << "\t\tUpdate User Screen\n\n";
    cout << "--------------------------------------\n\n";

    vector <stUserData> vUD = LoadUserDataToVector(UsersFile);
    string Name = ReadName();
    UpdateUser(vUD, Name);
}

void PerformManageMenuOptions(enManageUsersMenuOptions Option)
{
    switch (Option)
    {
    case enManageUsersMenuOptions::enListUsers:
    {
        system("cls");
        ShowUsersListScreen();
        GoBackToManageUsersMenu();
        break;
    }
    case enManageUsersMenuOptions::enAddNewUser:
    {
        system("cls");
        ShowAddUserScreen();
        GoBackToManageUsersMenu();
        break;
    }
    case enManageUsersMenuOptions::enDeleteUser:
    {
        system("cls");
        ShowDeleteUserScreen();
        GoBackToManageUsersMenu();
        break;
    }
    case enManageUsersMenuOptions::enUpdateUser:
    {
        system("cls");
        ShowUpdateUserScreen();
        GoBackToManageUsersMenu();
        break;
    }
    case enManageUsersMenuOptions::enFindUser:
    {
        system("cls");
        ShowFindUserScreen();
        GoBackToManageUsersMenu();
        break;
    }
    case enManageUsersMenuOptions::enMain_Menu:
    {
        GoBackToMainMenu();
    }
    }
}

void ShowManageUsersMenuScreen()
{
    if
        (!CheckAccessPermission(enPermissions::enManage_Users))
    {
        ShowAccessDeniedScreen();
        return;
    }

    system("cls");
    cout << "====================================================\n\n";
    cout << "\t\t\t  Manage Users Screen\n\n";
    cout << "====================================================\n\n";
    cout << "\t\t[1] Show Users List.\n";
    cout << "\t\t[2] Add New User.\n";
    cout << "\t\t[3] Delete User.\n";
    cout << "\t\t[4] Update User Info.\n";
    cout << "\t\t[5] Find User.\n";
    cout << "\t\t[6] Back To Main Menu.\n";
    cout << "====================================================\n\n";
    PerformManageMenuOptions((enManageUsersMenuOptions)ReadOption(6));
}

void ShowAccessDeniedScreen()
{
	cout << "--------------------------------------\n\n";
	cout << "\t\tAccess Denied Screen\n\n";
	cout << "--------------------------------------\n\n";
	cout << "You don't have permission to access this option.\n";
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
        case enMainMenuOptions::enManageUsers:
        {
            system("cls");
            ShowManageUsersMenuScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::enLogout:
        {
            system("cls");
            ShowLoginScreen();
            break;
        }
        }
}

vector <stUserData> LoadUserDataToVector(string FileName)
{
    fstream file;
    vector <string> vLine;
    vector <stUserData> vUD;
    stUserData UD;
    string line;

    file.open(FileName, ios::in);

    if (file.is_open())
    {
        while (getline(file, line))
        {
            vLine = Splitstring(line, "#//#");

            UD.Name = vLine[0];
            UD.Password = vLine[1];
            UD.Permissions = stoi(vLine[2]);

            vUD.push_back(UD);
        }
        file.close();
    }

    return vUD;
}

bool FindUserAndPassToLogin(string Name,string Password,stUserData& User)
{
    vector <stUserData> vUD = LoadUserDataToVector(UsersFile);

    for (stUserData& ud : vUD)
    {
        if (ud.Name == Name && ud.Password == Password)
        {
			User = ud;
            return true;
        }
    }

    return false;
}

bool LoadUserInfo(string Name, string Password)
{
    if(FindUserAndPassToLogin(Name, Password, CurrentUser))
    {
        return true;
    }
    return false;
}

void ShowLoginScreen()
{
	bool LoginFailed = false;
	string Name, Password;

    do
    {
        system("cls");
        cout << "====================================================\n\n";
        cout << "\t\t\t  Login Screen\n\n";
        cout << "====================================================\n\n";

		if (LoginFailed)
		{
			cout << "Invalid User Name or Password, please try again.\n\n";
		}

        cout << "Enter User Name : ";
        cin >> Name;

        cout << "Enter the password : ";
        cin >> Password;

        LoginFailed = !LoadUserInfo(Name, Password);

    } while (LoginFailed);
   
    
        ShowMainMenuScreen();

}

void Logout()
{
    ShowLoginScreen();
}

int main()
{
    ShowLoginScreen();

    return 0;
}
