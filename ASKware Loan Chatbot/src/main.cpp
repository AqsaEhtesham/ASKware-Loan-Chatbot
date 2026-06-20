#include <iostream>
#include <iomanip>
#include <conio.h>
#include <windows.h>
#include <string>
#include <vector>
#include <fstream>
#include <cctype>   
#include <limits>
#include "general_chat_header.h"
#include "imgae_file_header.h"
using namespace std;

bool userExist = false;

// asking for continue...
void skip()
{
	cout << "\033[33;3m" << "\nPress any key to continue!\033[0m";
	_getch();
}

// ui part
void title(string name = "ASKware CHAT BOT")
{
	cout << "\033[33m" << "************************************************************************************************************************\n" << "\033[00m";
	cout << "\033[33m" << "*\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t*" << "\033[00m" << endl;
	cout << "\033[33m" << "*\t\t\t\t\t\t     \033[00m" << name << "\t\t\t\t\t\t\t\t\033[33m*" << "\033[00m" << endl;
	cout << "\033[33m" << "*\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t*" << "\033[00m" << endl;
	cout << "\033[33m" << "************************************************************************************************************************\n" << "\033[00m";
}

// end of program screen
void endingscreen()
{
	system("cls");
	title();
	cout << "\033[33;3m" << "\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t    THANK YOU FOR USING \n\t\t\t\t\t\t\tTHE APP : )\n\n\n\n\n\n\n\n\n\n\n\n\n" << "\033[00m";
}

//smily face
void smily_face(string statement)
{
	system("cls");
	title();
	cout << "\n\n";
	cout ;  // Yellow color
	cout << "\033[93m" << "\t\t         ***********                                                        " << endl;
	cout << "\033[93m" << "\t\t       ***         ***                                                      " << endl;
	cout << "\033[93m" << "\t\t     **               **          \033[36m*     *****  *******  ******              " << endl;
	cout << "\033[93m" << "\t\t    *                   *         \033[36m*     *         *     *                   " << endl;
	cout << "\033[93m" << "\t\t   *                     *        \033[36m*     *****     *     ******              " << endl;
	cout << "\033[93m" << "\t\t  *     \033[00m ****   ****  \033[93m    *       \033[36m*     *         *          *              " << endl;
	cout << "\033[93m" << "\t\t  *      \033[00m****   ****   \033[93m   *       \033[36m****  *****     *     ******              " << endl;
	cout << "\033[93m" << "\t\t *                         *                                                " << endl;
	cout << "\033[93m" << "\t\t *                         *                                                " << endl;
	cout << "\033[93m" << "\t\t *                         *                                                " << endl;
	cout << "\033[93m" << "\t\t *      *           *      *      \033[36m  *****   *     *    *****   *******      " << endl;
	cout << "\033[93m" << "\t\t *       **       **       *      \033[36m *        *     *   *     *     *         " << endl;
	cout << "\033[93m" << "\t\t  *        *******        *      \033[36m *         *******   *******     *         " << endl;
	cout << "\033[93m" << "\t\t  *                       *       \033[36m *        *     *   *     *     *         " << endl;
	cout << "\033[93m" << "\t\t   *                     *         \033[36m *****   *     *   *     *     *         " << endl;
	cout << "\033[93m" << "\t\t    *                   *                                                   " << endl;
	cout << "\033[93m" << "\t\t     **               **                                                    " << endl;
	cout << "\033[93m" << "\t\t       ***         ***                                                      " << endl;
	cout << "\033[93m" << "\t\t         ***********                                                        " << endl;
	cout << "\033[00m";  // Reset color
	cout << "\n\n";
	skip();
}

// get int input in valid range
int validvalue_int(int l, int u, string s)
{
	int a = 0;
	while (true)
	{
		if (cin >> a && a >= l && a <= u)
		{
			return a;
		}
		cout << "\033[91;3m" << "\nYou entered invalid input. Kindly enter between the range!\n ";
		cout << "\033[93m" << "Enter " << s << " again: " << "\033[00m";
		cin.clear();
		cin.ignore();
	}
}

// return valid char value
char validvalue_char(string asked, bool continue_app, bool loantypes, bool exit, bool yesorno)
{
	cout << "\033[36m";
	char value = 0;
	while (true)
	{
		value = _getche();
		char lower = tolower(value);

		if (yesorno && (lower == 'y' || lower == 'n'))
			break;

		if (continue_app && (lower == 'u' || lower == 'a'))
			break;

		if (exit && lower == 'x')
		{
			endingscreen();
			return '0';
		}

		if (loantypes && (lower == 'h' || lower == 'c' || lower == 's' || lower == 'p'))
			break;

		cout << "\033[91;3m" << "\nYou entered invalid input. Kindly enter between the range!\n ";
		cout << "\033[00m" << "enter " << asked << " again: " << "\033[36m";
	}
	cout << "\033[00m";
	return value;
}

//update file info
void updateinfo(string* nameslist, int numberoffiles)
{
	ofstream infofile("file_info.txt", ios::trunc);

	if (!infofile)
	{
		cout << "\n\n\ninfo file is not opening!!!\n\n\n";
		return;
	}

	infofile << numberoffiles << '\n';

	for (int i = 0; i < numberoffiles; i++)
	{
		infofile << nameslist[i] << "\n";
	}

	infofile.close();
}

// fetch info from file info
string* loadfileinfo(int& finalnumber)
{
	const int stringSize = 25;
	ifstream file("file_info.txt");

	if (!file.is_open())
	{
		ofstream createfile("file_info.txt");
		if (createfile.is_open())
		{
			createfile << "0\n";
			createfile.close();
		}
		finalnumber = 0;
		return new string[stringSize];
	}

	string number;
	getline(file, number);

	finalnumber = stoi(number);
	string* names = new string[stringSize];

	for (int i = 0; i < finalnumber; i++)
	{
		getline(file, names[i]);
	}

	file.close();
	return names;
}

// convert string number to intger
int stringtonumber(const string& str)
{
	int num = 0;
	bool isnegative = false;
	int start = 0;

	if (str[0] == '-')
	{
		isnegative = true;
		start = 1;
	}

	for (int i = start; i < str.length(); i++)
	{
		if (str[i] >= '0' && str[i] <= '9')
		{
			num = num * 10 + (str[i] - '0');
		}
	}

	if (isnegative)
		num = -num;

	return num;
}

//opnes file with given name
bool fileopener(ifstream& file, string filename)
{
	file.open(filename);

	if (!file.is_open())
	{
		cout << "Your file \"" << filename << "\" is not opening!\n\n\n\n\n";
		return false;
	}

	return true;
}

// parse the first file into vector container
void firstfileparsing(vector<pair<string, string>>& data, ifstream& file)
{
	string line;
	string temp;

	while (getline(file, line))
	{
		int i = 0;
		temp = "";

		while (line[i] != '#')
		{
			temp += tolower(line[i++]);
		}

		i++;
		string remainder = "";
		while (i < line.size())
		{
			remainder += line[i++];
		}

		data.push_back({ temp,remainder });
	}
}

// parse the second file into vector container
void generalfileparsing(vector<string>& data, ifstream& file)
{
	string line;
	while (getline(file, line))
	{
		data.push_back(line);
	}
}

