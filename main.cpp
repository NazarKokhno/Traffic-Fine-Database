#include <iostream>
#include <windows.h>
#include <string>
#include <limits>
#include "BinaryTree.h"

using namespace std;

int main()
{
   BinarySearchTree<string> tree;  
   
   int choice;

   cout << "========== Traffic Fine Database ==========" << endl;
	
   do
   {
	   cout << "1. Add violation\n";
	   cout << "2. Find a car by number\n";
	   cout << "3. Show all cars\n";
	   cout << "4. Show cars within a number range\n";
	   cout << "0. Exit\n";
	   cout << "Your choice: ";
	   cin >> choice;
	   
	   switch (choice)
	   {
	   case 1:
	   {
		   string description;
		   string carNumber;
		   cout << "Enter the car number: ";
		   cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
		   getline(cin, carNumber);
		   
		   cout << "Enter a description: ";
		   getline(cin, description);
		   cout << "Enter the fine amount: ";
		   
		   double fine;
		   cin >> fine;
		  
		   tree.addViolation(carNumber,description, fine);
			
		   break;
	   }

	   case 2:
	   {
		   string carNumber;
		   
		   cout << "Enter the car number: ";
		   cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
		   getline(cin, carNumber);

		   tree.printByNumber(carNumber);

		   break;
	   }

	   case 3:
	   {
		   tree.print();
			
		   break;
	   }

	   case 4:
	   {
		   string carNumber1;
		   string carNumber2;
		   
		   cout << "Enter the first car number: ";
		   cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
		   getline(cin, carNumber1);

		   cout << "Enter the second car number: ";
		   getline(cin, carNumber2);

		   tree.printByRange(carNumber1, carNumber2);
		
		   break;
	   }

	   case 0:
	   {
		   cout << "Bye! Don't forget to save!" << endl;
		   break;
	   }
	   
	   default:
		   cout << "Error! Incorrect input." << endl;
		   break;
	   }
		

   } while (choice != 0);


   return 0;
}