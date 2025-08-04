
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <iomanip>
using namespace std;
enum enTransOp { eDeposit = 1, eWithDrow = 2, eTotalBalances = 3, eMainMenue = 4 };
struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};
const string ClientsFileName = "Clients.txt";


double CalclulateTotalBalances(string ClientsFileName);


vector <sClient> LoadCleintsDataFromFile(string ClientsFileName);
double CalclulateTotalBalances(string ClientsFileName)
{
	double Total = 0;
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	for (sClient& C : vClients)
	{
		Total += C.AccountBalance;
	}
	return Total;
}


void GoBackToTransActionsMenue();
void PerformTransactions(enTransOp Transop);
void ShowMainMenue();

vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord; // define a string variable
	// use find() function to get the position of the delimiters
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos); // store the word
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length()); /* erase() until
		positon and move to next word. */
	}
	if (S1 != "")
	{
		vString.push_back(S1); // it adds last word of the string.
	}
	return vString;
}

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector<string> vClientData;
	vClientData = SplitString(Line, Seperator);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);//cast string to double
	return Client;
}
string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);
	return stClientRecord;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}

sClient ReadNewClient()
{
	sClient Client;
	cout << "Enter Account Number? ";
	// Usage of std::ws will extract allthe whitespace character
	getline(cin >> ws, Client.AccountNumber);
	while (ClientExistsByAccountNumber(Client.AccountNumber,
		ClientsFileName))
	{
		cout << "\nClient with [" << Client.AccountNumber
			<< "] already exists, Enter another Account Number ? ";
		getline(cin >> ws, Client.AccountNumber);
	}
	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;

	return Client;
}

vector <sClient> LoadCleintsDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}
void PrintClientRecordLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void ShowAllClientsScreen()
{
	vector <sClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")Client(s).";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else
		for (sClient Client : vClients)
		{
			PrintClientRecordLine(Client);
			cout << endl;
		}
	cout <<
		"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

void PrintClientCard(sClient Client)
{
	cout << "\nThe following are the client details:\n";
	cout << "-----------------------------------";
	cout << "\nAccout Number: " << Client.AccountNumber;
	cout << "\nPin Code : " << Client.PinCode;
	cout << "\nName : " << Client.Name;
	cout << "\nPhone : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance;
	cout << "\n-----------------------------------\n";
}
bool FindClientByAccountNumber(string AccountNumber, vector	<sClient> vClients, sClient& Client)
{
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}
sClient ChangeClientRecord(string AccountNumber, sClient& Client)
{
	Client.AccountBalance = 0;

	Client.AccountNumber = AccountNumber;
	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance? ";

	double temp = Client.AccountBalance;
	cin >> Client.AccountBalance;

	return Client;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;

			return true;
		}
	}
	return false;
}
vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite
	string DataLine;
	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				//we only write records that are not marked for delete.
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}
void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}
void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}
void AddNewClients()
{
	char AddMore = 'Y';
	do
	{
		//system("cls");
		cout << "Adding New Client:\n\n";
		AddNewClient();
		cout << "\nClient Added Successfully, do you want to add more clients ? Y / N ? ";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');
}

bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients,
		Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
			SaveCleintsDataToFile(ClientsFileName, vClients);
			//Refresh Clients
			vClients = LoadCleintsDataFromFile(ClientsFileName);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients) {
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{

		PrintClientCard(Client);
		cout << "\n\nAre you sure you want update this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber, C);
					break;
				}
			}
			SaveCleintsDataToFile(ClientsFileName, vClients);
			cout << "\n\nClient Updated Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber
			<< ") is Not Found!";
		return false;
	}
}
string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "\nPlease enter AccountNumber? ";
	cin >> AccountNumber;
	return AccountNumber;
}
int  ShowTransActionsMenueScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tTransActions Menue Screen";
	cout << "\n-----------------------------------\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] WithDrow.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "Choose What do u want to do ?";
	short x;
	cin >> x;
	return x;
}
void ShowDeleteClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);
}
void ShowUpdateClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClients);
}
void ShowAddNewClientsScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------\n";
	AddNewClients();
}
void UpdateClientRecord(sClient UpdatedClient, string FileName)
{
	vector<sClient> Clients;
	fstream File;
	string Line;

	File.open(FileName, ios::in);
	while (getline(File, Line))
	{
		vector<string> ClientData = SplitString(Line, "#//#");

		if (ClientData.size() >= 5)
		{
			sClient Client;
			Client.AccountNumber = ClientData[0];
			Client.PinCode = ClientData[1];
			Client.Name = ClientData[2];
			Client.Phone = ClientData[3];
			Client.AccountBalance = stod(ClientData[4]);

			if (Client.AccountNumber == UpdatedClient.AccountNumber)
				Clients.push_back(UpdatedClient);
			else
				Clients.push_back(Client);
		}
	}
	File.close();

	File.open(FileName, ios::out | ios::trunc);
	for (sClient C : Clients)
	{
		File << C.AccountNumber << "#//#"
			<< C.PinCode << "#//#"
			<< C.Name << "#//#"
			<< C.Phone << "#//#"
			<< C.AccountBalance << "\n";
	}
	File.close();
}