// display properties of home file
void filepropertydisplay(vector<string>& data, int start, bool home, bool scooter, bool car)
{
	system("cls");
	title();
	string templine = data[0];
	int designspaces = 0;
	cout << "\n";

	for (int i = 0; i < data[0].size(); i++)
	{
		if (templine[i] == '#')
			designspaces += 7;
	}

	const int sizeofbox = (data[0].size() + designspaces) + 1;
	int size = data.size();

	for (int i = 0; i < size; i++)
	{
		templine = data[i];

		int stringlength = templine.size();

		for (int j = 0; j < start * 2; j++)
		{
			cout << " ";
		}

		for (int j = 0; j < sizeofbox; j++)
		{
			cout << "\033[91m" << "-";
		}

		cout << endl;
		for (int j = 0; j < start * 2; j++)
		{
			cout << " ";
		}
		cout << "| ";

		for (int j = 0; j < stringlength; j++)
		{
			if (templine[j] == '#')
			{
				cout << "   |   ";
				j++;
			}
			cout << "\033[36m" << templine[j] << "\033[91m";
		}

		int diff = 0;
		if (home)
			diff = sizeofbox - stringlength - 27;
		else if (scooter || car)
			diff = sizeofbox - stringlength - 45;

		for (int j = 0; j < diff; j++)
		{
			cout << " ";
		}
		cout << "|";
		cout << endl;
		for (int j = 0; j < start * 2; j++)
		{
			cout << " ";
		}

		for (int j = 0; j < sizeofbox; j++)
		{
			cout << "-";
		}

		cout << endl;
	}
	cout << "\033[00m";
}

//prints the respective line of response of the user
bool statement_print(vector<string>& file_data, string& statement, bool inputornot, char& userchoice_ch,
	int& userchoice_int, bool continue_app, bool loantypes, bool exit, bool homeloan, bool yesorno, bool scooterloan, 
	bool carloan)
{
	if (!(homeloan || scooterloan || carloan))
	{
		system("cls");
		title();
	}

	int size = statement.size();
	bool changecolour = true;

	cout << "\n\n\n\t\t\t\t";
	for (int i = 0; i < size; i++)
	{
		if (statement[i] == '.' || statement[i] == ',')
		{
			changecolour = false;
			cout << "\n\t\t\t\t";
			continue;
		}
		if (changecolour)
			cout << "\033[93m" << statement[i];
		else
			cout << "\033[00m" << statement[i];

	}

	if (inputornot)
	{
		cout << "\033[91m" << "\n\n\t\t\t\t> " << "\033[36m";

		if (homeloan || scooterloan || carloan)
		{
			userchoice_int = validvalue_int(1, file_data.size() - 1, "choice");
		}
		else
			userchoice_ch = validvalue_char("choice", continue_app, loantypes, exit, yesorno);

		if (userchoice_ch == '0')
			return false;
	}

	return true;
}

//the first screen to be displayed
bool entryscreen(vector<pair<string, string>>& firstfiledata, vector<string>& secondfiledata, string& statement,
	string& userinput, char& userchoice_ch, int& userchoice_int)
{
	int sizeofdata = firstfiledata.size();

	for (int i = 0; i < sizeofdata; i++)
	{
		if (firstfiledata[i].first[0] == '*')
		{
			statement = firstfiledata[i].second;
			break;
		}

		if (userinput == firstfiledata[i].first)
		{
			statement = firstfiledata[i].second;
			break;
		}
	}

	if (!statement_print(secondfiledata, statement, true, userchoice_ch, userchoice_int, true, false, true, false, false, false, false))
		return false;
}

// make a unique random number
int random_dig(string* namesoffile, int numberoffile)
{
	int number;
	bool duplicate;

	do
	{
		number = 100 + rand() % 900;
		duplicate = false;

		for (int i = 0; i < numberoffile; i++)
		{
			string line = namesoffile[i];
			line.erase(line.size() - 4);

			if (stoi(line) == number)
			{
				duplicate = true;
				break;
			}
		}
	} while (duplicate);

	return number;
}

// helper function to display progress bar for 4 sections
void displayprogressbar(int currentsection)
{
	int totalsections = 4; // total number of sections
	const int barwidth = 50;

	float progress = (float)currentsection / totalsections;
	int pos = (int)(barwidth * progress + 0.5f); // round to nearest integer

	cout << "\n  \033[33mPROGRESS: [\033[0m";
	for (int i = 0; i < barwidth; i++)
	{
		if (i < pos) cout << "\033[32m#\033[0m";
		else cout << "\033[31m.\033[0m";
	}
	cout << "\033[33m]\033[0m \t" << (int)(progress * 100 + 0.5f) << "\033[33m%\033[0m\n";

	cout << "  \033[33m\t\t\t  SECTION " << currentsection + 1 << " OF " << totalsections << "\033[0m\n\n";
}

// helper function to display section header
void displaysectionheader(string sectionname, int sectionnum)
{
	system("cls");
	title();
	displayprogressbar(sectionnum);

	cout << "\n           \033[1;36m" << sectionname << "\033[0m\n\n";
}

// updates the data of user file using applicantdata container
void userFileUpdator(vector<pair<string, string>>& applicantdata, string*& namesoffile, int& numberoffiles, int New_app_Num)
{
	applicantdata.push_back({ "------------------------------------------------------------ " , "" });

	string file_name_to_be_created = "";
	for (auto& p : applicantdata)
	{
		if (p.first == "Application no")
		{
			file_name_to_be_created += p.second;
			break;
		}
	}

	file_name_to_be_created += ".txt";
	bool isExist = false;

	for (char& c : file_name_to_be_created)
	{
		c = std::tolower(c);
	}

	for (int i = 0; i < numberoffiles; i++)
	{
		if (namesoffile[i] == file_name_to_be_created)
		{
			isExist = true;
			break;
		}
		isExist = false;
	}

	if (!isExist)
	{
		namesoffile[numberoffiles++] = file_name_to_be_created;
		updateinfo(namesoffile, numberoffiles);
	}

	ofstream infodata(file_name_to_be_created, ios::trunc);
	if (infodata.is_open())
	{
		for (int i = 0; i < applicantdata.size(); i++)
		{
			if (i == 0 || i == applicantdata.size() - 1)
				infodata << applicantdata[i].first << endl;
			else
				infodata << applicantdata[i].first << ": " << applicantdata[i].second << endl;
		}
		infodata.close();
	}
}

