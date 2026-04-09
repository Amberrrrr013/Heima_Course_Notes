#include"contact_struct.h"

void showcontact(contactbook* cb) {
    if (cb->personsize == 0) {
        cout << "The contact book is empty!" << endl;
        return;
    }

    cout << "=========== Contact List ===========" << endl;
    for (int i = 0; i < cb->personsize; i++) {
        cout << "NO." << i + 1 << endl;
        cout << "Name:" << cb->personlist[i].name << endl;
        cout << "Sex:" << (cb->personlist[i].sex == 1 ? "male" : "female") << endl;
        cout << "Age:" << cb->personlist[i].age << endl;
        cout << "Phone:" << cb->personlist[i].phone << endl;
        cout << "Address:" << cb->personlist[i].address << endl;
        cout << endl;
    }
}
