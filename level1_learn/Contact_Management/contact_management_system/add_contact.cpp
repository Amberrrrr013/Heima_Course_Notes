#include"contact_struct.h"

void addcontact(contactbook* cb) {
	if (cb->personsize == MAX) {
		cout << "The contact book is full!" << endl;
		return;
	}

	string name;
	cout << "please enter name:";
	cin >> name;
	cb->personlist[cb->personsize].name = name;

	int sex=-1;
	while (sex != 1 && sex != 0){
		cout << "please enter sex(1:male 0:female):";
		cin >> sex;
		if (sex != 1 && sex != 0) {
			cout << "please enter true sex!" << endl;
		}
	}
	cb->personlist[cb->personsize].sex = sex;

	int age=-1;
	cout << "please enter age:";
	while (age<0) {
		cout << "please enter age:";
		cin >> age;
		if (age<0) {
			cout << "please enter correct age!" << endl;
		}
	}
	cb->personlist[cb->personsize].age = age;

	string phone;
	cout << "please enter phone number:";
	cin >> phone;
	cb->personlist[cb->personsize].phone = phone;

	string address;
	cout << "please enter address:";
	cin >> address;
	cb->personlist[cb->personsize].address = address;

	cb->personsize++;
	cout << "successfully added!" << endl;
}