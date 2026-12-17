// geojson2poly.cpp : Defines the entry point for the application.
//
#include <stdexcept>


#include "geojson2poly.h"
#include "CWork.h"
#include "CArgs.h"

using namespace std;

int main(int argc_p, char *argv_p[])
{

	try
	{
		CArgs *pArgs_l = CArgs::getSingelton ();
		pArgs_l->setArgs (argc_p, argv_p);

		CWork *coWork_l = new CWork;
		coWork_l->doWork ();
	}
	catch (const exception& except_p)
	{
		cout << except_p.what();
		int i = 0;
	}

	cout << "Finished" << endl;
	return 0;
}
