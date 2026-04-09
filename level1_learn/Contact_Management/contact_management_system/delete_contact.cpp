#include"contact_struct.h"

int searchindex(contactbook* cb, string name) {
    for (int i = 0; i < cb->personsize; i++) {
        if (cb->personlist[i].name == name) {
            return i;
        }
    }
    return -1;
}

void deletecontact(contactbook* cb) {
    if (cb->personsize == 0) {
        cout << "The contact book is empty!" << endl;
        return;
    }

    string name;
    cout << "please enter the name you want to delete:";
    cin >> name;

    int index = searchindex(cb, name);
    if (index == -1) {
        cout << "Contact not found!" << endl;
        return;
    }

    for (int i = index; i < cb->personsize - 1; i++) {
        cb->personlist[i] = cb->personlist[i + 1];
    }
    cb->personsize--;
    cout << "successfully deleted!" << endl;
}
