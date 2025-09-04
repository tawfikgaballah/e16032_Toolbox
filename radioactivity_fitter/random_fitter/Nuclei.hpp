// In this header, class Nucleus is defined
// Author: Yongchi Xiao
// Date: 07/17/2019

#include<cstdlib>

#ifndef NUCLEI_HPP
#define NUCLEI_HPP

#include<cstdlib>

using namespace std;

class Nucleus : public TObject {
public:
	unsigned int Z, N; 
	double halflife;
	double halflifeError; 
	string name;

public:
	// abs. value of branching ratio
	double B0, B1, parB0, parB1;
	// error of second branch
	double b1, parb1;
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
		parB0         = 0;
		parB1         = 0;
		parb1         = 0;
	}
	void CalculateBranchingRatios() {
		// // verbose
		// printf("\n===\nBefore normalization...B0=%.1lf, B1=%.1lf, b1=%.1lf\n",
		// 	   B0, B1, b1); 
		
		// calculate the random error of branching ratios
		double random = 30.0*(0.5-rand()%100/100.0); 
		// double random = 0; 
		
		parB0 = B0/(B0+B1+random*b1);
		parB1 = 1.0 - parB0;

		// // verbose
		// printf("After normalization...parB0=%.3lf, parB1=%.3lf \n", 
		// 	   parB0, parB1); 

		
		// // if(abs(random - 0) > 1) {
		// if(parB0 < 0 || parB0 > 1 || parB1 < 0 || parB1 > 1) {
		// 	printf("Not valid errors for second branching ratio of nucleus %s, exiting...\n",
		// 		   name.c_str());
		// 	exit(EXIT_FAILURE); 
		// }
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