bool section1_personalinfo(vector<pair<string, string>>& applicantdata,
	string*& namesoffile, int& numberoffile, int New_app_Num)
{
	displaysectionheader("SECTION 1: PERSONAL INFORMATION", 0);
	string temp;
	bool valid = false;
	char choice;
	cin.ignore();

	// 1. FULL NAME
	cout << "\033[33m> Enter full name: \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = true;

		for (char c : temp)
			if (!isalpha(c) && c != ' ')
				valid = false;

		if (!valid)
			cout << "\033[31;3mInvalid! Only alphabets and spaces allowed. Enter again: \033[0m";
	}

	// format name
	{
		bool cap = true;
		for (int i = 0; i < temp.size(); i++)
		{
			if (cap && isalpha(temp[i]))
			{
				temp[i] = toupper(temp[i]);
				cap = false;
			}

			else temp[i] = tolower(temp[i]);

			if (temp[i] == ' ')
				cap = true;
		}
	}
	applicantdata.push_back({ "full name", temp });
	cout << "\033[32mFull name saved as: \033[0m" << temp << "\n\n";

	valid = false;

	// 2. FATHER NAME
	cout << "\033[33m> Enter father's name: \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = true;

		for (char c : temp)
			if (!isalpha(c) && c != ' ')
				valid = false;

		if (!valid)
			cout << "\033[31;3mInvalid! Only alphabets and spaces allowed. Enter again: \033[0m";
	}

	// format
	{
		bool cap = true;
		for (int i = 0; i < temp.size(); i++)
		{
			if (cap && isalpha(temp[i])) { temp[i] = toupper(temp[i]); cap = false; }
			else temp[i] = tolower(temp[i]);
			if (temp[i] == ' ') cap = true;
		}
	}
	applicantdata.push_back({ "father's name", temp });
	cout << "\033[32mFather's name saved as: \033[0m" << temp << "\n\n";

	valid = false;

	cout << "\033[93m> Enter postal address: \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = temp.length() >= 5;

		if (!valid)
			cout << "\033[31;3mAddress too short. Enter again: \033[0m";
	}
	applicantdata.push_back({ "postal address", temp });
	cout << "\033[32mPostal address saved as: \033[0m" << temp << "\n\n";

	valid = false;

	// 4. CONTACT NUMBER
	cout << "\033[33m> Enter contact number: \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = true;

		if (temp[0] == '+')
		{
			if (temp.length() != 13 || temp.substr(1, 2) != "92")
				valid = false;

			for (int i = 3; i < temp.length(); i++)
				if (!isdigit(temp[i])) valid = false;
		}
		else if (temp[0] == '0')
		{
			if (temp.length() != 11) valid = false;
			for (char c : temp)
				if (!isdigit(c)) valid = false;
		}
		else valid = false;

		if (!valid)
			cout << "\033[31;3mInvalid number! Enter again: \033[0m";
	}
	applicantdata.push_back({ "contact number", temp });
	cout << "\033[32mContact number saved as: \033[0m" << temp << "\n\n";

	valid = false;

	// 5. EMAIL
	cout << "\033[33m> Enter email address: \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = (temp.find('@') != string::npos &&
			temp.find('.') != string::npos &&
			temp.length() >= 6);

		if (!valid)
			cout << "\033[31;3mInvalid email. Try again: \033[0m";
	}
	applicantdata.push_back({ "email address", temp });
	cout << "\033[32mEmail saved as: \033[0m" << temp << "\n\n";

	valid = false;

	// 6. CNIC NUMBER
	cout << "\033[33m> Enter cnic number (without dashes): \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = true;

		if (temp.length() != 13) valid = false;
		for (char c : temp)
			if (!isdigit(c)) valid = false;

		if (!valid)
			cout << "\033[31;3mCNIC must be 13 digits. Try again: \033[0m";
	}
	temp.insert(5, "-");   // insert first dash
	temp.insert(13, "-");  // insert second dash
	applicantdata.push_back({ "cnic", temp });
	cout << "\033[32mCNIC saved as: \033[0m" << temp << "\n\n";

	valid = false;

	// 7. CNIC EXPIRY DATE
	cout << "\033[33m> Enter CNIC expiry date (DD-MM-YYYY format): \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = true;

		if (temp.length() != 10) valid = false;

		for (char c : temp)
			if (!isdigit(c) && c != '-' && c != '/')
				valid = false;

		if (!(temp[2] == temp[5] && (temp[2] == '-' || temp[2] == '/')))
			valid = false;

		int digitpos[8] = { 0,1,3,4,6,7,8,9 };
		for (int idx : digitpos)
			if (!isdigit(temp[idx]))
				valid = false;

		if (!valid)
		{
			cout << "\033[31;3mInvalid format! Use DD-MM-YYYY format\033[0m\n";
			continue;
		}

		int day = stoi(temp.substr(0, 2));
		int month = stoi(temp.substr(3, 2));
		int year = stoi(temp.substr(6, 4));

		if (month < 1 || month > 12)
		{
			valid = false;
			cout << "\033[31;3mInvalid month! 01-12\033[0m\n";
			continue;
		}
		if (day < 1 || day > 31)
		{
			valid = false;
			cout << "\033[31;3mInvalid day! 01-31\033[0m\n";
			continue;
		}
		if (year < 2025)
		{
			valid = false;
			cout << "\033[31;3mCNIC expired! Enter future date:\033[0m\n";
			continue;
		}
	}

	applicantdata.push_back({ "cnic expiry", temp });
	cout << "\033[32mCNIC expiry saved as: \033[0m" << temp << "\n\n";

	// EMPLOYMENT STATUS
	valid = false;
	while (!valid)
	{
		cout << "\033[93m> Select your employment status:\033[0m\n";
		cout << "   1. Employed\n   2. Self-employed\n   3. Unemployed\n";
		cout << "\033[33mPress number: \033[0m";

		choice = _getch();
		cout << choice << "\n";

		if (choice == '1') { temp = "employed"; valid = true; }
		else if (choice == '2') { temp = "self-employed"; valid = true; }
		else if (choice == '3') { temp = "unemployed"; valid = true; }
		else
			cout << "\033[31;3mInvalid! press 1,2,3.\033[0m\n";
	}
	applicantdata.push_back({ "employment status", temp });
	cout << "\033[32mEmployment Status successfully saved as: \033[0m" << temp << "\n\n";


	// MARITAL STATUS
	valid = false;
	while (!valid)
	{
		cout << "\033[93m> Select your marital status:\033[0m\n";
		cout << "   1. Single\n   2. Married\n";
		cout << "\033[33mPress number: \033[0m";

		choice = _getch();
		cout << choice << "\n";

		if (choice == '1') { temp = "single"; valid = true; }
		else if (choice == '2') { temp = "married"; valid = true; }
		else
			cout << "\033[31;3mInvalid! Press 1 or 2.\033[0m\n";
	}
	applicantdata.push_back({ "marital status", temp });
	cout << "\033[32mMarital Status successfully saved as: \033[0m" << temp << "\n\n";

	// GENDER
	valid = false;

	while (!valid)
	{
		cout << "\033[33m> Select your gender:\033[0m\n";   // yellow
		cout << "   1. Male\n";
		cout << "   2. Female\n";
		cout << "   3. Other\n";
		cout << "\033[32mPress the corresponding number (1-3): \033[0m";

		choice = _getch();
		cout << choice << "\n";   // echo selected key

		if (choice == '1') { temp = "Male"; valid = true; }
		else if (choice == '2') { temp = "Female"; valid = true; }
		else if (choice == '3') { temp = "Other"; valid = true; }
		else
			cout << "\033[31;3mInvalid choice! Please press 1, 2, or 3 only.\033[0m\n"; // red
	}

	applicantdata.push_back({ "gender", temp });
	cout << "\033[32mGender successfully saved as: \033[0m" << temp << "\n\n";

	// DEPENDENTS
	valid = false;
	cout << "\033[33m> Enter number of dependents: \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = true;

		for (char c : temp)
			if (!isdigit(c)) valid = false;

		if (!valid)
			cout << "\033[31;3mInvalid! Digits only: \033[0m";
	}
	applicantdata.push_back({ "dependents", temp });

	// write to file
	userFileUpdator(applicantdata, namesoffile, numberoffile, New_app_Num);

	cout << "\n\033[32;1mSECTION 1 completed!\033[0m\n";
	cout << "\033[33;3mPress any key to continue to next section...\033[0m";
	_getch();

	return true;
}

