# include<iostream>
# include<vector>
# include<cmath>

using namespace std;

int number=1000;
vector<int> all_number;

bool check_narcissistic(int check){
    int original=check;
    vector<int> temp;
    while(check>0){
        temp.push_back(check%10);
        check/=10;
    }
    int sum=pow(temp[0],3)+pow(temp[1],3)+pow(temp[2],3);
    if(sum==original)return true;
    else return false;
}

int main(){
    int i=0,j=0;
    cout<<"Here are all narcissistic number less than 1000:"<<endl;
    for(i=100;i<number;i++){
        if(check_narcissistic(i))all_number.push_back(i);
    }
    while(j<all_number.size()){
    cout<<all_number[j++]<<endl;
    }
}