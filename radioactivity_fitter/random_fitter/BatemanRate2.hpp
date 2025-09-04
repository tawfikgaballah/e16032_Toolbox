// This file defines functions describing the
// activities of nuclei in a decay cascade
// Author: Yongchi Xiao
// date: 07/17/2019

// In this file, the number of parameters involved
// in the decay cascade are reduced from 15 to 12
// the absolute values of the first branching ratio
// are now dependent on the second one

#include"BatemanNumber2.hpp"

#ifndef BATEMAN_RATE_HPP
#define BATEMAN_RATE_HPP

using namespace std;
using namespace bateman;

namespace batemanrate {
	double MotherRate(double *x, double *par);
	double Daughter1Rate(double *x, double *par);
	double Daughter2Rate(double *x, double *par);
	double Granddaughter1Rate(double *x, double *par);
	double Granddaughter2Rate(double *x, double *par);
	double Granddaughter3Rate(double *x, double *par);
	double TotalRate(double *x, double *par);
	double ConstBackground(double *x, double *par);
	double ExpBackground(double *x, double *par); 
}

double batemanrate::MotherRate(double *x, double *par) {
	double lambda = par[2];

	double val_ = (lambda*Mother(x, par));
	return val_; 
}

double batemanrate::Daughter1Rate(double *x, double *par) {
	double lambda = par[4];

	double val_ = (lambda*Daughter1(x, par));
	return val_; 
}
double batemanrate::Daughter2Rate(double *x, double *par) {
	double lambda = par[6];

	double val_ = (lambda*Daughter2(x, par));
	return val_; 
}

double batemanrate::Granddaughter1Rate(double *x, double *par) {
	double lambda = par[8];

	double val_ = (lambda*Granddaughter1(x, par));
	return val_; 
}
double batemanrate::Granddaughter2Rate(double *x, double *par) {
	double lambda = par[9];

	double val_ = (lambda*Granddaughter2(x, par));
	return val_; 
}
double batemanrate::Granddaughter3Rate(double *x, double *par) {
	double lambda = par[10];

	double val_ = (lambda*Granddaughter3(x, par));
	return val_; 
}
double batemanrate::TotalRate(double *x, double *par) {
	double val_ = 0;

	val_ += MotherRate(x, par);
	val_ += Daughter1Rate(x, par); 
	val_ += Daughter2Rate(x, par);
	val_ += Granddaughter1Rate(x, par); 
	val_ += Granddaughter2Rate(x, par); 
	val_ += Granddaughter3Rate(x, par);

	val_ += ConstBackground(x, par);
	// val_ += ExpBackground(x, par); 
 	
	return val_; 
}

double batemanrate::ConstBackground(double *x, double *par) {
	double val_ = 0;
	val_ += par[0];

	return val_; 
}

double batemanrate::ExpBackground(double *x, double *par) {
	double val_ = 0;

	val_ += par[0]*exp(-par[11]*x[0]);

	return val_; 
}

#endif
