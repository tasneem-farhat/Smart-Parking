#pragma once
#include<string>
using namespace std;

class Vehicle {
protected:
	string plateNumber;
	float entryTime;

public:
	
	Vehicle(string pn, float et) {
		this->plateNumber = pn;
		this->entryTime = et;
	}
	
	string GetPlateNumber() {
		return this->plateNumber;
	}

	float GetEntryTime() {
		return this->entryTime;
	}

	virtual  int GetHourPrice() = 0;

	float CalcBill(float exitTime) {

		float duration = exitTime - entryTime;
		int hourPrice = GetHourPrice();
		float bill = duration * hourPrice;

		return bill;
	}
};
