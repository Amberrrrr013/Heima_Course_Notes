#include"contact_struct.h"

int searchindex(contactbook* cb, string name);

void modifycontact(contactbook* cb) {
    if (cb->personsize == 0) {
        cout << "The contact book is empty!" << endl;
        return;
    }

    string name;
    cout << "please enter the name you want to modify:";
    cin >> name;

    int index = searchindex(cb, name);
    if (index == -1) {
        cout << "Contact not found!" << endl;
        return;
    }

    string newname;
    cout << "please enter new name:";
    cin >> newname;
    cb->personlist[index].name = newname;

    int sex = -1;
    while (sex != 1 && sex != 0) {
        cout << "please enter sex(1:male 0:female):";
        cin >> sex;
        if (sex != 1 && sex != 0) {
            cout << "please enter true sex!" << endl;
        }
    }
    cb->personlist[index].sex = sex;

    int age = -1;
    while (age < 0) {
        cout << "please enter age:";
        cin >> age;
        if (age < 0) {
            cout << "please enter correct age!" << endl;
        }
    }
    cb->personlist[index].age = age;

    string phone;
    cout << "please enter phone number:";
    cin >> phone;
    cb->personlist[index].phone = phone;

    string address;
    cout << "please enter address:";
    cin >> address;
    cb->personlist[index].address = address;

    cout << "successfully modified!" << endl;
}