// section 2: financial + utility information (merged)
bool section2_financialutility(vector<pair<string, string>>& applicantdata, string*& namesoffile, int& numberoffile, int New_app_Num)
{
	displaysectionheader("SECTION 2: FINANCIAL INFORMATION", 1);
	cin.ignore();

	if (!applicantdata.empty())
	{
		applicantdata.pop_back();
	}

	string temp;
	bool valid = false;
	char choice;

	// ANNUAL INCOME
	cout << "\033[33m> Enter your annual income (pkr): \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = true;
		for (char c : temp)
			if (!isdigit(c)) valid = false;

		if (!valid)
			cout << "\033[31;3mEnter numeric digits only: \033[0m";
	}
	applicantdata.push_back({ "annual income", temp });
	cout << "\033[32mAnnual income successfully saved as: \033[0m" << temp << "\n\n";


	// AVERAGE ELECTRICITY BILL
	valid = false;
	cout << "\n\033[33m> Enter your average monthly electricity bill: \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = true;
		for (char c : temp) if (!isdigit(c)) valid = false;

		if (!valid)
			cout << "\033[31;3mEnter digits only: \033[0m";
	}
	applicantdata.push_back({ "average electricity bill", temp });
	cout << "\033[32mAverage electricity bill saved as: \033[0m" << temp << "\n\n";

	// CURRENT BILL
	valid = false;
	cout << "\033[33m> Enter your current month electricity bill: \033[0m";
	while (!valid)
	{
		getline(cin, temp);
		valid = true;
		for (char c : temp) if (!isdigit(c)) valid = false;

		if (!valid)
			cout << "\033[31;3mEnter digits only: \033[0m";
	}
	applicantdata.push_back({ "current bill", temp });
	cout << "\033[32mCurrent electricity bill saved as: \033[0m" << temp << "\n\n";

	userFileUpdator(applicantdata, namesoffile, numberoffile, New_app_Num);

	// EXISTING LOANS
	valid = false;
	cout << "\033[33m> Do you have any existing loans? (y/n): \033[0m"; // yellow
	while (!valid)
	{
		choice = tolower(_getch());
		cout << choice << "\n";

		if (choice == 'y')
		{
			applicantdata.push_back({ "existing loans", "yes" });
			valid = true;

			// --- LOAN DETAILS ---
			// 1. loan active status
			bool loanvalid = false;
			while (!loanvalid)
			{
				cout << "\033[33m> Is the loan period active? (yes/no): \033[0m";
				getline(cin, temp);
				if (temp == "yes" || temp == "yes" || temp == "no" || temp == "no")
				{
					loanvalid = true;
					applicantdata.push_back({ "loan active status", temp });
					cout << "\033[32mLoan active status saved as: \033[0m" << temp << "\n\n";
				}
				else
					cout << "\033[31;3mInvalid input! enter yes or no: \033[0m";
			}

			// 2. total loan amount
			loanvalid = false;
			cout << "\033[33m> Enter total loan amount (pkr): \033[0m";
			while (!loanvalid)
			{
				getline(cin, temp);
				loanvalid = true;
				for (char c : temp) if (!isdigit(c)) loanvalid = false;

				if (!loanvalid)
					cout << "\033[31;3mEnter digits only: \033[0m";
			}
			applicantdata.push_back({ "total loan amount", temp });
			cout << "\033[32mTotal loan amount saved as: \033[0m" << temp << "\n\n";

			// 3. amount returned
			loanvalid = false;
			cout << "\033[33m> Enter amount returned (pkr): \033[0m";
			while (!loanvalid)
			{
				getline(cin, temp);
				loanvalid = true;
				for (char c : temp)
					if (!isdigit(c))
						loanvalid = false;

				if (!loanvalid)
					cout << "\033[31;3mEnter digits only: \033[0m";
			}
			applicantdata.push_back({ "amount returned", temp });
			cout << "\033[32mAmount returned saved as: \033[0m" << temp << "\n\n";

			// 4. loan amount still due
			loanvalid = false;
			cout << "\033[33m> Enter loan amount still due (pkr): \033[0m";
			while (!loanvalid)
			{
				getline(cin, temp);
				loanvalid = true;
				for (char c : temp)
					if (!isdigit(c))
						loanvalid = false;

				if (!loanvalid)
					cout << "\033[31;3mEnter digits only: \033[0m";
			}
			applicantdata.push_back({ "loan amount due", temp });
			cout << "\033[32mLoan amount due saved as: \033[0m" << temp << "\n\n";

			// 5. bank name
			loanvalid = false;
			cout << "\033[33m> Enter bank name: \033[0m";
			while (!loanvalid)
			{
				getline(cin, temp);
				loanvalid = temp.length() >= 2;
				if (!loanvalid)
					cout << "\033[31;3mInvalid! enter at least 2 characters: \033[0m";
			}
			applicantdata.push_back({ "bank name", temp });
			cout << "\033[32mBank name saved as: \033[0m" << temp << "\n\n";

			// 6. loan category
			loanvalid = false;
			while (!loanvalid)
			{
				cout << "\033[33m> Enter loan category (car, home, bike): \033[0m";
				getline(cin, temp);
				string templower = temp;
				for (char& c : templower) c = tolower(c);
				if (templower == "car" || templower == "home" || templower == "bike")
				{
					loanvalid = true;
					applicantdata.push_back({ "loan category", temp });
					cout << "\033[32mLoan category saved as: \033[0m" << temp << "\n\n";
				}
				else
					cout << "\033[31;3mInvalid input! enter car, home, or bike: \033[0m";
			}
		}
		else if (choice == 'n')
		{
			applicantdata.push_back({ "existing loans", "no" });
			valid = true;
		}
		else
			cout << "\033[31;3mPress y or n only: \033[0m";
	}

	cout << "\n\033[32mSECTION 2 complete!\033[0m\n";
	cout << "\033[33;3mPress any key to continue...\033[0m";
	_getch();

	return true;
}

