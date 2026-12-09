#include <iostream>
#include <fstream>
#include <string>
#include <conio.h>
#include <cstdlib>
#include <cmath>
#include <iomanip>

#include "Hashtable.hpp"
#include "Contact.hpp"


void LoadFile(Staccton::Hashtable<std::string, Staccton::Contact>&);
void SaveFile(Staccton::Hashtable<std::string, Staccton::Contact>&);
void AddRecord(Staccton::Hashtable<std::string, Staccton::Contact>&);
bool UpdateRecord(Staccton::Hashtable<std::string, Staccton::Contact>&, Staccton::Contact const&);
bool RemoveRecord(Staccton::Hashtable<std::string, Staccton::Contact>&, Staccton::Contact const&);
void ViewEmergencyRecord(Staccton::Hashtable<std::string, Staccton::Contact>&);
void ViewAllRecord(Staccton::Hashtable<std::string, Staccton::Contact>&);
bool FindRecord(Staccton::Hashtable<std::string, Staccton::Contact>&);
bool IsNumber(std::string);
bool ContainsCharacters(std::string);


int main()
{
	Staccton::Hashtable<std::string, Staccton::Contact> records;
	LoadFile(records);

	char key = '\0';

	while (key != 'X')
	{
		key = '\0';
		system("CLS");
		std::cout << R"(     _____/\\\\\\\\\\\____/\\\\\\\\\\\\\\\_____/\\\\\\\\\___________/\\\\\\\\\________/\\\\\\\\\__/\\\\\\\\\\\\\\\_______/\\\\\_______/\\\\\_____/\\\_       )";	std::cout << std::endl;
		std::cout << R"(      __\//\\\______\///________\/\\\________/\\\/////////\\\___/\\\/_____________/\\\/_________________\/\\\_________/\\\/__\///\\\__\/\\\/\\\__\/\\\_      )";	std::cout << std::endl;
		std::cout << R"(       ___\////\\\_______________\/\\\_______\/\\\_______\/\\\__/\\\______________/\\\___________________\/\\\________/\\\______\//\\\_\/\\\//\\\_\/\\\_     )";	std::cout << std::endl;
		std::cout << R"(        ______\////\\\____________\/\\\_______\/\\\\\\\\\\\\\\\_\/\\\_____________\/\\\___________________\/\\\_______\/\\\_______\/\\\_\/\\\\//\\\\/\\\_    )";	std::cout << std::endl;
		std::cout << R"(         _________\////\\\_________\/\\\_______\/\\\/////////\\\_\//\\\____________\//\\\__________________\/\\\_______\//\\\______/\\\__\/\\\_\//\\\/\\\_   )";	std::cout << std::endl;
		std::cout << R"(          __/\\\______\//\\\________\/\\\_______\/\\\_______\/\\\__\///\\\___________\///\\\________________\/\\\________\///\\\__/\\\____\/\\\__\//\\\\\\_  )";	std::cout << std::endl;
		std::cout << R"(           _\///\\\\\\\\\\\/_________\/\\\_______\/\\\_______\/\\\____\////\\\\\\\\\____\////\\\\\\\\\_______\/\\\__________\///\\\\\/_____\/\\\___\//\\\\\_ )";	std::cout << std::endl;
		std::cout << R"(            ___\///////////___________\///________\///________\///________\/////////________\/////////________\///_____________\/////_______\///_____\/////__)";	std::cout << std::endl << std::endl;
		std::cout << R"(	   ,   ,     ,'"".																	)"; std::cout << std::endl;
		std::cout << R"(	  /////|     )  ,|					########################################		)";	std::cout << std::endl;
		std::cout << R"(	 ///// |    /  /,'-.					##                                    ##	)";	std::cout << std::endl;
		std::cout << R"(	|~~~|  |   /  //  /.`.					##        [1] OPEN RECORDS [1]        ##	)";	std::cout << std::endl;
		std::cout << R"(	|===|  | ,'  //  /  `.`.				##                                    ##	)";	std::cout << std::endl;
		std::cout << R"(	|C 1|  |(    )--.`.   //|				##   [2] VIEW EMERGENCY NUMBERS [2]   ##	)";	std::cout << std::endl;
		std::cout << R"(	|O 1|  ||`--'|   `.`.// |				##                                    ##	)";	std::cout << std::endl;
		std::cout << R"(	|E 6| /  ` -'PROF  `./  /				##            [X] EXIT [X]            ##	)";	std::cout << std::endl;
		std::cout << R"(	|===|/     |YUMANG   | /				##                                    ##	)";	std::cout << std::endl;
		std::cout << R"(	'---'      |_________|/					########################################	)";	std::cout << std::endl;
		std::cout << R"()";


		key = toupper(_getch());

		switch (key)
		{
		case '1':
		{
			key = '\0';
			while (key != 'B')
			{
				system("CLS");
				std::cout << R"(     _____/\\\\\\\\\\\____/\\\\\\\\\\\\\\\_____/\\\\\\\\\___________/\\\\\\\\\________/\\\\\\\\\__/\\\\\\\\\\\\\\\_______/\\\\\_______/\\\\\_____/\\\_       )"; std::cout << std::endl;
				std::cout << R"(      __\//\\\______\///________\/\\\________/\\\/////////\\\___/\\\/_____________/\\\/_________________\/\\\_________/\\\/__\///\\\__\/\\\/\\\__\/\\\_      )";	std::cout << std::endl;
				std::cout << R"(       ___\////\\\_______________\/\\\_______\/\\\_______\/\\\__/\\\______________/\\\___________________\/\\\________/\\\______\//\\\_\/\\\//\\\_\/\\\_     )";	std::cout << std::endl;
				std::cout << R"(        ______\////\\\____________\/\\\_______\/\\\\\\\\\\\\\\\_\/\\\_____________\/\\\___________________\/\\\_______\/\\\_______\/\\\_\/\\\\//\\\\/\\\_    )";	std::cout << std::endl;
				std::cout << R"(         _________\////\\\_________\/\\\_______\/\\\/////////\\\_\//\\\____________\//\\\__________________\/\\\_______\//\\\______/\\\__\/\\\_\//\\\/\\\_   )";	std::cout << std::endl;
				std::cout << R"(          __/\\\______\//\\\________\/\\\_______\/\\\_______\/\\\__\///\\\___________\///\\\________________\/\\\________\///\\\__/\\\____\/\\\__\//\\\\\\_  )";	std::cout << std::endl;
				std::cout << R"(           _\///\\\\\\\\\\\/_________\/\\\_______\/\\\_______\/\\\____\////\\\\\\\\\____\////\\\\\\\\\_______\/\\\__________\///\\\\\/_____\/\\\___\//\\\\\_ )";	std::cout << std::endl;
				std::cout << R"(            ___\///////////___________\///________\///________\///________\/////////________\/////////________\///_____________\/////_______\///_____\/////__)";	std::cout << std::endl << std::endl;
				std::cout << R"(	   ,   ,     ,'"".																	)"; std::cout << std::endl;
				std::cout << R"(	  /////|     )  ,|					########################################		)";	std::cout << std::endl;
				std::cout << R"(	 ///// |    /  /,'-.					##                                    ##	)";	std::cout << std::endl;
				std::cout << R"(	|~~~|  |   /  //  /.`.					##      [1] VIEW ALL RECORDS [1]      ##	)";	std::cout << std::endl;
				std::cout << R"(	|===|  | ,'  //  /  `.`.				##                                    ##	)";	std::cout << std::endl;
				std::cout << R"(	|C 1|  |(    )--.`.   //|				##      [2] ADD A NEW RECORD [2]      ##	)";	std::cout << std::endl;
				std::cout << R"(	|O 1|  ||`--'|   `.`.// |				##                                    ##	)";	std::cout << std::endl;
				std::cout << R"(	|E 6| /  ` -'PROF  `./  /				##            [B] BACK [B]            ##	)";	std::cout << std::endl;
				std::cout << R"(	|===|/     |YUMANG   | /				##                                    ##	)";	std::cout << std::endl;
				std::cout << R"(	'---'      |_________|/					########################################	)";	std::cout << std::endl;
				std::cout << R"()";

				key = toupper(_getch());

				switch (key)
				{
				case '1':
				{
					ViewAllRecord(records);
					break;
				}
				case '2':
				{
					AddRecord(records);
					break;
				}
				}
			}
			break;
		}
		case '2':
		{
			system("CLS");
			ViewEmergencyRecord(records);
			break;
		}
		}
	}


	return 0;
}

