// In this header, class Nucleus is defined
// Author: Yongchi Xiao
// Date: 07/17/2019

#include<cstdlib>

#ifndef NUCLEI_HPP
#define NUCLEI_HPP

using namespace std;

class Nucleus : public TObject {
public:
	unsigned int Z, N; 
	double halflife;
	double halflifeError; 
	string name;

public:
	// abs. value of branching ratio
	double B0, B1;
	// error of second branch
	double b1;
public:
	Nucleus() {;}
	~Nucleus() {;};
	//
	void Reset() {
		Z             = 0;
		N             = 0;
		halflife      = 0;
		halflifeError = 0; 
		name          = "";
		B0            = 0;
		B1            = 0;
		b1            = 0;
	}
	void CalculateBranchingRatios(int push_ = 0) {
		B0 = B0/(B0+B1+push_*b1);
		B1 = 1 - B0;

		if(abs(push_ - 0) > 1) {
			printf("Not valid errors for second branching ratio of nucleus %s, exiting...\n",
				   name.c_str());
			exit(EXIT_FAILURE); 
		}
	}
	void SetHalflife(int push_ = 0) {
		halflife += halflifeError*push_;

		if(abs(push_ - 0) > 1) {
			printf("Not valid errors for halflife of nucleus %s, exiting...\n",
				   name.c_str());
			exit(EXIT_FAILURE); 
		}
	}

	void PrintName() {
		printf("Z=%d, N=%d \n", Z, N); 
	}

	void PrintBranchingRatios() {
		printf("B0 = %.1lf, B1 = %.1lf \n",
			   B0, B1); 
	}
	
	ClassDef(Nucleus, 1); 
};

Nucleus *nucleus = new Nucleus(); 


#endif
