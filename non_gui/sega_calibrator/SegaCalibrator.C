// Author: Yongchi Xiao
// Created: 03/2020

// UPDATED with ROOT 6.20

using namespace std;

#include "Selector2.hpp"

void SegaCalibrator(const char* fName,
					const int runNum, 
					const int chanNum) {
	gStyle->SetOptStat(0000);
	
	TFile *inroot = new TFile(fName, "READ");

	h1Sega->Add((TH1D*)inroot->Get(Form("h1SingleSega%d", chanNum)));
	h1Sega->SetTitle(Form("SeGA #%d; Energy [arb. u.]; Counts/bin",
						  chanNum));
	h1Sega->SetLineColor(kRed);
	
	h1Sega->GetXaxis()->SetRangeUser(10, 3000);

	c->cd();
	pSega = new TPad("pSega", "",
					 0.0, 0.0, 0.50, 1.0);
	pSega->SetLeftMargin(0.15);
	pSega->Draw("");
	// pSega->SetLogy();
	pSega->cd();
	h1Sega->Draw("hist");

	gPad->AddExec("exe",
                  Form("interactivetools::DoCalibration(%d,%d)", runNum, chanNum)); 

}
