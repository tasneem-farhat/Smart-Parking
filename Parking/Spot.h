#pragma once
#include<string>
#include <iostream>
#include "vehiclel.h";
#include "Moto.h";
#include "Car.h"
using namespace std;
class Spot {
private:
	int spotId;
	bool available = true;
	string type;
	Vehicle* vehicle = nullptr;

public:
	Spot(int id, string type) {
		this->spotId = id;
		this->type = type;
	}
	int GetId() {
		return spotId;
	}
	string GetType() {
		return type;
	}
	Vehicle* GetVehicle() {
		return vehicle;
	}
	bool IsAvailability() {
		return available;
	}

	void Occupy(Vehicle* v) {
		this->vehicle = v;
		available = false;
	}
	void Release()
	{
		this->vehicle = nullptr;
		available = true;
	}

};
