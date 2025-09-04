// Functions describing number of remaining nuclei
// in a decay cascade (only mother nuclei were existing
// at the beginning, 2 daughter nuclei and
// 3 granddaughters were assumed)
// Author: Yongchi Xiao;
// Date: 07/17/2019

using namespace std;

#ifndef BATEMAN_NUMBER_HPP
#define BATAMEN_NUMBER_HPP

namespace bateman {
	double Mother(double *x, double *par);
	double Daughter1(double *x, double *par);
	double Daughter2(double *x, double *par);
	double Granddaughter1(double *x, double *par); 
	double Granddaughter2(double *x, double *par); 
	double Granddaughter3(double *x, double *par); 
}
//__________Mother__________
double bateman::Mother(double *x, double *par) {
	double t = x[0];
	double N1      = par[1];
	double lambda1 = par[2];

	double val_ = N1*exp(-lambda1*t); // N

	return val_; 	  
}
//__________Daughters__________
double bateman::Daughter1(double *x, double *par) {
	double t = x[0];
	// from mother
	double N1      = par[1];
	double lambda1 = par[2];
	double b       = par[3];
	// this daughter
	double lambda2 = par[4];
	N1 *= b; // how many mother nuclei will decay to this daughter

	double val_ = 0;
	val_ += lambda1/(lambda2-lambda1)*N1*exp(-lambda1*t);
	val_ += -lambda1/(lambda2-lambda1)*N1*exp(-lambda2*t);

	return val_; 	
}
double bateman::Daughter2(double *x, double *par) {
	double t = x[0];
	// from mother
	double N1      = par[1];
	double lambda1 = par[2];
	double b       = 1 - par[3];
	// this daughter
	double lambda2 = par[6]; 
	N1 *= b; // how many mother nuclei will decay to this daughter

	double val_ = 0;
	val_ += lambda1/(lambda2-lambda1)*N1*exp(-lambda1*t);
	val_ += -lambda1/(lambda2-lambda1)*N1*exp(-lambda2*t);

	return val_; 	
}
//__________Granddaughters__________
double bateman::Granddaughter1(double *x, double *par) {
	double t = x[0];
	// mother
	double N1      = par[1];
	double lambda1 = par[2];
	double bm      = par[3];
	// daughter
	double lambda2 = par[4];
	double bd      = par[5]; 
	N1 *= bm;
	// this granddaughter
	double lambda3 = par[8];
	N1 *= bd; // number of mother nucleus finally ending in this branch

	double val_ = 0;
	val_ += lambda1/(lambda2-lambda1)*lambda2/(lambda3-lambda1)*N1*exp(-lambda1*t);
	val_ += -lambda1/(lambda2-lambda1)*lambda2/(lambda3-lambda2)*N1*exp(-lambda2*t);
	val_ += lambda1/(lambda3-lambda1)*lambda2/(lambda3-lambda2)*N1*exp(-lambda3*t);

	return val_; 
}
double bateman::Granddaughter2(double *x, double *par) {
	double t = x[0];

	//_____Path 1_____
	// mother
	double N1      = par[1];
	double lambda1 = par[2];
	double bm      = par[3];
	// daughter
	double lambda2 = par[4];
	double bd      = 1 - par[5]; 
	N1 *= bm;
	// this granddaughter
	double lambda3 = par[9];
	N1 *= bd; // number of mother nucleus finally ending in this branch

	double val_ = 0;
	val_ += lambda1/(lambda2-lambda1)*lambda2/(lambda3-lambda1)*N1*exp(-lambda1*t);
	val_ += -lambda1/(lambda2-lambda1)*lambda2/(lambda3-lambda2)*N1*exp(-lambda2*t);
	val_ += lambda1/(lambda3-lambda1)*lambda2/(lambda3-lambda2)*N1*exp(-lambda3*t);

	//_____Path 2_____
	// mother
	N1      = par[1]; 
	lambda1 = par[2];
	bm      = 1 - par[3]; 
	// daughter
	lambda2 = par[6];
	bd      = par[7]; 
	N1 *= bm;
	// this granddaughter
	lambda3 = par[9];
	N1 *= bd; // number of mother nucleus finally ending in this branch
	
	val_ += lambda1/(lambda2-lambda1)*lambda2/(lambda3-lambda1)*N1*exp(-lambda1*t);
	val_ += -lambda1/(lambda2-lambda1)*lambda2/(lambda3-lambda2)*N1*exp(-lambda2*t);
	val_ += lambda1/(lambda3-lambda1)*lambda2/(lambda3-lambda2)*N1*exp(-lambda3*t);

	
	return val_; 
}
double bateman::Granddaughter3(double *x, double *par) {
	double t = x[0];
	// mother
	double N1      = par[1];
	double lambda1 = par[2];
	double bm      = 1 - par[3]; 
	// daughter
	double lambda2 = par[6];
	double bd      = 1 - par[7]; 
	N1 *= bm;
	// this granddaughter
	double lambda3 = par[10];
	N1 *= bd; // number of mother nucleus finally ending in this branch

	double val_ = 0;
	val_ += lambda1/(lambda2-lambda1)*lambda2/(lambda3-lambda1)*N1*exp(-lambda1*t);
	val_ += -lambda1/(lambda2-lambda1)*lambda2/(lambda3-lambda2)*N1*exp(-lambda2*t);
	val_ += lambda1/(lambda3-lambda1)*lambda2/(lambda3-lambda2)*N1*exp(-lambda3*t);

	return val_; 
}

#endif