void LoadFile(Staccton::Hashtable<std::string, Staccton::Contact>& records)
{
	std::ifstream file("STACCTON.txt");

	std::string line;
	std::string str[3];
	std::string delimiter = ",";
	size_t pos = 0;
	int ctr = 0;
	int errCTR = 0;

	while (getline(file, line))
	{
		ctr = 0;
		while ((pos = line.find(delimiter)) != std::string::npos)
		{
			str[ctr++] = line.substr(0, pos);
			line.erase(0, pos + delimiter.length());
		}

		try
		{
			records.Add(str[0], Staccton::Contact(str[0], str[1], str[2] == "1"));
		}
		catch (std::runtime_error e)
		{
			errCTR++;
		}
	}

	if (errCTR > 0)
	{
		std::cout << " # ERROR # " << errCTR << " items were not added in the records!" << std::endl;
		system("PAUSE");
	}

	file.close();
}

void SaveFile(Staccton::Hashtable<std::string, Staccton::Contact>& records)
{
	std::ofstream file("STACCTON.txt");

	for (auto entries : records.ToLinkedList())
	{
		file << entries.Value.Name << "," << entries.Value.Number << "," << entries.Value.Type << "," << std::endl;
	}

	file.close();
}

void AddRecord(Staccton::Hashtable<std::string, Staccton::Contact>& records)
{
	Staccton::Contact newContact;
	char key = '\0';
	char etype = '\0';

	system("CLS");
	std::cout << std::endl;
	std::cout << R"(	:::::::'###::::'########::'########:::::'##::: ##:'########:'##:::::'##:::::'######:::'#######::'##::: ##:'########::::'###:::::'######::'########::::)";	std::cout << std::endl;
	std::cout << R"(	::::::'## ##::: ##.... ##: ##.... ##:::: ###:: ##: ##.....:: ##:'##: ##::::'##... ##:'##.... ##: ###:: ##:... ##..::::'## ##:::'##... ##:... ##..:::::)";	std::cout << std::endl;
	std::cout << R"(	:::::'##:. ##:: ##:::: ##: ##:::: ##:::: ####: ##: ##::::::: ##: ##: ##:::: ##:::..:: ##:::: ##: ####: ##:::: ##:::::'##:. ##:: ##:::..::::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	::::'##:::. ##: ##:::: ##: ##:::: ##:::: ## ## ##: ######::: ##: ##: ##:::: ##::::::: ##:::: ##: ## ## ##:::: ##::::'##:::. ##: ##:::::::::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	:::: #########: ##:::: ##: ##:::: ##:::: ##. ####: ##...:::: ##: ##: ##:::: ##::::::: ##:::: ##: ##. ####:::: ##:::: #########: ##:::::::::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	:::: ##.... ##: ##:::: ##: ##:::: ##:::: ##:. ###: ##::::::: ##: ##: ##:::: ##::: ##: ##:::: ##: ##:. ###:::: ##:::: ##.... ##: ##::: ##:::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	:::: ##:::: ##: ########:: ########::::: ##::. ##: ########:. ###. ###:::::. ######::. #######:: ##::. ##:::: ##:::: ##:::: ##:. ######::::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	::::..:::::..::........:::........::::::..::::..::........:::...::...:::::::......::::.......:::..::::..:::::..:::::..:::::..:::......::::::..::::::::)";	std::cout << std::endl << std::endl;

	while (key != 'Y' && key != 'N')
	{
		while (newContact.Name.empty() || ContainsCharacters(newContact.Name))
		{
			std::cout << " >> Enter a Name: ";
			getline(std::cin, newContact.Name);

			if (ContainsCharacters(newContact.Name))
			{
				std::cout << " # String contains illegal characters!" << std::endl;
				newContact.Name.clear();
			}
		}

		while (newContact.Number.empty() || !IsNumber(newContact.Number))
		{
			std::cout << " >> Enter a Number: ";
			getline(std::cin, newContact.Number);

			if (!IsNumber(newContact.Number))
			{
				std::cout << " # Number entered is not a number! (or length must be greater than three characters?)" << std::endl << std::endl;
			}
		}

		while (etype != '1' && etype != '2')
		{
			std::cout << " >> Choose a contact type" << std::endl;
			std::cout << "	[1] Emergency Record" << std::endl;
			std::cout << "	[2] Regular Record" << std::endl;

			etype = toupper(_getch());

			if (etype != '1' && etype != '2')
			{
				std::cout << " # Invalid Choice, Try Again!" << std::endl;
			}
			else
			{
				newContact.Type = etype == '1';
			}
		}

		std::cout << std::endl;
		std::cout << " >> CONTACT NAME: " << newContact.Name << std::endl;
		std::cout << " >> CONTACT NUMBER: " << newContact.Number << std::endl;
		std::cout << " >> CONTACT TYPE: " << (newContact.Type ? "EMERGENCY" : "REGULAR") << std::endl;

		std::cout << " >> Do you want to add the Record? [Y/N]" << std::endl << std::endl;
		key = toupper(_getch());
	}

	if (key == 'Y')
	{
		try
		{
			records.Add(newContact.Name, newContact);
			SaveFile(records);
			std::cout << std::endl << " >> Staccton::Contact Added." << std::endl;
		}
		catch (std::runtime_error e)
		{
			std::cout << e.what() << std::endl;
		}
	}
	else
	{
		std::cout << " >> Staccton::Contact not Added." << std::endl;
	}

	system("PAUSE");
}

