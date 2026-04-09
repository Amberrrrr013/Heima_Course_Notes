#include"contact_struct.h"

void clearcontact(contactbook* cb) {
    if (cb->personsize == 0) {
        cout << "The contact book is already empty!" << endl;
        return;
    }

    char confirm;
    cout << "Are you sure you want to delete all contacts? (y/n):";
    cin >> confirm;
    if (confirm == 'y' || confirm == 'Y') {
        cb->personsize = 0;
        cout << "successfully cleared!" << endl;
    }
    else {
        cout << "Clear operation cancelled!" << endl;
    }
}
