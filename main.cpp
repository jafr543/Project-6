#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>


using namespace std;

const string ClientsFileName = "jafr.txt";


void ShowATMMainMenueScreen();

struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

sClient currentClient;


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

        S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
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
    Client.AccountBalance = stod(vClientData[4]);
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

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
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

void AddDataLineToFile(string FileName, string  stDataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {

        MyFile << stDataLine << endl;

        MyFile.close();
    }
}

string ReadClientAccountNumber()
{
    string AccountNumber = "";

    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;

}

string ReadClientPincode()
{
    string Pincode = "";

    cout << "\nPlease enter Pincode? ";
    cin >> Pincode;
    return Pincode;

}

bool ChecktheAccountNumberAndPincode(string AccountNumber, string PinCode, vector<sClient>& vClients, sClient &Client)
{
    return(FindClientByAccountNumber(AccountNumber, vClients, Client))?((Client.PinCode==PinCode)) : false;
}

void CheckHowManyTrialsLeft(string AccountNumber, string PinCode, vector<sClient>& vClients, sClient &Client)
{
    short counter=3;


   while(ChecktheAccountNumberAndPincode(AccountNumber, PinCode, vClients, Client)==false)
   {
       system("cls");
    cout << "\n====================================\n";
    cout << "\tLogin Screen";
    cout << "\n====================================\n";
       counter--;

        if(counter==0)
        {
           cout << "\n\nyou have use All your trials for ToDay!\n\n";
           return;
        }

        cout << "AccountNumber or PinCode are wrong! You have [" << counter << "] more trials ,\n\n\a";
        AccountNumber = ReadClientAccountNumber();
        PinCode = ReadClientPincode();
   }

   currentClient = Client;

    ShowATMMainMenueScreen();
}

bool ChangeAmount(string AccountNumber ,double Amount ,vector<sClient> &vClient)
{

    char Answr='n';

        cout << "\n\nAre you sure you want to Preform this Transaction?[Y/N]?";
        cin >> Answr;

            if(toupper(Answr)=='Y'){

           for(sClient &C : vClient){

          if(C.AccountNumber==AccountNumber){
            C.AccountBalance+=Amount;

            SaveCleintsDataToFile(ClientsFileName,vClient);

            currentClient.AccountBalance=C.AccountBalance;

            cout << "\n\nDone successfully,The New Balance: "<< currentClient.AccountBalance;


                                return true;}
                                    }
                                   }  return false;
}

bool isMultiple5(int Amount)
{
    return(Amount%5==0)? true : false;
}

void TotalBalanceList(sClient Client)
{
    cout << "|" << setw(15) << left << Client.AccountNumber;
    cout << "|" << setw(12) << left << Client.Name;
    cout << "|" << setw(13) << left << Client.AccountBalance;
}

short  ReadQuickWithdrawOption()
{
    short Option=0;
    cout << "\n\nChoose What To Do [1]to[9]?";
    cin >> Option;

    while(Option<1 || Option>9)
  {
      cout << "Error Number out of Rang! Pleas Try again: ";
      cin >> Option;

  }
    return Option;
}

void PerfromQuickWithDraw(short Amount,vector<sClient>& vClient)
{
    short arr[8]={20,50,100,200,400,600,800,1000};

   if(Amount==9)
   {
     ShowATMMainMenueScreen();
     return;
   }

   else
    {
        Amount=arr[Amount-1];
        ChangeAmount(currentClient.AccountNumber,Amount*-1,vClient);
        return;
    }



   return;
}

void QuickWithDrawScreen()
{
    cout << "======================================\n";
    cout << "\t Quick Withdraw Screen";
    cout << "\n====================================\n\n";
    cout << "\t[1] 20\t\t[2] 50\n";
    cout << "\t[3] 100\t\t[4] 200\n";
    cout << "\t[5] 400\t\t[6] 600\n";
    cout << "\t[7] 800\t\t[8] 1000\n";
    cout << "\t[9] Exit\n";
    cout << "=======================================\n";
    cout << "Your Balance is: " << currentClient.AccountBalance;


   vector<sClient> vClient = LoadCleintsDataFromFile(ClientsFileName);

    PerfromQuickWithDraw(ReadQuickWithdrawOption(),vClient);

}