// section 3: reference information 
bool section3_referenceinfo(vector<pair<string, string>>& applicantdata, string*& namesoffile, int& numberoffile, int New_app_Num)
{
	displaysectionheader("SECTION 3: REFERENCES", 2);
	cin.ignore();

	if (!applicantdata.empty())
	{
		applicantdata.pop_back();
	}

	string temp;
	bool valid = false;

	for (int ref = 1; ref <= 2; ref++)
	{
		cout << "\n\033[33mEntering details for referee " << ref << ":\033[0m\n\n";

		//REFEREE NAME
		valid = false;
		while (!valid)
		{
			cout << "\033[33m> Enter name of referee " << ref << ": \033[0m";
			getline(cin, temp);
			valid = true;
			for (char c : temp)
				if (!isalpha(c) && c != ' ')
					valid = false;

			if (!valid)
				cout << "\033[31;3mInvalid! Only letters and spaces allowed.\033[0m\n";
		}

		// format name
		bool cap = true;
		for (int i = 0; i < temp.size(); i++)
		{
			if (cap && isalpha(temp[i])) { temp[i] = toupper(temp[i]); cap = false; }
			else temp[i] = tolower(temp[i]);
			if (temp[i] == ' ') cap = true;
		}
		applicantdata.push_back({ "referee " + to_string(ref) + " name", temp });
		cout << "\033[32mReferee " << ref << " name saved as: \033[0m" << temp << "\n\n";

		//REFEREE CNIC
		valid = false;
		while (!valid)
		{
			cout << "\033[33m> Enter cnic of referee " << ref << " (13 digits): \033[0m";
			getline(cin, temp);
			valid = true;
			if (temp.length() != 13) valid = false;
			for (char c : temp) if (!isdigit(c)) valid = false;

			if (!valid)
				cout << "\033[31;3mInvalid! cnic must be 13 digits.\033[0m\n";
		}
		applicantdata.push_back({ "referee " + to_string(ref) + " cnic", temp });
		cout << "\033[32mReferee " << ref << " CNIC saved as: \033[0m" << temp << "\n\n";

		//REFEREE CNIC DATE
		valid = false;
		while (!valid)
		{
			cout << "\033[33m> Enter issue date of cnic (DD-MM-YYYY format): \033[0m";
			getline(cin, temp);
			valid = true;

			// basic format check
			if (temp.length() != 10) valid = false;
			for (char c : temp)
				if (!isdigit(c) && c != '-' && c != '/') valid = false;
			if (!(temp[2] == temp[5] && (temp[2] == '-'))) valid = false;

			// check digit positions
			int digitspos[8] = { 0,1,3,4,6,7,8,9 };
			for (int idx : digitspos)
				if (!isdigit(temp[idx])) valid = false;

			// extract day, month, year
			int day = stoi(temp.substr(0, 2));
			int month = stoi(temp.substr(3, 2));
			int year = stoi(temp.substr(6, 4));

			if (month < 1 || month > 12) valid = false;
			if (day < 1 || day > 31) valid = false;
			if (year < 1900) valid = false; // assuming cnics won't be older than 1900

			if (!valid)
				cout << "\033[31;3mInvalid date! Use DD-MM-YYYY format with valid ranges.\033[0m\n";
		}
		applicantdata.push_back({ "referee " + to_string(ref) + " cnic issue date", temp });
		cout << "\033[32mReferee " << ref << " CNIC issue date saved as: \033[0m" << temp << "\n\n";

		//REFEREE PHONE NUMBER
		valid = false;
		while (!valid)
		{
			cout << "\033[33m> Enter phone number of referee " << ref << ": \033[0m";
			getline(cin, temp);
			valid = true;

			if (temp[0] == '+')
			{
				if (temp.length() != 13 || temp.substr(1, 2) != "92") valid = false;
				for (int i = 3; i < temp.size(); i++) if (!isdigit(temp[i])) valid = false;
			}
			else if (temp[0] == '0')
			{
				if (temp.length() != 11) valid = false;
				for (char c : temp) if (!isdigit(c)) valid = false;
			}
			else valid = false;

			if (!valid)
				cout << "\033[31;3mInvalid phone number.\033[0m\n";
		}
		applicantdata.push_back({ "referee " + to_string(ref) + " phone", temp });
		cout << "\033[32mReferee " << ref << " Phone saved as: \033[0m" << temp << "\n\n";

		//REFEREE EMAIL ADDRESS
		valid = false;
		while (!valid)
		{
			cout << "\033[33m> Enter email of referee " << ref << ": \033[0m";
			getline(cin, temp);
			valid = (temp.find('@') != string::npos && temp.find('.') != string::npos && temp.length() >= 6);

			if (!valid)
				cout << "\033[31;3mInvalid email address.\033[0m\n";
		}
		applicantdata.push_back({ "referee " + to_string(ref) + " email", temp });
		cout << "\033[32mReferee " << ref << " Email saved as: \033[0m" << temp << "\n\n";
	}

	userFileUpdator(applicantdata, namesoffile, numberoffile, New_app_Num);

	cout << "\n\033[32mAll reference information saved successfully!\033[0m\n";
	cout << "\033[33;3mPress any key to continue...\033[0m";
	_getch();

	return true;
}

// section 4: document uploads
bool section4_documents(vector<pair<string, string>>& applicantdata, string*& namesoffile, int& numberoffile, int New_app_Num)
{
	displaysectionheader("SECTION 4: DOCUMENTS", 3);
	cin.ignore();

	string newApp_id = to_string(New_app_Num);

	if (!applicantdata.empty())
	{
		applicantdata.pop_back();
	}

	bool valid = false;

	// vectors to store document names and validity
	vector<string> docnames = {
		"cnic front",
		"cnic back",
		"electricity bill",
		"salary slip / bank statement"
	};
	vector<bool> docvalid(4, false);

	string temp;

	for (int i = 0; i < docnames.size(); i++)
	{
		valid = false;
		while (!valid)
		{
			temp = "";
			cout << "\033[33m> Enter filename for " << docnames[i] << " (without .jpg) : \033[0m";
			getline(cin, temp);

			// call corresponding validation function
			if (i == 0) valid = check_image_path(temp, newApp_id);
			else if (i == 1) valid = check_image_path(temp, newApp_id);
			else if (i == 2) valid = check_image_path(temp, newApp_id);
			else if (i == 3) valid = check_image_path(temp, newApp_id);

			if (!valid)
				cout << "\033[31;3mInvalid image name! Please enter a correct file.\033[0m\n";
		}

		applicantdata.push_back({ docnames[i], "yes" });
		docvalid[i] = valid;
		cout << "\033[32m" << docnames[i] << " saved as: \033[0m" << temp << "\n\n";
	}

	// display summary of validity
	cout << "\n\033[33mDocument validation summary:\033[0m\n";
	for (int i = 0; i < docnames.size(); i++)
	{
		cout << docnames[i] << ": " << (docvalid[i] ? "yes" : "no") << endl;
	}

	userFileUpdator(applicantdata, namesoffile, numberoffile, New_app_Num);

	cout << "\n\033[32mAll document inputs completed!\033[0m\n\n";
	cout << "\033[33;3mPress any key to review...\033[0m";
	_getch();

	return true;
}

// main function
bool personalinfo(vector<pair<string, string>>& applicantdata, string*& namesoffile, int& numberoffiles, int& New_app_Num,
	string loan_for, int& userAppIndex)
{
	bool newApp_will_be_created = false;

	if (!applicantdata.empty())
	{
		for (auto& p : applicantdata)
		{
			if (p.first == "loan for")
			{
				if (p.second == loan_for)
				{
					newApp_will_be_created = false;
					break;
				}
				else
				{
					newApp_will_be_created = true;
					break;
				}
			}
		}
	}

	if(userAppIndex == -1 || newApp_will_be_created)
	{
		applicantdata.clear();
	}

	bool first_sec = false;
	bool second_sec = false;
	bool third_sec = false;
	bool forth_sec = false;
	bool fifth_sec = false;

	if (applicantdata.empty())
	{
		applicantdata.push_back({ "------------------------------------------------------------ " , "" });
		applicantdata.push_back({ "Application no" , to_string(New_app_Num)});
		applicantdata.push_back({ "STATUS " , "Pending" });
		applicantdata.push_back({ "Completed" , "no" });
		applicantdata.push_back({ "loan for" , loan_for });
		applicantdata.push_back({ "" , "" });
	}
	else
	{
		for (auto& p : applicantdata)
		{
			if (p.first == "full name")
			{
				first_sec = true;
				continue;
			}

			if (p.first == "employment status")
			{
				second_sec = true;
				continue;
			}

			if (p.first == "annual income")
			{
				third_sec = true;
				continue;
			}

			if (p.first == "referee 1 name")
			{
				forth_sec = true;
				continue;
			}

			if (p.first == "cnic front")
			{
				fifth_sec = true;
				break;
			}
		}
	}


	if (!first_sec)
	{
		if (!section1_personalinfo(applicantdata, namesoffile, numberoffiles, New_app_Num))
			return false;
	}
	if (!third_sec)
	{
		if (!section2_financialutility(applicantdata, namesoffile, numberoffiles, New_app_Num))
			return false;
	}
	if (!forth_sec)
	{
		if (!section3_referenceinfo(applicantdata, namesoffile, numberoffiles, New_app_Num))
			return false;
	}
	if (!fifth_sec)
	{
		if (userExist)
		{
			if (!section4_documents(applicantdata, namesoffile, numberoffiles, userAppIndex))
				return false;
		}
		else
		{
			if (!section4_documents(applicantdata, namesoffile, numberoffiles, New_app_Num))
				return false;
		}
	}

	cout << "\n\033[32;3mPersonal Information has been recorded successfully!\033[0m\n";
	skip();

	//if all sections are passed then the application is completed
	system("cls");
	title();

	for (auto& p : applicantdata)
	{
		if (p.first == "Completed")
		{
			p.second = "yes";
			break;
		}
	}

	applicantdata.pop_back();
	userFileUpdator(applicantdata, namesoffile, numberoffiles, New_app_Num);

	cout << "\n\n\n\n\n\n\n\t\t\t\t\t\033[0mApplication is \033[92;3mCompleted\033[0m....\n\n\n\n";
	skip();

	// display summary
	system("cls");
	title();

	cout << "\n\033[33m-----------  APPLICATION SUMMARY  --------------\033[0m\n\n";
	for (int i = 0; i < applicantdata.size(); i++)
	{
		if (i == 0 || i == applicantdata.size() - 1)
			cout << "\033[36m" << applicantdata[i].first << "\033[0m" << endl;
		else
			cout << "\033[36m" << applicantdata[i].first << ": \033[0m" << applicantdata[i].second << endl;
	}

	cout << "\n\033[33;3mPress any key to continue...\033[0m";
	_getch();

	return true;
}

