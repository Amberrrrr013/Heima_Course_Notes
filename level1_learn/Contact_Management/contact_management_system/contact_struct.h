#pragma once
#include<string>
#include<iostream>
using namespace std;

const int MAX = 100;

struct person
{
	string name;
	int sex;
	int age;
	string phone;
	string address;
};

struct contactbook
{
	struct person personlist[MAX];
	int personsize;
};