int ReadDepositAmount()
{
      int Amount=0;
   cout << "\nPleas Enter Deposit Amount: ";
   cin >> Amount;

   while(Amount<=0)
   {

       if(Amount==0)
       {
           cout << "\n\nError you Cant Deposit 0!, Pleas Try Again: ";
       }
       else
       {
          cout << "\n\nError! Pleas Enter a Positive Amount: ";
       }

       cin >> Amount;
   }
   return Amount;
}

void PerFormDepositAmount()
{
       sClient Client;
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    int Amount = ReadDepositAmount();

    ChangeAmount(currentClient.AccountNumber,Amount,vClients);
}

void ShowDepositScreen()
{
    cout << "\n====================================\n";
    cout << "\tDeposit Screen";
    cout << "\n====================================\n";
    cout << "Your Balance : " << currentClient.AccountBalance << "\n\n";

    PerFormDepositAmount();
}

int ReadNormalWithDrawAmount()
{
       int Amount=0;

    cout << "\nEnter an Amount multiple of 5's ?";

   cin >> Amount;

    while(Amount>currentClient.AccountBalance || isMultiple5(Amount)==false)
    {
        if(Amount>currentClient.AccountBalance)
        {
        cout << "\nAmount Exceeds the balance, you can withdraw up to : " << currentClient.AccountBalance << endl;
        cout << "\nPlease enter another amount? ";
        }
        else
        {
            cout << "\nAmount are Not Multiple of 5's ! Pleas Try Again: ";
        }

        cin >> Amount;
    }

    return Amount;
}
void PerformNormalWithdrawAmount()
{

    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

        int Amount = ReadNormalWithDrawAmount();

         ChangeAmount(currentClient.AccountNumber, Amount*-1, vClients);
}

void ShowNormalWithdrawScreen()
{

    cout << "\n====================================\n";
    cout << "\tNormal Withdraw Screen";
    cout << "\n====================================\n";
    cout << "Your Balance : " << currentClient.AccountBalance << "\n\n";


  PerformNormalWithdrawAmount();
}

void ShowCheckBalanceScreen()
{

    cout << "\n=========================================================\n";
    cout << "\n\t Your Total Balances is: " << currentClient.AccountBalance;
    cout << "\n\n=========================================================\n";

}

void ShowLoginScreen()
{
    cout << "\n====================================\n";
    cout << "\tLogin Screen";
    cout << "\n====================================\n";

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    sClient Client;
    string AccountNumber = ReadClientAccountNumber();
    string Pincode = ReadClientPincode();

    CheckHowManyTrialsLeft(AccountNumber, Pincode, vClients, Client);

}

enum enATMMainMenueOptions{

    enQuickWithdraw = 1, enNormalWithdraw = 2,
    enDeposit = 3, enChecklBalance = 4, enLogout = 5
};

void GoBackToATMMenue()
{
    cout << "\n\nPress any key to go back to ATM Menue...";
    system("pause>0");
    ShowATMMainMenueScreen();
}

short ReadATMMainMenueOption()
{
  short Option=0;
  cout << "Choose what do you want to do? [1 to 5]? ";
  cin >> Option;

  return Option;
}

void PerfromATMMainMenueOption(enATMMainMenueOptions ATMMainMenueOptions)
{
    switch(ATMMainMenueOptions)
    {
    case enATMMainMenueOptions::enQuickWithdraw:
         {
         system("cls");
         QuickWithDrawScreen();
         GoBackToATMMenue();
         break;
         }

    case enATMMainMenueOptions::enNormalWithdraw:
         system("cls");
         ShowNormalWithdrawScreen();
         GoBackToATMMenue();
         break;

    case enATMMainMenueOptions::enDeposit:
        system("cls");
        ShowDepositScreen();
        GoBackToATMMenue();
        break;

    case enATMMainMenueOptions::enChecklBalance:
        system("cls");
        ShowCheckBalanceScreen();
        GoBackToATMMenue();
        break;

    case enATMMainMenueOptions::enLogout:
        system("cls");
        ShowLoginScreen();
        break;
    }
}

void ShowATMMainMenueScreen()
{

    system("cls");
    cout << "\n===================================\n";
    cout << "\tATM Mine Menue Screen";
    cout << "\n===================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "=====================================\n";

    PerfromATMMainMenueOption((enATMMainMenueOptions)ReadATMMainMenueOption());
}

void Login()
{
   ShowLoginScreen();
}

int main()

{
    Login();
    system("pause>0");
    return 0;
}