void ViewEmergencyRecord(Staccton::Hashtable<std::string, Staccton::Contact>& records)
{
	Staccton::LinkedList<Staccton::Entry<std::string, Staccton::Contact>> list;
	Staccton::LinkedList<Staccton::Contact>* listPage;

	try
	{
		list = records.ToLinkedList().Sort().Where([](Staccton::Entry<std::string, Staccton::Contact> V) { return V.Value.Type; });
	}
	catch (std::runtime_error e)
	{

	}

	if (list.IsEmpty())
	{
		system("CLS");
		std::cout << "ERROR: No Contacts Found!" << std::endl;
		system("PAUSE");
		return;
	}

	char key = '\0';
	int maxCount = 12;
	int currentPage = 0;
	auto current = list.begin();
	auto terminal = list.end();

	auto limit = (int)ceil((double)list.Count() / (double)maxCount);
	listPage = new Staccton::LinkedList<Staccton::Contact>[limit]();

	for (int i = 0; i < limit; i++)
	{
		for (int j = 0; j < maxCount && current != terminal; j++)
		{
			listPage[i].Add((*current).Value);
			++current;
		}
	}

	while (key != 'B')
	{
		system("CLS");
		std::cout << R"(				-------------------------------------------------------------------------------------------	)"; std::cout << std::endl;
		std::cout << R"(				    ______                                                   __  __      __  ___				)";	std::cout << std::endl;
		std::cout << R"(				   / ____/___ ___  ___  _________ ____  ____  _______  __   / / / /___  / /_/ (_)___  ___	)";	std::cout << std::endl;
		std::cout << R"(				  / __/ / __ `__ \/ _ \/ ___/ __ `/ _ \/ __ \/ ___/ / / /  / /_/ / __ \/ __/ / / __ \/ _ \	)";	std::cout << std::endl;
		std::cout << R"(				 / /___/ / / / / /  __/ /  / /_/ /  __/ / / / /__/ /_/ /  / __  / /_/ / /_/ / / / / /  __/	)";	std::cout << std::endl;
		std::cout << R"(				/_____/_/ /_/ /_/\___/_/   \__, /\___/_/ /_/\___/\__, /  /_/ /_/\____/\__/_/_/_/ /_/\___/	)";	std::cout << std::endl;
		std::cout << R"(				                          /____/                /____/										)"; std::cout << std::endl;
		std::cout << R"(				-------------------------------------------------------------------------------------------	)";	std::cout << std::endl << std::endl;

		std::cout << "\t\t\t\t\t\t[B] Back\t[Q] Switch Left \t[E] Switch Right" << std::endl << std::endl;
		std::cout << "\t\t\t\t\t\t\t\t[ PAGE " << currentPage + 1 << " OF " << limit << " ITEMS ]" << std::endl << std::endl;
		std::cout << "\t\t\t\t\t" << std::setw(60) << std::setfill(' ') << std::left << "CONTACT NAME" << "\t" << "CONTACT NUMBER" << std::endl;
		for (auto contacts : listPage[currentPage])
		{
			std::cout << "\t\t\t\t\t" << std::setw(60) << std::setfill(' ') << std::left << contacts.Name << "\t" << contacts.Number << std::endl;
		}

		key = toupper(_getch());

		switch (key)
		{
		case 'Q':
		{
			currentPage = (currentPage == 0) ? currentPage : currentPage - 1;
			break;
		}
		case 'E':
		{
			currentPage = (currentPage == limit - 1) ? currentPage : currentPage + 1;
			break;
		}
		}
	}

	delete[] listPage;
}

