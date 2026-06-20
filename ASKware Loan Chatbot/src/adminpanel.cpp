//#include <iostream>
//#include <conio.h>
//#include <fstream>
//#include <windows.h>
//#include <iomanip>
//#include <string>
//#include <cctype>
//#include <vector>
//using namespace std;
//
//void skip()
//{
//    cout << "\007\n\n\033[00mPress any key to continue....";
//    _getch();
//}
//
//int validValue(int l, int u, char special, string s)
//{
//	int a = 0;
//	while (true)
//	{
//        if (cin >> a && (a >= l && a <= u) || a == special)
//		{
//			return a;
//		}
//		cout << "\033[91m" << "\nYou entered invalid input kindly enter between the range!!!\n ";
//		cout << "\033[93m" << "Enter " << s << " again: " << "\033[00m";
//		cin.clear();
//		cin.ignore();
//	}
//}
//
//void title(string name = "ADMIN PANEL") 
//{ 
//
//    cout << "\033[33m" << "************************************************************************************************************************\n" << "\033[00m";
//    cout << "\033[33m" << "*\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t*" << "\033[00m" << endl;
//    cout << "\033[33m" << "*\t\t\t\t\t\t\t\033[00m" << name << "\t\t\t\t\t\t\t\t\033[33m*" << "\033[00m" << endl;
//    cout << "\033[33m" << "*\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t*" << "\033[00m" << endl;
//    cout << "\033[33m" << "************************************************************************************************************************\n" << "\033[00m";
//}
//
////loading ka style 
//void loadingBar()
//{
//    cout << "\n\n\n\t\t\t" << "\033[93m" << "Loading Applications, Please wait..." << "\033[00m" << endl;
//    cout << "\t\t\t";
//
//    cout << "\033[36m" << "[" << "\033[00m";
//
//    for (int i = 0; i < 30; i++)
//    {
//        cout << "\033[32m" << ">" << "\033[00m";
//        Sleep(40);
//    }
//
//    cout << "\033[36m" << "]" << "\033[00m";
//
//    cout << "\n\t\t\t" << "\033[32m" << "Loading Complete!" << "\033[00m" << endl;
//    Sleep(1000);
//}
//
//void application_detail(vector<string>& application, string filename)
//{
//    ifstream file(filename + ".txt");
//
//    string line;
//    while (getline(file, line))
//    {
//        application.push_back(line);
//    }
//
//    file.close();
//}
//
//void accpetOrReject(vector<string>& particular_application_lines, string filename)
//{
//    char userChoice = '0';
//    cout << "\033[93m" << "Do you want to Accept or Reject the Application ( " << "\033[92m" << "y " << "\033[93m"
//        << " / " << "\033[92m" << "n " << "\033[93m" << ") or " << "\033[91m" << "b " << "\033[93m" << "to back: " << "\033[36m";
//    while (true)
//    {
//        userChoice = _getch();
//        userChoice = tolower(userChoice);
//
//        if (userChoice == 'y' || userChoice == 'n' || userChoice == 'b')
//            break;
//
//        cout << "\033[91m" << "\nYou entered invalid input kindly enter between the range!!!\n ";
//        cout << "\033[91m" << "Enter choice again: " << "\033[36m";
//    }
//
//    string status;
//    if (userChoice == 'y')
//    {
//        status = "Accepted";
//    }
//    else if (userChoice == 'n')
//    {
//        status = "Not Accepted";
//    }
//    else
//    {
//        return;
//    }
//
//    particular_application_lines[1] = ("STATUS : " + status);
//
//    ofstream file(filename + ".txt", ios::trunc);
//
//    for (string& line : particular_application_lines)
//    {
//        file << line << endl;
//    }
//
//    file.close();
//
//    system("cls");
//    title("Updates " + filename + " Application");
//
//    for (int i = 0; i < particular_application_lines.size(); i++)
//    {
//        string line = particular_application_lines[i];
//        if (i == 0 || i == particular_application_lines.size() - 2)
//        {
//            cout << "\033[90m" << "\t\t" << line;
//        }
//
//        else
//        {
//            bool itsTime = false;
//            cout << "\t\t";
//            for (int j = 0; j < line.size(); j++)
//            {
//                if (line[j] == ':')
//                {
//                    cout << "\033[36m" << line[j];
//                    itsTime = true;
//                    continue;
//                }
//
//                if (itsTime)
//                    cout << "\033[00m" << line[j];
//                else
//                    cout << "\033[36m" << line[j];
//
//            }
//        }
//
//        cout << endl;
//    }
//}
//
//// view all files
//void view_applications()
//{
//    system("cls");
//    title("All Loan Applications");
//
//    ifstream informationfile("file_info.txt");
//
//    if (!informationfile.is_open())
//    {
//        ofstream createFile("file_info.txt");
//
//        if (createFile.is_open())
//        {
//            createFile << "0\n";
//            createFile.close();
//        }
//        else {
//            cerr << "Error: Could not create file!" << endl;
//            return;
//        }
//
//        informationfile.open("file_info.txt");
//
//        if (!informationfile.is_open())
//        {
//            cerr << "Error: Could not open file even after creation!" << endl;
//            return;
//        }
//    }
//
//    cout << "\n\n";
//
//    int userChoice = 0;
//    vector<string> namesOfApplications;
//    string line;
//    getline(informationfile, line);
//    int applicantcount = stoi(line);
//
//    while (getline(informationfile, line))
//    {
//        if (line.size() >= 4 && line.substr(line.size() - 4) == ".txt")
//        {
//            line.erase(line.size() - 4);        // erases last 4 characters (.txt)
//        }
//
//        namesOfApplications.push_back(line);
//    }
//
//    informationfile.close();
//
//    cout << "\n\n";
//
//    if (applicantcount == 0)
//    {
//        cout << "\033[91m" << "\t\t\tNo applications found in the system." << "\033[00m";
//        skip();
//        return;
//    }
//    vector<string> particular_application_lines;
//    string filename;
//
//    cout << "\n\n\t\t\t\033[00m" << "The number of applications found are: " << "\033[92m" << applicantcount << "\n\n\033[00m";
//
//    for (int i = 0; i < namesOfApplications.size(); i++)
//    {
//        cout << "\033[00m\t\t\t" << i + 1 << ") " "\033[93m" << namesOfApplications[i] << endl << "\033[00m";
//    }
//
//    cout << "\n\n\t\t\tEnter the application number ( \033[93m1\033[00m - \033[93m" << applicantcount << "\033[00m )"
//        << " or \033[91mB\033[00m to back : ";
//    userChoice = validValue(1, applicantcount, 'b', "Option");
//
//    if (userChoice == 'b')
//        return;
//
//    filename = namesOfApplications[userChoice - 1];
//    application_detail(particular_application_lines, filename);
//
//    system("cls");
//    title(filename + " Application");
//
//    for (int i = 0; i < particular_application_lines.size(); i++)
//    {
//        string line = particular_application_lines[i];
//        if (i == 0 || i == particular_application_lines.size() - 2)
//        {
//            cout << "\033[90m" << "\t\t" << line;
//        }
//
//        else
//        {
//            bool itsTime = false;
//            cout << "\t\t";
//            for (int j = 0; j < line.size(); j++)
//            {
//                if (line[j] == ':')
//                {
//                    cout << "\033[36m" << line[j];
//                    itsTime = true;
//                    continue;
//                }
//
//                if (itsTime)
//                    cout << "\033[00m" << line[j];
//                else
//                    cout << "\033[36m" << line[j];
//
//            }
//        }
//
//        cout << endl;
//    }
//
//    accpetOrReject(particular_application_lines, filename);
//
//    skip();
//}
//
//int main()
//{
//    char choice = '0';
//
//    while (choice != 'x')
//    {
//        system("cls");
//        title("ADMIN PANEL MENU");
//
//        cout << "\n\n\n\t\t\t" << "\033[93m" << "Please select an option:" << "\033[00m" << endl;
//        cout << "\t\t\t" << "1. View All Applications" << endl;
//        cout << "\t\t\t" << "x. Exit Admin Panel" << endl;
//        cout << "\n\t\t\t" << "\033[91m" << "> " << "\033[36m";
//
//        choice = _getche();
//
//        switch (choice)
//        {
//        case '1':
//            loadingBar();
//            view_applications();
//            break;
//
//        case 'x':
//            cout << "\n\n\t\t\tExiting Admin Panel..." << endl << "\033[00m";
//            Sleep(1000);
//            break;
//
//        default:
//            cout << "\n\t\t\t" << "\033[91m" << "Invalid choice. Please try again." << "\033[00m";
//            Sleep(1000);
//            break;
//        }
//    }
//}