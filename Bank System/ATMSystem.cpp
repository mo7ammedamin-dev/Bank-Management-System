#include<iostream>
#include<vector>
#include<string>
#include<fstream>
using namespace std;

const string ClientsFile = "Clients.txt";

enum enATMOptions { enQuickWithdraw = 1, enNormalWithdraw = 2, enDeposit = 3, enCheckBalance = 4, enLogout = 5 };

struct stClientData
{
	string AccountNumber, PinCode, Name, Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};

stClientData CurrentClient;

void ShowATMMainMenuScreen();
void PerformATMMainMenuScreenOptions(enATMOptions Option);
void PerformQuickWithdrawTransaction(int Option);
void ShowNormalWithdrawScreen();
void Login();

vector <string> Splitstring(string s, string delim)
{
	vector <string> vS;
	size_t pos = 0;
	string token;
	while ((pos = s.find(delim)) != string::npos)
	{
		token = s.substr(0, pos);
		vS.push_back(token);
		s.erase(0, pos + delim.length());
	}
	vS.push_back(s);
	return vS;
}

string ConvertRecordToLine(stClientData Client, string delim)
{
	string line = "";
	line += Client.AccountNumber + delim;
	line += Client.PinCode + delim;
	line += Client.Name + delim;
	line += Client.Phone + delim;
	line += to_string(Client.AccountBalance);
	return line;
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
			if (vLine.size() == 5)
			{
				Client.AccountNumber = vLine[0];
				Client.PinCode = vLine[1];
				Client.Name = vLine[2];
				Client.Phone = vLine[3];
				Client.AccountBalance = stod(vLine[4]);
				vClients.push_back(Client);
			}
		}
		File.close();
	}
	return vClients;
}

void SaveClientDataToFile(string FileName,vector <stClientData> vClients)
{ 
	fstream file;
	string line;

	file.open(FileName, ios::out);

	if (file.is_open())
	{ 
		for (stClientData Client : vClients)
		{
			line = ConvertRecordToLine(Client, "#//#");
			file << line << endl;
		}
		file.close();
	}
}

short ReadOption(short From, short To)
{
	short Option;
	cin >> Option;
	while (Option < From || Option > To)
	{
		cout << "Invalid option, please try again: ";
		cin >> Option;
	}
	return Option;
}

void GoBackToATMMainMenu()
{
	cout << "\nPress any key to go back to ATM Main Menu...";
	system("pause>0");
	ShowATMMainMenuScreen();
}

void ShowATMMainMenuScreen()
{
	system("cls");
	cout << "===============================\n";
	cout << "\tATM Main Menu Screen\n";
	cout << "===============================\n";
	cout << "[1] Quick Withdraw.\n";
	cout << "[2] Normal Withdraw.\n";
	cout << "[3] Deposit.\n";
	cout << "[4] Check Balance.\n";
	cout << "[5] Logout.\n";
	cout << "===============================\n";
	cout << "Please choose what do you want to do? [1 to 5]: ";
	PerformATMMainMenuScreenOptions((enATMOptions)ReadOption(1, 5));
}

void ShowQuickWithdrawScreen()
{
	cout << "===============================\n";
	cout << "\n\t\tQuick Withdraw Screen\n";
	cout << "===============================\n";

	cout << "[1] 20\n";
	cout << "[2] 50\n";
	cout << "[3] 100\n";
	cout << "[4] 200\n";
	cout << "[5] 400\n";
	cout << "[6] 600\n";
	cout << "[7] 800\n";
	cout << "[8] 1000\n";
	cout << "[9] Exit\n";

	cout << "===============================\n";
	cout << "Your Balance: " << CurrentClient.AccountBalance << endl;
	cout << "\nPlease choose what to withdraw from [1 to 8]: ";
	PerformQuickWithdrawTransaction(ReadOption(1, 9));
}

int GetQuickWithdrawAmount(int Option)
{
	switch (Option)
	{
	case 1: return 20;
	case 2: return 50;
	case 3: return 100;
	case 4: return 200;
	case 5: return 400;
	case 6: return 600;
	case 7: return 800;
	case 8: return 1000;
	default:
		return -1;
	}
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <stClientData>& vClients)
{
	char Answer = 'n';

	cout << "\n\nAre you sure you want perfrom this transaction? y / n ? ";
		cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		for (stClientData& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveClientDataToFile(ClientsFile, vClients);
				cout << "\n\nDone Successfully. New balance is: "
					<< C.AccountBalance;
				return true;
			}
		}
		return false;
	}
}