void ViewAllRecord(Staccton::Hashtable<std::string, Staccton::Contact>& records)
{
	Staccton::LinkedList<Staccton::Entry<std::string, Staccton::Contact>> list;
	Staccton::LinkedList<Staccton::Contact>* listPage;

	try
	{
		list = records.ToLinkedList().Sort();
	}
	catch (std::runtime_error e)
	{
		system("CLS");
		std::cout << e.what() << std::endl;
		system("PAUSE");
		return;
	}

	char key = '\0';
	int maxCount = 12;
	int currentPage = 0;
	auto current = list.begin();
	auto terminal = list.end();

	auto limit = (int)ceil((double)list.Count() / (double)maxCount);
	listPage = new Staccton::LinkedList<Staccton::Contact>[limit]();

	for (int i = 0; i < limit; i++)
	{
		for (int j = 0; j < maxCount && current != terminal; j++)
		{
			listPage[i].Add((*current).Value);
			++current;
		}
	}

	while (key != 'B')
	{
		system("CLS");
		std::cout << R"(					-------------------------------------------------------------------------------------	)"; std::cout << std::endl;
		std::cout << R"(					   _____ __                  __                 ____                           __    	)";	std::cout << std::endl;
		std::cout << R"(					  / ___// /_____ ___________/ /_____  ____     / __ \___  _________  _________/ /____	)";	std::cout << std::endl;
		std::cout << R"(					  \__ \/ __/ __ `/ ___/ ___/ __/ __ \/ __ \   / /_/ / _ \/ ___/ __ \/ ___/ __  / ___/	)";	std::cout << std::endl;
		std::cout << R"(					 ___/ / /_/ /_/ / /__/ /__/ /_/ /_/ / / / /  / _, _/  __/ /__/ /_/ / /  / /_/ (__  ) 	)";	std::cout << std::endl;
		std::cout << R"(					/____/\__/\__,_/\___/\___/\__/\____/_/ /_/  /_/ |_|\___/\___/\____/_/   \__,_/____/  	)";	std::cout << std::endl;
		std::cout << R"(					-------------------------------------------------------------------------------------	)"; std::cout << std::endl << std::endl;

		std::cout << "\t\t\t\t\t[1] Search by NAME\t[B] Back\t[Q] Switch Left \t[E] Switch Right" << std::endl << std::endl;
		std::cout << "\t\t\t\t\t\t\t\t[ PAGE " << currentPage + 1 << " OF " << limit << " ITEMS ]" << std::endl << std::endl;
		std::cout << "\t\t\t\t\t" << std::setw(60) << std::setfill(' ') << std::left << "CONTACT NAME" << "\t" << "CONTACT NUMBER" << std::endl;
		for (auto contacts : listPage[currentPage])
		{
			std::cout << "\t\t\t\t\t" << std::setw(60) << std::setfill(' ') << std::left << contacts.Name << "\t" << contacts.Number << std::endl;
		}

		key = toupper(_getch());

		switch (key)
		{
		case '1':
		{
			if (FindRecord(records))
			{
				return;
			}
			break;
		}
		case 'Q':
		{
			currentPage = (currentPage == 0) ? currentPage : currentPage - 1;
			break;
		}
		case 'E':
		{
			currentPage = (currentPage == limit - 1) ? currentPage : currentPage + 1;
			break;
		}
		}
	}

	delete[] listPage;
}

