// This scripts defines class Fitter
// Author: Yongchi Xiao
// Date: 07/17/2019


#ifndef FITTER_HPP
#define FITTER_HPP

// headers needed
#include"DecayCascade.hpp"
#include"RootTools.hpp"
#include"TextTools.hpp"

using namespace std;

class Fitter : public TObject {
private:
	DecayCascade *decayCascade;
	TH1D *hDecayTime;
	TF1 *fTotal; 
private:
	string name;
	double fitRange; 
	string fitOption;
	double halflife;
	double halflifeError;
public:
	Fitter(){;}
	Fitter(DecayCascade *dc_,
		   // const char* fName_,
		   TH1D *h1_, 
		   string fitOption_ = "RQ0"); 
	~Fitter(){;}
	//
	// void LoadHistogram(const char* fName); 
	string GetName() {return name;}
	double GetHalflife() {return halflife;}
	double GetHalflifeErr() {return halflifeError;}
	DecayCascade* GetDecayCascade() {return decayCascade;} 
	void CalculateHalflife();
	void Verbose();
	void ConstrainParams(double MHT);
	void Fit();
	TH1D *GetHistogram() {return hDecayTime; }
	TF1 *GetFitFunction() {return fTotal;}
}; 

Fitter::Fitter(DecayCascade *dc_,
			   // const char* fName_,
			   TH1D *h1_, 
			   string fitOption_) {
	decayCascade  = dc_;
	hDecayTime    = new TH1D(); 
	name          = dc_->GetMotherNucleus()->name;
	fitRange      = dc_->GetTimeWin(); 
	fitOption     = fitOption_;
	halflife      = 0;
	halflifeError = 0;
	// LoadHistogram(fName_);
	hDecayTime->Add(h1_); 
	fTotal        = dc_->GetTotalActiv(); 
}
// void Fitter::LoadHistogram(const char* fName) {
// 	hDecayTime->Add(roottools::GetDecayTimeDistribution(fName, 
// 														decayCascade->GetMotherNucleus()->name));
// 	hDecayTime->SetTitle(Form("%s;Time/ms;Counts/ms",
// 							  decayCascade->GetMotherNucleus()->name.c_str())); 
// }
void Fitter::CalculateHalflife() {
	halflife = 0.693/fTotal->GetParameter(2);
	halflifeError = fTotal->GetParError(2)/fTotal->GetParameter(2)*0.693/fTotal->GetParameter(2); 
}

void Fitter::Verbose() {
	
	// printf("=====================================\n"); 
	// printf("Mother nucleus: %s\nExpected halflife = %.2lf\n",
	// 	   decayCascade->GetMotherNucleus()->name.c_str(),
	// 	   decayCascade->GetMotherNucleus()->halflife);
	// printf("Measured halflife = %.2lf (pm) %.2lf (ms) \n",
	// 	   halflife,
	// 	   halflifeError); 
	// printf("=====================================\n"); 
}

void Fitter::ConstrainParams(double MHT) {
	double *parFit = decayCascade->GetParams();
	Nucleus *motherNucl = decayCascade->GetMotherNucleus(); 

	// printf("While constraining parameters BEFORE fitting...\n");
	// for(int i = 0; i < 12; i++) {
	// 	printf("parFit[%d] = %.3lf \n",
	// 		   i, parFit[i]); 
	// }
	
	// background - const/exp. amplitude
	fTotal->SetParLimits(0, 1e0, 1e9);
	// mother
	fTotal->SetParLimits(1, 1e0, 1e9);
	if(MHT > 999) 
		fTotal->SetParLimits(2, parFit[2]/3., parFit[2]*3.);// halflife
	else
		fTotal->FixParameter(2, 0.693/MHT); 
	fTotal->FixParameter(3, parFit[3]); 
	//	fTotal->FixParameter(4, parFit[4]); 
	// daughter 1
	fTotal->FixParameter(4, parFit[4]); 
	fTotal->FixParameter(5, parFit[5]); 
	//	fTotal->FixParameter(7, parFit[7]); 	
	// daughter 2
	fTotal->FixParameter(6, parFit[6]); 
	fTotal->FixParameter(7, parFit[7]); 
	//	fTotal->FixParameter(10, parFit[10]); 
	// granddaughter x3
	fTotal->FixParameter(8, parFit[8]); 
	fTotal->FixParameter(9, parFit[9]); 
	fTotal->FixParameter(10, parFit[10]); 
	// for exp. background only
	fTotal->SetParLimits(11,
						 parFit[11]/10000.,
						 parFit[11]*10000.); 
}

void Fitter::Fit() {
	// hDecayTime->Rebin(15); 
	hDecayTime->Fit(fTotal, fitOption.c_str());
	CalculateHalflife();
	Verbose();
	double *parBack = fTotal->GetParameters(); 
	decayCascade->FeedFitParams(parBack); 
}

#endif
