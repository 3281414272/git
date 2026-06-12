#include "003.h"
#include <iostream>
using namespace std;

int main() {
	cout << "1) Stack default Time t1:\n";
	Time t1; 
	t1.show();

	cout << "\n2) Stack Time t2(23,59,58):\n";
	Time t2(23, 59, 58);
	t2.show();

	cout << "Tick t2 twice:\n";


	cout << "\n3) Copy construct t3 = t2:\n";
	Time t3 = t2; // copy construction
	t3.show();

	cout << "\n4) Heap allocated Time *ph = new Time(10,9,8):\n";
	Time *ph = new Time(10, 9, 8);
	ph->show();

	cout << "Modify *ph via pointer and then delete:\n";
	ph->setTime(12, 34, 56);
	ph->show();
	delete ph;

	cout << "\n5) Stack array Time arr[3]:\n";
	Time arr[3] = { Time(), Time(1,2,3), Time(4,5,6) };
	for (int i = 0; i < 3; ++i) arr[i].show();

	cout << "\n6) Heap array Time *harr = new Time[2]:\n";
	Time *harr = new Time[2]; // default-constructed elements
	harr[0].setTime(7,8,9);
	harr[1].setTime(11,22,33);
	for (int i = 0; i < 2; ++i) harr[i].show();
	delete[] harr;

	cout << "\n7) Pointer to existing object (pt = &t1):\n";
	Time *pt = &t1;
	pt->setTime(2,3,4);
	pt->show();
	cout << "Verify t1 shows same values:\n";
	t1.show();

	cout << "\nAll tests finished.\n";
	return 0;
}