bool FindRecord(Staccton::Hashtable<std::string, Staccton::Contact>& records)
{
	std::string input;
	char key = '\0';

	while (input.empty())
	{
		system("CLS");
		std::cout << std::endl;
		std::cout << R"(	:::::'######::'########::::'###::::'########:::'######::'##::::'##:::::'######:::'#######::'##::: ##:'########::::'###:::::'######::'########:)";	std::cout << std::endl;
		std::cout << R"(	::::'##... ##: ##.....::::'## ##::: ##.... ##:'##... ##: ##:::: ##::::'##... ##:'##.... ##: ###:: ##:... ##..::::'## ##:::'##... ##:... ##..::)";	std::cout << std::endl;
		std::cout << R"(	:::: ##:::..:: ##::::::::'##:. ##:: ##:::: ##: ##:::..:: ##:::: ##:::: ##:::..:: ##:::: ##: ####: ##:::: ##:::::'##:. ##:: ##:::..::::: ##::::)";	std::cout << std::endl;
		std::cout << R"(	::::. ######:: ######:::'##:::. ##: ########:: ##::::::: #########:::: ##::::::: ##:::: ##: ## ## ##:::: ##::::'##:::. ##: ##:::::::::: ##::::)";	std::cout << std::endl;
		std::cout << R"(	:::::..... ##: ##...:::: #########: ##.. ##::: ##::::::: ##.... ##:::: ##::::::: ##:::: ##: ##. ####:::: ##:::: #########: ##:::::::::: ##::::)";	std::cout << std::endl;
		std::cout << R"(	::::'##::: ##: ##::::::: ##.... ##: ##::. ##:: ##::: ##: ##:::: ##:::: ##::: ##: ##:::: ##: ##:. ###:::: ##:::: ##.... ##: ##::: ##:::: ##::::)";	std::cout << std::endl;
		std::cout << R"(	::::. ######:: ########: ##:::: ##: ##:::. ##:. ######:: ##:::: ##::::. ######::. #######:: ##::. ##:::: ##:::: ##:::: ##:. ######::::: ##::::)";	std::cout << std::endl;
		std::cout << R"(	:::::......:::........::..:::::..::..:::::..:::......:::..:::::..::::::......::::.......:::..::::..:::::..:::::..:::::..:::......::::::..:::::)";	std::cout << std::endl << std::endl;
		std::cout << " >> Enter a contact name: ";

		getline(std::cin, input);
	}

	try
	{
		Staccton::Contact cc = records[input];

		while (key != 'B')
		{
			system("CLS");
			std::cout << R"(	:::::'######::'########::::'###::::'########:::'######::'##::::'##:::::'######:::'#######::'##::: ##:'########::::'###:::::'######::'########:)";	std::cout << std::endl;
			std::cout << R"(	::::'##... ##: ##.....::::'## ##::: ##.... ##:'##... ##: ##:::: ##::::'##... ##:'##.... ##: ###:: ##:... ##..::::'## ##:::'##... ##:... ##..::)";	std::cout << std::endl;
			std::cout << R"(	:::: ##:::..:: ##::::::::'##:. ##:: ##:::: ##: ##:::..:: ##:::: ##:::: ##:::..:: ##:::: ##: ####: ##:::: ##:::::'##:. ##:: ##:::..::::: ##::::)";	std::cout << std::endl;
			std::cout << R"(	::::. ######:: ######:::'##:::. ##: ########:: ##::::::: #########:::: ##::::::: ##:::: ##: ## ## ##:::: ##::::'##:::. ##: ##:::::::::: ##::::)";	std::cout << std::endl;
			std::cout << R"(	:::::..... ##: ##...:::: #########: ##.. ##::: ##::::::: ##.... ##:::: ##::::::: ##:::: ##: ##. ####:::: ##:::: #########: ##:::::::::: ##::::)";	std::cout << std::endl;
			std::cout << R"(	::::'##::: ##: ##::::::: ##.... ##: ##::. ##:: ##::: ##: ##:::: ##:::: ##::: ##: ##:::: ##: ##:. ###:::: ##:::: ##.... ##: ##::: ##:::: ##::::)";	std::cout << std::endl;
			std::cout << R"(	::::. ######:: ########: ##:::: ##: ##:::. ##:. ######:: ##:::: ##::::. ######::. #######:: ##::. ##:::: ##:::: ##:::: ##:. ######::::: ##::::)";	std::cout << std::endl;
			std::cout << R"(	:::::......:::........::..:::::..::..:::::..:::......:::..:::::..::::::......::::.......:::..::::..:::::..:::::..:::::..:::......::::::..:::::)";	std::cout << std::endl << std::endl;
			std::cout << " >> Record Found!" << std::endl;
			std::cout << "    -> CONTACT NAME: " << cc.Name << std::endl;
			std::cout << "    -> CONTACT NUMBER: " << cc.Number << std::endl;
			std::cout << "    -> CONTACT TYPE" << (cc.Type ? "EMERGENCY" : "REGULAR") << std::endl << std::endl;

			std::cout << " [1] UPDATE RECORD" << std::endl;
			std::cout << " [2] DELETE RECORD" << std::endl;
			std::cout << " [B] BACK" << std::endl;

			key = toupper(_getch());

			switch (key)
			{
			case '1':
				if (UpdateRecord(records, cc))
				{
					return true;
				}
				break;
			case '2':
				if (RemoveRecord(records, cc))
				{
					return true;
				}
				break;
			}
		}
	}
	catch (std::runtime_error e)
	{
		system("CLS");
		std::cout << e.what() << std::endl;
		system("PAUSE");
		return false;
	}

	return false;
}