void PerformQuickWithdrawTransaction(int Option)
{
	if (Option == 9)
	{
		GoBackToATMMainMenu();
		return;
	}

	int WithdrawAmount = GetQuickWithdrawAmount(Option);

	if (WithdrawAmount == 0 || WithdrawAmount > CurrentClient.AccountBalance)
	{
		cout << "You don't have enough balance to perform this transaction, enter a lower amount.\n";
		system("pause");
		ShowQuickWithdrawScreen();
		return;
	}
	
	vector <stClientData> vClients = LoadClientDataFromFileToVector(ClientsFile);
	if (DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, -1 * WithdrawAmount, vClients))
	{
		CurrentClient.AccountBalance -= WithdrawAmount;
	}
}

double ReadAmount(int MultipleOf)
{
	double Amount = 0;

	do
	{
		cout << "Please enter the amount multiple of " << MultipleOf << "'s to withdraw: ";
		cin >> Amount;
	} while (Amount <= 0 || ((int)Amount % MultipleOf) != 0);

	return Amount;
}

void NormalWithdraw(double amount)
{
	double WithdrawAmount = amount;

	if (WithdrawAmount == 0 || WithdrawAmount > CurrentClient.AccountBalance)
	{
		cout << "You don't have enough balance to perform this transaction, enter a lower amount.\n";
		system("pause");
		ShowQuickWithdrawScreen();
		return;
	}

	vector <stClientData> vClients = LoadClientDataFromFileToVector(ClientsFile);
	if (DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, -1 * WithdrawAmount, vClients))
	{
		CurrentClient.AccountBalance -= WithdrawAmount;
	}
}

void ShowNormalWithdrawScreen()
{
	system("cls");
	cout << "===============================\n";
	cout << "\t\tNormal Withdraw Screen\n";
	cout << "===============================\n";
	
	NormalWithdraw(ReadAmount(5));
}

int ReadDepositAmount()
{
	int Amount = 0;
	do
	{
		cout << "Please enter a positive amount to deposit: ";
		cin >> Amount;

	} while (Amount <= 0);

	return Amount;
}

void Deposit(double amount)
{
	double DepositAmount = amount;

	vector <stClientData> vClients = LoadClientDataFromFileToVector(ClientsFile);
	if (DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, DepositAmount, vClients))
	{
		CurrentClient.AccountBalance += DepositAmount;
	}
}

void ShowDepositScreen()
{
	system("cls");
	cout << "===============================\n";
	cout << "\t\tDeposit Screen\n";
	cout << "===============================\n";
	
	Deposit((double)ReadDepositAmount());
}

void ShowCheckBalanceScreen()
{
	system("cls");
	cout << "===============================\n";
	cout << "\t\tCheck Balance Screen\n";
	cout << "===============================\n";
	cout << "Your current balance is: " << CurrentClient.AccountBalance << endl;
}

void PerformATMMainMenuScreenOptions(enATMOptions Option)
{
	switch (Option)
	{
	case enQuickWithdraw:
	{
		system("cls");
		ShowQuickWithdrawScreen();
		GoBackToATMMainMenu();
		break;
	}
	case enNormalWithdraw:
	{
		system("cls");
		ShowNormalWithdrawScreen();
		GoBackToATMMainMenu();
		break;
	}
	case enDeposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackToATMMainMenu();
		break;
	}
	case enCheckBalance:
	{
		system("cls");
		ShowCheckBalanceScreen();
		GoBackToATMMainMenu();
		break;
	}
	case enLogout:
	{
		system("cls");
		Login();
		break;
	}
	default:
		cout << "Invalid Option.\n";
		break;
	}
}

bool LoadClientInfo(string AccountNumber, string PinCode)
{
	vector <stClientData> vClients = LoadClientDataFromFileToVector(ClientsFile);
	for (stClientData Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber && Client.PinCode == PinCode)
		{
			CurrentClient = Client;
			return true;
		}
	}
	return false;
}

void Login()
{
	bool LoginFailed = false;
	
	do
	{
		system("cls");
		string AccountNumber, PinCode;
		cout << "===============================\n";
		cout << "\tATM Login Screen\n";
		cout << "===============================\n";

		if(LoginFailed)
			cout << "Invalid Account Number or Pin Code, please try again.\n\n";

		cout << "Please enter your account number: ";
		cin >> AccountNumber;
		cout << "Please enter your pin code: ";
		cin >> PinCode;

		LoginFailed = !LoadClientInfo(AccountNumber, PinCode);

	} while (LoginFailed);
	
	ShowATMMainMenuScreen();
}

int main()
{
	Login();

	return 0;
}