// verify loan for loan appplicant
bool proceed_to_personal_info(vector<pair<string, string>>& applicantdata, vector<string>& file_data,int userchoice_int
	, string*& namesoffile, int& numberoffiles, int& New_app_Num, int start, bool home, bool scooter, bool car,
	int& userAppIndex)
{
	cout << "\033[32;3m" << "\n\n\n\t\t\t\tShifting to personal info page......";
	Sleep(2000);
	cout << "\n\n\n";

	string nameofarea = file_data[userchoice_int];
	string temp;
	 
	for (int i = 0; i < nameofarea.size(); i++)
	{
		if (nameofarea[i] == '#')
			break;

		temp += nameofarea[i];
	}

	if (!personalinfo(applicantdata, namesoffile, numberoffiles, New_app_Num, temp, userAppIndex))
	{
		endingscreen();
		return false;
	}

	system("cls");
	title();
	filepropertydisplay(file_data, start, home, scooter, car);
	cout << "\n\n\t\t\t\tLoan for  \033[92m" << temp << "\033[00m" << " has been applied!\n\n";
	return true;
}

// monthy installments of the porduct
bool home_monthly_plan_handler(vector<string>& secondfiledata, int start)
{
	filepropertydisplay(secondfiledata, start, true, false, false);

	cout << "\033[93m" << "\n\n\t\t\tDo you want to see the monthly plan ( y / n ): \n\n\t\t\t" << "\033[91m> " << "\033[36m";
	char userwant = validvalue_char("choice", false, false, true, true);

	if (userwant == 'n' || userwant == '0')
		return false;

	system("cls");
	title("monthly installment plans");
	cout << "\033[00m";

	cout << "\n\n\t" << left;
	cout << "\033[33m";
	cout << setw(15) << "  area" << "| "
		<< setw(10) << "size" << "| "
		<< right;
	cout << setw(13) << "installments" << "| "
		<< setw(13) << "total price" << "| "
		<< setw(14) << "down payment" << "| "
		<< setw(20) << "monthly installment" << endl;
	cout << "\033[90m\t" << "  ---------------|-----------|--------------|--------------|---------------|--------------------" << "\033[00m" << endl;

	int sizeofsecondfilevector = secondfiledata.size();

	for (int j = 1; j < sizeofsecondfilevector; j++)
	{
		int sizeofstring = secondfiledata[j].size();
		int counter = 0;
		string name;
		string size;
		string installments;
		string price;
		string downpayment;

		for (int i = 0; i < sizeofstring; i++)
		{
			string line = secondfiledata[j];
			if (line[i] == '#')
			{
				counter++;
				continue;
			}

			if (line[i] == ',') { continue; }
			if (counter == 0) { name += line[i]; }
			else if (counter == 1) { size += line[i]; }
			else if (counter == 2) { installments += line[i]; }
			else if (counter == 3) { price += line[i]; }
			else if (counter == 4){ downpayment += line[i]; }		
		}

		int installments_num = stringtonumber(installments);
		int price_num = stringtonumber(price);
		int down_num = stringtonumber(downpayment);
		int monthlyinstallments = 0;

		if (installments_num > 0)
		{
			monthlyinstallments = (price_num - down_num) / installments_num;
		}

		cout << "\t" << left << "\033[36m" << j << ") "
			<< setw(15) << name << "\033[90m|\033[00m "
			<< setw(10) << size << "\033[90m|\033[00m "
			<< right;
		cout << "\033[36m"
			<< setw(13) << installments << "\033[90m|\033[00m "
			<< setw(13) << price << "\033[90m|\033[00m "
			<< setw(14) << downpayment << "\033[90m|\033[92m "
			<< setw(20) << "rs " << monthlyinstallments << "\033[00m\n" << endl;
	}
	return true;
}

// scooter file monthly plan separator
bool scooter_monthly_plan_handler(vector<string>& scooter_file_data, int start)
{
	//now we will hanfle the scooter loan here,,,
	system("cls");
	title("scooter loan plans");

	filepropertydisplay(scooter_file_data, start, false , true, false);

	cout << "\033[93m" << "\n\n\t\t\tDo you want to see the monthly plan ( Y / N ): \n\n\t\t\t" << "\033[91m> " << "\033[36m";
	char userwant = validvalue_char("choice", false, false, true, true);

	if (userwant == 'n' || userwant == '0')
		return false;

	system("cls");
	title("scooter loan plans");

	cout << "\n\n" << left;
	cout << "\033[33m"; // yellow header
	cout << setw(8) << "  make" << "| "
		<< setw(8) << "model" << "| "
		<< setw(10) << "distance" << "| "
		<< setw(10) << "ch. time" << "| "
		<< setw(10) << "max speed" << "| "
		<< setw(12) << "installments" << "| "
		<< setw(12) << "total price" << "| "
		<< setw(12) << "down payment" << "| "
		<< setw(20) << "monthly installment" << endl;

	cout << "\033[90m  ------|---------|-----------|-----------|-----------|-------------|-------------|-------------|--------------------" << "\033[00m\n" << endl;

	//acha now we will do the display of data by claculating string wagera 
	int sizeofdata_vector = scooter_file_data.size();

	for (int j = 1; j < sizeofdata_vector; j++)
	{
		string line = scooter_file_data[j];
		int sizeofstring = line.size();
		int counter = 0;

		//data ke liye strings 
		string make, model, distance, time, speed, installments, price, downpayment;

		for (int i = 0; i < sizeofstring; i++)
		{
			if (line[i] == '#') { counter++; continue; }
			if (line[i] == ',') continue;

			if (counter == 0) make += line[i];
			else if (counter == 1) model += line[i];
			else if (counter == 2) distance += line[i];
			else if (counter == 3) time += line[i];
			else if (counter == 4) speed += line[i];
			else if (counter == 5) installments += line[i];
			else if (counter == 6) price += line[i];
			else if (counter == 7) downpayment += line[i];
		}

		//ab yahan per hum saari calculation karne ki koshish karte hain ,,
		int installments_num = stringtonumber(installments);
		int price_num = stringtonumber(price);
		int down_num = stringtonumber(downpayment);
		int monthlyinstallments = 0;

		if (installments_num > 0) {
			monthlyinstallments = (price_num - down_num) / installments_num;
		}

		//ab yahan dta display hoga 
		cout << left
			<< setw(4) << j << " "
			<< "\033[36m"
			<< setw(10) << make << "\033[91m|\033[00m "
			<< setw(10) << model << "\033[91m|\033[00m "
			<< right
			<< setw(10) << distance << "\033[91m|\033[00m "
			<< setw(8) << time << "\033[91m|\033[00m "
			<< setw(8) << speed << "\033[91m|\033[00m "
			<< setw(10) << installments << "\033[91m|\033[00m "
			<< setw(12) << price << "\033[91m|\033[00m "
			<< setw(12) << downpayment << "\033[91m|\033[92m "
			<< setw(15) << "rs " << monthlyinstallments << "\033[00m" << endl;
	}

	return true;
}

