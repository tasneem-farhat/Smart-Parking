#pragma once
#include"vehiclel.h"
#include<string>
using namespace std;

class Motorcycle :public Vehicle {

public:
	Motorcycle(string pn, float et):Vehicle(pn,et){}

	int GetHourPrice()override {
		return 5;
	}
};