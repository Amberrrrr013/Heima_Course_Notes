#include"contact_struct.h"

int searchindex(contactbook* cb, string name);

void searchcontact(contactbook* cb) {
    if (cb->personsize == 0) {
        cout << "The contact book is empty!" << endl;
        return;
    }

    string name;
    cout << "please enter the name you want to search:";
    cin >> name;

    int index = searchindex(cb, name);
    if (index == -1) {
        cout << "Contact not found!" << endl;
        return;
    }

    cout << "Name:" << cb->personlist[index].name << endl;
    cout << "Sex:" << (cb->personlist[index].sex == 1 ? "male" : "female") << endl;
    cout << "Age:" << cb->personlist[index].age << endl;
    cout << "Phone:" << cb->personlist[index].phone << endl;
    cout << "Address:" << cb->personlist[index].address << endl;
}
