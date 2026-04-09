# include <iostream>
# include <vector>

using namespace std;

int main(){//arr [0~9] equal or larger
    int array[10];
    int i=0;
    cout << "plz enter 10 numbers:";
    while (i<10){
    cin >> array[i++]; 
    }
    for (int j=9;j>=0;j--){
        for (int k=0;k<j;k++){
            if(array[k]>array[k+1]){
                int temp=array[k];
                array[k]=array[k+1];
                array[k+1]=temp;
            }
        }
    }
    while(i--){
        cout<<array[9-i]<<'\t';
    }
}