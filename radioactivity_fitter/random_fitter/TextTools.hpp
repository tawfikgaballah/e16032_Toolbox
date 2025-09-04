// This script provides necessary tools
// for processing string and so on.
// Author: Yongchi Xiao
// Date: 07/17/2019


#ifndef TEXTTOOLS_HPP
#define TEXTTOOLS_HPP

#include<iostream>
#include<sstream>

using namespace std;

namespace texttools {
	unsigned int GetIntegersFromStrings(const string str);
	string GetTextFromStrings(const string str);
	unsigned int FindElementZ(const string element);
	unsigned int GetPIDBlobNumber(const string nucleus); 
	std::vector<pair<const string, int> > vecBlobID = {
		make_pair("40Si", 54),
		make_pair("37Al", 44), make_pair("38Al", 43), make_pair("39Al", 42),
		make_pair("34Mg", 34), make_pair("35Mg", 33), make_pair("36Mg", 32),
		make_pair("31Na", 24), make_pair("32Na", 23), make_pair("33Na", 22),
		make_pair("28Ne", 14), make_pair("29Ne", 13), make_pair("30Ne", 12)
	}; 
}
unsigned int texttools::GetIntegersFromStrings(const string str) {
	stringstream ss;
	ss << str;

	string temp;
	int found;
	while(!ss.eof()) {
		ss >> temp;
		if(stringstream(temp) >> found) {
			return found;
		}
	}

	return 1; 
}

string texttools::GetTextFromStrings(const string str) {
	string temp; 
	
	for(int i = 0; i < str.size(); i++) {
		if(!(str.at(i) >= '0' && str.at(i) <= '9')) {
			temp += str.at(i); 
		}
	}


	return temp; 
}

unsigned int texttools::FindElementZ(const string nucleus) {
	if(nucleus.compare("Ne") == 0) {
		return 10; 
	} else if(nucleus.compare("Na") == 0) {
		return 11; 
	} else if(nucleus.compare("Mg") == 0) {
		return 12; 
	} else if(nucleus.compare("Al") == 0) {
		return 13; 
	} else if(nucleus.compare("Si") == 0) {
		return 14; 
	} else if(nucleus.compare("P") == 0) {
		return 15; 
	} else if(nucleus.compare("S") == 0) {
		return 16; 
	} else if(nucleus.compare("Cl") == 0) {
		return 17; 
	} else {
		printf("CANNOT LOCATE Z NUMBER FOR THIS NUCLEUS! \n");
		exit(EXIT_FAILURE); 
	}

	return -1; 
}

unsigned int texttools::GetPIDBlobNumber(const string nucleus) {
	// WARNING:
	// This part is experiment dependent
	// blob ID may change if TCutG objects change

	bool found = false; 
	
	for(int i = 0; i < vecBlobID.size(); i++) {
		if(vecBlobID.at(i).first.compare(nucleus) == 0) {
			found = true; 
			return vecBlobID.at(i).second; 
		}
	}

	if(!found) {
		printf("CANNOT FIND BLOB ID FOR %s, EXITING...\n",
			   nucleus.c_str());
		exit(EXIT_FAILURE); 
	}

	return 0; 	
}



#endif
