#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include<fstream>
using namespace std;

string ClientFileName = "Clients.txt";

void ShowLogInScreen();
void ShowAtmMenueScreen();
void ShowQuickWithdrawScreen();

struct sClient {
	string AccountNumber;
	string PinCode;
	string ClientName;
	string ClientPhone;
	double Balance;
};
sClient CurrentClient;
vector<sClient> vClients;

enum eOptionsATMMenue {
	eQuickWithdraw = 1,
	eNormalWithdraw = 2,
	eDeposit = 3,
	eCkeackBalance = 4,
	eCardInfo = 5,
	eLogout = 6
};
enum eOptionsQuickWithdraw {
	e20 = 1,
	e50 = 2,
	e100 = 3,
	e200 = 4,
	e400 = 5,
	e600 = 6,
	e800 = 7,
	e1000 = 8,
	eExit = 9

};

/*======================================================================*/

void TitleAllScreen(string Title) {
	cout << "==============================================\n";
	printf("\t\t%s\n", Title.c_str());
	cout << "==============================================\n";
}

void GoBackAtmMenue() {
	printf("\n\nPress Any Key to Go back Main Menue... ");
	system("pause>0");
	ShowAtmMenueScreen();
}

bool ReadNumberDevidBy5(int& Amount) {
	cout << "\nEnter an Amount Multiple of 5's : ";
	cin >> Amount;
	if (Amount % 5 == 0)
		return true;
	return false;
}

bool CompareTowNumber(int& Amount, double& Balance) {
	return (Balance >= Amount);
}

vector<string> SplitString(string Phase, string Delim) {
	short Pos = 0;
	string Word;
	vector<string> splitWord;
	while ((Pos = Phase.find(Delim)) != std::string::npos) {
		Word = Phase.substr(0, Pos);
		if (Word != "")
			splitWord.push_back(Word);
		Phase.erase(0, Pos + Delim.length());
	}
	if (Phase != "")
		splitWord.push_back(Phase);
	return splitWord;
}

sClient ConvertLineToRecordClient(string Line, string Separator = "#//#") {
	sClient Client;
	vector<string> splitLine = SplitString(Line, Separator);
	Client.AccountNumber = splitLine[0];
	Client.PinCode = splitLine[1];
	Client.ClientName = splitLine[2];
	Client.ClientPhone = splitLine[3];
	Client.Balance = stod(splitLine[4]);
	return Client;
}

string ConvertRecordClientToLine(sClient Client, string Separator = "#//#") {
	string convertClient = "";
	convertClient += Client.AccountNumber + Separator;
	convertClient += Client.PinCode + Separator;
	convertClient += Client.ClientName + Separator;
	convertClient += Client.ClientPhone + Separator;
	convertClient += to_string(Client.Balance);
	return convertClient;
}

