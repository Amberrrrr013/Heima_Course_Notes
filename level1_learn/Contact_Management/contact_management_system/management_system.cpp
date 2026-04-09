#include<iostream>
#include<string>
#include"contact_struct.h"
using namespace std;

void showmenu();
void addcontact(contactbook* cb);
void deletecontact(contactbook* cb);
void searchcontact(contactbook* cb);
void modifycontact(contactbook* cb);
void showcontact(contactbook* cb);
void clearcontact(contactbook* cb);

int main()
{
	contactbook cb;
	cb.personsize = 0;

	int select = 0;
	while (true) {
		showmenu();
		cin >> select;
		switch (select) {
		case 1://1. add contact
			addcontact(&cb);
			break;
		case 2://2. delete contact
			deletecontact(&cb);
			break;
		case 3://3.search contact	 
			searchcontact(&cb);
			break;
		case 4://4. modify contact	 
			modifycontact(&cb);
			break;
		case 5://5.show contact
			showcontact(&cb);
			break;
		case 6://6. clear contact
			clearcontact(&cb);
			break;
		case 0://0.exit
			cout << "exit" << endl;
			return 0;
			break;
		default://error
			cout << "Please select again within 0-6" << endl;
			break;
		}
	}
	return 0;
}
