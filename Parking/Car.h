#pragma once
#include"vehiclel.h"
#include<string>
using namespace std;

class Car :public Vehicle {


public:
	
	Car(string pn, float et):Vehicle(pn,et) {}

	int GetHourPrice() override {
		return 10;
	}

};