// scooter file monthly plan separator
bool car_monthly_plan_handler(vector<string>& car_file_data, int start)
{
	//now we will hanfle the scooter loan here,,,
	system("cls");
	title("car loan plans");

	filepropertydisplay(car_file_data, start, false, false, true);

	cout << "\033[93m" << "\n\n\t\t\tDo you want to see the monthly plan ( Y / N ): \n\n\t\t\t" << "\033[91m> " << "\033[36m";
	char userwant = validvalue_char("choice", false, false, true, true);

	if (userwant == 'n' || userwant == '0')
		return false;

	system("cls");
	title("car loan plans");

	cout << "\n\n" << left;
	cout << "\033[33m"; // yellow header
	cout << setw(8) << "  make" << "| "
		<< setw(8) << "model" << "| "
		<< setw(10) << "engine" << "| "
		<< setw(10) << "used" << "| "
		<< setw(10) << "manufac_year" << "| "
		<< setw(12) << "installments" << "| "
		<< setw(12) << "down payment" << "| "
		<< setw(12) << "price" << "| "
		<< setw(20) << "monthly installment" << endl;

	cout << "  ------|---------|-----------|-----------|-------------|-------------|-------------|-------------|--------------------" << "\033[00m\n" << endl;

	//acha now we will do the display of data by claculating string wagera 
	int sizeofdata_vector = car_file_data.size();

	for (int j = 1; j < sizeofdata_vector; j++)
	{
		string line = car_file_data[j];
		int sizeofstring = line.size();
		int counter = 0;

		//data ke liye strings 
		string make, model, engine, used, manufacturing_year, installments, price, downpayment;

		for (int i = 0; i < sizeofstring; i++)
		{
			if (line[i] == '#') { counter++; continue; }
			if (line[i] == ',') continue;

			if (counter == 0) make += line[i];
			else if (counter == 1) model += line[i];
			else if (counter == 2) engine += line[i];
			else if (counter == 3) used += line[i];
			else if (counter == 4) manufacturing_year += line[i];
			else if (counter == 5) installments += line[i];
			else if (counter == 6) price += line[i];
			else if (counter == 7) downpayment += line[i];
		}

		//ab yahan per hum saari calculation karne ki koshish karte hain ,,
		int installments_num = stringtonumber(installments);
		int price_num = stringtonumber(price);
		int down_num = stringtonumber(downpayment);
		int monthlyinstallments = 0;

		if (installments_num > 0) {
			monthlyinstallments = (price_num - down_num) / installments_num;
		}

		//ab yahan dta display hoga 
		// truncate strings to fit
		string maketrunc = make.length() > 10 ? make.substr(0, 10) : make;
		string modeltrunc = model.length() > 10 ? model.substr(0, 10) : model;

		cout << left
			<< setw(3) << j << " "
			<< "\033[36m"
			<< setw(11) << maketrunc << "\033[91m|\033[00m "
			<< setw(11) << modeltrunc << "\033[91m|\033[00m "
			<< right
			<< setw(10) << engine << "\033[91m|\033[00m "
			<< setw(8) << used << "\033[91m|\033[00m "
			<< setw(6) << manufacturing_year << "\033[91m|\033[00m "
			<< setw(8) << installments << "\033[91m|\033[00m "
			<< setw(12) << price << "\033[91m|\033[00m "
			<< setw(12) << downpayment << "\033[91m|\033[92m "
			<< setw(14) << monthlyinstallments << "\033[00m" << endl;
	}

	return true;
}

// Main chatbot function
bool general_chat()
{
	vector<pair<string, string>> corpus;

	// Load the corpus
	if (!loadCorpus("human_chat_corpus.txt", corpus))
	{
		cout << "Failed to load corpus. Please check if 'human_chat_corpus.txt' exists." << endl;
		return false;
	}

	if (corpus.empty())
	{
		cout << "Corpus is empty. Please add conversation pairs to the file." << endl;
		return false;
	}

	cout << "\n\n\n";
	cout << "\t\t" << "\033[91mChatbot > " << "\033[00m"
		<< "Hello! I'm ready to chat. Type 'exit' or 'quit' to end the conversation.\n" << endl;

	string userInput;

	while (true)
	{
		cout << "\t\t" << "\033[36mUser > " << "\033[00m";
		getline(cin, userInput);

		userInput = trim(userInput);

		string lowerInput = toLowerCase(userInput);
		if (lowerInput == "exit" || lowerInput == "quit")
		{
			cout << "\n\t\t" << "\033[91mChatbot > " << "\033[00m" << "Goodbye! Have a great day!\n\n\n" << endl;
			return false;
		}

		string response = getResponse(userInput, corpus);
		cout << "\n\t\t" << "\033[91mChatbot > " << "\033[00m"
			<< response << endl << endl;
	}

	return true;
}

//manage all choices of loans in the project
bool loanchoicesdisplay(vector<pair<string, string>>& firstfiledata, vector<string>& secondfiledata, string& statement
	, char& userchoice_ch, vector<pair<string, string>>& applicantdata, vector<string>& scooter_file_data, int& userchoice_int
	, vector<string>& car_file_data, string*& namesoffile, int& numberoffile, int& New_app_Num,
	int& userAppIndex)
{
	int start = 0;
	// to move to loan section
	if (userchoice_ch == 'a')
	{
		for (int i = 0; i < firstfiledata.size(); i++)
		{
			if (firstfiledata[i].first.size() == 1 && firstfiledata[i].first[0] == userchoice_ch)
			{
				statement = firstfiledata[i].second;
				break;
			}
		}

		if (!statement_print(secondfiledata, statement, true, userchoice_ch, userchoice_int, false, true, true, false, false, false, false))
		{
			endingscreen();
			return false;
		}
	}

	else if (userchoice_ch == 'u')
	{
		for (int i = 0; i < firstfiledata.size(); i++)
		{
			if (firstfiledata[i].first.size() == 1 && firstfiledata[i].first[0] == userchoice_ch)
			{
				statement = firstfiledata[i].second;
				break;
			}
		}

		smily_face(statement);
		system("cls");
		title();

		if (general_chat())
		{
			endingscreen();
			return false;
		}
	}
	// apply for home loam
	if (userchoice_ch == 'h')
	{
		start = 12;
		for (int i = 0; i < firstfiledata.size(); i++)
		{
			if (firstfiledata[i].first.size() == 1 && firstfiledata[i].first[0] == userchoice_ch)
			{
				statement = firstfiledata[i].second;
				break;
			}
		}

		home_monthly_plan_handler(secondfiledata, start);

		if (!statement_print(secondfiledata, statement, true, userchoice_ch, userchoice_int, false, false, false, true, false, false, false))
		{
			endingscreen();
			return false;
		}

		proceed_to_personal_info(applicantdata, secondfiledata, userchoice_int, namesoffile, numberoffile, New_app_Num, 
		 start, true, false, false, userAppIndex);
	}

	// apply for scooter loan
	else if (userchoice_ch == 's')
	{
		start = 1;
		for (int i = 0; i < firstfiledata.size(); i++)
		{
			if (firstfiledata[i].first.size() == 1 && firstfiledata[i].first[0] == userchoice_ch)
			{
				statement = firstfiledata[i].second;
				break;
			}
		}

		scooter_monthly_plan_handler(scooter_file_data, start);

		if (!statement_print(scooter_file_data, statement, true, userchoice_ch, userchoice_int, false, false, false, true, false, true, false))
		{
			endingscreen();
			return false;
		}

		proceed_to_personal_info(applicantdata, scooter_file_data, userchoice_int, namesoffile, numberoffile, New_app_Num, 
			 start, false, true, false, userAppIndex);
	}

	// apply for car loan
	else if (userchoice_ch == 'c')
	{
		start = 1;
		for (int i = 0; i < firstfiledata.size(); i++)
		{
			if (firstfiledata[i].first.size() == 1 && firstfiledata[i].first[0] == userchoice_ch)
			{
				statement = firstfiledata[i].second;
				break;
			}
		}

		car_monthly_plan_handler(car_file_data, start);

		if (!statement_print(car_file_data, statement, true, userchoice_ch, userchoice_int, false, false, false, true, false, false, true))
		{
			endingscreen();
			return false;
		}

		proceed_to_personal_info(applicantdata, car_file_data, userchoice_int, namesoffile, numberoffile, New_app_Num,
			 start, false, false, true, userAppIndex);
	}

	return true;
}

