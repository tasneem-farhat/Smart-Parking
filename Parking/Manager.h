#pragma once
#include <iostream>
#include<queue>
#include <list>
#include<vector>
#include "vehiclel.h"
#include "Spot.h"
#include "Moto.h"
#include "Car.h"
using namespace std;
class Manager {
private:
	queue <Vehicle*>waitingCars;       ///////destructor
	queue <Vehicle*>waitingMotos;       ///////destructor
	list <Vehicle*>existing;      ///////destructor
	vector <Spot>spots;

public:
	Manager() {
		spots.push_back(Spot{ 1,"Moto" });
		spots.push_back(Spot{ 2,"Moto" });
		spots.push_back(Spot{ 3,"Car" });
		spots.push_back(Spot{ 4,"Car" });
		spots.push_back(Spot{ 5,"Car" });
	}

	bool SpotsAvailability(string type) {
		bool av = false;

		for (int i = 0; i < spots.size(); i++) {
			if (spots[i].GetType() == type && spots[i].IsAvailability()) {
				av = true;
				return av;
			}
		}
		return av;
	}
	void BookSpot(){
		cout << "1)Car" << endl;
		cout << "2)Motocycle" << endl;
		cout << "Choose Your vehicle (1 or 2)" << endl;
		int ch; cin >> ch;

		
		if (ch == 1) {

			string pn;
			float et;
			cout << "Enter Your Plate Number:"; cin >> pn;
			cout << "Enter The Entry Time:"; cin >> et;
			Vehicle* v;

			v = new Car(pn, et);

			if (!SpotsAvailability("Car")) {
				AddToWaitingList(v,"Car");
			}

			else {
				cout << "###Available Spots###" << endl;

				for (int i = 0; i < spots.size(); i++) {
					if (spots[i].IsAvailability() && spots[i].GetType() == "Car") {
						cout << "-> ID:" << spots[i].GetId() << endl;
					}
				}

				cout << "----------------------------" << endl;
				cout << "Select Your Favorite Spot ID: ";
				int c; cin >> c;

				bool s = false;
				for (int i = 0; i < spots.size(); i++) {
					if (spots[i].IsAvailability() && spots[i].GetId() == c && spots[i].GetType() == "Car") {


						spots[i].Occupy(v);

						existing.push_back(v);
						s = true;
						break;
					}
				}
				if (s)
					cout << "You Book The Spot Successfully" << endl;
				else { 
					cout << "In Valid ID" << endl; 
					delete v;
				}

			}
		}


		else if (ch == 2) {

			string pn;
			float et;
			cout << "Enter Your Plate Number:"; cin >> pn;
			cout << "Enter The Entry Time:"; cin >> et;
			Vehicle* v;

			v = new Motorcycle(pn, et); ///don't forget delete

			if (!SpotsAvailability("Moto")) {
				AddToWaitingList(v,"Moto");
			}

			else {

				cout << "##Available Spots##" << endl;
				for (int i = 0; i < spots.size(); i++) {
					if (spots[i].IsAvailability() && spots[i].GetType() == "Moto") {
						cout << "-> ID:" << spots[i].GetId() << endl;
					}
				}
				cout << "----------------------------" << endl;
				cout << "Select Your Favorite Spot ID: ";
				int c; cin >> c;


				bool s = false;
				for (int i = 0; i < spots.size(); i++) {
					if (spots[i].IsAvailability() && spots[i].GetId() == c && spots[i].GetType() == "Moto") {

						spots[i].Occupy(v);
						existing.push_back(v);
						s = true;
						break;
					}
				}
				if (s)
					cout << "You Book The Spot Successfully" << endl;
				
				else { 
					cout << "In Valid ID" << endl;
					delete v;
				}
				
			}

		}
	}

	void ExitVehicle() {
		cout << "Enter Your Plate Number:";
		string pn; cin >> pn;
		
		for (int i = 0; i < spots.size(); i++) {

			if (spots[i].GetVehicle() != nullptr && spots[i].GetVehicle()->GetPlateNumber() == pn) {

				float extime;
				cout << "Enter Your Exit Time: "; cin >> extime;
				float bill = spots[i].GetVehicle()->CalcBill(extime);
				cout << "Your Bill is:" << bill << "$" << endl;

				Vehicle* v = spots[i].GetVehicle();
				spots[i].Release();
				existing.remove(v);

				delete v;
				cout << "Vehicle Exit Successfully" << endl;

				Vehicle* vWait = HandleWaiting(spots[i].GetType());
				
				if (vWait!=nullptr) {
					spots[i].Occupy(vWait);
					existing.push_back(vWait);
				}
				return;
			}
		}
		cout << "Vehicle Not Found!" << endl;
	}

	void AddToWaitingList(Vehicle *v,string type) {
		if (type == "Car")
			waitingCars.push(v);

		else
			waitingMotos.push(v);

		cout << "!!You Are In Waiting List!!" << endl;
	}

	Vehicle* HandleWaiting(string type) {
		if (type == "Car") {

			if (waitingCars.empty())return nullptr;

			Vehicle* c = waitingCars.front();
			waitingCars.pop();
			return c;
		}

		else if (type == "Moto") {
			
			if (waitingMotos.empty())return nullptr;

			Vehicle* m = waitingMotos.front();
			waitingMotos.pop();
			return m;
		}
		return nullptr;
	}
	
	void ShowVehicle(string pn){
		for (int i = 0; i < spots.size(); i++) {
			if (spots[i].GetVehicle() != nullptr && spots[i].GetVehicle()->GetPlateNumber() == pn) {
				cout << "------------------------------\n";
				cout << "Your Type:" << spots[i].GetType() << endl;
				cout << "Your Spot ID:" << spots[i].GetId() << endl;
				cout << "Your Entry Time:" << spots[i].GetVehicle()->GetEntryTime() << endl;
				cout << "------------------------------\n";
				return;
			}
		}
		cout << "Not Found\n";
	
	}

	~Manager() {       
		for (const auto& item : existing) {
			delete item;
		}

		while (!waitingCars.empty()) {
			delete waitingCars.front();
			waitingCars.pop();
		}

		while (!waitingMotos.empty()) {
			delete waitingMotos.front();
			waitingMotos.pop();
		}
	}
};


