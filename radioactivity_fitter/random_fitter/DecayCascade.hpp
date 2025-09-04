// This script defines the decay cascade
// Author: Yongchi Xiao
// Date: 07/17/2019


#ifndef DECAY_CASCADE_HPP
#define DECAY_CASCADE_HPP

// ROOT default libs
#include"TH1D.h"
#include"TF1.h"
#include"TFile.h"

// needed headers
#include"Nuclei.hpp"
#include"BatemanRate2.hpp"
#include"TextTools.hpp"
#include"RootTools.hpp"

#include<cstdlib>

using namespace std; 
using namespace batemanrate; 

class DecayCascade : public TObject {
private:
	Nucleus *nucl[6]; 
private:
	double par[12];
	double timeWin;

private: 
	// activities
	TF1 *fTotal;
	TF1 *fMother;
	TF1 *fDaughter1, *fDaughter2;
	TF1 *fGranddaughter1, *fGranddaughter2, *fGranddaughter3;
	TF1 *fConstBackground;
	TF1 *fExpBackground; 
	int *shift; 
	
public:
	DecayCascade() {;}
	DecayCascade(double,
				 //const char* nucleus_);
				 Nucleus**); 
	~DecayCascade() {;}
	void AddNuclei(Nucleus** nuclPtr); 
	void InitializeParams();
	void InitializeRandomParams();
	void InitializeActivities(); 
	double *GetParams() {return par; }
	void FeedFitParams(double *fitPar);
	void SetTimeWin(double t_) {timeWin = t_; }
	double GetTimeWin() {return timeWin; }
	TF1* GetMotherActiv() {return fMother;}
	TF1* GetDaughterActiv(unsigned int i) {
		TF1 *f = 0; 
		switch(i) {
		case 1: f = fDaughter1; break;
		case 2: f = fDaughter2; break; 
		}
		return f; 
	}
	TF1* GetGranddaughterActiv(unsigned int i) {
		TF1 *f = 0;
		switch(i) {
		case 1: f = fGranddaughter1; break; 
		case 2: f = fGranddaughter2; break; 
		case 3: f = fGranddaughter3; break; 
		}
		return f; 
	}
	TF1 *GetTotalActiv() {
		return fTotal; 
	}
	TF1 *GetConstBackground() {
		return fConstBackground; 
	}
	TF1 *GetExpBackground() {
		return fExpBackground; 
	}
	Nucleus *GetMotherNucleus() {
		Nucleus *ptr = nucl[0]; 
		return ptr;
	}
	Nucleus *GetNucleus(int i) {
		Nucleus *ptr = nucl[i];
		return ptr; 
	}
	void GetParShift(int *shift_) {shift = shift_; }
	void ShiftBranchingRatios(); 

	
	ClassDef(DecayCascade, 1); 
}; 

DecayCascade::DecayCascade(double t_,
						   //const char* nucleus_) {
						   Nucleus **nucl_) {
	AddNuclei(nucl_);
	timeWin = t_; 
	//
	InitializeParams(); 
	InitializeActivities();
	//
}

// void DecayCascade::AddMotherNucleus(const char* nucleus_ = "") {
// 	// parse the name of the nucleus
// 	string element    = texttools::GetTextFromStrings(nucleus_);
// 	unsigned int iniA = texttools::GetIntegersFromStrings(nucleus_); 
// 	unsigned int iniZ = texttools::FindElementZ(element);
// 	unsigned int iniN = iniA - iniZ;
	
// 	// mother
// 	nucl[0] = roottools::GetNucleus(iniZ, iniN);
// 	// daughter
// 	nucl[1] = roottools::GetNucleus(iniZ+1, iniN-1); 
// 	nucl[2] = roottools::GetNucleus(iniZ+1, iniN-2);
// 	// granddaughter
// 	nucl[3] = roottools::GetNucleus(iniZ+2, iniN-2); 
// 	nucl[4] = roottools::GetNucleus(iniZ+2, iniN-3); 
// 	nucl[5] = roottools::GetNucleus(iniZ+2, iniN-4);

// 	// // verbose
// 	// for(int i = 0; i < 6; i++) {
// 	// 	nucl[i]->PrintName();
// 	// 	nucl[i]->PrintBranchingRatios(); 
// 	// }
// }

void DecayCascade::AddNuclei(Nucleus **nucl_) {
	nucl[0] = nucl_[0]; 
	nucl[1] = nucl_[1]; 
	nucl[2] = nucl_[2]; 
	nucl[3] = nucl_[3]; 
	nucl[4] = nucl_[4]; 
	nucl[5] = nucl_[5]; 
}

void DecayCascade::ShiftBranchingRatios() {
	// mother
	// nucl[0]->SetHalflife(); 
	nucl[0]->CalculateBranchingRatios(); 
	// daughter 1
	// nucl[1]->SetHalflife(); 
	nucl[1]->CalculateBranchingRatios(); 
	// daughter 2
	// nucl[2]->SetHalflife();
	nucl[2]->CalculateBranchingRatios(); 
	// // granddaughters
	// nucl[3]->SetHalflife();
	// nucl[4]->SetHalflife();
	// nucl[5]->SetHalflife();
}