bool UpdateRecord(Staccton::Hashtable<std::string, Staccton::Contact>& records, Staccton::Contact const& contact)
{
	Staccton::Contact replacement;
	char etype = '\0';
	char key = '\0';

	system("CLS");
	std::cout << std::endl;
	std::cout << R"(	::::'##::::'##:'########::'########:::::'###::::'########:'########:::::'######:::'#######::'##::: ##:'########::::'###:::::'######::'########::::)";	std::cout << std::endl;
	std::cout << R"(	:::: ##:::: ##: ##.... ##: ##.... ##:::'## ##:::... ##..:: ##.....:::::'##... ##:'##.... ##: ###:: ##:... ##..::::'## ##:::'##... ##:... ##..:::::)";	std::cout << std::endl;
	std::cout << R"(	:::: ##:::: ##: ##:::: ##: ##:::: ##::'##:. ##::::: ##:::: ##:::::::::: ##:::..:: ##:::: ##: ####: ##:::: ##:::::'##:. ##:: ##:::..::::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	:::: ##:::: ##: ########:: ##:::: ##:'##:::. ##:::: ##:::: ######:::::: ##::::::: ##:::: ##: ## ## ##:::: ##::::'##:::. ##: ##:::::::::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	:::: ##:::: ##: ##.....::: ##:::: ##: #########:::: ##:::: ##...::::::: ##::::::: ##:::: ##: ##. ####:::: ##:::: #########: ##:::::::::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	:::: ##:::: ##: ##:::::::: ##:::: ##: ##.... ##:::: ##:::: ##:::::::::: ##::: ##: ##:::: ##: ##:. ###:::: ##:::: ##.... ##: ##::: ##:::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	::::. #######:: ##:::::::: ########:: ##:::: ##:::: ##:::: ########::::. ######::. #######:: ##::. ##:::: ##:::: ##:::: ##:. ######::::: ##:::::::)";	std::cout << std::endl;
	std::cout << R"(	:::::.......:::..:::::::::........:::..:::::..:::::..:::::........::::::......::::.......:::..::::..:::::..:::::..:::::..:::......::::::..::::::::)";	std::cout << std::endl << std::endl;
	while (key != 'Y' && key != 'N')
	{
		while (replacement.Name.empty() || ContainsCharacters(replacement.Name))
		{
			std::cout << " >> Enter a Name: ";
			getline(std::cin, replacement.Name);

			if (ContainsCharacters(replacement.Name))
			{
				std::cout << " # String contains illegal characters!" << std::endl;
				replacement.Name.clear();
			}
		}

		while (replacement.Number.empty() || !IsNumber(replacement.Number))
		{
			std::cout << " >> Enter a Number: ";
			getline(std::cin, replacement.Number);

			if (!IsNumber(replacement.Number))
			{
				std::cout << " # Number entered is not a number! (or length must be greater than three characters?)" << std::endl;
			}
		}

		while (etype != '1' && etype != '2')
		{
			std::cout << " >> Choose a contact type" << std::endl;
			std::cout << "	[1] Emergency Record" << std::endl;
			std::cout << "	[2] Regular Record" << std::endl;

			etype = toupper(_getch());

			if (etype != '1' && etype != '2')
			{
				std::cout << " # Invalid Input! Try Again!" << std::endl;
			}
			else
			{
				replacement.Type = etype == '1';
			}
		}

		std::cout << std::endl;
		std::cout << " >> CONTACT NAME: " << replacement.Name << std::endl;
		std::cout << " >> CONTACT NUMBER: " << replacement.Number << std::endl;
		std::cout << " >> CONTACT TYPE: " << (replacement.Type ? "EMERGENCY" : "REGULAR") << std::endl << std::endl;
		std::cout << " >> Do you want to Update the selected Record? [Y/N]" << std::endl << std::endl;
		key = toupper(_getch());
	}

	if (key == 'Y')
	{
		try
		{
			records.Replace(contact.Name, replacement.Name, replacement);
			SaveFile(records);

			std::cout << std::endl << std::endl << "Contact Updated." << std::endl;
			system("PAUSE");
			return true;
		}
		catch (std::runtime_error e)
		{
			std::cout << e.what() << std::endl;
		}
	}
	else
	{
		std::cout << "Contact not updated." << std::endl;
	}

	system("PAUSE");

	return false;
}