void GoBackToTransActionsMenue()
{
	cout << "\n\nPress any key to go back to Transactions Menue...";
	system("pause>0");
	system("cls");

	PerformTransactions(enTransOp(ShowTransActionsMenueScreen()));
}
sClient GetClientByAccountNumber(string AccNum, string FileName)
{
	fstream File;
	File.open(FileName, ios::in);

	sClient Client;
	string Line;

	while (getline(File, Line))
	{
		vector<string> ClientData = SplitString(Line, "#//#");

		if (ClientData.size() >= 5)
		{
			if (ClientData[0] == AccNum)
			{
				Client.AccountNumber = ClientData[0];
				Client.PinCode = ClientData[1];
				Client.Name = ClientData[2];
				Client.Phone = ClientData[3];
				Client.AccountBalance = stod(ClientData[4]);
				break;
			}
		}
	}

	File.close();
	return Client;
}
void ShowFindClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tFind Client Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients =
		LoadCleintsDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();
	if (FindClientByAccountNumber(AccountNumber, vClients,
		Client))
		PrintClientCard(Client);
	else
		cout << "\nClient with Account Number[" << AccountNumber
		<< "] is not found!";
}
void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n-----------------------------------\n";
}
void ShowLogInScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tLog In Screen";
	cout << "\n-----------------------------------\n";
}
enum enMainMenueOptions
{
	eListClients = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5,
	eTransactions = 6,
	eManageUsers = 7,
	eLogOut = 8

};

