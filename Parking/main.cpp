#include<iostream>
#include "Car.h"
#include "Moto.h"
#include "Vehiclel.h"
#include"Manager.h"
#include"Spot.h"
using namespace std;

void Menu(Manager &m) {

	int c;

	do {
		cout << "1)Book Spot" << endl;
		cout << "2)Exit and View Your Bill" << endl;
		cout << "3)Show Your Vehicle Details" << endl;
		cout << "4)Exit From Menu...!" << endl;
		cout << "-------------------------------" << endl;
		cout << "Enter Your Choice:";

		cin >> c;
		string pn;
		switch (c) {
		case 1:
			m.BookSpot();
			break;

		case 2:
			m.ExitVehicle();
			break;

		case 3:
			cout << "Enter Your Plate Number Please:";
			cin >> pn;
			m.ShowVehicle(pn);
			break;

		case 4:
			cout << "Exit...!" << endl;
			break;
		default:
			cout << "InValid Choice" << endl;
		}
		if (c != 0)
		{
			system("pause");
			system("cls");
		}
	} while (c != 4);

}
int main() {

	Manager m; 
	Menu(m);

	return 0;
}