bool RemoveRecord(Staccton::Hashtable<std::string, Staccton::Contact>& records, Staccton::Contact const& contact)
{
	char key = '\0';

	while (key != 'Y' && key != 'N')
	{
		system("CLS");
		std::cout << std::endl;
		std::cout << R"(	::::'########::'########:'##:::::::'########:'########:'########:::::'######:::'#######::'##::: ##:'########::::'###:::::'######::'########::::)";	std::cout << std::endl;
		std::cout << R"(	:::: ##.... ##: ##.....:: ##::::::: ##.....::... ##..:: ##.....:::::'##... ##:'##.... ##: ###:: ##:... ##..::::'## ##:::'##... ##:... ##..:::::)";	std::cout << std::endl;
		std::cout << R"(	:::: ##:::: ##: ##::::::: ##::::::: ##:::::::::: ##:::: ##:::::::::: ##:::..:: ##:::: ##: ####: ##:::: ##:::::'##:. ##:: ##:::..::::: ##:::::::)";	std::cout << std::endl;
		std::cout << R"(	:::: ##:::: ##: ######::: ##::::::: ######:::::: ##:::: ######:::::: ##::::::: ##:::: ##: ## ## ##:::: ##::::'##:::. ##: ##:::::::::: ##:::::::)";	std::cout << std::endl;
		std::cout << R"(	:::: ##:::: ##: ##...:::: ##::::::: ##...::::::: ##:::: ##...::::::: ##::::::: ##:::: ##: ##. ####:::: ##:::: #########: ##:::::::::: ##:::::::)";	std::cout << std::endl;
		std::cout << R"(	:::: ##:::: ##: ##::::::: ##::::::: ##:::::::::: ##:::: ##:::::::::: ##::: ##: ##:::: ##: ##:. ###:::: ##:::: ##.... ##: ##::: ##:::: ##:::::::)";	std::cout << std::endl;
		std::cout << R"(	:::: ########:: ########: ########: ########:::: ##:::: ########::::. ######::. #######:: ##::. ##:::: ##:::: ##:::: ##:. ######::::: ##:::::::)";	std::cout << std::endl;
		std::cout << R"(	::::........:::........::........::........:::::..:::::........::::::......::::.......:::..::::..:::::..:::::..:::::..:::......::::::..::::::::)";	std::cout << std::endl << std::endl;
		std::cout << "Are you sure you want to delete the contact? [Y/ N]" << std::endl << std::endl;
		key = toupper(_getch());
	}

	if (key == 'Y')
	{
		try
		{
			records.Remove(contact.Name);

			SaveFile(records);
			std::cout << std::endl << "Contact is Removed in the list." << std::endl;
			system("PAUSE");
			return true;
		}
		catch (std::runtime_error e)
		{
			std::cout << e.what() << std::endl;
			system("PAUSE");
		}
	}

	return false;
}

bool IsNumber(std::string str)
{
	bool isNumber = true;

	for (auto x : str)
	{
		if (!isdigit(x) && isNumber)
		{
			isNumber = false;
		}
	}

	return isNumber && (str.length() >= 3);
}

bool ContainsCharacters(std::string str)
{
	bool hasCharacters = false;

	for (auto ch : str)
	{
		if (ch == ',' || ch == '\\')
		{
			hasCharacters = true;
			break;
		}
	}

	return hasCharacters;
}