void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	system("cls");
	ShowMainMenue();
}
short ReadMenueOption()
{
	cout << "Choose what do you want to do? [1 to 7]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}


void PerformDeposit(sClient Client, double DepAmount)
{
	Client.AccountBalance += DepAmount;
	UpdateClientRecord(Client, ClientsFileName);

	cout << "\nTranactions done Successfully .\nNew Balance is " << Client.AccountBalance << endl;
}
void PerformWithDraw(sClient Client, double WithDraw)
{
	WithDraw *= -1;
	PerformDeposit(Client, WithDraw);
}

void ShowWithDrawScreen()
{
	cout << "________________________________________________\n";
	cout << "\tWithdraw Screen \n";
	cout << "________________________________________________\n";

	string AccNum = ReadClientAccountNumber();

	while (!ClientExistsByAccountNumber(AccNum, ClientsFileName))
	{
		cout << "\nClient With Account Number [" << AccNum
			<< "] Not Existed. Enter Another Account Number. ";
		cin >> AccNum;
	}
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

	sClient	Client = GetClientByAccountNumber(AccNum, ClientsFileName);

	PrintClientCard(Client);

	cout << "\nPlease enter Withdraw Amount : ";
	double Withdraw;
	cin >> Withdraw;
	while (Withdraw > Client.AccountBalance)
	{
		cout << "Withdraw exceeds Account Balance .\nPlease Enter Another amount .\n";
		cin >> Withdraw;

	}


	char answer = 'n';
	cout << "\nAre u sure u want to perform this Tranaction y/n ?";
	cin >> answer;


	if (toupper(answer) == 'Y')
	{
		PerformWithDraw(Client, Withdraw);
	}

	else
	{
		cout << "\nTransaction was cancelled \n";
	}
	GoBackToTransActionsMenue();
}
void ShowDepositScreen()
{
	cout << "________________________________________________\n";
	cout << "\tDeposit Screen \n";
	cout << "________________________________________________\n";

	string AccNum = ReadClientAccountNumber();

	while (!ClientExistsByAccountNumber(AccNum, ClientsFileName))
	{
		cout << "\nClient With Account Number [" << AccNum
			<< "] Not Existed. Enter Another Account Number. ";
		cin >> AccNum;
	}

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

	sClient	Client = GetClientByAccountNumber(AccNum, ClientsFileName);

	PrintClientCard(Client);

	cout << "\nPlease enter Deposit Amount : ";
	double DepAmount;
	cin >> DepAmount;


	char answer = 'n';
	cout << "\nAre u sure u want to perform this Tranaction y/n ?";
	cin >> answer;


	if (toupper(answer) == 'Y')
	{
		PerformDeposit(Client, DepAmount);
	}

	else
	{
		cout << "\nTransaction was cancelled \n";
	}

	GoBackToTransActionsMenue();
}
void ShowTotalBalancesScreen()
{
	vector < sClient > vClients = LoadCleintsDataFromFile(ClientsFileName);
	cout << "\tBalance List (" << vClients.size() << ") client (s).\n";

	cout << "\n------------------------------------------------------------------\n";
	cout << "| " << setw(15) << " Account Number " << "| " << setw(30) << " Client Name " << "| " << setw(15) << " Balance ";
	cout << "\n------------------------------------------------------------------\n";

	for (sClient& c : vClients)
	{
		cout << "| " << setw(15) << c.AccountNumber << "| " << setw(30) << c.Name << "| " << setw(15) << c.AccountBalance;
		cout << "\n";
	}
	cout << "\n------------------------------------------------------------------\n";

	cout << "\tTotal Balances = " << CalclulateTotalBalances(ClientsFileName) << "\n";
	GoBackToTransActionsMenue();
}

void PerformTransactions(enTransOp Transop)
{
	switch (Transop)
	{

	case enTransOp::eDeposit:
		system("cls");
		ShowDepositScreen();
		GoBackToTransActionsMenue();
		break;

	case enTransOp::eWithDrow:
		system("cls");
		ShowWithDrawScreen();
		GoBackToTransActionsMenue();
		break;

	case enTransOp::eTotalBalances:
		system("cls");
		ShowTotalBalancesScreen();
		GoBackToTransActionsMenue();
		break;

	case enTransOp::eMainMenue:
		system("cls");
		ShowMainMenue();
		break;
	}
}
void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
 {
	switch (MainMenueOption)
	{
	case enMainMenueOptions::eListClients:
	{
		system("cls");
		ShowAllClientsScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueOptions::eAddNewClient:
		system("cls");
		ShowAddNewClientsScreen();
		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eDeleteClient:
		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eUpdateClient:
		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eFindClient:
		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eTransactions:
	{
		system("cls");
		int TransOper = ShowTransActionsMenueScreen();
		PerformTransactions(static_cast<enTransOp>(TransOper));
		break;
	}
	case enMainMenueOptions::eManageUsers:
		system("cls");
		////////_______________________
		ShowEndScreen();
		break;


	case enMainMenueOptions::eLogOut:
		system("cls");
		ShowEndScreen();
		break;

	}
}
void ShowMainMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	//cout << "\t[7] Manage Users.\n";
	//cout << "\t[8] Log out.\n";
	cout << "\t[7] Exit.\n";

	cout << "===========================================\n";
	PerfromMainMenueOption((enMainMenueOptions)ReadMenueOption());
}
enum enManageUsersOptions
{
	eListUser = 1, eAddUser = 2,
	eDeleteUser = 3, eUpdateUser = 4,
	eFindUser = 5,
	eBacktoMainMenue = 6,


};
	
		
int main()
{
	
	ShowMainMenue();
	system("pause>0");
	return 0;

}