vector<sClient> LoadClientsInfoFromFile(string FileName) {
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open()) {
		string Line;
		sClient Client;
		while (getline(MyFile, Line)) {
			Client = ConvertLineToRecordClient(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}

/*======================================================================*/

void UpdateClientsVector(sClient Client) {
	for (sClient& C : vClients) {
		if (C.AccountNumber == Client.AccountNumber)
			C = Client;
	}
}

void UpdateFile(string FileName) {

	fstream MyFile;
	MyFile.open(FileName, ios::out);//write Mode
	if (MyFile.is_open()) {
		for (sClient C : vClients) {
			MyFile << ConvertRecordClientToLine(C) << endl;
		}
		MyFile.close();
	}

}

void UpdateBalance(int Amount) {
	CurrentClient.Balance += Amount;
	UpdateClientsVector(CurrentClient);
	UpdateFile(ClientFileName);
}

/*======================================================================*/

void PerformQuickWithdraw(int Amount) {
	char Answer;
	bool GraterThanBalance = !CompareTowNumber(Amount, CurrentClient.Balance);

	if (GraterThanBalance) {

		cout << "\nThe Amount excesed Your balance, make another choice.\n";
		system("pause");
		system("cls");
		ShowQuickWithdrawScreen();

	}
	else {

		cout << "\nAre you sure you want perform this transaction ? Y/N ? ";
		cin >> Answer;

		if (toupper(Answer) == 'Y') {
			UpdateBalance(-1 * Amount);
			cout << "\nDone Successfully, Your New Balance is : " << CurrentClient.Balance;
		}
	}
}

void PerformQuickWithdrawOption(eOptionsQuickWithdraw QuickWithdrawOption) {

	switch (QuickWithdrawOption)
	{
	case e20:
		PerformQuickWithdraw(20);
		GoBackAtmMenue();
		break;
	case e50:
		PerformQuickWithdraw(50);
		GoBackAtmMenue();
		break;
	case e100:
		PerformQuickWithdraw(100);
		GoBackAtmMenue();
		break;
	case e200:
		PerformQuickWithdraw(200);
		GoBackAtmMenue();
		break;
	case e400:
		PerformQuickWithdraw(400);
		GoBackAtmMenue();
		break;
	case e600:
		PerformQuickWithdraw(600);
		GoBackAtmMenue();
		break;
	case e800:
		PerformQuickWithdraw(800);
		GoBackAtmMenue();
		break;
	case e1000:
		PerformQuickWithdraw(1000);
		GoBackAtmMenue();
		break;
	case eExit:
		break;
	default:
		break;
	}
}

short ReadQuickWithdrawOption() {
	short Option;
	cout << "\n\nChoose what to withdraw from [1] to [8] ? ";
	cin >> Option;
	return Option;
}

/*======================================================================*/

void ShowQuickWithdrawScreen() {

	TitleAllScreen("Quick Withdraw Screen");

	cout << "\t[1] 20  \t [2] 50\n";
	cout << "\t[3] 100 \t [4] 200\n";
	cout << "\t[5] 400 \t [6] 600\n";
	cout << "\t[7] 800 \t [8] 1000\n";
	cout << "\t[9] Exit\n";
	cout << "==============================================\n";
	cout << "Your Balance is " << CurrentClient.Balance;

	PerformQuickWithdrawOption(eOptionsQuickWithdraw(ReadQuickWithdrawOption()));

}

void ShowNormalWithdrawScreen() {
	int Amount = 0;
	char Answer;
	bool DevidBy5 = false;
	bool GraterThanBalance = false;

	TitleAllScreen("Normal Withdraw Screen");
	do {

		if (GraterThanBalance) {

			cout << "\nThe Amount excesed Your balance, make another choice.\n";
			system("pause");
			system("cls");
			TitleAllScreen("Normal Withdraw Screen");

		}
		do {

			DevidBy5 = !ReadNumberDevidBy5(Amount);

		} while (DevidBy5);

		GraterThanBalance = !CompareTowNumber(Amount, CurrentClient.Balance);

	} while (GraterThanBalance);

	cout << "\nAre you sure you want perform this amount ? Y/N ? ";
	cin >> Answer;

	if (toupper(Answer) == 'Y') {
		UpdateBalance(-1 * Amount);
		cout << "\nDone Successfully, Your New Balance is : " << CurrentClient.Balance;
	}

}

void ShowDepositScreen() {

	int Amount = 0;
	char Answer;

	TitleAllScreen("Deposit Screen");

	cout << "\nEnter a positive Deposit Amount : ";
	cin >> Amount;

	cout << "\nAre you sure you want Deposit this amount ? Y/N ? ";
	cin >> Answer;

	if (toupper(Answer) == 'Y') {
		UpdateBalance(Amount);
		cout << "\nDone Successfully, Your New Balance is : " << CurrentClient.Balance;
	}
}

void ShowCheakBalanceScreen() {
	TitleAllScreen("Cheack Balance Screen");
	cout << "\nYour Balance Is : " << CurrentClient.Balance << "\n";
}

void ShowCardInfoScreen() {
	TitleAllScreen("Card Info Screen");
	cout << "Your Account Number : " << CurrentClient.AccountNumber;
	cout << "\nYour User Name : " << CurrentClient.ClientName;
	cout << "\nYour Phone : " << CurrentClient.ClientPhone;
	cout << "\nYour PinCode : " << CurrentClient.PinCode;
	cout << "\nYour Balance : " << CurrentClient.Balance;
	cout << "\n==============================================\n";
}

/*======================================================================*/

void PerformClientOption(eOptionsATMMenue ClientOption) {
	switch (ClientOption)
	{
	case eQuickWithdraw:
		system("cls");
		ShowQuickWithdrawScreen();
		GoBackAtmMenue();
		break;
	case eNormalWithdraw:
		system("cls");
		ShowNormalWithdrawScreen();
		GoBackAtmMenue();
		break;
	case eDeposit:
		system("cls");
		ShowDepositScreen();
		GoBackAtmMenue();
		break;
	case eCkeackBalance:
		system("cls");
		ShowCheakBalanceScreen();
		GoBackAtmMenue();
		break;
	case eCardInfo:
		system("cls");
		ShowCardInfoScreen();
		GoBackAtmMenue();
	case eLogout:
		ShowLogInScreen();
		break;
	default:
		break;
	}
}

short ReadClientOption() {
	short Option;
	cout << "Choose what do you want to do ? [1-6] ? ";
	cin >> Option;
	return Option;
}

void ShowAtmMenueScreen() {
	system("cls");
	TitleAllScreen("ATM Main Menue Screen");
	printf("\t[1] Quick Withdraw.\n");
	printf("\t[2] Normal Withdraw.\n");
	printf("\t[3] Deposit.\n");
	printf("\t[4] Cheack Balance.\n");
	printf("\t[5] Info Card.\n");
	printf("\t[6] LogOut.\n");
	cout << "==============================================\n";
	PerformClientOption(eOptionsATMMenue(ReadClientOption()));
}

/*======================================================================*/

bool CheackCLient(string AccountNumber, string PinCode) {
	for (sClient C : vClients) {
		if ((C.AccountNumber == AccountNumber) && (C.PinCode == PinCode)) {
			CurrentClient = C;
			return true;
		}
	}
	return false;
}

void ShowLogInScreen() {
	string AccountNumber;
	string PinCode;
	bool InvalidAccount = false;
	vClients = LoadClientsInfoFromFile(ClientFileName);

	do {
		system("cls");
		TitleAllScreen("LogIn Screen");
		if (InvalidAccount) {
			cout << "Invalid Account Number / PinCode!\n\n";
		}
		cout << "Enter Account Number : ";
		cin >> AccountNumber;

		cout << "Enter PinCode : ";
		cin >> PinCode;
		InvalidAccount = !CheackCLient(AccountNumber, PinCode);

	} while (InvalidAccount);

	ShowAtmMenueScreen();
}

/*======================================================================*/

int main()
{
	ShowLogInScreen();
}