void File_to_applicantData(string filename, vector<pair<string, string>>& applicantdata)
{
	ifstream file(filename);

	string line;
	bool colonFound = false;
	while (getline(file, line))
	{
		colonFound = false;
		string first = "";
		string second = "";

		for (int i = 0; i < line.size(); i++)
		{
			if (line[i] == ':')
			{
				colonFound = true;
				i++;
				continue;
			}

			if (!colonFound)
				first += line[i];
			else 
				second += line[i];
		}
		applicantdata.push_back({ first , second });
	}

	file.close();
}

int existingUser(string*& namesoffile, int &numberoffiles, vector<pair<string, string>>& applicantdata)
{
	system("cls");	
	title();
	int index = -1;
	bool cnic_check = false;
	bool id_check = false;
	bool correct = true;
	string id_name;
	string cnic_name;

	cout << "\033[93m" << "\n\n\n\n\n\n\t\t\t\tHave you Applied for the loan before? Press Y / N  or X to exit: \n\n\n";
	cout << "\033[91m" << "\t\t\t\t> " << "\033[36m";

	char userChoice = validvalue_char("choice", false, false, true, true);

    if (userChoice == 'y')
    {
		while (true)
		{
			system("cls");
			title();

			if (!correct)
			{
				cout << "\033[91;3m" << "\n\n\n\t\t\t\t\tWrong Info!" << "\033[0m";
			}

			if (!id_check)
			{
				cout << "\033[93m" << "\n\n\n\t\t\t\t\tEnter your Application number before Proceeding: \n\n\n";
				cout << "\033[91m" << "\t\t\t\t\t> " << "\033[36m";
				cin >> id_name;
				cin.ignore();
			}

			if (!cnic_check)
			{
				cout << "\033[93m" << "\n\n\n\n\n\t\t\t\t\tEnter your CNIC number before Proceeding: \n\n\n";
				cout << "\033[91m" << "\t\t\t\t\t> " << "\033[36m";
				cin >> cnic_name;
				cin.ignore();
			}

			for (int i = 0; i < numberoffiles; i++)
			{
				string line = namesoffile[i];
				line.erase(line.size() - 4);

				if (id_name == line)
				{
					cnic_check = false;
					id_check = true;
					File_to_applicantData(namesoffile[i], applicantdata);

					string cnic_temp;
					for (auto& p : applicantdata)
					{
						if (p.first == "cnic")
						{
							cnic_temp = p.second;
							break;
						}
					}

					if (cnic_temp == cnic_name)
					{
						cout << "\033[92m\n\n\t\t\t\t\t " << id_name << "\033[00m Application Already Exists...\t\t\t\t";
						Sleep(1200);

						cnic_check = true;
						index = stringtonumber(id_name);
						userExist = true;

						cout << "\n\033[33m-----------  APPLICATION SUMMARY  --------------\033[0m\n\n";
						for (int i = 0; i < applicantdata.size(); i++)
						{
							if (i == 0 || i == applicantdata.size() - 1)
								cout << "\033[36m" << applicantdata[i].first << "\033[0m" << endl;
							else
								cout << "\033[36m" << applicantdata[i].first << ": \033[0m" << applicantdata[i].second << endl;
						}

						cout << "\n\033[33;3mPress any key to continue...\033[0m";
						_getch();
					}
					else
					{
						correct = false;
						break;
					}

					if (cnic_check && id_check)
					{
						break;
					}
				}
				else
					correct = false;
			}
			if (cnic_check && id_check)
			{
				break;
			}
		}

		cout << "\n\n\t\t\t\t\t\t\t\033[32;3m" << "Proceeding...." << "\033[00m" << endl;
	}
    else if (userChoice == 'n')
    {
		cout << "\n\n\t\t\t\t\t\t\t\033[32;3m" << "Proceeding...." << "\033[00m" << endl;
    }
    else
    {
		return -100;
    }

	Sleep(2000);
	return index;
}

int main()
{
	vector<pair<string, string>> utterence_file_data;
	vector<string> home_file_data;
	vector<string> scooter_file_data;
	vector<string> car_file_data;
	vector<pair<string, string>> applicantdata;

	ifstream utterances_file;
	ifstream home_file;
	ifstream scooter_file;
	ifstream car_file;

	int numberoffiles = 0;
	string* namesoffile = loadfileinfo(numberoffiles);

	char userchoice_ch = '0';
	int userchoice_int = 0;
	string statement;

	string filename = "utterances.txt";
	if (!fileopener(utterances_file, filename))
		return 0;

	filename = "home.txt";
	if (!fileopener(home_file, filename))
		return 0;

	filename = "scooter.txt";
	if (!fileopener(scooter_file, filename))
		return 0;

	filename = "car.txt";
	if (!fileopener(car_file, filename))
		return 0;

	firstfileparsing(utterence_file_data, utterances_file);
	generalfileparsing(home_file_data, home_file);
	generalfileparsing(scooter_file_data, scooter_file);
	generalfileparsing(car_file_data, car_file);

	//title();
	//loadingbar();
	title();

	string userinput;
	cout << "\033[93m" << "\n\n\n\t\t\t\t\t\tHOW MAY I HELP YOU ?\n\n\n";
	cout << "\033[91m" << "\t\t\t\t\t> " << "\033[36m";
	getline(cin, userinput);

	for (int i = 0; i < userinput.size(); i++)
	{
		userinput[i] = tolower(userinput[i]);
	}

	//1st screen 
	if (!entryscreen(utterence_file_data, home_file_data, statement, userinput, userchoice_ch, userchoice_int))
		return 0;

	int New_app_Num = -5532;
	int userAppIndex = 0;
	// user presence check
	if(userchoice_ch == 'a')
	{
		userAppIndex = existingUser(namesoffile, numberoffiles, applicantdata);

		if (userAppIndex == -100)
			return 0;

		New_app_Num = random_dig(namesoffile, numberoffiles);
	}

	// loan types and its appplying proceedure
	if (!loanchoicesdisplay(utterence_file_data, home_file_data, statement, userchoice_ch, applicantdata, scooter_file_data,
		userchoice_int, car_file_data, namesoffile, numberoffiles, New_app_Num, userAppIndex))
		return 0; 

	skip();
	endingscreen();

	utterances_file.close();
	home_file.close();
	scooter_file.close();
	car_file.close();
}
