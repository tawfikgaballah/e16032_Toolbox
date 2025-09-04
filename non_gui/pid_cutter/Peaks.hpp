// Here defines the 2d function
// to describe the global distribution of peaks
// on PID
#ifndef PEAKS_HPP
#define PEAKS_HPP

using namespace std;

#include"Parameters.hpp"

double Gaus2d(double *x, double *par) {
	double value = 0;

	double norm = par[0];
	double xMean = par[1];
	double xSigma = par[2];
	double yMean = par[3];
	double ySigma = par[4]; 

	value += norm*TMath::Gaus(x[0], xMean, xSigma)*TMath::Gaus(x[1], yMean, ySigma); 
	
	return value; 
}









#endif