void DecayCascade::InitializeParams() {
	// set parameters
	par[0]  = 100; // const. level OR. exp. amplitude
	// mother
	par[1]  = 1e4;
	par[2]  = 0.693/nucl[0]->halflife;
	par[3]  = nucl[0]->B0; 
	//	par[4]  = nucl[0]->betaBranch.at(1);
	// daughter 1
	par[4]  = 0.693/nucl[1]->halflife;
	par[5]  = nucl[1]->B0; 
	//	par[7]  = nucl[1]->betaBranch.at(1);
	// daughter 2
	par[6]  = 0.693/nucl[2]->halflife;
	par[7]  = nucl[2]->B0; 
	//	par[10] = nucl[2]->betaBranch.at(1);
	// granddaughter x3
	par[8] = 0.693/nucl[3]->halflife;
	par[9] = 0.693/nucl[4]->halflife;
	par[10] = 0.693/nucl[5]->halflife;
	// for exp. background only;
	// decay constant
	par[11] = 0.693/20000.; 

	// // verbose
	// printf("Initializing parameters...\n"); 
	// for(int i = 0; i < 12; i++) {
	// 	printf("par[%d] = %.3lf \n",
	// 		   i, par[i]); 
	// }
}

void DecayCascade::InitializeRandomParams() {
	// generate a random coefficient;
	double random[12] = {};
	for(int i = 0; i < 12; i++) {
		random[i] = 30.0*(0.5-rand()%100/100.0);
	}
	
	// set parameters
	par[0]  = 100; // const. level OR. exp. amplitude
	// mother
	par[1]  = 1e4;
	par[2]  = 0.693/(nucl[0]->halflife + random[2]*nucl[0]->halflifeError);
	par[3]  = nucl[0]->parB0; 
	//	par[4]  = nucl[0]->betaBranch.at(1);
	// daughter 1
	par[4]  = 0.693/(nucl[1]->halflife + random[4]*nucl[1]->halflifeError);
	par[5]  = nucl[1]->parB0; 
	//	par[7]  = nucl[1]->betaBranch.at(1);
	// daughter 2
	par[6]  = 0.693/(nucl[2]->halflife + random[6]*nucl[2]->halflifeError);
	par[7]  = nucl[2]->parB0; 
	//	par[10] = nucl[2]->betaBranch.at(1);
	// grandomdaughter x3
	par[8] = 0.693/(nucl[3]->halflife + random[3]*nucl[3]->halflifeError);
	par[9] = 0.693/(nucl[4]->halflife + random[4]*nucl[4]->halflifeError);
	par[10] = 0.693/(nucl[5]->halflife + random[5]*nucl[5]->halflifeError);
	// for exp. background only;
	// decay constant
	par[11] = 0.693/20000.; 

	// // verbose
	// printf("Initializing parameters...\n"); 
	// for(int i = 0; i < 12; i++) {
	// 	if(i == 3 || i == 5 | i == 7) {
	// 		printf("par[%d] = %.3lf \n",
	// 			   i, par[i]); 
	// 	}
	// }
}


void DecayCascade::InitializeActivities() {

	// total
	fTotal = new TF1("fTotal",
					 batemanrate::TotalRate,
					 0, timeWin+10, 12);
	fTotal->SetParameters(par);
	fTotal->SetLineColor(2);
	fTotal->SetMinimum(0.001); 
	// mother
	fMother = new TF1("fMother",
					  batemanrate::MotherRate,
					  0, timeWin+10, 12);
	fMother->SetParameters(par);
	fMother->SetLineColor(48);
	// daughter x2
	fDaughter1 = new TF1("fDaughter1",
						 batemanrate::Daughter1Rate,
						 0, timeWin+10, 12);
	fDaughter1->SetParameters(par);
	fDaughter1->SetLineColor(3);
	//
	fDaughter2 = new TF1("fDaughter2",
						 batemanrate::Daughter2Rate,
						 0, timeWin+10, 12);
	fDaughter2->SetParameters(par);
	fDaughter2->SetLineColor(4);
	
	// granddaughter x3
	fGranddaughter1 = new TF1("fGranddaughter1",
							  batemanrate::Granddaughter1Rate,
							  0, timeWin+10, 12);
	fGranddaughter1->SetParameters(par);
	fGranddaughter1->SetLineColor(5); 
	//
	fGranddaughter2 = new TF1("fGranddaughter2",
							  batemanrate::Granddaughter2Rate,
							  0, timeWin+10, 12);
	fGranddaughter2->SetParameters(par);
	fGranddaughter2->SetLineColor(6); 
	//
	fGranddaughter3 = new TF1("fGranddaughter3",
							  batemanrate::Granddaughter3Rate,
							  0, timeWin+10, 12);
	fGranddaughter3->SetParameters(par);
	fGranddaughter3->SetLineColor(7);
	// below are different background
	fConstBackground = new TF1("fConstBackground",
							   batemanrate::ConstBackground,
							   0, timeWin+10, 12);
	fConstBackground->SetParameters(par);
	fConstBackground->SetLineColor(1);
	//
	fExpBackground = new TF1("fExpBackground",
							 batemanrate::ExpBackground,
							 0, timeWin+10, 12);
	fExpBackground->SetParameters(par);
	fExpBackground->SetLineColor(1); 
}

void DecayCascade::FeedFitParams(double *fitPar) {
	fTotal->SetParameters(fitPar);
	fMother->SetParameters(fitPar);
	fDaughter1->SetParameters(fitPar);
	fDaughter2->SetParameters(fitPar);
	fGranddaughter1->SetParameters(fitPar);
	fGranddaughter2->SetParameters(fitPar);
	fGranddaughter3->SetParameters(fitPar);
	fConstBackground->SetParameters(fitPar);
	fExpBackground->SetParameters(fitPar); 
}


#endif
